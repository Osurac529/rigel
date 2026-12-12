# Engine Design

This will describe the goals of the engine design.

The Engine should hold a collection of pipelines. Each pipeline should have a signature that uniquely identifies its capabilities. The Engine should have a collection of assets. Each asset should have a signature that describes its requirements from a pipeline. An asset should be matched to a pipeline based on the pipeline's signature and the asset's signature.

The Engine should be able to draw the assets. The assets should be sorted in a way that minimizes the amount of state switching in the GPU.
1. For each pipeline, draw it's assets.
1. The asset's should be sorted by material so the material is bound once.

Asset
An asset holds the data to render an object as well as other information such as a scene graph, collider, bounding volume.

There can be one monolithic vertex buffer, each asset references the vertex buffer and holds its offsets into the vertex buffer. There can also be one monolithic index buffer and it can hold its offset into the index buffer.

All assets could be treated as instances even if there is only one instance of that asset.

The Engine can hold vertex and index buffers. Assets reference the vertex and index buffer with offets.

class Engine
- list<pipeline> pipelines
// vertex_buffers is a list because there might be different formats
- list<VertexBuffer> vertex_buffers
- list<IndexBuffer> index_buffers
- list<Asset> assets
- list<Material> materials

The Engine creates a render pass encoder. For each pipeline it binds it to the render pass encoder.

class Asset
- int: vertex_buffer_index
- int: index_buffer_index
- int: index_count
- int: index_offset
- int: vertex_offset
- int: material_index

Binding order:
1. pipeline
1. vertexbuffer
1. indexbuffer
1. material
1. asset

```
render_pass_encoder = Create()

for pipeline in pipelines:
	 render_pass_encoder.SetPipeline(pipeline)
	 render_pass_encoder.SetVertexBuffer(0, vertex_buffer)
	 render_pass_encoder.SetIndexBuffer(index_buffer)
	 render_pass_encoder.SetBindGroup(0, per_frame_uniform)

	 for material in materials:
		render_pass_encoder.SetBindGroup(1, material)

		for asset in assets:
			render_pass_encoder.SetBindGroup(2, asset.uniform)
			render_pass_encoder.DrawIndexed(asset.index_count, )

render_pass_encoder.End()
```

Idea: The asset can define enough requirements that the pipeline can be built dynamically and then if another asset needs the same pipeline it can be reused. Including the shaders.

If the asset defines:
- vertex buffer layouts
	- shader locations and types
- material
	- which texture of the material goes with which texture coordinates
- primitive state
	- topology
	- front face (ccw, cw)
	- cull mode (none, back, front)
	- depth buffer required (true, false)
- index buffer/format


An asset file should contain:
- vertex buffer layouts
- monolithic vertex buffers
  - each vertex buffer declares which vertex buffer layout applies
- monolithic index buffers
  - holds index format
- samplers	
- textures
  - which sampler to use
- materials
  - which textures to use
  - which texture coordinates attribute to use for a texture, this is not part of the material itself but here to facilitate code generation of fragment shader
- assets:
  - which vertex buffers to use
  - offset into vertex buffer
  - which index buffer to use
  - offset into index buffer
  - index count
  - which material to use
  - topology, front face, cull mode, depth buffer required
  - instance transforms, array of 4x4 matrices (optional)
- hierarchies
  - parent/child relationships between assets with 4x4 matrices
  - nodes array:
	- array of nodes where each node and refer to other nodes by index
	- node field possible combinations:
		- matrix and children (usually root node)
		- matrix, children and an asset
		- matrix and asset
		- asset

Based on an asset file should be able to automatically generate:
 - pipeline
 - vertex shader
	- which vertex attributes are available
	- position, normal, tangent, texture coordiantes
	- position, normal, tangent, texture coordiantes 0, texture coordiantes 1
	- position, normal
 - fragment shader
	- which texture coordinates apply to which material texture:
	  -	textureSample(material_texture_0, texture_sampler, in.texture_coordinate_0)
	  -	textureSample(material_texture_1, texture_sampler, in.texture_coordinate_1)
	- which sampler applies to which texture

To build an asset file a json configuration could be used:
{
"assets":[
{
"name": "Asteroid",
"geometry": "C:\path\asteroid.obj",
// material is optional.
// if not provided here then the geometry file can provide it.
// if not in geometry file then a default material will be used.
"material":
{
// two albedo fields mutually exclusive, default: albedo_value 1,1,1,1
"albedo": "C:\path\albedo.png",
"albedo_value": [1,1,1,1],

// two roughness fields are mutually exclusive, default: roughness_value 0
"roughness": "C:\path\roughness.png",
"roughness_value": 0.5,

// two metallic fields are mutually exclusive, default: metallic_value 0
"metallic": "C:\path\metallic.png",
"metallic_value": 0.5,

// if this field is present then roughness, roughness_value, metallic and metallic_value cannot be present
// default: roughness_value 0, metallic_value 0
"roughness_metallic": "C:\\path\\roughness_metallic.png",

// two emissive fields mutually exclusive, default: emissive_value 0,0,0
"emissive": "C:\\path\\emissive.png",
"emissive_value": [1,1,1]

// optional, no default
"normal": "C:\\path\\normal.png",

// optional, no default
"occlusion": "C:\\path\\occlusion.png",
},
{
"name": "Box",
"geometry": "C:\path\box.glb"
}
}
]
}