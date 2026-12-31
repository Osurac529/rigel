struct PerFrameUniforms
{
    world_to_camera: mat4x4f,
    camera_to_projection: mat4x4f
};

struct PerDrawUniforms
{
    local_to_world: mat4x4f,
    normal_transform: mat3x3f
};

@group(0) @binding(0) var<uniform> per_frame_uniforms : PerFrameUniforms;
@group(2) @binding(0) var<uniform> per_draw_uniforms : PerDrawUniforms;
@group(2) @binding(1) var<storage, read> joint_matrices : array<mat4x4f>;

struct VertexInput
{
    // locations match geometry::AttributeIDs
    @location(0) position: vec3f,
    @location(1) normal: vec3f,
    @location(2) tangent: vec4f,
    @location(3) texture_coordinate_0: vec2f,
    @location(4) texture_coordinate_1: vec2f,
    @location(10) joint_0: vec4u,
    @location(13) weight_0: vec4f,
};

struct FragmentInput
{
    @builtin(position) position: vec4f,
    @location(0) world_position: vec3f,
    @location(1) world_tangent: vec3f,
    @location(2) world_normal: vec3f,
    @location(3) texture_coordinate_0: vec2f,
    @location(4) texture_coordinate_1: vec2f,
    @location(5) @interpolate(flat) handedness: f32,
};

@vertex
fn vs_main(in: VertexInput) -> FragmentInput {
    var out: FragmentInput;

    let skin_matrix = in.weight_0.x * joint_matrices[in.joint_0.x] +
                      in.weight_0.y * joint_matrices[in.joint_0.y] +
                      in.weight_0.z * joint_matrices[in.joint_0.z] +
                      in.weight_0.w * joint_matrices[in.joint_0.w];

    out.world_position = (per_draw_uniforms.local_to_world * skin_matrix * vec4f(in.position, 1)).xyz;

    out.position = per_frame_uniforms.camera_to_projection * 
                   per_frame_uniforms.world_to_camera * 
                   vec4f(out.world_position, 1);

    out.texture_coordinate_0 = in.texture_coordinate_0;
    out.texture_coordinate_1 = in.texture_coordinate_1;

    // Gram-Schmidt re-orthogonalize
    // This is theoretically not necessary but we will keep it since compressing
    // tangents into low-precision formats may cause some drift, will experiment with this.
    let tangent = normalize(in.tangent.xyz - dot(in.tangent.xyz, in.normal) * in.normal);

    out.world_tangent = per_draw_uniforms.normal_transform * tangent;

    out.world_normal = per_draw_uniforms.normal_transform * in.normal;

    out.handedness = in.tangent.w;

    return out;
}

struct FragmentOutput
{
    @location(0) world_position : vec4f,
    @location(1) world_normal : vec4f,
    @location(2) albedo : vec4f,
    @location(3) roughness_metallic : vec2f,
    //@location(4) light_accumulation: vec4f
};


@group(1) @binding(0) var albedo_texture : texture_2d<f32>;
@group(1) @binding(1) var normal_texture : texture_2d<f32>;
@group(1) @binding(2) var roughness_texture : texture_2d<f32>;
@group(1) @binding(3) var metallic_texture : texture_2d<f32>;
@group(1) @binding(4) var emissive_texture : texture_2d<f32>;
@group(1) @binding(5) var occlusion_texture : texture_2d<f32>;
@group(1) @binding(6) var albedo_sampler : sampler;
@group(1) @binding(7) var normal_sampler : sampler;
@group(1) @binding(8) var roughness_sampler : sampler;
@group(1) @binding(9) var metallic_sampler : sampler;
@group(1) @binding(10) var emissive_sampler : sampler;
@group(1) @binding(11) var occlusion_sampler : sampler;
// 0 = albedo, 1 = normal, 2 = roughness, 3 = metallic, 4 = emissive, 5 = occlusion
@group(1) @binding(12) var<uniform> texture_coordinates_map : array<vec4u, 6>;

@fragment
fn fs_main(in: FragmentInput) -> FragmentOutput {
    var out: FragmentOutput;

    let world_normal = normalize(in.world_normal);
    var world_tangent = normalize(in.world_tangent);

    // Gram-Schmidt orthogonalization to fix interpolation drift
    world_tangent = normalize(world_tangent - dot(world_tangent, world_normal) * world_normal);

    // reconstruct bi-tangent
    let world_bi_tangent = cross(world_normal, world_tangent) * in.handedness;

    let TBN = mat3x3f(world_tangent, world_bi_tangent, world_normal);

    // unpack from [0,1] to [-1,1]
    let tangent = textureSample(normal_texture, normal_sampler, select(in.texture_coordinate_0,in.texture_coordinate_1,0 == texture_coordinates_map[1].x)).xyz * 2.0 - 1.0;

    // pack from [-1,1] to [0,1]
    out.world_normal = vec4f(normalize(TBN * tangent) * 0.5 + 0.5, 1);

    out.world_position = vec4f(in.world_position, textureSample(occlusion_texture, occlusion_sampler, select(in.texture_coordinate_0,in.texture_coordinate_1,0 == texture_coordinates_map[5].x)).r);

    out.albedo = textureSample(albedo_texture, albedo_sampler, select(in.texture_coordinate_0,in.texture_coordinate_1,0 == texture_coordinates_map[0].x)).rgba;

    out.roughness_metallic = vec2f(textureSample(roughness_texture, roughness_sampler, select(in.texture_coordinate_0,in.texture_coordinate_1,0 == texture_coordinates_map[2].x)).r,
                                   textureSample(metallic_texture, metallic_sampler, select(in.texture_coordinate_0,in.texture_coordinate_1,0 == texture_coordinates_map[3].x)).r);

    //out.light_accumulation.rgb = textureSample(emissive_texture, emissive_sampler, select(in.texture_coordinate_0,in.texture_coordinate_1,0 == texture_coordinates_map[4].x)).rgb;

    return out;
}
