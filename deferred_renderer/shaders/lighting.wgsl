struct VertexOutput {
    @builtin(position) position: vec4f,
    @location(0) uv: vec2f,
}

@vertex
fn vs_main(@builtin(vertex_index) vertexIndex: u32) -> VertexOutput {
    // Generates a full-screen triangle spanning clip space
    let pos = array<vec2f, 3>(
        vec2f(-1.0, -1.0),
        vec2f( 3.0, -1.0),
        vec2f(-1.0,  3.0)
    );
    
    var out: VertexOutput;
    out.position = vec4f(pos[vertexIndex], 0.0, 1.0);
    // Maps positions from [-1, 1] to UV [0, 1] space
    out.uv = pos[vertexIndex] * vec2f(0.5, -0.5) + vec2f(0.5, 0.5);
    return out;
}

struct PointLight {
    position: vec3f,
    radius: f32,
    color: vec3f,
}

struct DirectionalLight {
    direction: vec3f,
    color: vec3f,
}

struct Lights {
    camera_world_position: vec3f,
    //point_lights: array<PointLight>,
    point_lights: array<PointLight, 3>,
    //directional_lights: array<DirectionalLight>,
    directional_lights: array<DirectionalLight, 3>,
}

const PI:f32 = 3.14159265359;

@group(0) @binding(0) var texture_sampler : sampler;
@group(0) @binding(1) var world_position_texture : texture_2d<f32>;
@group(0) @binding(2) var albedo_texture : texture_2d<f32>;
@group(0) @binding(3) var normal_texture : texture_2d<f32>;
@group(0) @binding(4) var roughness_metallic_texture : texture_2d<f32>;
//@group(0) @binding(5) var<storage> lights : Lights;
//@group(0) @binding(5) var<uniform> lights : Lights;

fn DistributionGGX(N:vec3f, H:vec3f, roughness:f32) -> f32
{
    let a      = roughness*roughness;
    let a2     = a*a;
    let NdotH  = max(dot(N, H), 0.0);
    let NdotH2 = NdotH*NdotH;
	
    let num   = a2;
    var denom = (NdotH2 * (a2 - 1.0) + 1.0);
    denom = PI * denom * denom;
	
    return num / denom;
}

fn GeometrySchlickGGX(NdotV:f32, roughness:f32) -> f32
{
    let r = (roughness + 1.0);
    let k = (r*r) / 8.0;

    let num   = NdotV;
    let denom = NdotV * (1.0 - k) + k;
	
    return num / denom;
}

fn GeometrySmith( N:vec3f, V:vec3f, L:vec3f, roughness:f32) -> f32
{
    let NdotV = max(dot(N, V), 0.0);
    let NdotL = max(dot(N, L), 0.0);
    let ggx2  = GeometrySchlickGGX(NdotV, roughness);
    let ggx1  = GeometrySchlickGGX(NdotL, roughness);
	
    return ggx1 * ggx2;
}

fn FresnelSchlick(cosTheta:f32, F0:vec3f) -> vec3f
{
    return F0 + (1.0 - F0) * pow(clamp(1.0 - cosTheta, 0.0, 1.0), 5.0);
}  

@fragment
fn fs_main(in: VertexOutput) -> @location(0) vec4f {
/*
    let normal = textureSample(normal_texture, texture_sampler, in.uv).xyz * 2.0 - 1.0;
    let albedo = textureSample(albedo_texture, texture_sampler, in.uv).rgb;

    let light_direction = normalize(vec3f(0,1,-1));
    let light_color = vec3f(1,1,1);
    let color = light_color * albedo * max(dot(normal, light_direction), 0);
    
    //return vec4f(pow(color, vec3f(1.0/2.2)), 1);
    return vec4f(color, 1);
*/
    let normal = textureSample(normal_texture, texture_sampler, in.uv).xyz * 2.0 - 1.0;
    let world_position = textureSample(world_position_texture, texture_sampler, in.uv).xyz;
    //let view_vector = normalize(lights.camera_world_position - world_position);
    let view_vector = normalize(vec3f(0, 0, -2) - world_position);
    let albedo = textureSample(albedo_texture, texture_sampler, in.uv).rgb;
    let roughness_metallic = textureSample(roughness_metallic_texture, texture_sampler, in.uv).xy;

    let F0 = mix(vec3f(0.04), albedo, roughness_metallic.y);

    //let num_lights = arraylength(&lights.point_lights);
    let num_lights: u32 = 1;
    var point_lights: array<PointLight, 3>;
    point_lights[0].position = vec3f(0,2,-2);
    point_lights[0].color = vec3f(.5,.5,.5);

    var Lo = vec3f(0.0);

    for (var i: u32 = 0; i < num_lights; i++) {
        let point_light = point_lights[i];

        let light_vector = normalize(point_light.position - world_position);
        let half_vector = normalize(view_vector + light_vector);

        let distance = length(point_light.position - world_position);
        let attenuation = 1.0 / (distance * distance);
        let radiance = point_light.color * attenuation;

        // cook-torrance brdf
        let NDF = DistributionGGX(normal, half_vector, roughness_metallic.x);
        let G = GeometrySmith(normal, view_vector, light_vector, roughness_metallic.x);
        let F = FresnelSchlick(max(dot(half_vector, view_vector), 0.0), F0);

        let kS = F;
        var kD = vec3f(1.0) - kS;
        kD *= 1.0 - roughness_metallic.y;

        let NdotL = max(dot(normal, light_vector), 0.0);

        let numerator = NDF * G * F;
        let denominator = 4.0 * max(dot(normal, view_vector), 0.0) * NdotL + 0.0001;
        let specular = numerator / denominator;
        
        Lo += (kD * albedo / PI + specular) * radiance * NdotL;
    }

    //let ambient = vec3f(0.003) * albedo; // * ao
    //var color = ambient + Lo;
    var color = Lo;
    //color = color / (color + vec3(1.0));

    // gamma/srgb
    color = pow(color, vec3f(1.0/2.2));
    //color = pow(color, vec3f(2.2));

    return vec4(color, 1.0);        
}
