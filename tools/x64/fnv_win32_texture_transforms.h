#pragma once
#include "BSShaderStage.h"

// 00E8D3D0 takes these by address from the active texture effect.
struct ModelMatrix3 {
    float m_afEntries[3][3];
    float GetEntry(unsigned row, unsigned col) const { return m_afEntries[row][col]; }
};
struct ModelPoint3 { float x, y, z; };
struct ModelRendererView;
using TextureTransform = void __cdecl(const ModelMatrix3*, const ModelPoint3*,
                                      BeamStage*, bool, const ModelRendererView*);

// 00E81100 populates 0126F738..0126F748 only during shader initialization.
extern TextureTransform* g_textureTransforms[5];
TextureTransform SetShadowWorldView;
TextureTransform NiD3DShader_PackWorldPerspectiveEffect;
TextureTransform UpdateWorldViewMatrix;
TextureTransform SetWorldViewFromShadow;
TextureTransform SetWorldViewMatrix;

static_assert(sizeof(g_textureTransforms) == 20);
static_assert(sizeof(ModelMatrix3) == 0x24 && sizeof(ModelPoint3) == 12);
static_assert(offsetof(BeamStage, m_pkTexture) == 8);
static_assert(offsetof(BeamStage, m_uiTextureFormat) == 0x0c);
static_assert(offsetof(BeamStage, m_pTextureState) == 0x10);
static_assert(offsetof(BeamStage, m_transform) == 0x1c);
static_assert(offsetof(BeamStage, m_flags) == 0x5c);
static_assert(offsetof(BeamStage, m_byte5e) == 0x5e);
