// Fixed-function vertex fallbacks shared by prepacking and live geometry.
#include "fnv_win32_vertex_upload.h"
#include "fnv_win32_geometry_groups.h"
#include "fnv_asm_helpers.h"
#include "BSShaderStage.h"
#include <d3d9.h>
#include <cstdio>
#include <cstring>

void __fastcall SetGeometryGroupIndex(NiGeometryBufferData*, int, int);
void __fastcall SetVertexDeclaration(NiGeometryBufferData*, int, COMUnknownInterface*);
void __stdcall CopyStridedElements(char*, char*, unsigned, unsigned, unsigned);
void FnvDeformVertices(const NiSkinInstance*, const NiPoint3*, const NiPoint3*, unsigned,
                       NiPoint3*, NiPoint3*, NiPoint3*, NiPoint3*, unsigned);

namespace FnvVertexUpload {
static_assert(offsetof(FnvPartition, m_usBones) == 0x20 && offsetof(FnvPartition, m_usVertices) == 0x1c);
static_assert(offsetof(FnvPartition, m_pfWeights) == 8 && offsetof(FnvPartition, m_pusVertexMap) == 0xc);
static_assert(offsetof(FnvPartition, m_pkBuffData) == 0x28 && offsetof(NiGeometryData, m_pkBuffData) == 0x34);
static_assert(offsetof(NiVBChip, m_pkVB) == 8 && offsetof(NiVBChip, m_uiOffset) == 0xc);
static_assert(offsetof(NiVBChip, m_uiLockFlags) == 0x10 && offsetof(NiVBChip, m_uiSize) == 0x14);

// E8C120: no declared UV set still reserves TEX1. Only a real set
// participates in the stage clamp and in the actual UV copy.
void Describe(NiGeometryData* data, const void* partition, Layout& out)
{
    const auto* part = static_cast<const FnvPartition*>(partition);
    out.position = 0;
    out.weights = 12;
    const bool blend = part && part->m_usBones;
    out.fvf = blend ? D3DFVF_XYZB3 : D3DFVF_XYZ;
    out.stride = blend ? 24 : 12;
    if (data->m_pkNormal) {
        out.fvf |= D3DFVF_NORMAL;
        out.normal = out.stride;
        out.stride += 12;
    }
    if (data->m_pkColor) {
        out.fvf |= D3DFVF_DIFFUSE;
        out.color = out.stride;
        out.stride += 4;
    }
    if (!(data->m_usDataFlags & 1) || BSStageState::maxBlendStages) {
        out.fvf |= D3DFVF_TEX1;
        out.uv = out.stride;
        out.stride += 8;
    }
}

// E8EEB0. Zero streams is not a cached packet.
bool Ready(const NiGeometryBufferData* data)
{
    static_assert(offsetof(NiGeometryBufferData, m_uiRegisterStreamCount) == 0x20);
    static_assert(offsetof(NiGeometryBufferData, m_ppkVertexBuffers) == 0x28);
    for (unsigned i = 0; i < data->m_uiRegisterStreamCount; ++i) {
        auto* chip = data->m_ppkVertexBuffers[i];
        if (!chip || !chip->m_pkVB)
            return false;
    }
    return data->m_uiRegisterStreamCount != 0;
}

// E8BFA0. Preserve the old group across the release and allocation calls.
bool Allocate(NiGeometryBufferData* data, unsigned stream)
{
    auto* group = data->m_pkOwnerGroup;
    group->ReleaseChip(data, stream);
    auto* chip = group->CreateChip(data, stream);
    if (chip && stream < data->m_uiRegisterStreamCount)
        data->m_ppkVertexBuffers[stream] = chip;
    return chip != nullptr;
}

void BindDeclaration(NiGeometryBufferData* data, unsigned declaration)
{
    SetVertexDeclaration(data, 0, reinterpret_cast<COMUnknownInterface*>(declaration));
}

static bool reusable(NiVBChip* chip, const Layout& layout, unsigned count)
{
    if (!chip || !chip->m_pkVB)
        return false;
    D3DVERTEXBUFFER_DESC desc;
    chip->m_pkVB->GetDesc(&desc);
    return desc.Format == D3DFMT_VERTEXDATA && desc.FVF == layout.fvf &&
           desc.Size >= count * layout.stride;
}

static unsigned argb(const NiColorA& color)
{
    // Both PC routines round the intermediate float via FISTP; no clamping.
    auto byteValue = [](float v) { return static_cast<unsigned>(fnv_FloatToInt(float(v * 255.0))); };
    return byteValue(color.a) << 24 | byteValue(color.r) << 16 |
           byteValue(color.g) << 8 | byteValue(color.b);
}

static void packWeights(const FnvPartition& part, char* out, unsigned stride)
{
    // E8CA0A: the legacy FVF path reads +20, not +24. For two or
    // four components the final weight is implicit.
    const unsigned n = part.m_usBones;
    const unsigned stored = n && n != 1 && n != 3 ? n - 1 : n;
    const float* weights = part.m_pfWeights;
    for (unsigned i = 0; i < part.m_usVertices; ++i) {
        float remainder = 1.0f;
        for (unsigned j = 0; j < n; ++j)
            remainder -= weights[j];
        if (fabsf(remainder) > 1.e-5f) {
            char message[256];
            std::snprintf(message, sizeof(message),
                "ILLEGAL WEIGHTS! Vertex %4d - Weight Sum %8.5f  (%8.5f)\n",
                i, 1.0 - remainder, double(remainder));
        }
        if (stored) {
            std::memcpy(out, weights, stored * sizeof(float));
            weights += n;
            out += stride;
        }
    }
}

static NiVBChip* upload(NiDX9VertexBufferManager* manager, NiGeometryData* data,
    NiSkinInstance* skin, const FnvPartition* part, unsigned dirty, NiVBChip* chip, char* out)
{
    const unsigned count = part ? part->m_usVertices : data->GetVertexCount();
    if (!part && !count)
        return chip;
    auto* positions = data->m_pkVertex;
    auto* normals = data->m_pkNormal;
    auto* colors = data->m_pkColor;
    const bool uv = (data->m_usDataFlags & 1) && BSStageState::maxBlendStages;
    const auto* map = part ? part->m_pusVertexMap : nullptr;
    Layout layout{};
    Describe(data, part, layout);
    auto* packet = static_cast<NiGeometryBufferData*>(part ? part->m_pkBuffData : data->m_pkBuffData);
    SetGeometryGroupIndex(packet, 0, layout.fvf);
    if (packet->m_uiRegisterStreamCount)
        packet->m_puiVertexStrides[0] = layout.stride;
    const bool ownLock = !out;
    if (ownLock) {
        if (!reusable(chip, layout, count)) {
            if (!Allocate(packet, 0))
                return nullptr;
            chip = packet->m_ppkVertexBuffers[0];
            dirty = 0xfff;
        }
        out = manager->LockVB(chip->m_pkVB, chip->m_uiOffset, chip->m_uiSize, chip->m_uiLockFlags);
    }

    const unsigned stride = layout.stride;
    if (part) {
        if (positions && (dirty & 1)) {
            for (unsigned i = 0; i < count; ++i)
                std::memcpy(out + stride * i, positions + map[i], 12);
            packWeights(*part, out + layout.weights, stride);
        }
        if (normals && (dirty & 2))
            for (unsigned i = 0; i < count; ++i)
                std::memcpy(out + layout.normal + stride * i, normals + map[i], 12);
    } else if (skin) {
        if (positions && (dirty & 1))
            FnvDeformVertices(skin, positions, normals, data->m_usVertices,
                reinterpret_cast<NiPoint3*>(out),
                normals ? reinterpret_cast<NiPoint3*>(out + layout.normal) : nullptr,
                nullptr, nullptr, stride);
    } else {
        if (positions && (dirty & 1))
            CopyStridedElements(out, reinterpret_cast<char*>(positions), stride, 12, count);
        if (normals && (dirty & 2))
            CopyStridedElements(out + layout.normal, reinterpret_cast<char*>(normals), stride, 12, count);
    }
    if (colors && (dirty & 4))
        for (unsigned i = 0; i < count; ++i) {
            const unsigned packed = argb(colors[part ? map[i] : i]);
            std::memcpy(out + layout.color + stride * i, &packed, 4);
        }
    if (uv && (dirty & 8)) {
        const auto* coords = data->m_pkTexture; // A66960
        for (unsigned i = 0; i < count; ++i)
            std::memcpy(out + layout.uv + stride * i, coords + (part ? map[i] : i), 8);
    }
    return ownLock && !manager->UnlockVB(chip->m_pkVB) ? nullptr : chip;
}

// @fnv 0x00e8c1e0
NiVBChip* Pack(NiDX9VertexBufferManager* manager, NiGeometryData* data, NiSkinInstance* skin,
               unsigned dirty, NiVBChip* chip, char* out)
{
    return upload(manager, data, skin, nullptr, dirty, chip, out);
}

// @fnv 0x00e8c820
NiVBChip* PackSkinned(NiDX9VertexBufferManager* manager, NiGeometryData* data, NiSkinInstance* skin,
                      const void* partition, unsigned dirty, NiVBChip* chip, char* out)
{
    return upload(manager, data, skin, static_cast<const FnvPartition*>(partition), dirty, chip, out);
}
}
