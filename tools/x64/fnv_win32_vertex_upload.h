#pragma once
#include "fnv_dx9_vertex_buffers.h"

class NiGeometryData;
class NiGeometryBufferData;
class NiVBChip;
class NiSkinInstance;

namespace FnvVertexUpload {
// The console and terrain units only have partial views of the partition.
// The owner resolves the type and checks all offsets before using it.
struct Layout {
    unsigned fvf, stride, position, weights, normal, color, uv;
};
void Describe(NiGeometryData*, const void* partition, Layout&);
bool Ready(const NiGeometryBufferData*);
bool Allocate(NiGeometryBufferData*, unsigned stream);
NiVBChip* Pack(NiDX9VertexBufferManager*, NiGeometryData*, NiSkinInstance*,
               unsigned dirty, NiVBChip*, char* destination);
NiVBChip* PackSkinned(NiDX9VertexBufferManager*, NiGeometryData*, NiSkinInstance*,
                      const void* partition, unsigned dirty, NiVBChip*, char* destination);
void BindDeclaration(NiGeometryBufferData*, unsigned declaration);
}
