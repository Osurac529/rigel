# Scene Graph

The scene graph will primarily handle parent/child relationships such as matrices, so that rotations/translations can be relative to a parent.

## Node Types
1. Node - Has Traverse method all dependents need to implement.
1. Leaf - Is a Node. Has no children, has a parent.
1. Scene - Is not a Node. Has children, has no parent.
1. Group - Is a Node. Has children, has a parent.
1. Transform - Is a Group. Has a matrix.
1. Renderable - Is a Leaf. Has an asset.

## Concept
A scene graph will be traversed to apply parent nodes to child nodes and during travesal no rendering occurs, instead the traversal records the state at each node and what needs to be drawn. Once everything is gathered then things can be sorted by pipeline, then by material.

The scene graph traversal happens first, then actual rendering this is to avoid switching between pipelines and materials too much.

The goal is for the GPU to do most of the culling, not the scene graph.

A Scene node (has no parents, has children, cannot be added as a child of any node) could have vertex buffers in it and each renderable references a vertex buffer with offsets instead of holding a vertex buffer itself.