#pragma once

// E6FBB0: ECX is the renderer. Preserve the original two stack arguments
// for shader packets using private views of the renderer and NiTransform.
namespace FnvWorld {
void __fastcall SetModelTransform(void* renderer, void*, const void* transform, bool push);
void __fastcall ApplyGeometryTransforms(void* renderer, void*, void* skin, void* partition, const void* transform);
void SetVertexBlendCount(void* state, unsigned count);
}
