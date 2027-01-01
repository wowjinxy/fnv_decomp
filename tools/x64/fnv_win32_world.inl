#include "fnv_win32_world.h"
#include "NiTransform.h"
#include "NiSkinPartition.h"
#include <cstring>

extern NiPoint3 DAT_011f474c;
void __cdecl BuildTransformMatrix(float*, const NiMatrix3&, const NiPoint3&, float);

namespace FnvWorld {
static_assert(offsetof(NiDX9Renderer, pD3DDevice) == 0x288);
static_assert(offsetof(NiDX9Renderer, cameraRight) == 0x634 && offsetof(NiDX9Renderer, cameraUp) == 0x640);
static_assert(offsetof(NiDX9Renderer, modelRight) == 0x64c && offsetof(NiDX9Renderer, modelUp) == 0x658);
static_assert(offsetof(NiDX9Renderer, pRenderState) == 0x8b8);
static_assert(offsetof(NiDX9Renderer, kD3DWorld) == 0x940);
static_assert(sizeof(NiDX9Renderer::kD3DWorld) == sizeof(D3DMATRIX));
static_assert(sizeof(NiTransform) == 0x34 && offsetof(NiTransform, m_Translate) == 0x24
    && offsetof(NiTransform, m_fScale) == 0x30);

// E6C780 with the E73604..17 initial camera: right=Z and up=Y.
// Both camera-relative and absolute branches have zero origin here.
static void ResetCamera(NiDX9Renderer& r)
{
    DAT_011f474c.x = DAT_011f474c.y = DAT_011f474c.z = 0;
    for (unsigned i = 0; i < 3; ++i) {
        r.modelRight[i] = r.cameraRight[i] = i == 2 ? 1.f : 0.f;
        r.modelUp[i] = r.cameraUp[i] = i == 1 ? 1.f : 0.f;
    }
}

static FnvStartup::DX9RenderState* NativeState(void* state)
{
    auto* r = FnvStartup::shaderServiceRenderer;
    return r && r->pRenderState == state ? r->pRenderState : nullptr;
}

void SetVertexBlendCount(void* state, unsigned count)
{
    if (auto* native = NativeState(state))
        native->SetVertexBlendCount(count);
    else {
        using Set = void(__thiscall*)(void*, unsigned);
        (*static_cast<Set**>(state))[11](state, count);
    }
}

static void Normalize(NiDX9Renderer& r, const NiTransform& world)
{
    if (auto* native = NativeState(r.pRenderState))
        native->SetNormalizeNormals(world.m_fScale);
    else {
        using Apply = void(__thiscall*)(void*, const NiTransform&);
        (*reinterpret_cast<Apply**>(r.pRenderState))[12](r.pRenderState, world);
    }
}

// E6FDA0 normalizes BEFORE conversion. Fixed function uploads four
// palette entries even when the partition declares fewer than four bones.
void __fastcall ApplyGeometryTransforms(void* renderer, void*, void* skin, void* partition, const void* transform)
{
    auto& r = *static_cast<NiDX9Renderer*>(renderer);
    const auto& world = *static_cast<const NiTransform*>(transform);
    const auto& part = *static_cast<const NiSkinPartition::Partition*>(partition);
    static_assert(offsetof(NiSkinPartition::Partition, m_usBones) == 0x20 &&
        offsetof(NiSkinPartition::Partition, m_pusBones) == 4);
    Normalize(r, world);
    BuildTransformMatrix(r.kD3DWorld, world.m_Rotate, world.m_Translate, world.m_fScale);
    if (part.m_usBones <= 4) {
        const D3DMATRIX* matrices;
        std::memcpy(&matrices, static_cast<const char*>(skin) + 0x28, sizeof(matrices));
        for (unsigned i = 0; i < 4; ++i)
            r.pD3DDevice->SetTransform(D3DTS_WORLDMATRIX(i), matrices + part.m_pusBones[i]);
    }
}

// PC E6FBB0. The two vectors are row vectors in camera space, not positions.
void __fastcall SetModelTransform(void* renderer, void*, const void* transform, bool push)
{
    auto& r = *static_cast<NiDX9Renderer*>(renderer);
    const auto& world = *static_cast<const NiTransform*>(transform);
    BuildTransformMatrix(r.kD3DWorld, world.m_Rotate, world.m_Translate, world.m_fScale);
    if (push)
        r.pD3DDevice->SetTransform(D3DTS_WORLD, reinterpret_cast<const D3DMATRIX*>(r.kD3DWorld));
    Normalize(r, world);

    // Reload after both callbacks. PC stores the scaled coefficients as
    // floats, but keeps the dot products in x87 registers until the final store.
    float scaled[3][3];
    for (unsigned i = 0; i < 3; ++i)
        for (unsigned j = 0; j < 3; ++j)
            scaled[i][j] = world.m_Rotate.m_pEntry[i][j] * world.m_fScale;
    auto rotate = [&](const float* v, float* out) {
        for (unsigned j = 0; j < 3; ++j)
            out[j] = static_cast<float>(double(v[0]) * scaled[0][j]
                + double(v[1]) * scaled[1][j] + double(v[2]) * scaled[2][j]);
    };
    rotate(r.cameraRight, r.modelRight);
    rotate(r.cameraUp, r.modelUp);
}
}
