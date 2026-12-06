# Rigel Mesh Format

This is a little endian binary format.

Todo:
 - Add scene graph support
 - Make separate types for any sepcific WGPU types such as WGPUVertexFormat.

## Primitive Types
|type|size|
|---|---|
|byte|8 bits|
|uint8|1 byte [0,255]|
|uint16|2 bytes [0,32767]|
|int32|4 bytes [-2^31, 2^31]|
|uint32|4 bytes [0, 2^32-1]|
|uint64|8 bytes [0, 2^64-1]|
|float|4 bytes single precision float|
|string|uint16 length followed by length bytes|

## Header
|Field|Type|Value|
|---|---|---|
|file_id|UUID v4|8187d967-2486-49ec-b823-80328e9c9cb0|
|version|uint16|1|

## Chunk
A chunk will have a size, type, and version. This is meant so that chunks can be skipped if not supported by a parser for example.

|Field|Type|Value|
|---|---|---|
|type|uint16|See table for types.|
|version|uint16|Version of the format of this chunk.|
|size|uint64|Size in bytes, starting at the beginning of the chunk itself, which would be the next byte after this field.|

## Chunk Types
|Type|Value|
|---|---|
|Vertex Buffer|1|
|Vertex Buffer Layout|2|
|Index Buffer|3|
|Sphere Bounding Volume|4|
|AABB Bounding Volume|5|
|OBB Bounding Volume|6|
|Material|7|

### Vertex Buffer

|Field|Type|Value|
|---|---|---|
|type|uint16|1|
|version|uint16|1|
|size|uint64|dynamic|
|buffer_size|uint64|Size in bytes of the following buffer field.|
|buffer|byte[buffer_size]||
|topology|WGPUPrimitiveTopology||

### Vertex Layout

|Field|Type|Value|
|---|---|---|
|type|uint16|2|
|version|uint16|1|
|size|uint64|dynamic|
|step_mode|WGPUVertexStepMode||
|stride|uint64|Stride in bytes of each vertex.|
|attribute_count|uint64|Number of attributes in each vertex.|
|attribute[attribute_count]|Attribute (see below)||

Attribute

|Field|Type|Value|
|---|---|---|
|format|WGPUVertexFormat||
|offset|uint64||
|shader_location|uint32||

### Index Buffer
|Field|Type|Value|
|---|---|---|
|type|uint16|3|
|version|uint16|1|
|size|uint64|dynamic|
|format|WGPUIndexFormat||
|buffer_size|uint64|Size in bytes of the following buffer field.|
|buffer|byte[buffer_size]|
|index_count|uint32||

### Sphere Bounding Volume
|Field|Type|Value|
|---|---|---|
|type|uint16|4|
|version|uint16|1|
|size|uint64|16|
|center|float[3]||
|radius|float||

### AABB Bounding Volume
|Field|Type|Value|
|---|---|---|
|type|uint16|5|
|version|uint16|1|
|size|uint64|24|
|min|float[3]||
|max|float[3]||

### OBB Bounding Volume
|Field|Type|Value|
|---|---|---|
|type|uint16|6|
|version|uint16|1|
|size|uint64|48|
|center|float[3]||
|half_x_axis|float[3]||
|half_y_axis|float[3]||
|half_z_axis|float[3]||

### Material
|Field|Type|Value|
|---|---|---|
|type|uint16|7|
|version|uint16|1|
|size|uint64|dynamic|
|albedo|Albedo||
|roughness_metallic|RoughnessMetallic||
|emissive|Texture||
|normal|Texture||
|occlusion|Texture||

Texture

Albedo

|Field|Type|Value|
|---|---|---|
|source|int32|1 = none, 2 = embedded, 3 = file When none is used only the factor will be applied.|
|embedded|EmebddedTexture|Only present if source = 2 Format will be RGBA8|
|file|string|Only present if source = 3|
|factor|float[4]|r,g,b,a [0,1] Only present if source = 1|

RoughnessMetallic

|Field|Type|Value|
|---|---|---|
|source|int32|1 = none, 2 = embedded, 3  = file When none is used only the factor will be applied.|
|embedded|EmebddedTexture|Only present if source = 2 Format will be RG8|
|file|string|Only present if source = 3|
|factor|float[2]|metallic, roughness [0,1] Only present if source = 1|

Emissive

|Field|Type|Value|
|---|---|---|
|source|int32|1 = none, 2 = embedded, 3  = file When none is used only the factor will be applied.|
|embedded|EmebddedTexture|Only present if source = 2 Format will be RGB8|
|file|string|Only present if source = 3|
|factor|float[3]|r,g,b [0,1] Only present if source = 1|

Normal

|Field|Type|Value|
|---|---|---|
|source|int32|1 = none, 2 = embedded, 3  = file When none is used only the factor will be applied.|
|embedded|EmebddedTexture|Only present if source = 2 Format will be RGB8|
|file|string|Only present if source = 3|

Occlusion

|Field|Type|Value|
|---|---|---|
|source|int32|1 = none, 2 = embedded, 3  = file When none is used only the factor will be applied.|
|embedded|EmebddedTexture|Only present if source = 2 Format will be R8|
|file|string|Only present if source = 3|

EmebddedTexture

|Field|Type|Value|
|---|---|---|
|width|uint32|Width of image|
|height|uint32|Height of image|
|format|R8 (1byte),RG8 (2 bytes),RGB8 (3 bytes),RGBA8 (4 bytes)||
|data|```byte[width*height*sizeof(format)]```|
