#include "../../include/ImageSpaceLighting.h"
#include "../../include/ImageSpaceBlurTable.h"
#include "../../include/BSShaderLevels.h"
#include "NiShaderRTTI.h"
#include "../../include/BSShaderFactories.h"
#include "../../include/NiPointer.h"
#include "bsshadermanager_decls.h"
// bsshader/shadowlightshader.cpp: ShadowLightShader, ShaderS, ShaderAdapter, ObjectArray and more (59 functions)

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "../../include/NiPointer.h"
#include "../../include/NiPoint2.h"
#include "../../include/NiCameraOrigin.h"
#include "../../include/NiTransform.h"
#include <windows.h>

// The legacy declarations below use these shared base and container definitions.
#define FNV_LAYOUT_SUPPORT_H
#define FNV_NIREFOBJECT_H
#define FNV_JOIN_IMPL(a, b) a##b
#define FNV_JOIN(a, b) FNV_JOIN_IMPL(a, b)
#define FNV_STATIC_ASSERT(condition) typedef char FNV_JOIN(fnv_static_assert_, __LINE__)[(condition) ? 1 : -1]
#include "../../include/NiAVObject.h"
#include "NiMemObject.h"

extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(volatile long*);
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(volatile long*);

inline unsigned int NiAtomicIncrement(unsigned int& value)
{
    return InterlockedIncrement(reinterpret_cast<volatile long*>(&value));
}
inline unsigned int NiAtomicSubtract(unsigned int& value)
{
    return InterlockedDecrement(reinterpret_cast<volatile long*>(&value));
}
inline void NiRefObject::IncRefCount()
{
    NiAtomicIncrement(m_uiRefCount);
}
inline void NiRefObject::DecRefCount()
{
    if (NiAtomicSubtract(m_uiRefCount) == 0)
        DeleteThis();
}
inline NiRefObject::NiRefObject() : m_uiRefCount(0)
{
    NiAtomicIncrement(ms_lObjectCount);
}

template <class T> inline NiPointer<T>::NiPointer()
{
    m_pObject = 0;
    if (m_pObject != 0)
        m_pObject->IncRefCount();
}
template <class T> inline NiPointer<T>::NiPointer(T* pkNew)
{
    m_pObject = pkNew;
    if (m_pObject != 0)
        m_pObject->IncRefCount();
}
template <class T> inline NiPointer<T>::NiPointer(const NiPointer& kSrc)
{
    m_pObject = kSrc.m_pObject;
    if (m_pObject != 0)
        m_pObject->IncRefCount();
}
template <class T> inline NiPointer<T>::~NiPointer()
{
    if (m_pObject != 0)
        m_pObject->DecRefCount();
}
template <class T> inline NiPointer<T>& NiPointer<T>::operator=(T* pkNew)
{
    if (m_pObject != pkNew)
    {
        if (m_pObject != 0)
            m_pObject->DecRefCount();
        m_pObject = pkNew;
        if (m_pObject != 0)
            m_pObject->IncRefCount();
    }
    return *this;
}
template <class T> inline NiPointer<T>& NiPointer<T>::operator=(const NiPointer& kSrc)
{
    if (m_pObject != kSrc.m_pObject)
    {
        if (m_pObject != 0)
            m_pObject->DecRefCount();
        m_pObject = kSrc.m_pObject;
        if (m_pObject != 0)
            m_pObject->IncRefCount();
    }
    return *this;
}
template <class T> inline NiPointer<T>::operator T*() const { return m_pObject; }
template <class T> inline T* NiPointer<T>::operator->() const { return m_pObject; }

#include "BSSkinBinding.h"
#include "shadowlightshader_decls.h"
#include "shadowlightshader_effect.h"

// These shared declarations use the same reference-count operations as NiRefObject.
inline void NiD3DShaderConstantMap::IncRefCount() { NiRefObject::IncRefCount(); }
inline void NiD3DShaderConstantMap::DecRefCount() { NiRefObject::DecRefCount(); }
inline void NiShaderConstantMapEntry::IncRefCount() { NiRefObject::IncRefCount(); }
inline void NiShaderConstantMapEntry::DecRefCount() { NiRefObject::DecRefCount(); }
#include "../../include/BSFaceGenMorphData.h"
#include "../../include/BSShader.h"
#include "../../include/BSShaderPPLightingProperty.h"
#include "../../include/ShadowSceneLight.h"
#include "../../include/BSShaderAccumulator.h"
#include "../../include/GO.h"
#include "../../include/NiD3DPass.h"
#include "../../include/BSShaderPassPool.h"
#include "../../include/NiD3DPixelShader.h"
#include "../../include/NiD3DVertexShader.h"
#include "../../include/_D3DXMACRO.h"
#include "../../include/NiShaderConstantMapEntry.h"
#include "../../include/Vec4.h"

namespace BSBatchPass
{
// 0x00fb9b60/90 construct contiguous arrays, not one global per compiled
// shader. Vertex partitions are SLS1, SLS1S, SLS2; pixel partitions SLS1, SLS2.
NiPointer<NiD3DPixelShader> shadowPixelShaders[208];   // 0x011fda48
NiPointer<NiD3DVertexShader> shadowVertexShaders[156]; // 0x011fdd88
constexpr unsigned skinnedVertexStart = 31;           // 0x011fde04
constexpr unsigned model2VertexStart = 31 + 22;       // 0x011fde5c
constexpr unsigned model2PixelStart = 48;             // 0x011fdb08
static void ClearShadowPrograms()
{
    for (auto& program : shadowVertexShaders)
        program = nullptr;
    for (auto& program : shadowPixelShaders)
        program = nullptr;
}

// PC 0x00fb9bc0 constructs 759 smart pointers; 0x00fdcd80 destroys them.
// The presets below address individual slots of these tables. Indices use
// (PC target - table base) / 4, not the reconstructed DAT_ spelling.
NiPointer<NiD3DPass> shadowPasses[759]; // 0x011fdff8
unsigned int vertexEnable[759]{};       // 0x011fcc80
unsigned int pixelEnable[759]{};        // 0x011fc0a0
unsigned int vertexDisable[759]{};      // 0x011fb4c0
unsigned int pixelDisable[759]{};       // 0x011fa8e0

static void ClearShadowPasses()
{
    for (auto& pass : shadowPasses)
        pass = nullptr;
}

// PC 0x011febd8 / 0x011fec30. CreateConstantMaps leaves pixel slots 11..14
// unassigned; the masks and release loops still index all 22 positions.
NiPointer<NiShaderConstantMapEntry> vertexConstants[22];
NiPointer<NiShaderConstantMapEntry> pixelConstants[22];

static void ClearShadowConstants()
{
    for (auto& entry : vertexConstants)
        entry = nullptr;
    for (auto& entry : pixelConstants)
        entry = nullptr;
}
}

// Only the low byte of the enabled field participates in PC checks.
static bool ShadowConstantEnabled(const NiPointer<NiShaderConstantMapEntry>& entry)
{
    return (entry.m_pObject->m_bEnabled & 0xffu) != 0;
}

#if !defined(_WIN64)
static_assert(sizeof(BSBatchPass::shadowVertexShaders) == 0x270, "PC vertex programs");
static_assert(sizeof(BSBatchPass::shadowPixelShaders) == 0x340, "PC pixel programs");
static_assert(sizeof(BSBatchPass::shadowPasses) == 0xbdc, "PC shadow pass table");
static_assert(sizeof(BSBatchPass::vertexEnable) == 0xbdc && sizeof(BSBatchPass::pixelEnable) == 0xbdc &&
              sizeof(BSBatchPass::vertexDisable) == 0xbdc && sizeof(BSBatchPass::pixelDisable) == 0xbdc,
              "PC shadow pass masks");
static_assert(offsetof(NiD3DPass, m_uiRefCount) == 0x64, "PC pass references");
static_assert(sizeof(BSBatchPass::vertexConstants) == 0x58, "vertex entry table");
static_assert(sizeof(BSBatchPass::pixelConstants) == 0x58, "pixel entry table");
static_assert(offsetof(NiShaderConstantMapEntry, m_bEnabled) == 8, "entry enable byte");
static_assert(offsetof(NiShaderConstantMapEntry, m_uiRegisterCount) == 0x20, "register count");
static_assert(offsetof(NiD3DPass, m_spPixelShader) == 0x44, "pixel shader");
static_assert(offsetof(NiD3DPass, m_spVertexShader) == 0x5c, "vertex shader");
#endif

class D3DRenderStateGroup
{
public:
    static D3DRenderStateGroup* GetCurrentRenderStateGroup();
    void SetRenderState(unsigned int state, unsigned int value, bool save);
};

inline void NiD3DPass::IncRefCount() { ++m_uiRefCount; }
inline void NiD3DPass::DecRefCount()
{
    if (--m_uiRefCount == 0)
        DestroyPass();
}
inline D3DRenderStateGroup* NiD3DPass::GetRenderStateGroup()
{
    if (!m_pkRenderStateGroup)
        m_pkRenderStateGroup = D3DRenderStateGroup::GetCurrentRenderStateGroup();
    return m_pkRenderStateGroup;
}
#include "../../include/MemoryManager.h"
#include "../../include/NiDefaultBound.h"
#include "../../include/NiPoint3.h"

inline NiShaderConstantMapEntry* GetConstantMapEntry(NiD3DShaderConstantMap* map, const char* name)
{
    return map->GetEntry(name);
}

// Lazily creates the four NiD3DShaderConstantMap objects, registers their shader constants and caches the resulting handles in globals.
// @fnv 0x00b7e430
// src: XBOX_RETAIL_PDB 0x00b7e430
// pdb: ShadowLightShader::CreateConstantMaps | ShadowLightShader.obj | retail, string-set bridge, high
// pdb locals: uiDefinedMatrixFlags, uiConstantPoint4Flags, uiConstantMatrixFlags, uiConstantPoint1Flags
void ShadowLightShader::CreateConstantMaps()
{
    if (!m_spSecondShaderConstantMap.m_pObject)
    {
        m_spSecondShaderConstantMap = new NiD3DShaderConstantMap(m_pShaderObject, 0u);
        m_spSecondShaderConstantMap.m_pObject->AddConstant8(DAT_010A1E50, 0x20000009, 0, DAT_01011584, 0x0, 0, 0, false);
        m_spSecondShaderConstantMap.m_pObject->AddConstant8("SkinWorldViewProjTranspose", 0x20000009, 1, DAT_01011584, 0x0, 0,
                                                      0, false);
        m_spSecondShaderConstantMap.m_pObject->SetConstant("ShadowProj", 0x10000009, 0, 18, 4, DAT_01011584, 0x40, 4,
                                                        DAT_011fd968, false);
        m_spSecondShaderConstantMap.m_pObject->SetConstant("SkinWorldTranspose", 0x10000009, 0, 9, 4, DAT_01011584, 0x40,
                                                        4, DAT_011fec88, false);
        m_spSecondShaderConstantMap.m_pObject->SetConstant("WorldTranspose", 0x10000009, 0, 8, 4, DAT_01011584, 0x40, 4,
                                                        DAT_011fecc8, false);
        m_spSecondShaderConstantMap.m_pObject->SetConstant("ShadowProjData", 0x10000007, 0, 22, 1, DAT_01011584, 0x10, 4,
                                                        DAT_011fd874, false);
        m_spSecondShaderConstantMap.m_pObject->SetConstant("ShadowProjTransform", 0x10000007, 0, 23, 1, DAT_01011584, 0x10,
                                                        4, DAT_011fd884, false);
        m_spSecondShaderConstantMap.m_pObject->SetConstant("HighDetailRange", 0x10000007, 0, 12, 1, DAT_01011584, 0x10, 4,
                                                        DAT_011fa2e0, false);
        m_spSecondShaderConstantMap.m_pObject->SetConstant("LightData", 0x10000009, 0, 25, 10, DAT_01011584, 0xa0, 4,
                                                        DAT_011fd9a8, false);
        m_spSecondShaderConstantMap.m_pObject->SetConstant(DAT_010AF60C, 0x10000007, 0, 14, 1, DAT_01011584, 0x10, 4,
                                                        DAT_011FA280, false);
        m_spSecondShaderConstantMap.m_pObject->SetConstant(DAT_010AF5E4, 0x10000007, 0, 15, 1, DAT_01011584, 0x10, 4,
                                                        DAT_011FA290, false);
        m_spSecondShaderConstantMap.m_pObject->SetConstant("EyePosition", 0x10000007, 0, 16, 1, DAT_01011584, 0x10, 4,
                                                        DAT_011fd894, false);
        m_spSecondShaderConstantMap.m_pObject->SetConstant("BoundCenter", 0x10000007, 0, 24, 1, DAT_01011584, 0x10, 4,
                                                        DAT_011fd8b4, false);
        m_spSecondShaderConstantMap.m_pObject->SetConstant("LODLandParams", 0x10000007, 0, 19, 1, DAT_01011584, 0x10, 4,
                                                        DAT_011fa0b0, false);
        m_spSecondShaderConstantMap.m_pObject->SetConstant("DepthData", 0x10000007, 0, 17, 1, DAT_01011584, 0x10, 4,
                                                        DAT_011fd954, false);
        m_spSecondShaderConstantMap.m_pObject->SetConstant("PrevWorldViewPT", 0x10000009, 0, 35, 4, DAT_01011584, 0x40, 4,
                                                        DAT_011fed08, false);
        m_spSecondShaderConstantMap.m_pObject->SetConstant("PrevWorldViewT", 0x10000009, 0, 39, 4, DAT_01011584, 0x40, 4,
                                                        DAT_011fed48, false);
        m_spSecondShaderConstantMap.m_pObject->SetConstant("BoneMatrix3", 0x20000009, 1179648, 44, 54, 0, 0x0, 0, 0,
                                                        false);
        m_spSecondShaderConstantMap.m_pObject->AddConstant8("WorldViewTranspose", 0x20000009, 4, DAT_01011584, 0x0, 0, 0,
                                                      false);
        m_spSecondShaderConstantMap.m_pObject->AddConstant8("SkinWorldViewTranspose", 0x20000009, 5, DAT_01011584, 0x0, 0, 0,
                                                      false);
        m_spSecondShaderConstantMap.m_pObject->SetConstant("Time", 0x10000004, 0, 13, 1, DAT_01011584, 0x4, 4,
                                                        DAT_011fd868, false);
        m_spSecondShaderConstantMap.m_pObject->SetConstant("PrevBoneMatrix3", 0x10000009, 0, 98, 54, DAT_01011584, 0x360,
                                                        4, DAT_011fa580, false);
        BSBatchPass::vertexConstants[0] = GetConstantMapEntry(m_spSecondShaderConstantMap.m_pObject, DAT_010A1E50);
        BSBatchPass::vertexConstants[1] = GetConstantMapEntry(m_spSecondShaderConstantMap.m_pObject, "WorldTranspose");
        BSBatchPass::vertexConstants[12] = GetConstantMapEntry(m_spSecondShaderConstantMap.m_pObject, "SkinWorldTranspose");
        BSBatchPass::vertexConstants[2] = GetConstantMapEntry(m_spSecondShaderConstantMap.m_pObject, "SkinWorldViewProjTranspose");
        BSBatchPass::vertexConstants[3] = GetConstantMapEntry(m_spSecondShaderConstantMap.m_pObject, "ShadowProj");
        BSBatchPass::vertexConstants[4] = GetConstantMapEntry(m_spSecondShaderConstantMap.m_pObject, "ShadowProjData");
        BSBatchPass::vertexConstants[5] = GetConstantMapEntry(m_spSecondShaderConstantMap.m_pObject, "ShadowProjTransform");
        BSBatchPass::vertexConstants[16] = GetConstantMapEntry(m_spSecondShaderConstantMap.m_pObject, "HighDetailRange");
        BSBatchPass::vertexConstants[6] = GetConstantMapEntry(m_spSecondShaderConstantMap.m_pObject, "LightData");
        BSBatchPass::vertexConstants[7] = GetConstantMapEntry(m_spSecondShaderConstantMap.m_pObject, DAT_010AF60C);
        BSBatchPass::vertexConstants[8] = GetConstantMapEntry(m_spSecondShaderConstantMap.m_pObject, DAT_010AF5E4);
        BSBatchPass::vertexConstants[9] = GetConstantMapEntry(m_spSecondShaderConstantMap.m_pObject, "EyePosition");
        BSBatchPass::vertexConstants[10] = GetConstantMapEntry(m_spSecondShaderConstantMap.m_pObject, "BoneMatrix3");
        BSBatchPass::vertexConstants[13] = GetConstantMapEntry(m_spSecondShaderConstantMap.m_pObject, "WorldViewTranspose");
        BSBatchPass::vertexConstants[14] = GetConstantMapEntry(m_spSecondShaderConstantMap.m_pObject, "SkinWorldViewTranspose");
        BSBatchPass::vertexConstants[15] = GetConstantMapEntry(m_spSecondShaderConstantMap.m_pObject, "Time");
        BSBatchPass::vertexConstants[17] = GetConstantMapEntry(m_spSecondShaderConstantMap.m_pObject, "BoundCenter");
        BSBatchPass::vertexConstants[21] = GetConstantMapEntry(m_spSecondShaderConstantMap.m_pObject, "LODLandParams");
        BSBatchPass::vertexConstants[18] = GetConstantMapEntry(m_spSecondShaderConstantMap.m_pObject, "DepthData");
        BSBatchPass::vertexConstants[19] = GetConstantMapEntry(m_spSecondShaderConstantMap.m_pObject, "PrevWorldViewPT");
        BSBatchPass::vertexConstants[20] = GetConstantMapEntry(m_spSecondShaderConstantMap.m_pObject, "PrevWorldViewT");
        BSBatchPass::vertexConstants[11] = GetConstantMapEntry(m_spSecondShaderConstantMap.m_pObject, "PrevBoneMatrix3");
        spDefaultVertexConstantMap = m_spSecondShaderConstantMap;
    }
    if (!m_spFirstShaderConstantMap.m_pObject)
    {
        m_spFirstShaderConstantMap = new NiD3DShaderConstantMap(m_pShaderObject, 2u);
        m_spFirstShaderConstantMap.m_pObject->SetConstant("eye dir", 0x10000007, 0, 0, 1, DAT_01011584, 0x10, 4,
                                                       DAT_011fd8a4, false);
        m_spFirstShaderConstantMap.m_pObject->SetConstant(DAT_010AF568, 0x10000007, 0, 1, 1, DAT_01011584, 0x10, 4,
                                                       DAT_011FA0C0, false);
        m_spFirstShaderConstantMap.m_pObject->SetConstant("LightColors", 0x10000009, 0, 3, 10, DAT_01011584, 0xa0, 4,
                                                       DAT_011FA0D0, false);
        m_spFirstShaderConstantMap.m_pObject->SetConstant("Light Direction", 0x10000007, 0, 18, 1, DAT_01011584, 0x10, 4,
                                                       DAT_011fd9a8, false);
        m_spFirstShaderConstantMap.m_pObject->SetConstant("Light Position0", 0x10000007, 0, 19, 1, DAT_01011584, 0x10, 4,
                                                       DAT_011fd9b8, false);
        m_spFirstShaderConstantMap.m_pObject->SetConstant("Light Position1", 0x10000007, 0, 20, 1, DAT_01011584, 0x10, 4,
                                                       DAT_011fd9c8, false);
        m_spFirstShaderConstantMap.m_pObject->SetConstant("Light Position2", 0x10000007, 0, 21, 1, DAT_01011584, 0x10, 4,
                                                       DAT_011fd9d8, false);
        m_spFirstShaderConstantMap.m_pObject->SetConstant("Light Position3", 0x10000007, 0, 22, 1, DAT_01011584, 0x10, 4,
                                                       DAT_011fd9e8, false);
        m_spFirstShaderConstantMap.m_pObject->SetConstant("Emittance Color", 0x10000007, 0, 2, 1, DAT_01011584, 0x10, 4,
                                                       DAT_011fa270, false);
        m_spFirstShaderConstantMap.m_pObject->SetConstant("EyePosition", 0x10000007, 0, 17, 1, DAT_01011584, 0x10, 4,
                                                       DAT_011fd894, false);
        m_spFirstShaderConstantMap.m_pObject->SetConstant("Toggles", 0x10000007, 0, 27, 1, DAT_01011584, 0x10, 4,
                                                       DAT_011fa2d0, false);
        m_spFirstShaderConstantMap.m_pObject->SetConstant("HairTint", 0x10000007, 0, 28, 1, DAT_01011584, 0x10, 4,
                                                       DAT_011fa090, false);
        m_spFirstShaderConstantMap.m_pObject->SetConstant("STBBColorConstants", 0x10000007, 0, 30, 1, DAT_01011584, 0x10,
                                                       4, DAT_011fa2f0, false);
        m_spFirstShaderConstantMap.m_pObject->SetConstant("LODTEXPARAMS", 0x10000007, 0, 31, 1, DAT_01011584, 0x10, 4,
                                                       DAT_011fa300, false);
        m_spFirstShaderConstantMap.m_pObject->SetConstant("RefractionParams", 0x10000004, 0, 29, 1, DAT_01011584, 0x4, 4,
                                                       DAT_011fd944, false);
        m_spFirstShaderConstantMap.m_pObject->SetConstant("FogParams", 0x10000004, 0, 14, 1, DAT_01011584, 0x4, 4,
                                                       DAT_011fd8c4, false);
        m_spFirstShaderConstantMap.m_pObject->SetConstant("FogColor", 0x10000004, 0, 15, 1, DAT_01011584, 0x4, 4,
                                                       DAT_011fd8d4, false);
        m_spFirstShaderConstantMap.m_pObject->SetConstant("FogPlane", 0x10000004, 0, 16, 1, DAT_01011584, 0x4, 4,
                                                       DAT_011fd8e4, false);
        BSBatchPass::pixelConstants[15] = GetConstantMapEntry(m_spFirstShaderConstantMap.m_pObject, "HairTint");
        BSBatchPass::pixelConstants[0] = GetConstantMapEntry(m_spFirstShaderConstantMap.m_pObject, "eye dir");
        BSBatchPass::pixelConstants[1] = GetConstantMapEntry(m_spFirstShaderConstantMap.m_pObject, DAT_010AF568);
        BSBatchPass::pixelConstants[2] = GetConstantMapEntry(m_spFirstShaderConstantMap.m_pObject, "LightColors");
        BSBatchPass::pixelConstants[6] = GetConstantMapEntry(m_spFirstShaderConstantMap.m_pObject, "Light Direction");
        BSBatchPass::pixelConstants[7] = GetConstantMapEntry(m_spFirstShaderConstantMap.m_pObject, "Light Position0");
        BSBatchPass::pixelConstants[8] = GetConstantMapEntry(m_spFirstShaderConstantMap.m_pObject, "Light Position1");
        BSBatchPass::pixelConstants[9] = GetConstantMapEntry(m_spFirstShaderConstantMap.m_pObject, "Light Position2");
        BSBatchPass::pixelConstants[10] = GetConstantMapEntry(m_spFirstShaderConstantMap.m_pObject, "Light Position3");
        BSBatchPass::pixelConstants[3] = GetConstantMapEntry(m_spFirstShaderConstantMap.m_pObject, "Emittance Color");
        BSBatchPass::pixelConstants[5] = GetConstantMapEntry(m_spFirstShaderConstantMap.m_pObject, "EyePosition");
        BSBatchPass::pixelConstants[4] = GetConstantMapEntry(m_spFirstShaderConstantMap.m_pObject, "Toggles");
        BSBatchPass::pixelConstants[16] = GetConstantMapEntry(m_spFirstShaderConstantMap.m_pObject, "RefractionParams");
        BSBatchPass::pixelConstants[17] = GetConstantMapEntry(m_spFirstShaderConstantMap.m_pObject, "FogParams");
        BSBatchPass::pixelConstants[18] = GetConstantMapEntry(m_spFirstShaderConstantMap.m_pObject, "FogColor");
        BSBatchPass::pixelConstants[19] = GetConstantMapEntry(m_spFirstShaderConstantMap.m_pObject, "FogPlane");
        BSBatchPass::pixelConstants[20] = GetConstantMapEntry(m_spFirstShaderConstantMap.m_pObject, "LODTEXPARAMS");
        BSBatchPass::pixelConstants[21] = GetConstantMapEntry(m_spFirstShaderConstantMap.m_pObject, "STBBColorConstants");
        spDefaultPixelConstantMap = m_spFirstShaderConstantMap;
    }
    if (!spTexEffectVConstantMap.m_pObject)
    {
        spTexEffectVConstantMap = new NiD3DShaderConstantMap(m_pShaderObject, 0u);
        spTexEffectVConstantMap.m_pObject->AddConstant8(DAT_010A1E50, 0x20000009, 0, DAT_01011584, 0x0, 0, 0, false);
        spTexEffectVConstantMap.m_pObject->AddConstant8("SkinWorldViewProjTranspose", 0x20000009, 4, DAT_01011584, 0x0, 0, 0,
                                             false);
        spTexEffectVConstantMap.m_pObject->SetConstant("BoneMatrix3", 0x20000009, 1179648, 14, 54, 0, 0x0, 0, 0, false);
        spTexEffectVConstantMap.m_pObject->SetConstant("EyePosition", 0x10000007, 0, 8, 1, DAT_01011584, 0x10, 4, DAT_011fd894,
                                               false);
        spTexEffectVConstantMap.m_pObject->SetConstant("U Offset", 0x10000004, 0, 9, 1, DAT_01011584, 0x4, 4, DAT_011fd85c,
                                               false);
        spTexEffectVConstantMap.m_pObject->SetConstant("V Offset", 0x10000004, 0, 10, 1, DAT_01011584, 0x4, 4, DAT_011fd860,
                                               false);
        spTexEffectVConstantMap.m_pObject->SetConstant("Z scaler", 0x10000004, 0, 11, 1, DAT_01011584, 0x4, 4, DAT_011fd864,
                                               false);
        spTexEffectVConstantMap.m_pObject->SetConstant("FogParam", 0x10000007, 0, 12, 1, DAT_01011584, 0x10, 4, DAT_011fd934,
                                               false);
        spTexEffectVConstantMap.m_pObject->SetConstant("FogColor", 0x10000007, 0, 13, 1, DAT_01011584, 0x10, 4, DAT_011fd924,
                                               false);
    }
    if (!m_spFillColorConstantMap.m_pObject)
    {
        m_spFillColorConstantMap = new NiD3DShaderConstantMap(m_pShaderObject, 2u);
        m_spFillColorConstantMap.m_pObject->SetConstant("Fill Color", 0x10000007, 0, 0, 1, DAT_01011584, 0x10, 4,
                                                     DAT_011fd8f4, false);
        m_spFillColorConstantMap.m_pObject->SetConstant("Rim Color", 0x10000007, 0, 1, 1, DAT_01011584, 0x10, 4,
                                                     DAT_011fd904, false);
        m_spFillColorConstantMap.m_pObject->SetConstant("fVars", 0x10000007, 0, 2, 1, DAT_01011584, 0x10, 4, DAT_011fd914,
                                                     false);
    }
}

void* __cdecl memcpy(void*, const void*, size_t);
#pragma function(memcpy)

struct __declspec(align(16)) Mat16
{
    float m[4][4];
};

// Reset SkinWorldTranspose to identity when enabled and skin data is present.
// @fnv 0x00b79050
// pdb: ShadowLightShader::SetupGeometryConstants_SkinToCube | ShadowLightShader.obj | debug, call graph, low
// pdb params: apSkin
// pdb locals: kD3DMat
void __stdcall ResetTransform(int param_1)
{
    if (ShadowConstantEnabled(BSBatchPass::vertexConstants[12]) && param_1 != 0)
    {
        Mat16 identityMat;
        identityMat.m[0][1] = identityMat.m[0][2] = identityMat.m[0][3] = identityMat.m[1][0] = identityMat.m[1][2] =
            identityMat.m[1][3] = identityMat.m[2][0] = identityMat.m[2][1] = identityMat.m[2][3] =
                identityMat.m[3][0] = identityMat.m[3][1] = identityMat.m[3][2] = 0.0f;
        identityMat.m[0][0] = identityMat.m[1][1] = identityMat.m[2][2] = identityMat.m[3][3] = 1.0f;
        memcpy((void*)DAT_011fec88, &identityMat, 0x40);
    }
}

extern float _DAT_011f940c;
extern const double _DAT_01012640;
extern const double _DAT_0104eea0;

// Update the refraction time only when its vertex constant is enabled.
// @fnv 0x00b790d0
// pdb: ShadowLightShader::SetupGeometryConstants_RefractionTime | ShadowLightShader.obj | debug, call graph, low
// pdb params: pprop
void __stdcall UpdateScaledValue(const char* param_1)
{
    if (ShadowConstantEnabled(BSBatchPass::vertexConstants[15]))
    {
        *(float*)DAT_011fd868 = (_DAT_011f940c / _DAT_01012640) * _DAT_0104eea0 * *(const int*)(param_1 + 0xe4);
    }
}


inline Vec4::Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}

extern Vec4 _DAT_011FA0C0[];

// For message 0x93/0x1f1-0x1f5 sets an object field from param_2[9]+2, then writes two Vec4 flag vectors into _DAT_011FA0C0 based on param_2[11].
// @fnv 0x00b79410
// src: COMMUNITY 0x00b79410
// pdb: ShadowLightShader::SetupGeometryConstants_LandTextureMask | ShadowLightShader.obj | debug, upstream name already matches, high
// pdb params: epass, apRenderPass
// pdb locals: ic0, bset, ic1, itexture, kmask
void __stdcall ShadowLightShader_SetupGeometryConstants_LandTextureMask(unsigned int epass, unsigned char* apRenderPass)
{
    int iSlotA;
    int iSlotB;

    switch (epass)
    {
    case 0x93:
    case 0x1f1:
    case 0x1f2:
    case 0x1f3:
    case 0x1f4:
    case 0x1f5: {
        iSlotA = 2;
        iSlotB = 3;
        int iValue = apRenderPass[9] + 2;
        if (iValue <= 3)
            iValue = 3;
        BSBatchPass::pixelConstants[2]->m_uiRegisterCount = iValue;
        break;
    }
    case 0x1f6:
        iSlotA = 0;
        iSlotB = 27;
        break;
    default:
        return;
    }

    int c = apRenderPass[11];
    _DAT_011FA0C0[iSlotA] =
        Vec4(c == 1 ? 1.0f : 0.0f, c == 2 ? 1.0f : 0.0f, c == 3 ? 1.0f : 0.0f, c == 4 ? 1.0f : 0.0f);
    _DAT_011FA0C0[iSlotB] =
        Vec4(c == 5 ? 1.0f : 0.0f, c == 6 ? 1.0f : 0.0f, c == 7 ? 1.0f : 0.0f, c == 8 ? 1.0f : 0.0f);
}

extern const float g_011c3bb8_arg1;
extern float DAT_011fd948;

// @fnv 0x00b796f0
// src: COMMUNITY 0x00b796f0
// pdb: ShadowLightShader::SetupGeometryConstants_RefractionPower | ShadowLightShader.obj | debug, upstream name already matches, high
// pdb params: pprop
void __stdcall ShadowLightShader_SetupGeometryConstants_RefractionPower(const char* pprop)
{
    if (ShadowConstantEnabled(BSBatchPass::pixelConstants[16]))
    {
        *const_cast<float*>(DAT_011fd944) = *(const float*)(pprop + 0xe0);
        if ((*(const unsigned int*)(pprop + 0x24) & 0x10) > 0)
            DAT_011fd948 = g_011c3bb8_arg1;
        else
            DAT_011fd948 = 1.0f;
    }
}

extern float DAT_011fa304;
extern float DAT_011fa308;
extern float DAT_011fa30c;

struct Float4
{
    float x, y, z, w;
};

// Update LODTEXPARAMS from the four property floats when enabled.
// @fnv 0x00b798c0
// src: COMMUNITY 0x00b798c0
// pdb: ShadowLightShader::SetupGeometryConstants_LODTexParams | ShadowLightShader.obj | debug, upstream name already matches, high
// pdb params: pprop
// pdb locals: texparams
void __stdcall ShadowLightShader_SetupGeometryConstants_LODTexParams(const float* pprop)
{
    if (ShadowConstantEnabled(BSBatchPass::pixelConstants[20]))
    {
        Float4 v;
        v.x = pprop[0x3c];
        v.y = pprop[0x3d];
        v.w = pprop[0x3e];
        v.z = pprop[0x3f];

        *reinterpret_cast<Float4*>(const_cast<float*>(DAT_011fa300)) = v;
    }
}

// @fnv 0x00b79950
// src: GAMEBRYO_LIB 0x00b79950
// pdb: NiD3DPass::SetVertexShader | NiXenonErrorShader.obj | debug, upstream name already matches, high
// pdb params: pkVertexShader
void NiD3DPass::SetVertexShader(NiD3DVertexShader* pkVertexShader)
{
    m_spVertexShader = pkVertexShader;
}

class NiMatrix3;
class NiPoint3;

void __cdecl BuildTransformMatrix(float*, NiMatrix3 const&, NiPoint3 const&, float);

// @fnv 0x00b799a0
// src: COMMUNITY 0x00b799a0
void __cdecl NiD3DUtility_GetD3DFromNi_(float* pDest, const char* pTransform)
{
    BuildTransformMatrix(pDest, *(const NiMatrix3*)pTransform, *(const NiPoint3*)(pTransform + 0x24),
                         *(const float*)(pTransform + 0x30));
}

// @fnv 0x00b79db0
void __fastcall SetField60And64(char* thisPtr, int, int aiValue, char b)
{
    *(int*)(thisPtr + 0x60) = aiValue;
    *(thisPtr + 0x64) = b;
}

// @fnv 0x00b7a6f0
// src: COMMUNITY 0x00b7a6f0
int __fastcall ShadowLightShader_GetShaderDeclaration(unsigned char* _this, int, unsigned char* a1, unsigned char* pFlagsSource)
{
    if (*reinterpret_cast<int*>(a1 + 0xbc) != 0)
        return *reinterpret_cast<int*>(_this + 0x70);
    if (pFlagsSource && (*reinterpret_cast<unsigned int*>(pFlagsSource + 0x20) & 0x1000) > 0)
        return *reinterpret_cast<int*>(_this + 0x74);
    if ((*reinterpret_cast<unsigned int*>(pFlagsSource + 0x20) & 0x4000) > 0)
        return *reinterpret_cast<int*>(_this + 0x78);
    return *reinterpret_cast<int*>(_this + 0x6c);
}

// The virtual call at +0x128 receives every pass, including empty slots.
// @fnv 0x00b78a40
// src: COMMUNITY 0x00b78a40
// pdb: ShadowLightShader::ClearPassStages | ShadowLightShader.obj | retail, upstream name already matches, high
// pdb locals: i
void __fastcall ShadowLightShader_ClearPassStages(BSShader* shader)
{
    for (const auto& pass : BSBatchPass::shadowPasses)
        shader->ClearTextureStages(pass.m_pObject);
}

extern float DAT_012023e0;
extern float DAT_011fd958;

// @fnv 0x00b78a70
// src: COMMUNITY 0x00b78a70
// pdb: ShadowLightShader::UpdateFarNear | ShadowLightShader.obj | debug, upstream name already matches, high
void ShadowLightShader_UpdateFarNear()
{
    const_cast<float*>(DAT_011fd954)[0] = 1.0f / DAT_012023e0;
    DAT_011fd958 = 0.0f;
}

extern const double runtimeInitializationDouble5;
extern float DAT_011f95f4;
extern float DAT_011f95f8;
extern float DAT_011f95fc;
extern float DAT_011f9600;



// @fnv 0x00b79100
// src: COMMUNITY 0x00b79100
// pdb: ShadowLightShader::SetupGeometryConstants_HighDetailRange | ShadowLightShader.obj | debug, upstream name already matches, high
// pdb params: apGeometry
// pdb locals: adjustedLoadedRange, ploadedRange
void __stdcall ShadowLightShader_SetupGeometryConstants_HighDetailRange(int apGeometry)
{
    if (ShadowConstantEnabled(BSBatchPass::vertexConstants[16]))
    {
        Vec4 v;
        v.x = DAT_011f95f4 - DAT_011f474c.x;
        v.y = DAT_011f95f8 - DAT_011f474c.y;
        v.z = DAT_011f95fc - runtimeInitializationDouble5;
        v.w = DAT_011f9600 - runtimeInitializationDouble5;
        *reinterpret_cast<Vec4*>(const_cast<float*>(DAT_011fa2e0)) = v;
    }
}

extern float DAT_011fd8b8;
extern float DAT_011fd8bc;

// @fnv 0x00b79180
// src: COMMUNITY 0x00b79180
// pdb: ShadowLightShader::PostGeometry | ShadowLightShader.obj | retail, object-file run extension, low
// pdb note: debug build links it to ShadowLightShader::SetupGeometryConstants_WorldBoundCenter
// pdb params: apState
// pdb locals: auiCurrentPass, pprop
void __stdcall ShadowLightShader_SetupGeometryConstants_WorldBoundCenter(void* param_1)
{
    if (ShadowConstantEnabled(BSBatchPass::vertexConstants[17]))
    {
        const auto* geometry = static_cast<const NiAVObject*>(param_1);
        const auto* bound = reinterpret_cast<const NiBound*>(geometry->m_kWorldBound);
        const NiPoint3& center = (bound ? *bound : ::DAT_011f4288).m_kCenter;

        float vals[3];
        vals[0] = center.x - DAT_011f474c.x;
        vals[1] = center.y - DAT_011f474c.y;
        vals[2] = center.z - DAT_011f474c.z;
        *(float*)DAT_011fd8b4 = vals[0];
        DAT_011fd8b8 = vals[1];
        DAT_011fd8bc = vals[2];
    }
}


// @fnv 0x00b79930
// src: GUESS 0x00b79930 (confidence: high)
void __fastcall NiD3DPass_ReleasePassReference(NiD3DPass** slot)
{
    NiD3DPass* p = *slot;
    if (p && --p->m_uiRefCount == 0)
        p->DestroyPass();
}

extern MemoryManager g_memoryManager;
inline void* GO::operator new[](std::size_t size)
{
    return g_memoryManager.Allocate(size);
}


// Allocates an array of count GO objects via GO::operator new[] and returns the pointer.
// @fnv 0x00b79a60
GO* __cdecl AllocateGOArray(unsigned int count)
{
    return new GO[count];
}

// @fnv 0x00b79dd0
// src: COMMUNITY 0x00b79dd0
const NiRTTI* __cdecl ShadowLightShader_GetRTTI()
{
    return &NiShaderTypes::ShadowLightShader;
}

void __cdecl ShadowLightShader_PresetAmbDiffTexPasses_1x();
void __cdecl ShadowLightShader_PresetADPasses_2x();
void __cdecl ShadowLightShader_PresetADTPasses_2x();
void __cdecl ShadowLightShader_PresetADTSPasses_2x();
void __cdecl ShadowLightShader_PresetLandscape_2x();
void __cdecl ShadowLightShader_PresetSpecularPasses_2x();
void __cdecl ShadowLightShader_PresetTextureEffectPasses_2x();

struct FUN_00b78980_shell
{
    void __thiscall ShadowLightShader_PresetZOnlyPasses_1x();
    void __thiscall ShadowLightShader_PresetAmbientPasses_1x();
    void __thiscall InitGraphicsResources();
    void __thiscall ShadowLightShader_PresetDiffuseDirPasses_1x();
    void __thiscall ShadowLightShader_PresetTexturePasses_1x();
    void __thiscall ShadowLightShader_PresetSpecularPasses_1x();
    void __thiscall ShadowLightShader_PresetEnvMapPasses_1x();
    void __thiscall ShadowLightShader_PresetFogPasses_1x();
    void __thiscall ConfigureBeamPasses();
    void __thiscall ShadowLightShader_PresetLandscape_1x();
    void __thiscall ShadowLightShader_PresetDiffusePasses_2x();
    void __thiscall ShadowLightShader_PresetEnvMapPasses_2x();
    void __thiscall ShadowLightShader_PresetRenderNormalsPasses_2x();
    void __thiscall ShadowLightShader_PresetDepthPasses_2x();
    void __thiscall ShadowLightShader_PresetVelocityPasses_2x();
    void __thiscall ShadowLightShader_PresetLocalMapPasses_2x();
    void __thiscall ShadowLightShader_PresetWaterFogPasses_2x();
    void __thiscall ShadowLightShader_ReloadShaders();
};

// @fnv 0x00b78980
// src: XBOX_RETAIL_PDB 0x00b78980
// pdb: ShadowLightShader::ReloadShaders | ShadowLightShader.obj | retail, object-file gap fill, high
void __thiscall FUN_00b78980_shell::ShadowLightShader_ReloadShaders()
{
    ((void(__thiscall*)(void*))(*(void***)this)[0x51])(this);
    ShadowLightShader_PresetZOnlyPasses_1x();
    ShadowLightShader_PresetAmbientPasses_1x();
    ShadowLightShader_PresetAmbDiffTexPasses_1x();
    InitGraphicsResources();
    ShadowLightShader_PresetDiffuseDirPasses_1x();
    ShadowLightShader_PresetTexturePasses_1x();
    ShadowLightShader_PresetSpecularPasses_1x();
    ShadowLightShader_PresetEnvMapPasses_1x();
    ShadowLightShader_PresetFogPasses_1x();
    ConfigureBeamPasses();
    if (BSShaderLevels::renderer >= 2)
    {
        ShadowLightShader_PresetADPasses_2x();
        ShadowLightShader_PresetADTPasses_2x();
        ShadowLightShader_PresetADTSPasses_2x();
        ShadowLightShader_PresetDiffusePasses_2x();
        ShadowLightShader_PresetSpecularPasses_2x();
        ShadowLightShader_PresetEnvMapPasses_2x();
        ShadowLightShader_PresetLandscape_2x();
        ShadowLightShader_PresetRenderNormalsPasses_2x();
        ShadowLightShader_PresetDepthPasses_2x();
        ShadowLightShader_PresetVelocityPasses_2x();
        ShadowLightShader_PresetLocalMapPasses_2x();
        ShadowLightShader_PresetTextureEffectPasses_2x();
        ShadowLightShader_PresetWaterFogPasses_2x();
    }
    else
    {
        ShadowLightShader_PresetLandscape_1x();
    }
}

namespace fnv_00b78ef0 {
struct Matrix_b78ef0
{
    float m[16];
};
void* __stdcall D3DXVec3TransformCoord_00ee6df8(NiPoint3* out, const NiPoint3* v, const Matrix_b78ef0* m);
extern float DAT_011fa2a0;
extern float DAT_011fa2a4;
extern float DAT_011fa2a8;

// @fnv 0x00b78ef0
// pdb: ShadowLightShader::SetupGeometryConstants_EyePos | ShadowLightShader.obj | debug, call graph, low
// pdb params: epass, aWorld, d3dInvWorld
// pdb locals: eyepos, vEyeObjectPos, vEyePos, vEyeDir
void __stdcall UpdateEyePosition(unsigned int type, char* geom, Matrix_b78ef0 matrix)
{
    if (ShadowConstantEnabled(BSBatchPass::vertexConstants[9]) || ShadowConstantEnabled(BSBatchPass::pixelConstants[5]))
    {
        float* eyePos = (float*)DAT_011fd894;
        float* eyeDir = (float*)DAT_011fd8a4;
        switch (type)
        {
        case 0x244:
        case 0x245:
        case 0x246:
        case 0x247:
        case 0x248:
        case 0x249:
        case 0x24a:
        case 0x24b: {
            NiPoint3& pos = *(NiPoint3*)matrix.m;
            pos.x = DAT_011fa2a0;
            pos.y = DAT_011fa2a4;
            pos.z = DAT_011fa2a8;
            NiPoint3 dir;
            dir.x = pos.x - *(float*)(geom + 0x24);
            dir.y = pos.y - *(float*)(geom + 0x28);
            dir.z = pos.z - *(float*)(geom + 0x2c);
            dir.Unitize_004a0c10();
            eyeDir[0] = dir.x;
            eyeDir[1] = dir.y;
            eyeDir[2] = dir.z;
            eyeDir[3] = 0.0f;
            pos.x -= DAT_011f474c.x;
            pos.y -= DAT_011f474c.y;
            pos.z -= DAT_011f474c.z;
            eyePos[0] = pos.x;
            eyePos[1] = pos.y;
            eyePos[2] = pos.z;
            eyePos[3] = 1.0f;
            break;
        }
        default: {
            NiPoint3 out;
            NiPoint3 pos;
            pos.x = DAT_011fa2a0;
            pos.y = DAT_011fa2a4;
            pos.z = DAT_011fa2a8;
            D3DXVec3TransformCoord_00ee6df8(&out, &pos, &matrix);
            eyePos[0] = out.x;
            eyePos[1] = out.y;
            eyePos[2] = out.z;
            eyePos[3] = *(float*)(geom + 0x30);
            break;
        }
        }
    }
}
}  // namespace fnv_00b78ef0

struct BSFogProperty;
BSFogProperty* __cdecl BSShaderManager_GetFogProperty(int);
extern unsigned char DAT_011f91c4;
extern float DAT_010af2f0;
extern float DAT_011fa2d4;
extern float DAT_011fa2d8;
extern float DAT_011fa2dc;
struct GeomS
{
    virtual void Gb0();
    virtual void Gb1();
    virtual void Gb2();
    virtual void Gb3();
    virtual void Gb4();
    virtual void Gb5();
    virtual void Gb6();
    virtual void Gb7();
    virtual void Gb8();
    virtual void Gb9();
    virtual void Gb10();
    virtual void Gb11();
    virtual void Gb12();
    virtual void Gb13();
    virtual void Gb14();
    virtual void Gb15();
    virtual void Gb16();
    virtual void Gb17();
    virtual void Gb18();
    virtual void Gb19();
    virtual void Gb20();
    virtual void Gb21();
    virtual void Gb22();
    virtual void Gb23();
    virtual void Gb24();
    virtual void Gb25();
    virtual void Gb26();
    virtual void Gb27();
    virtual void Gb28();
    virtual void Gb29();
    virtual void Gb30();
    virtual void Gb31();
    virtual void Gb32();
    virtual void Gb33();
    virtual void Gb34();
    virtual void Gb35();
    virtual void Gb36();
    virtual void Gb37();
    virtual void Gb38();
    virtual void Gb39();
    virtual void Gb40();
    virtual void Gb41();
    virtual void Gb42();
    virtual void Gb43();
    virtual void Gb44();
    virtual void Gb45();
    virtual void Gb46();
    virtual void Gb47();
    virtual void Gb48();
    virtual void Gb49();
    virtual void Gb50();
    virtual void Gb51();
    virtual void Gb52();
    virtual void Gb53();
    virtual void Gb54();
    virtual void Gb55();
    virtual void Gb56();
    virtual void Gb57();
    virtual void Gb58();
    virtual void Gb59();
    virtual void Gb60();
    virtual int GetFlag(int, int);
};
struct GeomData
{
    char pad[0x20];
    unsigned int uiFlags;
    char pad24[0xc];
    float fAlpha;
};
struct PropS
{
    char pad[8];
    unsigned char bFlag;
};
struct MatS
{
    char pad[0x18];
    unsigned short usFlags;
    unsigned char ucAlpha;
    unsigned short GetField(unsigned short usMask, unsigned short usPos) const
    {
        return (unsigned short)((usFlags & usMask) >> usPos);
    }
    bool GetBit(unsigned short usMask) const
    {
        return (usFlags & usMask) != 0;
    }
};
struct ShaderS
{
    virtual void Va0();
    virtual void Va1();
    virtual void Va2();
    virtual void Va3();
    virtual void Va4();
    virtual void Va5();
    virtual void Va6();
    virtual void Va7();
    virtual void Va8();
    virtual void Va9();
    virtual void Va10();
    virtual void Va11();
    virtual void Va12();
    virtual void Va13();
    virtual void Va14();
    virtual void Va15();
    virtual void Va16();
    virtual void Va17();
    virtual void Va18();
    virtual void Va19();
    virtual void Va20();
    virtual void Va21();
    virtual void Va22();
    virtual void Va23();
    virtual void Va24();
    virtual void Va25();
    virtual void Va26();
    virtual void Va27();
    virtual void Va28();
    virtual void Va29();
    virtual void Va30();
    virtual void Va31();
    virtual void Va32();
    virtual void Va33();
    virtual void Va34();
    virtual void Va35();
    virtual void Va36();
    virtual void Va37();
    virtual void Va38();
    virtual void Va39();
    virtual void Va40();
    virtual void Va41();
    virtual void Va42();
    virtual void Va43();
    virtual void Va44();
    virtual void Va45();
    virtual void Va46();
    virtual void Va47();
    virtual void Va48();
    virtual void Va49();
    virtual void Va50();
    virtual void Va51();
    virtual void Va52();
    virtual void Va53();
    virtual void Va54();
    virtual void Va55();
    virtual void Va56();
    virtual void Va57();
    virtual void Va58();
    virtual void Va59();
    virtual void Va60();
    virtual void Va61();
    virtual void Va62();
    virtual void Va63();
    virtual void Va64();
    virtual void Va65();
    virtual void Va66();
    virtual void Va67();
    virtual void Va68();
    virtual void Va69();
    virtual void Va70();
    virtual void Va71();
    virtual void Va72();
    virtual void Va73();
    virtual void Va74();
    virtual void Va75();
    virtual void Va76();
    virtual void Va77();
    virtual void Va78();
    virtual void Va79();
    virtual void Va80();
    virtual void Va81();
    virtual void Va82();
    virtual void Va83();
    virtual void Va84();
    virtual void SetFog(void*, BSFogProperty*, void*);
    void ShadowLightShader_UpdateTogglesConstantLand(void*, int, GeomS*, int);
    void ApplyFogAndAlpha(unsigned int uiPass, void* pArg2, GeomS* pGeom, void* pArg4, PropS* pProp, MatS* pMatrix);
};

// Sets fog or pass-specific state, then updates DAT_011fa2dc/DAT_011fa2d8 alpha values from the geometry and material flags.
// @fnv 0x00b795b0
// pdb: ShadowLightShader::SetupGeometryConstants_Toggles | ShadowLightShader.obj | debug, call graph, low
// pdb params: epass, pgeometry, pprop, pmaterialProperty, apRenderPass, palphaProp
// pdb locals: pmasktex
void ShaderS::ApplyFogAndAlpha(unsigned int uiPass, void* pArg2, GeomS* pGeom, void* pArg4, PropS* pProp, MatS* pMatrix)
{
    if (!ShadowConstantEnabled(BSBatchPass::pixelConstants[4]))
        return;
    if (uiPass - 0x1f7 <= 0x37)
        ShadowLightShader_UpdateTogglesConstantLand(pArg2, 0, pGeom, 0);
    else
        SetFog(pArg2, BSShaderManager_GetFogProperty(DAT_011f91c4), pArg4);
    if (pProp && !pProp->bFlag)
        DAT_011fa2d4 = 0.0f;
    if (!((((GeomData*)pGeom)->uiFlags & 0x4000) > 0) && (uiPass < 0x248 || uiPass > 0x24b))
    {
        if ((unsigned char)(pMatrix->usFlags >> 9) & 1)
        {
            float fRef = pMatrix->ucAlpha;
            float fAlpha = 1.0 > fRef ? 1.0f : fRef;
            DAT_011fa2dc = fAlpha / 255.0;
        }
        else
        {
            DAT_011fa2dc = pMatrix->GetBit(1) ? DAT_010af2f0 : 0.0f;
        }
        return;
    }
    if (uiPass - 0x248 <= 3)
    {
        DAT_011fa2dc = pGeom->GetFlag(5, 0) ? 1.0f : 0.0f;
        DAT_011fa2d8 = ((GeomData*)pGeom)->fAlpha;
    }
}

namespace fnv_00b7a170 {

// Initializes the shader system, clears constant map entries and pass arrays, releases stored passes, and zeroes the shader state buffers.
// @fnv 0x00b7a170
// pdb: ShadowLightShader::Initialize | ShadowLightShader.obj | retail, object-file run extension, low
// pdb locals: i
bool __fastcall ResetShaderState(BSShader* shader)
{
    shader->BSShader::Initialize();
    BSBatchPass::ClearShadowPrograms();
    BSBatchPass::ClearShadowPasses();
    BSBatchPass::ClearShadowConstants();
    for (auto& mask : BSBatchPass::vertexEnable)
        mask = 0;
    for (auto& mask : BSBatchPass::pixelEnable)
        mask = 0;
    for (auto& mask : BSBatchPass::vertexDisable)
        mask = 0;
    for (auto& mask : BSBatchPass::pixelDisable)
        mask = 0;
    return true;
}
}  // namespace fnv_00b7a170

namespace fnv_00b7a730 {
struct FUN_00b78980_shell
{
    void ShadowLightShader_PresetAmbientPasses_1x();
    void InitGraphicsResources();
    void ShadowLightShader_PresetDiffuseDirPasses_1x();
    void ShadowLightShader_PresetTexturePasses_1x();
    void ShadowLightShader_PresetSpecularPasses_1x();
    void ShadowLightShader_PresetEnvMapPasses_1x();
    void ShadowLightShader_PresetFogPasses_1x();
    void ShadowLightShader_PresetLandscape_1x();
    void ConfigureBeamPasses();
    void ShadowLightShader_PresetZOnlyPasses_1x();
    void ShadowLightShader_PresetConstAlphaPasses_1x();
    void ShadowLightShader_PresetDiffusePasses_2x();
    void ShadowLightShader_PresetEnvMapPasses_2x();
    void ShadowLightShader_PresetRenderNormalsPasses_2x();
    void ShadowLightShader_PresetDepthPasses_2x();
    void ShadowLightShader_PresetVelocityPasses_2x();
    void ShadowLightShader_PresetLocalMapPasses_2x();
    void ShadowLightShader_PresetWaterFogPasses_2x();
    bool InitializePasses();
};

// Resets all 0x2f7 NiD3DPass entries to DAT_011fdd88, then runs the base pass setup and, at particle shader level >= 2, the extra setup routines; returns true.
// @fnv 0x00b7a730
bool FUN_00b78980_shell::InitializePasses()
{
    for (auto& pass : BSBatchPass::shadowPasses)
    {
        NiD3DPass::CreateD3DPass(pass);
        pass->m_spVertexShader = BSBatchPass::shadowVertexShaders[0].m_pObject;
    }
    ShadowLightShader_PresetZOnlyPasses_1x();
    ShadowLightShader_PresetConstAlphaPasses_1x();
    ShadowLightShader_PresetAmbientPasses_1x();
    ShadowLightShader_PresetAmbDiffTexPasses_1x();
    InitGraphicsResources();
    ShadowLightShader_PresetDiffuseDirPasses_1x();
    ShadowLightShader_PresetTexturePasses_1x();
    ShadowLightShader_PresetSpecularPasses_1x();
    ShadowLightShader_PresetEnvMapPasses_1x();
    ShadowLightShader_PresetFogPasses_1x();
    ConfigureBeamPasses();
    if (BSShaderLevels::renderer >= 2)
    {
        ShadowLightShader_PresetADPasses_2x();
        ShadowLightShader_PresetADTPasses_2x();
        ShadowLightShader_PresetADTSPasses_2x();
        ShadowLightShader_PresetDiffusePasses_2x();
        ShadowLightShader_PresetSpecularPasses_2x();
        ShadowLightShader_PresetEnvMapPasses_2x();
        ShadowLightShader_PresetLandscape_2x();
        ShadowLightShader_PresetRenderNormalsPasses_2x();
        ShadowLightShader_PresetDepthPasses_2x();
        ShadowLightShader_PresetVelocityPasses_2x();
        ShadowLightShader_PresetLocalMapPasses_2x();
        ShadowLightShader_PresetTextureEffectPasses_2x();
        ShadowLightShader_PresetWaterFogPasses_2x();
    }
    else
    {
        ShadowLightShader_PresetLandscape_1x();
    }
    return true;
}
}  // namespace fnv_00b7a730

struct ShaderEntry
{
    const char* f00;
    const char* f01;
    const char* f02;
    const char* f03;
    const char* f04;
    const char* f05;
    const char* f06;
    const char* f07;
    const char* f08;
    const char* f09;
    const char* f10;
    const char* f11;
    const char* f12;
    const char* f13;
    const char* f14;
    const char* f15;
    const char* f16;
    const char* f17;
    const char* f18;
};
// The PC rows contain a path and nine pairs. Compile*Shader can append
// the HDR macro, so give it a writable list with room for a terminator.
struct ShadowShaderMacros
{
    _D3DXMACRO entries[11]{};

    explicit ShadowShaderMacros(const ShaderEntry& e)
        : entries{{e.f01, e.f02}, {e.f03, e.f04}, {e.f05, e.f06},
                  {e.f07, e.f08}, {e.f09, e.f10}, {e.f11, e.f12},
                  {e.f13, e.f14}, {e.f15, e.f16}, {e.f17, e.f18}}
    {}

    explicit ShadowShaderMacros(const char* const (&row)[19])
    {
        for (unsigned i = 0; i < 9; ++i)
            entries[i] = {row[2 * i + 1], row[2 * i + 2]};
    }
};

struct B71 : BSShader
{
    void ShadowLightShader_LoadVertexShaders();
};
// Fills a shader-entry table and creates/refreshes the vertex shader objects in three global arrays, releasing replaced ones.
// @fnv 0x00b71bf0
// src: XBOX_RETAIL_PDB 0x00b71bf0
// pdb: ShadowLightShader::LoadVertexShaders | ShadowLightShader.obj | retail, unique string literal, high
// pdb locals: pvs1sShader, pvs1Shader, ptempFName, pcacheFName, i, pvs2Filename
void B71::ShadowLightShader_LoadVertexShaders()
{
    ShaderEntry shaderEntries[156]{};
    char pathBuffers[2][260];
    shaderEntries[125].f00 = "lighting\\1x\\v\\base.v.hlsl";
    shaderEntries[125].f01 = 0;
    shaderEntries[126].f00 = 0;
    shaderEntries[126].f01 = 0;
    shaderEntries[127].f00 = 0;
    shaderEntries[127].f01 = 0;
    shaderEntries[128].f00 = "lighting\\1x\\v\\diffusePt.v.hlsl";
    shaderEntries[128].f01 = 0;
    shaderEntries[129].f00 = "lighting\\1x\\v\\diffuseDir.v.hlsl";
    shaderEntries[129].f01 = 0;
    shaderEntries[130].f00 = "lighting\\1x\\v\\base.v.hlsl";
    shaderEntries[130].f01 = 0;
    shaderEntries[131].f00 = "lighting\\1x\\v\\base.v.hlsl";
    shaderEntries[131].f01 = "VC";
    shaderEntries[131].f02 = "";
    shaderEntries[131].f03 = 0;
    shaderEntries[132].f00 = "lighting\\1x\\v\\base.v.hlsl";
    shaderEntries[132].f01 = "FACEGENBLEND";
    shaderEntries[132].f02 = "";
    shaderEntries[132].f03 = 0;
    shaderEntries[133].f00 = "lighting\\1x\\v\\specularPt.v.hlsl";
    shaderEntries[133].f01 = 0;
    shaderEntries[134].f00 = "lighting\\1x\\v\\specularDir.v.hlsl";
    shaderEntries[134].f01 = 0;
    shaderEntries[135].f00 = "lighting\\1x\\v\\ambDiffuseDirTexture.v.hlsl";
    shaderEntries[135].f01 = 0;
    shaderEntries[136].f00 = "lighting\\1x\\v\\ambDiffuseDirTexture.v.hlsl";
    shaderEntries[136].f01 = "FOG";
    shaderEntries[136].f02 = "";
    shaderEntries[136].f03 = 0;
    shaderEntries[137].f00 = "lighting\\1x\\v\\ambDiffuseDirTexture.v.hlsl";
    shaderEntries[137].f01 = "VC";
    shaderEntries[137].f02 = "";
    shaderEntries[137].f03 = 0;
    shaderEntries[138].f00 = "lighting\\1x\\v\\ambDiffuseDirTexture.v.hlsl";
    shaderEntries[138].f01 = "FOG";
    shaderEntries[138].f02 = "";
    shaderEntries[138].f03 = "VC";
    shaderEntries[138].f04 = "";
    shaderEntries[138].f05 = 0;
    shaderEntries[139].f00 = "lighting\\1x\\v\\ambDiffuseDirTexture.v.hlsl";
    shaderEntries[139].f01 = "FACEGENBLEND";
    shaderEntries[139].f02 = "";
    shaderEntries[139].f03 = 0;
    shaderEntries[140].f00 = "lighting\\1x\\v\\ambDiffuseDirTexture.v.hlsl";
    shaderEntries[140].f01 = "FACEGENBLEND";
    shaderEntries[140].f02 = "";
    shaderEntries[140].f03 = "FOG";
    shaderEntries[140].f04 = "";
    shaderEntries[140].f05 = 0;
    shaderEntries[141].f00 = "lighting\\1x\\v\\ambDiffuseDirAndPt.v.hlsl";
    shaderEntries[141].f01 = 0;
    shaderEntries[142].f00 = "lighting\\1x\\v\\base.v.hlsl";
    shaderEntries[142].f01 = "FOG";
    shaderEntries[142].f02 = "";
    shaderEntries[142].f03 = "NO_TEX";
    shaderEntries[142].f04 = "";
    shaderEntries[142].f05 = 0;
    shaderEntries[143].f00 = "lighting\\1x\\v\\base.v.hlsl";
    shaderEntries[143].f01 = "FOG";
    shaderEntries[143].f02 = "";
    shaderEntries[143].f03 = "TEX";
    shaderEntries[143].f04 = "";
    shaderEntries[143].f05 = 0;
    shaderEntries[144].f00 = "lighting\\1x\\v\\envmap.v.hlsl";
    shaderEntries[144].f01 = 0;
    shaderEntries[145].f00 = "lighting\\1x\\v\\vertDir.v.hlsl";
    shaderEntries[145].f01 = 0;
    shaderEntries[146].f00 = "lighting\\1x\\v\\vertDir.v.hlsl";
    shaderEntries[146].f01 = "VC";
    shaderEntries[146].f02 = "";
    shaderEntries[146].f03 = 0;
    shaderEntries[147].f00 = "lighting\\1x\\v\\vertDirAndPt.v.hlsl";
    shaderEntries[147].f01 = 0;
    shaderEntries[148].f00 = "lighting\\1x\\v\\vertDirAndPt.v.hlsl";
    shaderEntries[148].f01 = "VC";
    shaderEntries[148].f02 = "";
    shaderEntries[148].f03 = 0;
    shaderEntries[149].f00 = "lighting\\1x\\v\\base.v.hlsl";
    shaderEntries[149].f01 = "SI";
    shaderEntries[149].f02 = "";
    shaderEntries[149].f03 = 0;
    shaderEntries[150].f00 = "lighting\\1x\\v\\land.v.hlsl";
    shaderEntries[150].f01 = 0;
    shaderEntries[151].f00 = "lighting\\1x\\v\\land.v.hlsl";
    shaderEntries[151].f01 = "LANDALPHA";
    shaderEntries[151].f02 = "";
    shaderEntries[151].f03 = 0;
    shaderEntries[152].f00 = "lighting\\1x\\v\\land.v.hlsl";
    shaderEntries[152].f01 = "LANDALPHA";
    shaderEntries[152].f02 = "";
    shaderEntries[152].f03 = "SI";
    shaderEntries[152].f04 = "";
    shaderEntries[152].f05 = 0;
    shaderEntries[153].f00 = "lighting\\1x\\v\\land.v.hlsl";
    shaderEntries[153].f01 = "PTLIGHT";
    shaderEntries[153].f02 = "";
    shaderEntries[153].f03 = 0;
    shaderEntries[154].f00 = "lighting\\1x\\v\\land.v.hlsl";
    shaderEntries[154].f01 = "LANDALPHA";
    shaderEntries[154].f02 = "";
    shaderEntries[154].f03 = "PTLIGHT";
    shaderEntries[154].f04 = "";
    shaderEntries[154].f05 = 0;
    shaderEntries[155].f00 = 0;
    shaderEntries[155].f01 = 0;
    shaderEntries[103].f00 = "lighting\\1x\\v\\base.v.hlsl";
    shaderEntries[103].f01 = "SKIN";
    shaderEntries[103].f02 = "";
    shaderEntries[103].f03 = 0;
    shaderEntries[104].f00 = "lighting\\1x\\v\\base.v.hlsl";
    shaderEntries[104].f01 = "SKIN";
    shaderEntries[104].f02 = "";
    shaderEntries[104].f03 = "FOG";
    shaderEntries[104].f04 = "";
    shaderEntries[104].f05 = "NO_TEX";
    shaderEntries[104].f06 = "";
    shaderEntries[104].f07 = 0;
    shaderEntries[105].f00 = "lighting\\1x\\v\\base.v.hlsl";
    shaderEntries[105].f01 = "SKIN";
    shaderEntries[105].f02 = "";
    shaderEntries[105].f03 = "FOG";
    shaderEntries[105].f04 = "";
    shaderEntries[105].f05 = "TEX";
    shaderEntries[105].f06 = "";
    shaderEntries[105].f07 = 0;
    shaderEntries[106].f00 = "lighting\\1x\\v\\diffusePt.v.hlsl";
    shaderEntries[106].f01 = "SKIN";
    shaderEntries[106].f02 = "";
    shaderEntries[106].f03 = 0;
    shaderEntries[107].f00 = "lighting\\1x\\v\\diffuseDir.v.hlsl";
    shaderEntries[107].f01 = "SKIN";
    shaderEntries[107].f02 = "";
    shaderEntries[107].f03 = 0;
    shaderEntries[108].f00 = "lighting\\1x\\v\\base.v.hlsl";
    shaderEntries[108].f01 = "SKIN";
    shaderEntries[108].f02 = "";
    shaderEntries[108].f03 = 0;
    shaderEntries[109].f00 = "lighting\\1x\\v\\base.v.hlsl";
    shaderEntries[109].f01 = "SKIN";
    shaderEntries[109].f02 = "";
    shaderEntries[109].f03 = "VC";
    shaderEntries[109].f04 = "";
    shaderEntries[109].f05 = 0;
    shaderEntries[110].f00 = "lighting\\1x\\v\\base.v.hlsl";
    shaderEntries[110].f01 = "SKIN";
    shaderEntries[110].f02 = "";
    shaderEntries[110].f03 = "FACEGENBLEND";
    shaderEntries[110].f04 = "";
    shaderEntries[110].f05 = 0;
    shaderEntries[111].f00 = "lighting\\1x\\v\\specularPt.v.hlsl";
    shaderEntries[111].f01 = "SKIN";
    shaderEntries[111].f02 = "";
    shaderEntries[111].f03 = 0;
    shaderEntries[112].f00 = "lighting\\1x\\v\\specularDir.v.hlsl";
    shaderEntries[112].f01 = "SKIN";
    shaderEntries[112].f02 = "";
    shaderEntries[112].f03 = 0;
    shaderEntries[113].f00 = "lighting\\1x\\v\\ambDiffuseDirTexture.v.hlsl";
    shaderEntries[113].f01 = "SKIN";
    shaderEntries[113].f02 = "";
    shaderEntries[113].f03 = 0;
    shaderEntries[114].f00 = "lighting\\1x\\v\\ambDiffuseDirTexture.v.hlsl";
    shaderEntries[114].f01 = "SKIN";
    shaderEntries[114].f02 = "";
    shaderEntries[114].f03 = "VC";
    shaderEntries[114].f04 = "";
    shaderEntries[114].f05 = 0;
    shaderEntries[115].f00 = "lighting\\1x\\v\\ambDiffuseDirTexture.v.hlsl";
    shaderEntries[115].f01 = "SKIN";
    shaderEntries[115].f02 = "";
    shaderEntries[115].f03 = "FOG";
    shaderEntries[115].f04 = "";
    shaderEntries[115].f05 = 0;
    shaderEntries[116].f00 = "lighting\\1x\\v\\ambDiffuseDirTexture.v.hlsl";
    shaderEntries[116].f01 = "SKIN";
    shaderEntries[116].f02 = "";
    shaderEntries[116].f03 = "FOG";
    shaderEntries[116].f04 = "";
    shaderEntries[116].f05 = "VC";
    shaderEntries[116].f06 = "";
    shaderEntries[116].f07 = 0;
    shaderEntries[117].f00 = "lighting\\1x\\v\\ambDiffuseDirTexture.v.hlsl";
    shaderEntries[117].f01 = "SKIN";
    shaderEntries[117].f02 = "";
    shaderEntries[117].f03 = "FACEGENBLEND";
    shaderEntries[117].f04 = "";
    shaderEntries[117].f05 = 0;
    shaderEntries[118].f00 = "lighting\\1x\\v\\ambDiffuseDirTexture.v.hlsl";
    shaderEntries[118].f01 = "SKIN";
    shaderEntries[118].f02 = "";
    shaderEntries[118].f03 = "FACEGENBLEND";
    shaderEntries[118].f04 = "";
    shaderEntries[118].f05 = "FOG";
    shaderEntries[118].f06 = "";
    shaderEntries[118].f07 = 0;
    shaderEntries[119].f00 = "lighting\\1x\\v\\ambDiffuseDirAndPt.v.hlsl";
    shaderEntries[119].f01 = "SKIN";
    shaderEntries[119].f02 = "";
    shaderEntries[119].f03 = 0;
    shaderEntries[120].f00 = "lighting\\1x\\v\\envmap.v.hlsl";
    shaderEntries[120].f01 = "SKIN";
    shaderEntries[120].f02 = "";
    shaderEntries[120].f03 = 0;
    shaderEntries[121].f00 = 0;
    shaderEntries[121].f01 = 0;
    shaderEntries[122].f00 = 0;
    shaderEntries[122].f01 = 0;
    shaderEntries[123].f00 = "lighting\\1x\\v\\base.v.hlsl";
    shaderEntries[123].f01 = "SKIN";
    shaderEntries[123].f02 = "";
    shaderEntries[123].f03 = "SI";
    shaderEntries[123].f04 = "";
    shaderEntries[123].f05 = 0;
    shaderEntries[124].f00 = 0;
    shaderEntries[124].f01 = 0;
    shaderEntries[0].f00 = "lighting\\2x\\v\\ADTS.v.hlsl";
    shaderEntries[0].f01 = 0;
    shaderEntries[1].f00 = "lighting\\2x\\v\\ADTS.v.hlsl";
    shaderEntries[1].f01 = "LOD";
    shaderEntries[1].f02 = "";
    shaderEntries[1].f03 = 0;
    shaderEntries[2].f00 = "lighting\\2x\\v\\landlod.v.hlsl";
    shaderEntries[2].f01 = "MODELSPACENORM";
    shaderEntries[2].f02 = "";
    shaderEntries[2].f03 = "LODLANDCLIP";
    shaderEntries[2].f04 = "";
    shaderEntries[2].f05 = "GEOMORPH";
    shaderEntries[2].f06 = "";
    shaderEntries[2].f07 = 0;
    shaderEntries[3].f00 = "lighting\\2x\\v\\ADTS.v.hlsl";
    shaderEntries[3].f01 = "SKIN";
    shaderEntries[3].f02 = "";
    shaderEntries[3].f03 = 0;
    shaderEntries[4].f00 = "lighting\\2x\\v\\ADTS.v.hlsl";
    shaderEntries[4].f01 = "PROJ_SHADOW";
    shaderEntries[4].f02 = "";
    shaderEntries[4].f03 = 0;
    shaderEntries[5].f00 = "lighting\\2x\\v\\landlod.v.hlsl";
    shaderEntries[5].f01 = "MODELSPACENORM";
    shaderEntries[5].f02 = "";
    shaderEntries[5].f03 = "PROJ_SHADOW";
    shaderEntries[5].f04 = "";
    shaderEntries[5].f05 = "LODLANDCLIP";
    shaderEntries[5].f06 = "";
    shaderEntries[5].f07 = "GEOMORPH";
    shaderEntries[5].f08 = "";
    shaderEntries[5].f09 = 0;
    shaderEntries[5].f10 = 0;
    shaderEntries[5].f11 = 0;
    shaderEntries[5].f12 = 0;
    shaderEntries[5].f13 = 0;
    shaderEntries[5].f14 = 0;
    shaderEntries[5].f15 = 0;
    shaderEntries[5].f16 = 0;
    shaderEntries[5].f17 = 0;
    shaderEntries[5].f18 = 0;
    shaderEntries[6].f00 = "lighting\\2x\\v\\ADTS.v.hlsl";
    shaderEntries[6].f01 = "SKIN";
    shaderEntries[6].f02 = "";
    shaderEntries[6].f03 = "PROJ_SHADOW";
    shaderEntries[6].f04 = "";
    shaderEntries[6].f05 = 0;
    shaderEntries[7].f00 = "lighting\\2x\\v\\ADTS.v.hlsl";
    shaderEntries[7].f01 = "STBB";
    shaderEntries[7].f02 = "";
    shaderEntries[7].f03 = 0;
    shaderEntries[8].f00 = "lighting\\2x\\v\\ADTS.v.hlsl";
    shaderEntries[8].f01 = "LIGHTS";
    shaderEntries[8].f02 = "2";
    shaderEntries[8].f03 = 0;
    shaderEntries[9].f00 = "lighting\\2x\\v\\ADTS.v.hlsl";
    shaderEntries[9].f01 = "LIGHTS";
    shaderEntries[9].f02 = "2";
    shaderEntries[9].f03 = "SKIN";
    shaderEntries[9].f04 = "";
    shaderEntries[9].f05 = 0;
    shaderEntries[10].f00 = "lighting\\2x\\v\\ADTS.v.hlsl";
    shaderEntries[10].f01 = "LIGHTS";
    shaderEntries[10].f02 = "2";
    shaderEntries[10].f03 = "PROJ_SHADOW";
    shaderEntries[10].f04 = "";
    shaderEntries[10].f05 = 0;
    shaderEntries[11].f00 = "lighting\\2x\\v\\ADTS.v.hlsl";
    shaderEntries[11].f01 = "LIGHTS";
    shaderEntries[11].f02 = "2";
    shaderEntries[11].f03 = "SKIN";
    shaderEntries[11].f04 = "";
    shaderEntries[11].f05 = "PROJ_SHADOW";
    shaderEntries[11].f06 = "";
    shaderEntries[11].f07 = 0;
    shaderEntries[12].f00 = "lighting\\2x\\v\\ADTS.v.hlsl";
    shaderEntries[12].f01 = "SPECULAR";
    shaderEntries[12].f02 = "";
    shaderEntries[12].f03 = 0;
    shaderEntries[13].f00 = "lighting\\2x\\v\\ADTS.v.hlsl";
    shaderEntries[13].f01 = "SPECULAR";
    shaderEntries[13].f02 = "";
    shaderEntries[13].f03 = "SKIN";
    shaderEntries[13].f04 = "";
    shaderEntries[13].f05 = 0;
    shaderEntries[14].f00 = "lighting\\2x\\v\\ADTS.v.hlsl";
    shaderEntries[14].f01 = "SPECULAR";
    shaderEntries[14].f02 = "";
    shaderEntries[14].f03 = "PROJ_SHADOW";
    shaderEntries[14].f04 = "";
    shaderEntries[14].f05 = 0;
    shaderEntries[15].f00 = "lighting\\2x\\v\\ADTS.v.hlsl";
    shaderEntries[15].f01 = "SPECULAR";
    shaderEntries[15].f02 = "";
    shaderEntries[15].f03 = "SKIN";
    shaderEntries[15].f04 = "";
    shaderEntries[15].f05 = "PROJ_SHADOW";
    shaderEntries[15].f06 = "";
    shaderEntries[15].f07 = 0;
    shaderEntries[16].f00 = "lighting\\2x\\v\\ADTS.v.hlsl";
    shaderEntries[16].f01 = "SPECULAR";
    shaderEntries[16].f02 = "";
    shaderEntries[16].f03 = "LIGHTS";
    shaderEntries[16].f04 = "2";
    shaderEntries[16].f05 = 0;
    shaderEntries[17].f00 = "lighting\\2x\\v\\ADTS.v.hlsl";
    shaderEntries[17].f01 = "SPECULAR";
    shaderEntries[17].f02 = "";
    shaderEntries[17].f03 = "LIGHTS";
    shaderEntries[17].f04 = "2";
    shaderEntries[17].f05 = "SKIN";
    shaderEntries[17].f06 = "";
    shaderEntries[17].f07 = 0;
    shaderEntries[18].f00 = "lighting\\2x\\v\\ADTS.v.hlsl";
    shaderEntries[18].f01 = "SPECULAR";
    shaderEntries[18].f02 = "";
    shaderEntries[18].f03 = "LIGHTS";
    shaderEntries[18].f04 = "2";
    shaderEntries[18].f05 = "PROJ_SHADOW";
    shaderEntries[18].f06 = "";
    shaderEntries[18].f07 = 0;
    shaderEntries[19].f00 = "lighting\\2x\\v\\ADTS.v.hlsl";
    shaderEntries[19].f01 = "SPECULAR";
    shaderEntries[19].f02 = "";
    shaderEntries[19].f03 = "LIGHTS";
    shaderEntries[19].f04 = "2";
    shaderEntries[19].f05 = "SKIN";
    shaderEntries[19].f06 = "";
    shaderEntries[19].f07 = "PROJ_SHADOW";
    shaderEntries[19].f08 = "";
    shaderEntries[19].f09 = 0;
    shaderEntries[19].f10 = 0;
    shaderEntries[19].f11 = 0;
    shaderEntries[19].f12 = 0;
    shaderEntries[19].f13 = 0;
    shaderEntries[19].f14 = 0;
    shaderEntries[19].f15 = 0;
    shaderEntries[19].f16 = 0;
    shaderEntries[19].f17 = 0;
    shaderEntries[19].f18 = 0;
    shaderEntries[20].f00 = "lighting\\2x\\v\\ADTS10.v.hlsl";
    shaderEntries[20].f01 = "LIGHTS";
    shaderEntries[20].f02 = "9";
    shaderEntries[20].f03 = 0;
    shaderEntries[21].f00 = "lighting\\2x\\v\\ADTS10.v.hlsl";
    shaderEntries[21].f01 = "LIGHTS";
    shaderEntries[21].f02 = "9";
    shaderEntries[21].f03 = "SKIN";
    shaderEntries[21].f04 = "";
    shaderEntries[21].f05 = 0;
    shaderEntries[22].f00 = "lighting\\2x\\v\\ADTS10.v.hlsl";
    shaderEntries[22].f01 = "LIGHTS";
    shaderEntries[22].f02 = "4";
    shaderEntries[22].f03 = 0;
    shaderEntries[23].f00 = "lighting\\2x\\v\\ADTS10.v.hlsl";
    shaderEntries[23].f01 = "OPT";
    shaderEntries[23].f02 = "";
    shaderEntries[23].f03 = "LIGHTS";
    shaderEntries[23].f04 = "4";
    shaderEntries[23].f05 = 0;
    shaderEntries[24].f00 = "lighting\\2x\\v\\ADTS10.v.hlsl";
    shaderEntries[24].f01 = "LIGHTS";
    shaderEntries[24].f02 = "4";
    shaderEntries[24].f03 = "SKIN";
    shaderEntries[24].f04 = "";
    shaderEntries[24].f05 = 0;
    shaderEntries[25].f00 = "lighting\\2x\\v\\ADTS10.v.hlsl";
    shaderEntries[25].f01 = "SPECULAR";
    shaderEntries[25].f02 = "";
    shaderEntries[25].f03 = "LIGHTS";
    shaderEntries[25].f04 = "4";
    shaderEntries[25].f05 = 0;
    shaderEntries[26].f00 = "lighting\\2x\\v\\ADTS10.v.hlsl";
    shaderEntries[26].f01 = "OPT";
    shaderEntries[26].f02 = "";
    shaderEntries[26].f03 = "SPECULAR";
    shaderEntries[26].f04 = "";
    shaderEntries[26].f05 = "LIGHTS";
    shaderEntries[26].f06 = "4";
    shaderEntries[26].f07 = 0;
    shaderEntries[27].f00 = "lighting\\2x\\v\\ADTS10.v.hlsl";
    shaderEntries[27].f01 = "SPECULAR";
    shaderEntries[27].f02 = "";
    shaderEntries[27].f03 = "LIGHTS";
    shaderEntries[27].f04 = "4";
    shaderEntries[27].f05 = "SKIN";
    shaderEntries[27].f06 = "";
    shaderEntries[27].f07 = 0;
    shaderEntries[28].f00 = "lighting\\2x\\v\\AD.v.hlsl";
    shaderEntries[28].f01 = "LIGHTS";
    shaderEntries[28].f02 = "2";
    shaderEntries[28].f03 = 0;
    shaderEntries[29].f00 = "lighting\\2x\\v\\AD.v.hlsl";
    shaderEntries[29].f01 = "LIGHTS";
    shaderEntries[29].f02 = "2";
    shaderEntries[29].f03 = "SKIN";
    shaderEntries[29].f04 = "";
    shaderEntries[29].f05 = 0;
    shaderEntries[30].f00 = "lighting\\2x\\v\\AD.v.hlsl";
    shaderEntries[30].f01 = "LIGHTS";
    shaderEntries[30].f02 = "2";
    shaderEntries[30].f03 = "PROJ_SHADOW";
    shaderEntries[30].f04 = "";
    shaderEntries[30].f05 = 0;
    shaderEntries[31].f00 = "lighting\\2x\\v\\AD.v.hlsl";
    shaderEntries[31].f01 = "LIGHTS";
    shaderEntries[31].f02 = "2";
    shaderEntries[31].f03 = "SKIN";
    shaderEntries[31].f04 = "";
    shaderEntries[31].f05 = "PROJ_SHADOW";
    shaderEntries[31].f06 = "";
    shaderEntries[31].f07 = 0;
    shaderEntries[32].f00 = "lighting\\2x\\v\\AD.v.hlsl";
    shaderEntries[32].f01 = "LIGHTS";
    shaderEntries[32].f02 = "3";
    shaderEntries[32].f03 = 0;
    shaderEntries[33].f00 = "lighting\\2x\\v\\AD.v.hlsl";
    shaderEntries[33].f01 = "LIGHTS";
    shaderEntries[33].f02 = "3";
    shaderEntries[33].f03 = "SKIN";
    shaderEntries[33].f04 = "";
    shaderEntries[33].f05 = 0;
    shaderEntries[34].f00 = "lighting\\2x\\v\\AD.v.hlsl";
    shaderEntries[34].f01 = "LIGHTS";
    shaderEntries[34].f02 = "3";
    shaderEntries[34].f03 = "PROJ_SHADOW";
    shaderEntries[34].f04 = "";
    shaderEntries[34].f05 = 0;
    shaderEntries[35].f00 = "lighting\\2x\\v\\AD.v.hlsl";
    shaderEntries[35].f01 = "LIGHTS";
    shaderEntries[35].f02 = "3";
    shaderEntries[35].f03 = "SKIN";
    shaderEntries[35].f04 = "";
    shaderEntries[35].f05 = "PROJ_SHADOW";
    shaderEntries[35].f06 = "";
    shaderEntries[35].f07 = 0;
    shaderEntries[36].f00 = "lighting\\2x\\v\\DiffusePt.v.hlsl";
    shaderEntries[36].f01 = "LIGHTS";
    shaderEntries[36].f02 = "2";
    shaderEntries[36].f03 = 0;
    shaderEntries[37].f00 = "lighting\\2x\\v\\DiffusePt.v.hlsl";
    shaderEntries[37].f01 = "LIGHTS";
    shaderEntries[37].f02 = "2";
    shaderEntries[37].f03 = "SKIN";
    shaderEntries[37].f04 = "";
    shaderEntries[37].f05 = 0;
    shaderEntries[38].f00 = "lighting\\2x\\v\\DiffusePt.v.hlsl";
    shaderEntries[38].f01 = "LIGHTS";
    shaderEntries[38].f02 = "3";
    shaderEntries[38].f03 = 0;
    shaderEntries[39].f00 = "lighting\\2x\\v\\DiffusePt.v.hlsl";
    shaderEntries[39].f01 = "LIGHTS";
    shaderEntries[39].f02 = "3";
    shaderEntries[39].f03 = "SKIN";
    shaderEntries[39].f04 = "";
    shaderEntries[39].f05 = 0;
    shaderEntries[40].f00 = "lighting\\2x\\v\\Specular.v.hlsl";
    shaderEntries[40].f01 = 0;
    shaderEntries[41].f00 = "lighting\\2x\\v\\Specular.v.hlsl";
    shaderEntries[41].f01 = "SKIN";
    shaderEntries[41].f02 = "";
    shaderEntries[41].f03 = 0;
    shaderEntries[42].f00 = "lighting\\2x\\v\\Specular.v.hlsl";
    shaderEntries[42].f01 = "PROJ_SHADOW";
    shaderEntries[42].f02 = "";
    shaderEntries[42].f03 = 0;
    shaderEntries[43].f00 = "lighting\\2x\\v\\Specular.v.hlsl";
    shaderEntries[43].f01 = "SKIN";
    shaderEntries[43].f02 = "";
    shaderEntries[43].f03 = "PROJ_SHADOW";
    shaderEntries[43].f04 = "";
    shaderEntries[43].f05 = 0;
    shaderEntries[44].f00 = "lighting\\2x\\v\\Specular.v.hlsl";
    shaderEntries[44].f01 = "POINT";
    shaderEntries[44].f02 = "";
    shaderEntries[44].f03 = 0;
    shaderEntries[45].f00 = "lighting\\2x\\v\\Specular.v.hlsl";
    shaderEntries[45].f01 = "SKIN";
    shaderEntries[45].f02 = "";
    shaderEntries[45].f03 = "POINT";
    shaderEntries[45].f04 = "";
    shaderEntries[45].f05 = 0;
    shaderEntries[46].f00 = "lighting\\2x\\v\\Specular.v.hlsl";
    shaderEntries[46].f01 = "NUM_PT_LIGHTS";
    shaderEntries[46].f02 = "2";
    shaderEntries[46].f03 = "POINT";
    shaderEntries[46].f04 = "";
    shaderEntries[46].f05 = 0;
    shaderEntries[47].f00 = "lighting\\2x\\v\\Specular.v.hlsl";
    shaderEntries[47].f01 = "NUM_PT_LIGHTS";
    shaderEntries[47].f02 = "2";
    shaderEntries[47].f03 = "SKIN";
    shaderEntries[47].f04 = "";
    shaderEntries[47].f05 = "POINT";
    shaderEntries[47].f06 = "";
    shaderEntries[47].f07 = 0;
    shaderEntries[48].f00 = "lighting\\2x\\v\\Specular.v.hlsl";
    shaderEntries[48].f01 = "NUM_PT_LIGHTS";
    shaderEntries[48].f02 = "3";
    shaderEntries[48].f03 = "POINT";
    shaderEntries[48].f04 = "";
    shaderEntries[48].f05 = 0;
    shaderEntries[49].f00 = "lighting\\2x\\v\\Specular.v.hlsl";
    shaderEntries[49].f01 = "NUM_PT_LIGHTS";
    shaderEntries[49].f02 = "3";
    shaderEntries[49].f03 = "SKIN";
    shaderEntries[49].f04 = "";
    shaderEntries[49].f05 = "POINT";
    shaderEntries[49].f06 = "";
    shaderEntries[49].f07 = 0;
    shaderEntries[50].f00 = "lighting\\2x\\v\\EnvMap.v.hlsl";
    shaderEntries[50].f01 = "ENVMAP";
    shaderEntries[50].f02 = "";
    shaderEntries[50].f03 = 0;
    shaderEntries[51].f00 = "lighting\\2x\\v\\EnvMap.v.hlsl";
    shaderEntries[51].f01 = "SKIN";
    shaderEntries[51].f02 = "";
    shaderEntries[51].f03 = "ENVMAP";
    shaderEntries[51].f04 = "";
    shaderEntries[51].f05 = 0;
    shaderEntries[52].f00 = "lighting\\2x\\v\\EnvMap.v.hlsl";
    shaderEntries[52].f01 = "ENVMAP";
    shaderEntries[52].f02 = "";
    shaderEntries[52].f03 = "EYE";
    shaderEntries[52].f04 = 0;
    shaderEntries[52].f05 = 0;
    shaderEntries[53].f00 = "lighting\\2x\\v\\land.v.hlsl";
    shaderEntries[53].f01 = "PROJ_SHADOW";
    shaderEntries[53].f02 = "";
    shaderEntries[53].f03 = 0;
    shaderEntries[54].f00 = "lighting\\2x\\v\\land.v.hlsl";
    shaderEntries[54].f01 = "LANDALPHA";
    shaderEntries[54].f02 = "";
    shaderEntries[54].f03 = "PROJ_SHADOW";
    shaderEntries[54].f04 = "";
    shaderEntries[54].f05 = 0;
    shaderEntries[55].f00 = "lighting\\2x\\v\\landlighting.v.hlsl";
    shaderEntries[55].f01 = "DIFF";
    shaderEntries[55].f02 = "";
    shaderEntries[55].f03 = "PTLIGHT";
    shaderEntries[55].f04 = "";
    shaderEntries[55].f05 = 0;
    shaderEntries[56].f00 = "lighting\\2x\\v\\landlighting.v.hlsl";
    shaderEntries[56].f01 = "SPECULAR";
    shaderEntries[56].f02 = "";
    shaderEntries[56].f03 = 0;
    shaderEntries[57].f00 = 0;
    shaderEntries[58].f00 = "lighting\\2x\\v\\landlighting.v.hlsl";
    shaderEntries[58].f01 = "LANDALPHA";
    shaderEntries[58].f02 = "";
    shaderEntries[58].f03 = "DIFF";
    shaderEntries[58].f04 = "";
    shaderEntries[58].f05 = "PTLIGHT";
    shaderEntries[58].f06 = "";
    shaderEntries[58].f07 = 0;
    shaderEntries[59].f00 = "lighting\\2x\\v\\landlighting.v.hlsl";
    shaderEntries[59].f01 = "LANDALPHA";
    shaderEntries[59].f02 = "";
    shaderEntries[59].f03 = "SPECULAR";
    shaderEntries[59].f04 = "";
    shaderEntries[59].f05 = 0;
    shaderEntries[60].f00 = 0;
    shaderEntries[61].f00 = "lighting\\2x\\v\\landlighting.v.hlsl";
    shaderEntries[61].f01 = "SPECULAR";
    shaderEntries[61].f02 = "";
    shaderEntries[61].f03 = "PROJ_SHADOW";
    shaderEntries[61].f04 = "";
    shaderEntries[61].f05 = 0;
    shaderEntries[62].f00 = "lighting\\2x\\v\\landlighting.v.hlsl";
    shaderEntries[62].f01 = "LANDALPHA";
    shaderEntries[62].f02 = "";
    shaderEntries[62].f03 = "SPECULAR";
    shaderEntries[62].f04 = "";
    shaderEntries[62].f05 = "PROJ_SHADOW";
    shaderEntries[62].f06 = "";
    shaderEntries[62].f07 = 0;
    shaderEntries[63].f00 = "lighting\\2x\\v\\depthmap.v.hlsl";
    shaderEntries[63].f01 = "DEPTHMAP";
    shaderEntries[63].f02 = "";
    shaderEntries[63].f03 = 0;
    shaderEntries[64].f00 = "lighting\\2x\\v\\depthmap.v.hlsl";
    shaderEntries[64].f01 = "DEPTHMAP";
    shaderEntries[64].f02 = "";
    shaderEntries[64].f03 = "ALPHATEST";
    shaderEntries[64].f04 = "";
    shaderEntries[64].f05 = 0;
    shaderEntries[65].f00 = "lighting\\2x\\v\\depthmap.v.hlsl";
    shaderEntries[65].f01 = "DEPTHMAP";
    shaderEntries[65].f02 = "";
    shaderEntries[65].f03 = "SKIN";
    shaderEntries[65].f04 = "";
    shaderEntries[65].f05 = 0;
    shaderEntries[66].f00 = "lighting\\2x\\v\\depthmap.v.hlsl";
    shaderEntries[66].f01 = "DEPTHMAP";
    shaderEntries[66].f02 = "";
    shaderEntries[66].f03 = "SKIN";
    shaderEntries[66].f04 = "";
    shaderEntries[66].f05 = "ALPHATEST";
    shaderEntries[66].f06 = "";
    shaderEntries[66].f07 = 0;
    shaderEntries[67].f00 = "lighting\\2x\\v\\depthmap.v.hlsl";
    shaderEntries[67].f01 = "DEPTHMAP";
    shaderEntries[67].f02 = "";
    shaderEntries[67].f03 = "WATERDEPTH";
    shaderEntries[67].f04 = "";
    shaderEntries[67].f05 = 0;
    shaderEntries[68].f00 = "lighting\\2x\\v\\renderNormals.v.hlsl";
    shaderEntries[68].f01 = 0;
    shaderEntries[69].f00 = "lighting\\2x\\v\\renderNormals.v.hlsl";
    shaderEntries[69].f01 = "SKIN";
    shaderEntries[69].f02 = "";
    shaderEntries[69].f03 = 0;
    shaderEntries[70].f00 = "lighting\\2x\\v\\renderNormals.v.hlsl";
    shaderEntries[70].f01 = "FIRE";
    shaderEntries[70].f02 = "";
    shaderEntries[70].f03 = 0;
    shaderEntries[71].f00 = "lighting\\2x\\v\\renderNormals.v.hlsl";
    shaderEntries[71].f01 = "CLEAR";
    shaderEntries[71].f02 = "";
    shaderEntries[71].f03 = 0;
    shaderEntries[72].f00 = "lighting\\2x\\v\\renderNormals.v.hlsl";
    shaderEntries[72].f01 = "CLEAR";
    shaderEntries[72].f02 = "";
    shaderEntries[72].f03 = "SKIN";
    shaderEntries[72].f04 = "";
    shaderEntries[72].f05 = 0;
    shaderEntries[73].f00 = "lighting\\2x\\v\\renderDepth.v.hlsl";
    shaderEntries[73].f01 = 0;
    shaderEntries[74].f00 = "lighting\\2x\\v\\renderDepth.v.hlsl";
    shaderEntries[74].f01 = "SKIN";
    shaderEntries[74].f02 = "";
    shaderEntries[74].f03 = 0;
    shaderEntries[75].f00 = "lighting\\2x\\v\\renderDepth.v.hlsl";
    shaderEntries[75].f01 = "MODELSPACENORM";
    shaderEntries[75].f02 = "";
    shaderEntries[75].f03 = 0;
    shaderEntries[76].f00 = "lighting\\2x\\v\\renderVelocity.v.hlsl";
    shaderEntries[76].f01 = 0;
    shaderEntries[77].f00 = "lighting\\2x\\v\\renderVelocity.v.hlsl";
    shaderEntries[77].f01 = "SKIN";
    shaderEntries[77].f02 = "";
    shaderEntries[77].f03 = 0;
    shaderEntries[78].f00 = "lighting\\2x\\v\\land.v.hlsl";
    shaderEntries[78].f01 = 0;
    shaderEntries[79].f00 = "lighting\\2x\\v\\land.v.hlsl";
    shaderEntries[79].f01 = "LANDALPHA";
    shaderEntries[79].f02 = "";
    shaderEntries[79].f03 = 0;
    shaderEntries[80].f00 = "lighting\\2x\\v\\land.v.hlsl";
    shaderEntries[80].f01 = "LANDLO";
    shaderEntries[80].f02 = "";
    shaderEntries[80].f03 = "FOG";
    shaderEntries[80].f04 = "";
    shaderEntries[80].f05 = 0;
    shaderEntries[81].f00 = "lighting\\2x\\v\\land.v.hlsl";
    shaderEntries[81].f01 = "LANDALPHA";
    shaderEntries[81].f02 = "";
    shaderEntries[81].f03 = "SI";
    shaderEntries[81].f04 = "";
    shaderEntries[81].f05 = 0;
    shaderEntries[82].f00 = "lighting\\2x\\v\\land.v.hlsl";
    shaderEntries[82].f01 = "PTLIGHT";
    shaderEntries[82].f02 = "";
    shaderEntries[82].f03 = 0;
    shaderEntries[83].f00 = "lighting\\2x\\v\\land.v.hlsl";
    shaderEntries[83].f01 = "LANDALPHA";
    shaderEntries[83].f02 = "";
    shaderEntries[83].f03 = "PTLIGHT";
    shaderEntries[83].f04 = "";
    shaderEntries[83].f05 = 0;
    shaderEntries[84].f00 = "lighting\\2x\\v\\localMap.v.hlsl";
    shaderEntries[84].f01 = 0;
    shaderEntries[85].f00 = "lighting\\2x\\v\\localMap.v.hlsl";
    shaderEntries[85].f01 = "SKIN";
    shaderEntries[85].f02 = "";
    shaderEntries[85].f03 = 0;
    shaderEntries[86].f00 = "lighting\\2x\\v\\localMap.v.hlsl";
    shaderEntries[86].f01 = "CLEAR";
    shaderEntries[86].f02 = "";
    shaderEntries[86].f03 = 0;
    shaderEntries[87].f00 = "lighting\\1x\\v\\texEffect.v.hlsl";
    shaderEntries[87].f01 = 0;
    shaderEntries[88].f00 = "lighting\\1x\\v\\texEffect.v.hlsl";
    shaderEntries[88].f01 = "SKIN";
    shaderEntries[88].f02 = "";
    shaderEntries[88].f03 = 0;
    shaderEntries[89].f00 = "lighting\\2x\\v\\SimpleShadow.v.hlsl";
    shaderEntries[89].f01 = "SHADOWMAP";
    shaderEntries[89].f02 = "";
    shaderEntries[89].f03 = 0;
    shaderEntries[90].f00 = "lighting\\2x\\v\\SimpleShadow.v.hlsl";
    shaderEntries[90].f01 = "SHADOWMAP";
    shaderEntries[90].f02 = "";
    shaderEntries[90].f03 = "SKIN";
    shaderEntries[90].f04 = "";
    shaderEntries[90].f05 = 0;
    shaderEntries[91].f00 = "lighting\\2x\\v\\SimpleShadow.v.hlsl";
    shaderEntries[91].f01 = "SHADOWMAP";
    shaderEntries[91].f02 = "";
    shaderEntries[91].f03 = "LAND";
    shaderEntries[91].f04 = "";
    shaderEntries[91].f05 = "VC";
    shaderEntries[91].f06 = "";
    shaderEntries[91].f07 = 0;
    shaderEntries[92].f00 = "lighting\\2x\\v\\WaterFog.v.hlsl";
    shaderEntries[92].f01 = 0;
    shaderEntries[93].f00 = "lighting\\2x\\v\\WaterFog.v.hlsl";
    shaderEntries[93].f01 = "SKIN";
    shaderEntries[93].f02 = "";
    shaderEntries[93].f03 = 0;
    shaderEntries[94].f00 = "lighting\\2x\\v\\WaterFog.v.hlsl";
    shaderEntries[94].f01 = "TEXCOORD";
    shaderEntries[94].f02 = "";
    shaderEntries[94].f03 = 0;
    shaderEntries[95].f00 = "lighting\\2x\\v\\WaterFog.v.hlsl";
    shaderEntries[95].f01 = "SKIN";
    shaderEntries[95].f02 = "";
    shaderEntries[95].f03 = "TEXCOORD";
    shaderEntries[95].f04 = "";
    shaderEntries[95].f05 = 0;
    shaderEntries[96].f00 = "lighting\\2x\\v\\WaterFog.v.hlsl";
    shaderEntries[96].f01 = "VC";
    shaderEntries[96].f02 = "";
    shaderEntries[96].f03 = 0;
    shaderEntries[97].f00 = "lighting\\2x\\v\\WaterFog.v.hlsl";
    shaderEntries[97].f01 = "VC";
    shaderEntries[97].f02 = "";
    shaderEntries[97].f03 = "SKIN";
    shaderEntries[97].f04 = "";
    shaderEntries[97].f05 = 0;
    shaderEntries[98].f00 = "lighting\\2x\\v\\WaterFog.v.hlsl";
    shaderEntries[98].f01 = "VC";
    shaderEntries[98].f02 = "";
    shaderEntries[98].f03 = "TEXCOORD";
    shaderEntries[98].f04 = "";
    shaderEntries[98].f05 = 0;
    shaderEntries[99].f00 = "lighting\\2x\\v\\WaterFog.v.hlsl";
    shaderEntries[99].f01 = "VC";
    shaderEntries[99].f02 = "";
    shaderEntries[99].f03 = "SKIN";
    shaderEntries[99].f04 = "";
    shaderEntries[99].f05 = "TEXCOORD";
    shaderEntries[99].f06 = "";
    shaderEntries[99].f07 = 0;
    shaderEntries[100].f00 = "lighting\\2x\\v\\LandO.v.hlsl";
    shaderEntries[100].f01 = "FOG";
    shaderEntries[100].f02 = "";
    shaderEntries[100].f03 = 0;
    shaderEntries[101].f00 = "lighting\\2x\\v\\LandO.v.hlsl";
    shaderEntries[101].f01 = "FOG";
    shaderEntries[101].f02 = "";
    shaderEntries[101].f03 = "PROJ_SHADOW";
    shaderEntries[101].f04 = "";
    shaderEntries[101].f05 = 0;
    shaderEntries[102].f00 = "lighting\\2x\\v\\adts.v.hlsl";
    shaderEntries[102].f01 = "LIGHTS";
    shaderEntries[102].f02 = "0";
    shaderEntries[102].f03 = 0;

    auto load = [&](unsigned firstDefinition, unsigned firstProgram, int count,
                    const char* format, bool clearMissing) {
        for (int i = 0; i < count; ++i)
        {
            const auto& definition = shaderEntries[firstDefinition + i];
            auto& program = BSBatchPass::shadowVertexShaders[firstProgram + i];
            if (!definition.f00)
            {
                if (clearMissing)
                    program = nullptr;
                continue;
            }
            BSShader::GetShaderPath(definition.f00, pathBuffers[0]);
            sprintf_s(pathBuffers[1], sizeof(pathBuffers[1]), format, i);
            ShadowShaderMacros macros(definition);
            program = CompileVertexShader(pathBuffers[0], macros.entries, "vs_2_0", pathBuffers[1]);
        }
    };

    load(125, 0, 31, "SLS1%03i.vso", false);
    load(103, BSBatchPass::skinnedVertexStart, 22, "SLS1S%03i.vso", false);
    if (BSShaderLevels::renderer >= 2)
        load(0, BSBatchPass::model2VertexStart, 103, "SLS2%03i.vso", true);
}

inline void NiD3DPixelShader::IncRefCount()
{
    NiAtomicIncrement(m_uiRefCount);
}
inline void NiD3DPixelShader::DecRefCount()
{
    if (NiAtomicSubtract(m_uiRefCount) == 0)
        DeleteThis();
}
inline void NiD3DVertexShader::IncRefCount()
{
    NiAtomicIncrement(m_uiRefCount);
}
inline void NiD3DVertexShader::DecRefCount()
{
    if (NiAtomicSubtract(m_uiRefCount) == 0)
        DeleteThis();
}

inline unsigned int NiD3DPass::GetStageCount() const
{
    return m_uiStageCount;
}
inline void NiD3DPass::AppendStage(BeamStage* stage)
{
    NiD3DPass_SetStage(m_uiCurrentStage, stage);
}
inline void NiD3DPass::SetRenderState(unsigned int state, unsigned int value, bool save)
{
    GetRenderStateGroup()->SetRenderState(state, value, save);
}

// @fnv 0x00bebd20
// src: COMMUNITY 0x00bebd20
// pdb: ShadowLightShader::PresetADTPasses_2x | ShadowLightShader_Preset_2x.obj | retail, upstream name already matches, high
// pdb locals: sppass, spstage
void __cdecl ShadowLightShader_PresetADTPasses_2x()
{
    using namespace BSBatchPass;
    struct Preset
    {
        unsigned slot, vertexProgram, pixelProgram;
        unsigned enableVS, enablePS, disableVS, disablePS;
    };
    // Program indices are relative to the SLS2 partitions. The PC visits
    // 296 twice, checking the updated stage count on its second visit.
    static constexpr Preset presets[] = {
        {251,  0,  0,    0x380,     0x2c,    0x300,      0x0},
        {252,  0,  1,    0x380,     0x2c,    0x300,     0x24},
        {253,  1,  2,    0x380,     0x2c,    0x300,     0x24},
        {565,  7,  8,    0x380, 0x40002c,    0x300, 0x400028},
        {254,  2,  3, 0x420384, 0x20002c,  0x20380,     0x2c},
        {255,  0,  4,    0x380,     0x3c,    0x300,      0xc},
        {260,  0,  9,    0x380,     0x3c,    0x300,      0xc},
        {261,  3,  0,    0xb80,     0x2c,    0x308,      0x0},
        {262,  3,  4,    0xb80,     0x3c,    0x300,      0xc},
        {265,  3,  9,    0xb80,     0x3c,    0x300,      0xc},
        {266,  4,  5,    0x3f0,     0x2c,    0x360,      0x8},
        {267,  5,  6, 0x4203f0,     0x2c,  0x20360,      0x8},
        {268,  4,  7,    0x3f0,     0x3c,    0x360,      0xc},
        {272,  4, 10,    0x3f0,     0x3c,    0x360,      0xc},
        {273,  6,  5,    0xbf0,     0x2c,    0x360,      0x8},
        {274,  6,  7,    0xbf0,     0x3c,    0x360,      0xc},
        {277,  6, 10,    0xbf0,     0x3c,    0x360,      0xc},
        {278,  8, 11,    0x380,     0x2c,    0x300,      0x0},
        {279,  8, 12,    0x380,     0x3c,    0x300,      0x4},
        {283,  8, 13,    0x380,     0x3c,    0x300,      0x4},
        {284,  9, 11,    0xb80,     0x2c,    0x300,      0x0},
        {285,  9, 12,    0xb80,     0x3c,    0x300,      0x4},
        {288,  9, 13,    0xb80,     0x3c,    0x300,      0x4},
        {289, 10, 14,    0x3f0,     0x2c,    0x360,      0x0},
        {290, 10, 15,    0x3f0,     0x3c,    0x360,      0x4},
        {294, 10, 16,    0x3f0,     0x3c,    0x360,      0x4},
        {295, 11, 14,    0xbf0,     0x2c,    0x360,      0x0},
        {296, 11, 15,    0xbf0,     0x3c,    0x360,      0x4},
        {296, 11, 15,    0xbf0,     0x3c,    0x360,      0x4},
        { 16, 63, 70,   0x4080,      0x0,      0x0,      0x0},
        { 17, 64, 71,   0x4080,      0x0,      0x0,      0x0},
        { 18, 65, 72,   0x8880,      0x0,      0x0,      0x0},
        { 19, 66, 73,   0x8880,      0x0,      0x0,      0x0},
    };

    NiPointer<NiD3DPass> pass;
    NiPointer<StageReturn> stage;
    for (const auto& preset : presets)
    {
        const unsigned slot = preset.slot;
        const bool singleStage = slot >= 16 && slot <= 19;
        const unsigned stageCount = singleStage ? 1 : 8;
        pass = shadowPasses[slot];
        if (pass->GetStageCount() < stageCount)
        {
            for (unsigned index = 0; index < stageCount; ++index)
            {
                AssignStageFromPool(stage.m_pObject);
                const bool clamp = index == 5 || (index == 7 && slot != 254) ||
                                   (index < 2 && slot == 565);
                const unsigned mipFilter = index == 5 || index == 7 ? 0 : 2;
                ConfigureBeamStage(stage.m_pObject, index, clamp ? 3 : 1, mipFilter, true);
                if (slot == 254 && index < 2)
                    stage->ApplyPairToState(0);
                if (index == 5)
                {
                    stage->m_pkTexture = ::DAT_011f9534.m_pObject;
                    stage->m_uiTextureFormat = 1;
                }
                if (singleStage)
                    pass->AppendStage(stage.m_pObject);
                else
                    pass->NiD3DPass_SetStage(index, stage.m_pObject);
            }
        }
        pass->SetVertexShader(shadowVertexShaders[model2VertexStart + preset.vertexProgram].m_pObject);
        pass->SetPixelShader(shadowPixelShaders[model2PixelStart + preset.pixelProgram].m_pObject);
        if (slot != 252 && slot != 253)
        {
            pass->SetRenderState(27, 0, true);
            if (slot != 565)
                pass->SetRenderState(15, slot == 17 || slot == 19, true);
            pass->SetRenderState(7, 1, true);
            pass->SetRenderState(23, 4, true);
            pass->SetRenderState(14, 1, true);
        }
        vertexEnable[slot] = preset.enableVS;
        pixelEnable[slot] = preset.enablePS;
        // Omitted stores preserve prior masks, unlike an explicit zero.
        if (!singleStage)
        {
            vertexDisable[slot] = preset.disableVS;
            if (slot != 261)
                pixelDisable[slot] = preset.disablePS;
        }
    }
}

struct GraphicsResource
{
    virtual void UnknownMethod();
    virtual void ReleaseSelf();
    volatile long refCount;
    void IncRefCount()
    {
        InterlockedIncrement(&refCount);
    }
    void DecRefCount()
    {
        if (InterlockedDecrement(&refCount) == 0)
            ReleaseSelf();
    }
};
struct GraphicsManager
{
    void SetNodeValue(unsigned int setting, unsigned int mode, unsigned int enabled);
};
struct RefSlot
{
    GraphicsResource* m_pObject;
    RefSlot& operator=(GraphicsResource* object)
    {
        if (m_pObject != object)
        {
            if (m_pObject != 0)
                m_pObject->DecRefCount();
            m_pObject = object;
            if (m_pObject != 0)
                m_pObject->IncRefCount();
        }
        return *this;
    }
};
struct GraphicsSystem : StageSet
{
    unsigned int GetVersion() const { return m_uiStageCount; }
    GraphicsManager* manager30;
    void* pixelConstants;
    char* pixelProgram;
    char* pixelEntry;
    char* pixelTarget;
    RefSlot material44;
    void* vertexConstants;
    unsigned int enabledStages;
    char* vertexProgram;
    char* vertexEntry;
    char* vertexTarget;
    RefSlot material5c;
    unsigned int unk60;
    unsigned int strongCount64;
    void FUN_00e80190();
};
static_assert(offsetof(GraphicsSystem, manager30) == offsetof(NiD3DPass, m_pkRenderStateGroup), "Pass state");
static_assert(offsetof(GraphicsSystem, strongCount64) == offsetof(NiD3DPass, m_uiRefCount), "Pass references");
struct ScopedSystem
{
    GraphicsSystem* ptr;
    ScopedSystem() : ptr(0)
    {}
    explicit ScopedSystem(GraphicsSystem* p) : ptr(p)
    {
        if (ptr)
            ++ptr->strongCount64;
    }
    ~ScopedSystem()
    {
        if (ptr && --ptr->strongCount64 == 0)
            ptr->FUN_00e80190();
    }
    void reset(GraphicsSystem* p)
    {
        if (p != ptr)
        {
            if (ptr && --ptr->strongCount64 == 0)
                ptr->FUN_00e80190();
            ptr = p;
            if (ptr)
                ++ptr->strongCount64;
        }
    }
    void resetFromGlobal(GraphicsSystem* const& p)
    {
        if (ptr != p)
        {
            if (ptr && --ptr->strongCount64 == 0)
                ptr->FUN_00e80190();
            ptr = p;
            if (ptr)
                ++ptr->strongCount64;
        }
    }
    GraphicsSystem* operator->() const
    {
        return ptr;
    }
};
struct ScopedTemporary
{
    StageReturn* ptr;
    ScopedTemporary() : ptr(0)
    {}
    ~ScopedTemporary()
    {
        if (ptr)
            ptr->DecRefCount();
    }
};
extern "C" GraphicsManager* __cdecl FUN_00e7f5d0();
// 0x011fe938/3c are pass slots 592/593. Each gets its own SLS2 vertex
// program (87/88), sharing pixel program 89 and the same state sequence.
// @fnv 0x00c00be0
// src: XBOX_RETAIL_PDB 0x00c00be0
// pdb: ShadowLightShader::PresetTextureEffectPasses_2x | ShadowLightShader_Preset_2x.obj | retail, object-file gap fill, high
// pdb locals: sppass, spstage
void __cdecl ShadowLightShader_PresetTextureEffectPasses_2x()
{
    using namespace BSBatchPass;
    NiPointer<NiD3DPass> pass;
    NiPointer<StageReturn> stage;
    for (unsigned i = 0; i < 2; ++i)
    {
        const unsigned slot = 592 + i;
        pass = shadowPasses[slot];
        if (pass->GetStageCount() < 2)
        {
            for (unsigned index = 0; index < 2; ++index)
            {
                AssignStageFromPool(stage.m_pObject);
                ConfigureBeamStage(stage.m_pObject, index, 1, 2, 1);
                pass->AppendStage(stage.m_pObject);
            }
        }
        pass->SetVertexShader(shadowVertexShaders[model2VertexStart + 87 + i].m_pObject);
        pass->SetPixelShader(shadowPixelShaders[model2PixelStart + 89].m_pObject);
        pass->SetRenderState(27, 1, true);
        pass->SetRenderState(19, 5, true);
        pass->SetRenderState(20, 6, true);
        pass->SetRenderState(171, 1, true);
        pass->SetRenderState(15, 0, true);
        pass->SetRenderState(7, 1, true);
        pass->SetRenderState(23, 3, true);
        pass->SetRenderState(14, 0, true);
        vertexEnable[slot] = 0;
        pixelEnable[slot] = 0;
    }
}

inline NiPoint2 NiPoint2::operator-(const NiPoint2& b) const
{
    NiPoint2 r = *this;
    r.x -= b.x;
    r.y -= b.y;
    return r;
}
inline NiPoint2 NiPoint2::operator*(float s) const
{
    NiPoint2 r = *this;
    r.x *= s;
    r.y *= s;
    return r;
}
inline NiPoint2 NiPoint2::operator+(const NiPoint2& b) const
{
    NiPoint2 r = b;
    r.x += x;
    r.y += y;
    return r;
}
// Exe 0x00b791f0: unit-local Vector4f view; declarations and layout are preserved.
struct ShadowlightshaderVector4fView
{
    float x, y, z, w;
    ShadowlightshaderVector4fView(float a, float b, float c, float d) : x(a), y(b), z(c), w(d)
    {}
};
struct Params
{
    int unk00, unk04, unk08, unk0c, unk10, unk14, unk18, unk1c;
    int unk20, unk24, unk28, unk2c, unk30, unk34, unk38, unk3c;
    int unk40, unk44, unk48, unk4c, unk50, unk54, unk58, unk5c;
    int unk60, unk64, unk68, unk6c, unk70, unk74, unk78, unk7c;
    float value80, value84, value88, x, y, z, w, a, b;
};

extern float DAT_011f940c, DAT_011f94ac;
extern float DAT_011ad838;
extern const float DAT_011ad808;
extern NiPoint2 DAT_011f962c, DAT_011f9634;
extern bool DAT_011f94aa;
float __cdecl BSMAX_00404010(float, float);
float __cdecl BSMIN(float, float);
// @fnv 0x00b791f0
// src: COMMUNITY 0x00b791f0
// pdb: ShadowLightShader::SetupGeometryConstants_LODLandParams | ShadowLightShader.obj | retail, upstream name already matches, high
// pdb params: epass, pprop, pgeometry
// pdb locals: lerpedcenter, translate, fcurrenttime, flerpval
void __stdcall ShadowLightShader_SetupGeometryConstants_LODLandParams(unsigned int epass, Params* pprop, Params* pgeometry)
{
    if (!ShadowConstantEnabled(BSBatchPass::vertexConstants[21]))
        return;
    if (epass == 254)
    {
        (*reinterpret_cast<ShadowlightshaderVector4fView*>(const_cast<float*>(DAT_011fa0b0))) =
            ShadowlightshaderVector4fView(pprop->value80, DAT_011ad808, 0.0f, 0.0f);
        return;
    }
    if (epass == 97)
    {
        (*reinterpret_cast<ShadowlightshaderVector4fView*>(const_cast<float*>(DAT_011fa0b0))) = ShadowlightshaderVector4fView(1.0f, 0.0f, 0.0f, 0.0f);
        return;
    }
    if (epass == 560)
    {
        struct Triple
        {
            float x, y, z;
        };
        Triple pos = *reinterpret_cast<Triple*>(&pgeometry->x);
        float ratio = (DAT_011f940c - DAT_011f94ac) / (DAT_011ad838 * 5.0);
        ratio = BSMIN(1.0f, BSMAX_00404010(0.0f, ratio));
        NiPoint2 uv = (DAT_011f962c - DAT_011f9634) * ratio + DAT_011f9634;
        if (ratio == 1.0f)
            DAT_011f94aa = false;
        (*reinterpret_cast<ShadowlightshaderVector4fView*>(const_cast<float*>(DAT_011fa0b0))) = *reinterpret_cast<ShadowlightshaderVector4fView*>(&pprop->z);
        reinterpret_cast<ShadowlightshaderVector4fView*>(const_cast<float*>(DAT_011fa0b0))->z = uv.x - pos.x;
        reinterpret_cast<ShadowlightshaderVector4fView*>(const_cast<float*>(DAT_011fa0b0))->w = uv.y - pos.y;
    }
}

struct NLPt3
{
    float x, y, z;
    NLPt3()
    {}
    NLPt3(float a, float b, float c) : x(a), y(b), z(c)
    {}
    float Dot(const NLPt3& p) const
    {
        const float& rz = z;
        return x * p.x + y * p.y + rz * p.z;
    }
};

struct NLPlane
{
    NLPt3 normal;
    float constant;
    NLPlane()
    {}
    NLPlane(float a, float b, float c, float d) : normal(a, b, c), constant(d)
    {}
};

extern NLPt3 DAT_011fa2a0;
extern NLPlane DAT_011f9604;
extern float DAT_011f9614;
extern float DAT_011f9618;

// @fnv 0x00b79730
// pdb: ShadowLightShader::SetupGeometryConstants_WaterFog | ShadowLightShader.obj | debug, object-file run extension, low
// pdb locals: knear, waterplane, eyepos, waterplanenormal, feyetoplanedist, kfar
void __cdecl UpdatePlaneFromPoint()
{
    if (ShadowConstantEnabled(BSBatchPass::pixelConstants[19]))
    {

        NLPt3 pt(DAT_011fa2a0.x, DAT_011fa2a0.y, DAT_011fa2a0.z);
        NLPlane plane;
        plane = DAT_011f9604;
        NLPt3 normal = DAT_011f9604.normal;
        float i = plane.normal.Dot(pt);
        NLPlane outPlane(normal.x, normal.y, normal.z, i - plane.constant);
        *(NLPlane*)DAT_011fd8e4 = outPlane;

        float m_fEndValue = DAT_011f9618;
        float dot = DAT_011f9614;
        if (m_fEndValue == 0.0f && dot == 0.0f)
        {
            *(NLPlane*)DAT_011fd8c4 = NLPlane(0.0f, 0.0f, -1.0f, 0.0f);
        }
        else
        {
            *(NLPlane*)DAT_011fd8c4 = NLPlane(m_fEndValue, m_fEndValue - dot, 1.0f, 1.0f);
        }
    }
}

struct ShaderBase
{
    ShaderBase();
    virtual ~ShaderBase();
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    NiPointer<NiRefObject> resource28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
};
struct ShaderVector
{
    float x, y, z, w;
    ShaderVector(float a, float b, float c, float d) : x(a), y(b), z(c), w(d)
    {}
};
extern ShaderVector shaderConstant;
extern float DAT_012023e0;
struct FUN_00b79b00 : ShaderBase
{
    int mode;
    NiPointer<NiRefObject> resource6c, resource70, resource74, resource78;
    NiPointer<NiRefObject> resource7c, resource80, resource84, resource88;
    virtual ~FUN_00b79b00();
    FUN_00b79b00(NiRefObject*, NiRefObject*, NiRefObject*, NiRefObject*);
};
// @fnv 0x00b79b00
// pdb: ShadowLightShader::ShadowLightShader | ShadowLightShader.obj | retail, call graph, medium
// pdb params: apShaderDecl, apSkinnedShaderDecl, apModelSpaceNormShaderDecl, apSplatTexturingShaderDecl
FUN_00b79b00::FUN_00b79b00(NiRefObject* apResourceA, NiRefObject* apResourceB, NiRefObject* apResourceC,
                           NiRefObject* apResourceD)
{
    mode = 1;
    resource28 = apResourceA;
    resource6c = apResourceA;
    resource70 = apResourceB;
    resource74 = apResourceC;
    resource78 = apResourceD;
    resource80 = 0;
    resource7c = 0;
    resource88 = 0;
    resource84 = 0;
    shaderConstant = ShaderVector(1.0f / DAT_012023e0, 0, 0, 0);
    unk60 = 0;
}

namespace fnv_00b7a380 {

struct FUN_00e76700_desc
{
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035(int a0, int a1, int a2, int a3, int a4);
    virtual void v036();
    virtual void v037(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7);
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
};
extern void* DAT_011f9508;
FUN_00e76700_desc* __cdecl NiDX9ShaderDeclaration_Create(void* apRenderer, int aiType, int aiFlag);

class FUN_00b79b00
{
  public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048(FUN_00e76700_desc* apDesc);
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    static void* operator new(size_t size)
    {
        return BSFaceGenMorphData::operator new(size);
    }
    FUN_00b79b00(FUN_00e76700_desc* ap0, FUN_00e76700_desc* ap1, FUN_00e76700_desc* ap2, FUN_00e76700_desc* ap3);
    char pad[0x88];
};

}  // namespace fnv_00b7a380

// Builds four morph descriptors via FUN_00e76700, fills them with v035/v037 entries, creates a FUN_00b79b00 from them, runs its setup calls and returns it.
// @fnv 0x00b7a380
// src: COMMUNITY 0x00b7a380
// pdb: ShadowLightShader::CreateShader | ShadowLightShader.obj | retail, upstream name already matches, high
// pdb locals: pModelSpaceNormShaderDecl, pSplatTexturingShaderDecl, spShaderDecl, eInput, pshader, pSkinnedShaderDecl
NiShader* BSShaderFactories::CreateShadowLight()
{
    using fnv_00b7a380::DAT_011f9508;
    using fnv_00b7a380::NiDX9ShaderDeclaration_Create;
    using fnv_00b7a380::FUN_00e76700_desc;
    using fnv_00b7a380::FUN_00b79b00;
    FUN_00e76700_desc* pDesc0 = NiDX9ShaderDeclaration_Create(DAT_011f9508, 6, 1);
    FUN_00e76700_desc* pDesc1 = NiDX9ShaderDeclaration_Create(DAT_011f9508, 8, 1);
    FUN_00e76700_desc* pDesc2 = NiDX9ShaderDeclaration_Create(DAT_011f9508, 3, 1);
    FUN_00e76700_desc* pDesc3 = NiDX9ShaderDeclaration_Create(DAT_011f9508, 8, 1);
    pDesc0->v035(0, 0, 0, 2, 0);
    pDesc0->v035(1, 3, 3, 2, 0);
    pDesc0->v035(2, 5, 4, 3, 0);
    pDesc0->v035(3, 7, 5, 1, 0);
    pDesc0->v035(4, 14, 13, 2, 0);
    pDesc0->v035(5, 15, 14, 2, 0);
    pDesc0->v045();
    pDesc1->v035(0, 0, 0, 2, 0);
    pDesc1->v035(1, 1, 1, 3, 0);
    pDesc1->v035(2, 2, 2, 4, 0);
    pDesc1->v035(3, 3, 3, 2, 0);
    pDesc1->v035(4, 5, 4, 3, 0);
    pDesc1->v035(5, 7, 5, 1, 0);
    pDesc1->v035(6, 14, 13, 2, 0);
    pDesc1->v035(7, 15, 14, 2, 0);
    pDesc1->v045();
    pDesc2->v035(0, 0, 0, 2, 0);
    pDesc2->v035(1, 3, 5, 1, 0);
    pDesc2->v037(0, 2, 5, (int)0x80000000, 0, 5, 1, 0);
    pDesc2->v045();
    pDesc3->v035(0, 0, 0, 2, 0);
    pDesc3->v035(1, 3, 3, 2, 0);
    pDesc3->v035(2, 5, 4, 3, 0);
    pDesc3->v035(3, 7, 5, 1, 0);
    pDesc3->v035(4, 14, 13, 2, 0);
    pDesc3->v035(5, 15, 14, 2, 0);
    pDesc3->v037(0, 6, 8, (int)0x80000000, 3, 5, 1, 0);
    pDesc3->v037(0, 7, 9, (int)0x80000001, 3, 5, 2, 0);
    pDesc3->v045();
    FUN_00b79b00* pShader = new FUN_00b79b00(pDesc0, pDesc1, pDesc2, pDesc3);
    pShader->v019();
    pShader->v081();
    pShader->v084();
    pShader->v071();
    pShader->v048(pDesc0);
    return reinterpret_cast<NiShader*>(pShader);
}

struct Counter
{
    unsigned int v;
    Counter& operator--()
    {
        --v;
        return *this;
    }
    operator unsigned int() const
    {
        return v;
    }
};
struct TmpA
{
    int unk00[24];
};
struct Tmp : TmpA, Counter
{
    void NiD3DTextureStage_ReturnStageToPool();
    void DecRef()
    {
        if (--*(Counter*)this == 0)
            NiD3DTextureStage_ReturnStageToPool();
    }
};
struct State
{
    void SetNodeValue(int s, int v, int f);
};
struct Pass
{
    int unk00[5];
    int m_14;
    unsigned int m_18;
    int unk1c[5];
    State* m_30;
    int unk34[4];
    NiPointer<NiD3DPixelShader> pixelShader;
    int unk48[5];
    NiPointer<NiD3DVertexShader> vertexShader;
    int unk60;
    unsigned int m_ref;
    __forceinline void IncRefCount() { ++m_ref; }
    __forceinline void DecRefCount() { if (--m_ref == 0) FUN_00e80190(); }
    void FUN_00e80190();
    void NiD3DPass_SetStage(int a, Tmp* t);
    State* GetState()
    {
        if (!m_30)
            m_30 = (State*)FUN_00e7f5d0();
        return m_30;
    }
};
using ::NiPointer;
template <class T> struct NiPtr2
{
    T* p;
    NiPtr2() : p(0)
    {}
    ~NiPtr2()
    {
        if (p)
            p->DecRef();
    }
    operator T*()
    {
        return p;
    }
};
void AssignStageFromPool(NiPtr2<Tmp>* out);
void ConfigureBeamStage(Tmp* apStage, bool aiStageNum, bool aiAddressValue, int aiMipFilter, bool abAniso);
extern NiPointer<Pass> DAT_011fe01c;
extern NiPointer<Pass> DAT_011fe048;
extern NiPointer<Pass> DAT_011fe04c;
extern NiPointer<Pass> DAT_011fe158;
extern NiPointer<Pass> DAT_011fe15c;
extern NiPointer<Pass> DAT_011fe160;
extern NiPointer<Pass> DAT_011fe164;
extern NiPointer<Pass> DAT_011fe168;
extern NiPointer<Pass> DAT_011fe16c;
extern NiPointer<Pass> DAT_011fe170;
extern NiPointer<Pass> DAT_011fe174;
extern NiPointer<Pass> DAT_011fe17c;
extern NiPointer<Pass> DAT_011fe180;
extern NiPointer<Pass> DAT_011fe184;
extern NiPointer<Pass> DAT_011feb50;
extern NiPointer<Pass> DAT_011feb54;

// @fnv 0x00be22b0
// src: COMMUNITY 0x00be22b0
// pdb: ShadowLightShader::PresetAmbientPasses_1x | ShadowLightShader_Preset_1x.obj | retail, upstream name already matches, high
// pdb locals: sppass, spstage
void ShadowLightShader_PresetAmbientPasses_1x()
{
    NiPointer<Pass> pass;
    NiPtr2<Tmp> tmp;
    pass = DAT_011fe01c;
    unsigned int n = pass->m_18;
    if (n < 1)
    {
        AssignStageFromPool(&tmp);
        ConfigureBeamStage(tmp, 0, 1, 2, 1);
        pass->NiD3DPass_SetStage(pass->m_14, tmp);
    }
    pass->vertexShader = BSBatchPass::shadowVertexShaders[0].m_pObject;
    pass->pixelShader = BSBatchPass::shadowPixelShaders[0].m_pObject;
    pass->GetState()->SetNodeValue(0x1b, 0, 1);
    pass->GetState()->SetNodeValue(7, 1, 1);
    pass->GetState()->SetNodeValue(0x17, 2, 1);
    pass->GetState()->SetNodeValue(0xe, 0, 1);
    pass->GetState()->SetNodeValue(0x16, 1, 1);
    BSBatchPass::vertexEnable[9] = 0x800;
    BSBatchPass::pixelEnable[9] = 4;
    pass = DAT_011fe158;
    if (pass->m_18 < 1)
    {
        AssignStageFromPool(&tmp);
        ConfigureBeamStage(tmp, 0, 1, 2, 1);
        pass->NiD3DPass_SetStage(pass->m_14, tmp);
    }
    pass->vertexShader = BSBatchPass::shadowVertexShaders[0].m_pObject;
    pass->pixelShader = BSBatchPass::shadowPixelShaders[0].m_pObject;
    pass->GetState()->SetNodeValue(0x1b, 0, 1);
    pass->GetState()->SetNodeValue(0xf, 0, 1);
    pass->GetState()->SetNodeValue(7, 1, 1);
    pass->GetState()->SetNodeValue(0x17, 4, 1);
    pass->GetState()->SetNodeValue(0xe, 1, 1);
    BSBatchPass::vertexEnable[88] = 0;
    BSBatchPass::pixelEnable[88] = 4;
    pass = DAT_011fe17c;
    if (pass->m_18 < 1)
    {
        AssignStageFromPool(&tmp);
        ConfigureBeamStage(tmp, 0, 1, 2, 1);
        pass->NiD3DPass_SetStage(pass->m_14, tmp);
    }
    pass->vertexShader = BSBatchPass::shadowVertexShaders[55].m_pObject;
    pass->pixelShader = BSBatchPass::shadowPixelShaders[197].m_pObject;
    pass->GetState()->SetNodeValue(0x1b, 0, 1);
    pass->GetState()->SetNodeValue(0xf, 0, 1);
    pass->GetState()->SetNodeValue(7, 1, 1);
    pass->GetState()->SetNodeValue(0x17, 4, 1);
    pass->GetState()->SetNodeValue(0xe, 1, 1);
    BSBatchPass::vertexEnable[97] = 0x420304;
    BSBatchPass::pixelEnable[97] = 4;
    BSBatchPass::vertexDisable[97] = 0x20304;
    pass = DAT_011fe180;
    if (pass->m_18 < 1)
    {
        AssignStageFromPool(&tmp);
        ConfigureBeamStage(tmp, 0, 1, 2, 1);
        pass->NiD3DPass_SetStage(pass->m_14, tmp);
    }
    pass->vertexShader = BSBatchPass::shadowVertexShaders[17].m_pObject;
    pass->pixelShader = BSBatchPass::shadowPixelShaders[198].m_pObject;
    pass->GetState()->SetNodeValue(0x1b, 0, 1);
    pass->GetState()->SetNodeValue(0xf, 0, 1);
    pass->GetState()->SetNodeValue(7, 1, 1);
    pass->GetState()->SetNodeValue(0x17, 4, 1);
    pass->GetState()->SetNodeValue(0xe, 1, 1);
    BSBatchPass::vertexEnable[98] = 0x300;
    BSBatchPass::pixelEnable[98] = 4;
    pass = DAT_011fe184;
    if (pass->m_18 < 1)
    {
        AssignStageFromPool(&tmp);
        ConfigureBeamStage(tmp, 0, 1, 2, 1);
        pass->NiD3DPass_SetStage(pass->m_14, tmp);
    }
    pass->vertexShader = BSBatchPass::shadowVertexShaders[155].m_pObject;
    pass->pixelShader = BSBatchPass::shadowPixelShaders[199].m_pObject;
    pass->GetState()->SetNodeValue(0x1b, 0, 1);
    pass->GetState()->SetNodeValue(0xf, 0, 1);
    pass->GetState()->SetNodeValue(7, 1, 1);
    pass->GetState()->SetNodeValue(0x17, 4, 1);
    pass->GetState()->SetNodeValue(0xe, 1, 1);
    BSBatchPass::vertexEnable[99] = 0x300;
    BSBatchPass::pixelEnable[99] = 4;
    pass = DAT_011fe15c;
    if (pass->m_18 < 1)
    {
        AssignStageFromPool(&tmp);
        ConfigureBeamStage(tmp, 0, 1, 2, 1);
        pass->NiD3DPass_SetStage(pass->m_14, tmp);
        AssignStageFromPool(&tmp);
        ConfigureBeamStage(tmp, 1, 1, 2, 1);
        pass->NiD3DPass_SetStage(pass->m_14, tmp);
    }
    pass->vertexShader = BSBatchPass::shadowVertexShaders[24].m_pObject;
    pass->pixelShader = BSBatchPass::shadowPixelShaders[36].m_pObject;
    pass->GetState()->SetNodeValue(0x1b, 0, 1);
    pass->GetState()->SetNodeValue(0xf, 0, 1);
    pass->GetState()->SetNodeValue(7, 1, 1);
    pass->GetState()->SetNodeValue(0x17, 4, 1);
    pass->GetState()->SetNodeValue(0xe, 1, 1);
    BSBatchPass::vertexEnable[89] = 0;
    BSBatchPass::pixelEnable[89] = 0x14;
    BSBatchPass::pixelDisable[89] = 4;
    pass = DAT_011fe160;
    if (pass->m_18 < 1)
    {
        AssignStageFromPool(&tmp);
        ConfigureBeamStage(tmp, 0, 1, 2, 1);
        pass->NiD3DPass_SetStage(pass->m_14, tmp);
    }
    pass->vertexShader = BSBatchPass::shadowVertexShaders[0].m_pObject;
    pass->pixelShader = BSBatchPass::shadowPixelShaders[0].m_pObject;
    pass->GetState()->SetNodeValue(0x1b, 0, 1);
    pass->GetState()->SetNodeValue(0xf, 1, 1);
    pass->GetState()->SetNodeValue(7, 1, 1);
    pass->GetState()->SetNodeValue(0x17, 4, 1);
    pass->GetState()->SetNodeValue(0xe, 1, 1);
    BSBatchPass::vertexEnable[90] = 0;
    BSBatchPass::pixelEnable[90] = 4;
    pass = DAT_011fe164;
    if (pass->m_18 < 2)
    {
        AssignStageFromPool(&tmp);
        ConfigureBeamStage(tmp, 0, 1, 2, 1);
        pass->NiD3DPass_SetStage(pass->m_14, tmp);
        AssignStageFromPool(&tmp);
        ConfigureBeamStage(tmp, 1, 1, 2, 1);
        pass->NiD3DPass_SetStage(pass->m_14, tmp);
    }
    pass->vertexShader = BSBatchPass::shadowVertexShaders[24].m_pObject;
    pass->pixelShader = BSBatchPass::shadowPixelShaders[36].m_pObject;
    pass->GetState()->SetNodeValue(0x1b, 0, 1);
    pass->GetState()->SetNodeValue(0xf, 1, 1);
    pass->GetState()->SetNodeValue(7, 1, 1);
    pass->GetState()->SetNodeValue(0x17, 4, 1);
    pass->GetState()->SetNodeValue(0xe, 1, 1);
    BSBatchPass::vertexEnable[91] = 0;
    BSBatchPass::pixelEnable[91] = 0x14;
    BSBatchPass::pixelDisable[91] = 4;
    pass = DAT_011fe168;
    if (pass->m_18 < 1)
    {
        AssignStageFromPool(&tmp);
        ConfigureBeamStage(tmp, 0, 1, 2, 1);
        pass->NiD3DPass_SetStage(pass->m_14, tmp);
    }
    pass->vertexShader = BSBatchPass::shadowVertexShaders[31].m_pObject;
    pass->pixelShader = BSBatchPass::shadowPixelShaders[0].m_pObject;
    pass->GetState()->SetNodeValue(0x1b, 0, 1);
    pass->GetState()->SetNodeValue(0xf, 0, 1);
    pass->GetState()->SetNodeValue(7, 1, 1);
    pass->GetState()->SetNodeValue(0x17, 4, 1);
    pass->GetState()->SetNodeValue(0xe, 1, 1);
    BSBatchPass::vertexEnable[92] = 0x800;
    BSBatchPass::pixelEnable[92] = 4;
    pass = DAT_011fe16c;
    if (pass->m_18 < 1)
    {
        AssignStageFromPool(&tmp);
        ConfigureBeamStage(tmp, 0, 1, 2, 1);
        pass->NiD3DPass_SetStage(pass->m_14, tmp);
        AssignStageFromPool(&tmp);
        ConfigureBeamStage(tmp, 1, 1, 2, 1);
        pass->NiD3DPass_SetStage(pass->m_14, tmp);
    }
    pass->vertexShader = BSBatchPass::shadowVertexShaders[51].m_pObject;
    pass->pixelShader = BSBatchPass::shadowPixelShaders[36].m_pObject;
    pass->GetState()->SetNodeValue(0x1b, 0, 1);
    pass->GetState()->SetNodeValue(0xf, 0, 1);
    pass->GetState()->SetNodeValue(7, 1, 1);
    pass->GetState()->SetNodeValue(0x17, 4, 1);
    pass->GetState()->SetNodeValue(0xe, 1, 1);
    BSBatchPass::vertexEnable[93] = 0x800;
    BSBatchPass::pixelEnable[93] = 0x14;
    BSBatchPass::pixelDisable[93] = 4;
    pass = DAT_011fe170;
    if (pass->m_18 < 1)
    {
        AssignStageFromPool(&tmp);
        ConfigureBeamStage(tmp, 0, 1, 2, 1);
        pass->NiD3DPass_SetStage(pass->m_14, tmp);
    }
    pass->vertexShader = BSBatchPass::shadowVertexShaders[31].m_pObject;
    pass->pixelShader = BSBatchPass::shadowPixelShaders[0].m_pObject;
    pass->GetState()->SetNodeValue(0x1b, 0, 1);
    pass->GetState()->SetNodeValue(0xf, 1, 1);
    pass->GetState()->SetNodeValue(7, 1, 1);
    pass->GetState()->SetNodeValue(0x17, 4, 1);
    pass->GetState()->SetNodeValue(0xe, 1, 1);
    BSBatchPass::vertexEnable[94] = 0x800;
    BSBatchPass::pixelEnable[94] = 4;
    pass = DAT_011fe174;
    if (pass->m_18 < 2)
    {
        AssignStageFromPool(&tmp);
        ConfigureBeamStage(tmp, 0, 1, 2, 1);
        pass->NiD3DPass_SetStage(pass->m_14, tmp);
        AssignStageFromPool(&tmp);
        ConfigureBeamStage(tmp, 1, 1, 2, 1);
        pass->NiD3DPass_SetStage(pass->m_14, tmp);
    }
    pass->vertexShader = BSBatchPass::shadowVertexShaders[51].m_pObject;
    pass->pixelShader = BSBatchPass::shadowPixelShaders[36].m_pObject;
    pass->GetState()->SetNodeValue(0x1b, 0, 1);
    pass->GetState()->SetNodeValue(0xf, 1, 1);
    pass->GetState()->SetNodeValue(7, 1, 1);
    pass->GetState()->SetNodeValue(0x17, 4, 1);
    pass->GetState()->SetNodeValue(0xe, 1, 1);
    BSBatchPass::vertexEnable[95] = 0x800;
    BSBatchPass::pixelEnable[95] = 0x14;
    BSBatchPass::pixelDisable[95] = 4;
    pass = DAT_011feb50;
    if (pass->m_18 < 1)
    {
        AssignStageFromPool(&tmp);
        ConfigureBeamStage(tmp, 0, 1, 2, 1);
        pass->NiD3DPass_SetStage(pass->m_14, tmp);
    }
    pass->vertexShader = BSBatchPass::shadowVertexShaders[24].m_pObject;
    pass->pixelShader = BSBatchPass::shadowPixelShaders[37].m_pObject;
    pass->GetState()->SetNodeValue(0x1b, 0, 1);
    pass->GetState()->SetNodeValue(0xf, 1, 1);
    pass->GetState()->SetNodeValue(7, 1, 1);
    pass->GetState()->SetNodeValue(0x17, 4, 1);
    pass->GetState()->SetNodeValue(0xe, 0, 1);
    BSBatchPass::vertexEnable[726] = 0;
    BSBatchPass::pixelEnable[726] = 0x14;
    BSBatchPass::pixelDisable[726] = 4;
    pass = DAT_011feb54;
    if (pass->m_18 < 1)
    {
        AssignStageFromPool(&tmp);
        ConfigureBeamStage(tmp, 0, 1, 2, 1);
        pass->NiD3DPass_SetStage(pass->m_14, tmp);
    }
    pass->vertexShader = BSBatchPass::shadowVertexShaders[51].m_pObject;
    pass->pixelShader = BSBatchPass::shadowPixelShaders[37].m_pObject;
    pass->GetState()->SetNodeValue(0x1b, 0, 1);
    pass->GetState()->SetNodeValue(0xf, 1, 1);
    pass->GetState()->SetNodeValue(7, 1, 1);
    pass->GetState()->SetNodeValue(0x17, 4, 1);
    pass->GetState()->SetNodeValue(0xe, 0, 1);
    BSBatchPass::vertexEnable[727] = 0x800;
    BSBatchPass::pixelEnable[727] = 0x14;
    BSBatchPass::pixelDisable[727] = 4;
    pass = DAT_011fe048;
    pass->vertexShader = BSBatchPass::shadowVertexShaders[24].m_pObject;
    pass->pixelShader = BSBatchPass::shadowPixelShaders[38].m_pObject;
    pass->GetState()->SetNodeValue(0x1b, 0, 1);
    pass->GetState()->SetNodeValue(0xf, 1, 1);
    pass->GetState()->SetNodeValue(7, 1, 1);
    pass->GetState()->SetNodeValue(0x17, 4, 1);
    pass->GetState()->SetNodeValue(0xe, 0, 1);
    BSBatchPass::vertexEnable[20] = 0;
    BSBatchPass::pixelEnable[20] = 0x14;
    BSBatchPass::pixelDisable[20] = 4;
    pass = DAT_011fe04c;
    pass->vertexShader = BSBatchPass::shadowVertexShaders[51].m_pObject;
    pass->pixelShader = BSBatchPass::shadowPixelShaders[38].m_pObject;
    pass->GetState()->SetNodeValue(0x1b, 0, 1);
    pass->GetState()->SetNodeValue(0xf, 1, 1);
    pass->GetState()->SetNodeValue(7, 1, 1);
    pass->GetState()->SetNodeValue(0x17, 4, 1);
    pass->GetState()->SetNodeValue(0xe, 0, 1);
    BSBatchPass::vertexEnable[21] = 0x800;
    BSBatchPass::pixelEnable[21] = 0x14;
    BSBatchPass::pixelDisable[21] = 4;
}

extern GraphicsSystem* DAT_011fe1e8;
extern GraphicsSystem* DAT_011fe1ec;
extern GraphicsResource* DAT_011fddc8;
extern GraphicsResource* DAT_011fdabc;
extern GraphicsResource* DAT_011fde44;
extern NiPointer<NiRefObject> DAT_011f950c;

// Configures two graphics systems: sets materials and manager entries, and for version < 4 creates and registers four temporary resources per system.
// @fnv 0x00be7420
// pdb: ShadowLightShader::PresetAmbDiffDirAndPtPasses_1x | ShadowLightShader_Preset_1x.obj | debug, object-file gap fill, medium
// pdb locals: sppass, spstage
void __cdecl InitGraphicsResources()
{
    ScopedSystem system;
    ScopedTemporary temporary;
    system.reset(DAT_011fe1e8);

    if (system->GetVersion() < 4)
    {
        AssignStageFromPool(temporary.ptr);
        ConfigureBeamStage(temporary.ptr, 0, 1, 2, 1);
        system->NiD3DPass_SetStage(system->m_uiCurrentStage, temporary.ptr);

        AssignStageFromPool(temporary.ptr);
        ConfigureBeamStage(temporary.ptr, 1, 3, 2, 1);
        temporary.ptr->m_pkTexture = DAT_011f9534.m_pObject;
        system->NiD3DPass_SetStage(system->m_uiCurrentStage, temporary.ptr);

        AssignStageFromPool(temporary.ptr);
        ConfigureBeamStage(temporary.ptr, 2, 3, 2, 1);
        temporary.ptr->m_pkTexture = DAT_011f9538.m_pObject;
        system->NiD3DPass_SetStage(system->m_uiCurrentStage, temporary.ptr);

        AssignStageFromPool(temporary.ptr);
        ConfigureBeamStage(temporary.ptr, 3, 1, 2, 1);
        temporary.ptr->m_pkTexture = DAT_011f950c.m_pObject;
        system->NiD3DPass_SetStage(system->m_uiCurrentStage, temporary.ptr);
    }
    system->material5c = DAT_011fddc8;
    system->material44 = DAT_011fdabc;
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(27, 0, 1);
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(15, 0, 1);
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(7, 1, 1);
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(23, 4, 1);
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(14, 1, 1);
    BSBatchPass::vertexEnable[124] = 128;
    BSBatchPass::pixelEnable[124] = 12;

    system.resetFromGlobal(DAT_011fe1ec);
    if (system->GetVersion() < 4)
    {
        AssignStageFromPool(temporary.ptr);
        ConfigureBeamStage(temporary.ptr, 0, 1, 2, 1);
        system->NiD3DPass_SetStage(system->m_uiCurrentStage, temporary.ptr);
        AssignStageFromPool(temporary.ptr);
        ConfigureBeamStage(temporary.ptr, 1, 3, 2, 1);
        temporary.ptr->m_pkTexture = DAT_011f9534.m_pObject;
        system->NiD3DPass_SetStage(system->m_uiCurrentStage, temporary.ptr);
        AssignStageFromPool(temporary.ptr);
        ConfigureBeamStage(temporary.ptr, 2, 3, 2, 1);
        temporary.ptr->m_pkTexture = DAT_011f9538.m_pObject;
        system->NiD3DPass_SetStage(system->m_uiCurrentStage, temporary.ptr);
        AssignStageFromPool(temporary.ptr);
        ConfigureBeamStage(temporary.ptr, 3, 1, 2, 1);
        temporary.ptr->m_pkTexture = DAT_011f950c.m_pObject;
        system->NiD3DPass_SetStage(system->m_uiCurrentStage, temporary.ptr);
    }
    system->material5c = DAT_011fde44;
    system->material44 = DAT_011fdabc;
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(27, 0, 1);
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(15, 0, 1);
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(7, 1, 1);
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(23, 4, 1);
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(14, 1, 1);
    BSBatchPass::vertexEnable[125] = 0x880;
    BSBatchPass::pixelEnable[125] = 12;
}

extern GraphicsSystem* DAT_011fe4a8;
extern GraphicsSystem* DAT_011fe4b0;
extern GraphicsSystem* DAT_011fe4ac;
extern GraphicsSystem* DAT_011fe4b4;
extern GraphicsResource* DAT_011fdd98;
extern GraphicsResource* DAT_011fde14;
extern GraphicsResource* DAT_011fdd94;
extern GraphicsResource* DAT_011fde10;
extern GraphicsResource* DAT_011fda50;
extern GraphicsResource* DAT_011fda4c;
// @fnv 0x00be78e0
// src: COMMUNITY 0x00be78e0
// pdb: ShadowLightShader::PresetDiffuseLightPasses_1x | ShadowLightShader_Preset_1x.obj | debug, object-file gap fill, medium
// pdb locals: sppass, spstage
void __cdecl ShadowLightShader_PresetDiffuseDirPasses_1x()
{
    ScopedSystem system;
    ScopedTemporary temp;
    system.resetFromGlobal(DAT_011fe4a8);
    if (system->GetVersion() < 1)
    {
        AssignStageFromPool(temp.ptr);
        ConfigureBeamStage(temp.ptr, 0, 1, 2, 1);
        system->NiD3DPass_SetStage(system->m_uiCurrentStage, temp.ptr);
    }
    system->material5c = DAT_011fdd98;
    system->material44 = DAT_011fda50;
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(19, 2, 1);
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(20, 2, 1);
    BSBatchPass::vertexEnable[300] = 128;
    BSBatchPass::pixelEnable[300] = 8;
    BSBatchPass::pixelDisable[300] = 8;
    system.resetFromGlobal(DAT_011fe4b0);
    if (system->GetVersion() < 1)
    {
        AssignStageFromPool(temp.ptr);
        ConfigureBeamStage(temp.ptr, 0, 1, 2, 1);
        system->NiD3DPass_SetStage(system->m_uiCurrentStage, temp.ptr);
    }
    system->material5c = DAT_011fde14;
    system->material44 = DAT_011fda50;
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(19, 2, 1);
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(20, 2, 1);
    BSBatchPass::vertexEnable[302] = 2176;
    BSBatchPass::pixelEnable[302] = 8;
    BSBatchPass::pixelDisable[302] = 8;
    system.resetFromGlobal(DAT_011fe4ac);
    if (system->GetVersion() < 4)
    {
        AssignStageFromPool(temp.ptr);
        ConfigureBeamStage(temp.ptr, 0, 1, 2, 1);
        system->NiD3DPass_SetStage(system->m_uiCurrentStage, temp.ptr);
        AssignStageFromPool(temp.ptr);
        ConfigureBeamStage(temp.ptr, 1, 3, 2, 1);
        temp.ptr->m_pkTexture = DAT_011f9534.m_pObject;
        system->NiD3DPass_SetStage(system->m_uiCurrentStage, temp.ptr);
        AssignStageFromPool(temp.ptr);
        ConfigureBeamStage(temp.ptr, 2, 3, 2, 1);
        temp.ptr->m_pkTexture = DAT_011f9538.m_pObject;
        system->NiD3DPass_SetStage(system->m_uiCurrentStage, temp.ptr);
        AssignStageFromPool(temp.ptr);
        ConfigureBeamStage(temp.ptr, 3, 1, 2, 1);
        temp.ptr->m_pkTexture = DAT_011f950c.m_pObject;
        system->NiD3DPass_SetStage(system->m_uiCurrentStage, temp.ptr);
    }
    system->material5c = DAT_011fdd94;
    system->material44 = DAT_011fda4c;
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(19, 2, 1);
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(20, 2, 1);
    BSBatchPass::vertexEnable[301] = 128;
    BSBatchPass::pixelEnable[301] = 8;
    BSBatchPass::pixelDisable[301] = 8;
    system.resetFromGlobal(DAT_011fe4b4);
    if (system->GetVersion() < 4)
    {
        AssignStageFromPool(temp.ptr);
        ConfigureBeamStage(temp.ptr, 0, 1, 2, 1);
        system->NiD3DPass_SetStage(system->m_uiCurrentStage, temp.ptr);
        AssignStageFromPool(temp.ptr);
        ConfigureBeamStage(temp.ptr, 1, 3, 2, 1);
        temp.ptr->m_pkTexture = DAT_011f9534.m_pObject;
        system->NiD3DPass_SetStage(system->m_uiCurrentStage, temp.ptr);
        AssignStageFromPool(temp.ptr);
        ConfigureBeamStage(temp.ptr, 2, 3, 2, 1);
        temp.ptr->m_pkTexture = DAT_011f9538.m_pObject;
        system->NiD3DPass_SetStage(system->m_uiCurrentStage, temp.ptr);
        AssignStageFromPool(temp.ptr);
        ConfigureBeamStage(temp.ptr, 3, 1, 2, 1);
        temp.ptr->m_pkTexture = DAT_011f950c.m_pObject;
        system->NiD3DPass_SetStage(system->m_uiCurrentStage, temp.ptr);
    }
    system->material5c = DAT_011fde10;
    system->material44 = DAT_011fda4c;
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(19, 2, 1);
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(20, 2, 1);
    BSBatchPass::pixelEnable[303] = 8;
    BSBatchPass::pixelDisable[303] = 8;
    BSBatchPass::vertexEnable[303] = 2176;
}

namespace ShaderVariants {
struct RefObject
{
    virtual void slot0();
    virtual void DeleteThis();
    long m_iObjectReferenceCount;
};
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(volatile long*);
extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(volatile long*);
struct ShaderRefPointer
{
    RefObject* object;
    __forceinline void operator=(RefObject* value)
    {
        RefObject* old = object;
        if (old != value)
        {
            if (old && InterlockedDecrement(&old->m_iObjectReferenceCount) == 0)
                old->DeleteThis();
            object = value;
            if (value)
                InterlockedIncrement(&value->m_iObjectReferenceCount);
        }
    }
};
struct RenderStateBlock
{
    void SetNodeValue(unsigned int, unsigned int, bool);
};
RenderStateBlock* FUN_00e7f5d0();
struct ShaderStage
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int texture;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5c;
    int references;
    void NiD3DTextureStage_ReturnStageToPool();
    __forceinline void Release()
    {
        --references;
        if (references == 0)
            NiD3DTextureStage_ReturnStageToPool();
    }
};
struct ShaderStagePointer
{
    ShaderStage* object;
    ShaderStagePointer() : object(0)
    {}
    ~ShaderStagePointer()
    {
        if (object)
            object->Release();
    }
};
void AssignStageFromPool(ShaderStagePointer*);
void ConfigureBeamStage(ShaderStage*, unsigned int, unsigned int, unsigned int, bool);
struct ShaderPass
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int stageCount;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    RenderStateBlock* state;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    ShaderRefPointer pixelShader;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    ShaderRefPointer vertexShader;
    unsigned int unk60;
    int references;
    __forceinline unsigned int Count()
    {
        return stageCount;
    }
    void FUN_00e80190();
    void NiD3DPass_SetStage(unsigned int, ShaderStage*);
    __forceinline RenderStateBlock* GetState()
    {
        if (!state)
            state = FUN_00e7f5d0();
        return state;
    }
};
struct ShaderPassPointer
{
    ShaderPass* object;
    ShaderPassPointer() : object(0)
    {}
    ~ShaderPassPointer()
    {
        if (object && --object->references == 0)
            object->FUN_00e80190();
    }
    __forceinline void operator=(ShaderPass* const& value)
    {
        if (object != value)
        {
            if (object && --object->references == 0)
                object->FUN_00e80190();
            object = value;
            if (object)
                ++object->references;
        }
    }
    __forceinline ShaderPass* operator->()
    {
        return object;
    }
};
extern RefObject* DAT_011fda54;
extern RefObject* DAT_011fda58;
extern RefObject* DAT_011fda5c;
extern RefObject* DAT_011fda60;
extern RefObject* DAT_011fdd9c;
extern RefObject* DAT_011fdda0;
extern RefObject* DAT_011fdda4;
extern RefObject* DAT_011fde18;
extern RefObject* DAT_011fde1c;
extern RefObject* DAT_011fde20;
extern ShaderPass* DAT_011fe520;
extern ShaderPass* DAT_011fe524;
extern ShaderPass* DAT_011fe528;
extern ShaderPass* DAT_011fe52c;
extern ShaderPass* DAT_011fe530;
extern ShaderPass* DAT_011fe534;
extern ShaderPass* DAT_011fe538;
extern ShaderPass* DAT_011fe540;
// @fnv 0x00be7f40
// src: COMMUNITY 0x00be7f40
// pdb: ShadowLightShader::PresetTexturePasses_1x | ShadowLightShader_Preset_1x.obj | retail, upstream name already matches, high
// pdb locals: sppass, spstage
void ShadowLightShader_PresetTexturePasses_1x()
{
    ShaderPassPointer pass;
    ShaderStagePointer stage;
    pass = DAT_011fe520;
    if (pass->Count() < 1)
    {
        AssignStageFromPool(&stage);
        ConfigureBeamStage(stage.object, 0, 1, 2, true);
        pass->NiD3DPass_SetStage(pass->unk14, stage.object);
    }
    pass->vertexShader = DAT_011fdd9c;
    pass->pixelShader = DAT_011fda54;
    pass->GetState()->SetNodeValue(19, 9, 1);
    pass->GetState()->SetNodeValue(20, 1, 1);
    BSBatchPass::vertexEnable[330] = 0;
    BSBatchPass::pixelEnable[330] = 0;
    pass = DAT_011fe524;
    if (pass->Count() < 3)
    {
        AssignStageFromPool(&stage);
        ConfigureBeamStage(stage.object, 0, 1, 2, true);
        pass->NiD3DPass_SetStage(pass->unk14, stage.object);
        AssignStageFromPool(&stage);
        ConfigureBeamStage(stage.object, 1, 1, 2, true);
        pass->NiD3DPass_SetStage(pass->unk14, stage.object);
        AssignStageFromPool(&stage);
        ConfigureBeamStage(stage.object, 2, 1, 2, true);
        pass->NiD3DPass_SetStage(pass->unk14, stage.object);
    }
    pass->vertexShader = DAT_011fdda4;
    pass->pixelShader = DAT_011fda5c;
    pass->GetState()->SetNodeValue(19, 9, 1);
    pass->GetState()->SetNodeValue(20, 1, 1);
    BSBatchPass::vertexEnable[331] = 0;
    BSBatchPass::pixelEnable[331] = 0;
    pass = DAT_011fe528;
    if (pass->Count() < 2)
    {
        AssignStageFromPool(&stage);
        ConfigureBeamStage(stage.object, 0, 1, 2, true);
        pass->NiD3DPass_SetStage(pass->unk14, stage.object);
        AssignStageFromPool(&stage);
        ConfigureBeamStage(stage.object, 1, 1, 2, true);
        pass->NiD3DPass_SetStage(pass->unk14, stage.object);
    }
    pass->vertexShader = DAT_011fdda0;
    pass->pixelShader = DAT_011fda60;
    pass->GetState()->SetNodeValue(19, 9, 1);
    pass->GetState()->SetNodeValue(20, 1, 1);
    BSBatchPass::vertexEnable[332] = 0;
    BSBatchPass::pixelEnable[332] = 16;
    pass = DAT_011fe52c;
    if (pass->Count() < 1)
    {
        AssignStageFromPool(&stage);
        ConfigureBeamStage(stage.object, 0, 1, 2, true);
        pass->NiD3DPass_SetStage(pass->unk14, stage.object);
    }
    pass->vertexShader = DAT_011fde18;
    pass->pixelShader = DAT_011fda54;
    pass->GetState()->SetNodeValue(19, 9, 1);
    pass->GetState()->SetNodeValue(20, 1, 1);
    BSBatchPass::vertexEnable[333] = 2048;
    BSBatchPass::pixelEnable[333] = 0;
    pass = DAT_011fe530;
    if (pass->Count() < 1)
    {
        AssignStageFromPool(&stage);
        ConfigureBeamStage(stage.object, 0, 1, 2, true);
        pass->NiD3DPass_SetStage(pass->unk14, stage.object);
    }
    pass->vertexShader = DAT_011fdda0;
    pass->pixelShader = DAT_011fda58;
    pass->GetState()->SetNodeValue(19, 9, 1);
    pass->GetState()->SetNodeValue(20, 1, 1);
    BSBatchPass::vertexEnable[334] = 0;
    BSBatchPass::pixelEnable[334] = 0;
    pass = DAT_011fe534;
    if (pass->Count() < 1)
    {
        AssignStageFromPool(&stage);
        ConfigureBeamStage(stage.object, 0, 1, 2, true);
        pass->NiD3DPass_SetStage(pass->unk14, stage.object);
    }
    pass->vertexShader = DAT_011fde1c;
    pass->pixelShader = DAT_011fda58;
    pass->GetState()->SetNodeValue(19, 9, 1);
    pass->GetState()->SetNodeValue(20, 1, 1);
    BSBatchPass::vertexEnable[335] = 2048;
    BSBatchPass::pixelEnable[335] = 0;
    pass = DAT_011fe538;
    if (pass->Count() < 3)
    {
        AssignStageFromPool(&stage);
        ConfigureBeamStage(stage.object, 0, 1, 2, true);
        pass->NiD3DPass_SetStage(pass->unk14, stage.object);
        AssignStageFromPool(&stage);
        ConfigureBeamStage(stage.object, 1, 1, 2, true);
        pass->NiD3DPass_SetStage(pass->unk14, stage.object);
        AssignStageFromPool(&stage);
        ConfigureBeamStage(stage.object, 2, 1, 2, true);
        pass->NiD3DPass_SetStage(pass->unk14, stage.object);
    }
    pass->vertexShader = DAT_011fde20;
    pass->pixelShader = DAT_011fda5c;
    pass->GetState()->SetNodeValue(19, 9, 1);
    pass->GetState()->SetNodeValue(20, 1, 1);
    BSBatchPass::vertexEnable[336] = 2048;
    BSBatchPass::pixelEnable[336] = 0;
    pass = DAT_011fe540;
    if (pass->Count() < 2)
    {
        AssignStageFromPool(&stage);
        ConfigureBeamStage(stage.object, 0, 1, 2, true);
        pass->NiD3DPass_SetStage(pass->unk14, stage.object);
        AssignStageFromPool(&stage);
        ConfigureBeamStage(stage.object, 1, 1, 2, true);
        pass->NiD3DPass_SetStage(pass->unk14, stage.object);
    }
    pass->vertexShader = DAT_011fde1c;
    pass->pixelShader = DAT_011fda60;
    pass->GetState()->SetNodeValue(19, 9, 1);
    pass->GetState()->SetNodeValue(20, 1, 1);
    BSBatchPass::vertexEnable[338] = 2048;
    BSBatchPass::pixelEnable[338] = 16;
}

}

namespace fnv_00be8960 {
struct RefObject
{
    virtual void slot0();
    virtual void DeleteThis();
    long m_iObjectReferenceCount;
};
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(volatile long*);
extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(volatile long*);
struct ShaderRefPointer
{
    RefObject* object;
    __forceinline void operator=(RefObject* value)
    {
        RefObject* old = object;
        if (old != value)
        {
            if (old && InterlockedDecrement(&old->m_iObjectReferenceCount) == 0)
                old->DeleteThis();
            object = value;
            if (value)
                InterlockedIncrement(&value->m_iObjectReferenceCount);
        }
    }
};
struct RenderStateBlock
{
    void SetNodeValue(unsigned int, unsigned int, bool);
};
RenderStateBlock* FUN_00e7f5d0();
struct ShaderStage
{
    unsigned int unk00;
    unsigned int unk04;
    void* texture;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5c;
    int references;
    void NiD3DTextureStage_ReturnStageToPool();
    __forceinline void Release()
    {
        --references;
        if (references == 0)
            NiD3DTextureStage_ReturnStageToPool();
    }
};
struct ShaderStagePointer
{
    ShaderStage* object;
    ShaderStagePointer() : object(0)
    {}
    ~ShaderStagePointer()
    {
        if (object)
            object->Release();
    }
};
void AssignStageFromPool(ShaderStagePointer*);
void ConfigureBeamStage(ShaderStage*, unsigned int, unsigned int, unsigned int, bool);
struct ShaderPass
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int stageCount;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    RenderStateBlock* state;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    ShaderRefPointer pixelShader;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    ShaderRefPointer vertexShader;
    unsigned int unk60;
    int references;
    __forceinline unsigned int Count()
    {
        return stageCount;
    }
    void FUN_00e80190();
    void NiD3DPass_SetStage(unsigned int, ShaderStage*);
    __forceinline RenderStateBlock* GetState()
    {
        if (!state)
            state = FUN_00e7f5d0();
        return state;
    }
};
struct ShaderPassPointer
{
    ShaderPass* object;
    ShaderPassPointer() : object(0)
    {}
    ~ShaderPassPointer()
    {
        if (object && --object->references == 0)
            object->FUN_00e80190();
    }
    __forceinline void operator=(ShaderPass* const& value)
    {
        if (object != value)
        {
            if (object && --object->references == 0)
                object->FUN_00e80190();
            object = value;
            if (object)
                ++object->references;
        }
    }
    __forceinline ShaderPass* operator->()
    {
        return object;
    }
};
extern ShaderPass* DAT_011fe548;
extern ShaderPass* DAT_011fe54c;
extern ShaderPass* DAT_011fe550;
extern ShaderPass* DAT_011fe554;
extern RefObject* DAT_011fddac;
extern RefObject* DAT_011fda68;
extern RefObject* DAT_011fdda8;
extern RefObject* DAT_011fda64;
extern RefObject* DAT_011fde28;
extern RefObject* DAT_011fde24;
// @fnv 0x00be8960
// src: COMMUNITY 0x00be8960
// pdb: ShadowLightShader::PresetSpecularPasses_1x | ShadowLightShader_Preset_1x.obj | debug, upstream name already matches, high
// pdb locals: sppass, spstage
void ShadowLightShader_PresetSpecularPasses_1x()
{
    ShaderPassPointer pass;
    ShaderStagePointer stage;
    pass = DAT_011fe548;
    if (pass->Count() < 1)
    {
        AssignStageFromPool(&stage);
        ConfigureBeamStage(stage.object, 0, 1, 2, true);
        pass->NiD3DPass_SetStage(pass->unk14, stage.object);
    }
    pass->vertexShader = DAT_011fddac;
    pass->pixelShader = DAT_011fda68;
    pass->GetState()->SetNodeValue(19, 2, 1);
    pass->GetState()->SetNodeValue(20, 2, 1);
    BSBatchPass::vertexEnable[340] = 0x480;
    BSBatchPass::pixelEnable[340] = 8;
    pass = DAT_011fe54c;
    if (pass->Count() < 4)
    {
        AssignStageFromPool(&stage);
        ConfigureBeamStage(stage.object, 0, 1, 2, true);
        pass->NiD3DPass_SetStage(pass->unk14, stage.object);
        AssignStageFromPool(&stage);
        ConfigureBeamStage(stage.object, 1, 3, 2, true);
        stage.object->texture = ::DAT_011f9534.m_pObject;
        pass->NiD3DPass_SetStage(pass->unk14, stage.object);
        AssignStageFromPool(&stage);
        ConfigureBeamStage(stage.object, 2, 3, 2, true);
        stage.object->texture = ::DAT_011f9538.m_pObject;
        pass->NiD3DPass_SetStage(pass->unk14, stage.object);
        AssignStageFromPool(&stage);
        ConfigureBeamStage(stage.object, 3, 1, 2, true);
        stage.object->texture = ::DAT_011f950c.m_pObject;
        pass->NiD3DPass_SetStage(pass->unk14, stage.object);
    }
    pass->vertexShader = DAT_011fdda8;
    pass->pixelShader = DAT_011fda64;
    pass->GetState()->SetNodeValue(19, 2, 1);
    pass->GetState()->SetNodeValue(20, 2, 1);
    BSBatchPass::vertexEnable[341] = 0x480;
    BSBatchPass::pixelEnable[341] = 8;
    pass = DAT_011fe550;
    if (pass->Count() < 1)
    {
        AssignStageFromPool(&stage);
        ConfigureBeamStage(stage.object, 0, 1, 2, true);
        pass->NiD3DPass_SetStage(pass->unk14, stage.object);
    }
    pass->vertexShader = DAT_011fde28;
    pass->pixelShader = DAT_011fda68;
    pass->GetState()->SetNodeValue(19, 2, 1);
    pass->GetState()->SetNodeValue(20, 2, 1);
    BSBatchPass::vertexEnable[342] = 0xc80;
    BSBatchPass::pixelEnable[342] = 8;
    pass = DAT_011fe554;
    if (pass->Count() < 4)
    {
        AssignStageFromPool(&stage);
        ConfigureBeamStage(stage.object, 0, 1, 2, true);
        pass->NiD3DPass_SetStage(pass->unk14, stage.object);
        AssignStageFromPool(&stage);
        ConfigureBeamStage(stage.object, 1, 3, 2, true);
        stage.object->texture = ::DAT_011f9534.m_pObject;
        pass->NiD3DPass_SetStage(pass->unk14, stage.object);
        AssignStageFromPool(&stage);
        ConfigureBeamStage(stage.object, 2, 3, 2, true);
        stage.object->texture = ::DAT_011f9538.m_pObject;
        pass->NiD3DPass_SetStage(pass->unk14, stage.object);
        AssignStageFromPool(&stage);
        ConfigureBeamStage(stage.object, 3, 1, 2, true);
        stage.object->texture = ::DAT_011f950c.m_pObject;
        pass->NiD3DPass_SetStage(pass->unk14, stage.object);
    }
    pass->vertexShader = DAT_011fde24;
    pass->pixelShader = DAT_011fda64;
    pass->GetState()->SetNodeValue(19, 2, 1);
    pass->GetState()->SetNodeValue(20, 2, 1);
    BSBatchPass::vertexEnable[343] = 0xc80;
    BSBatchPass::pixelEnable[343] = 8;
}
}  // namespace fnv_00be8960

extern GraphicsSystem* DAT_011fe908;
extern GraphicsSystem* DAT_011fe90c;
extern GraphicsSystem* DAT_011fe910;
extern GraphicsSystem* DAT_011fe914;
extern GraphicsResource* DAT_011fddd4;
extern GraphicsResource* DAT_011fde48;
extern GraphicsResource* DAT_011fdac8;
extern GraphicsResource* DAT_011fdacc;

// @fnv 0x00be8fb0
// src: COMMUNITY 0x00be8fb0
// pdb: ShadowLightShader::PresetEnvMapPasses_1x | ShadowLightShader_Preset_1x.obj | debug, upstream name already matches, high
// pdb locals: sppass, spstage
void __cdecl ShadowLightShader_PresetEnvMapPasses_1x()
{
    ScopedSystem system;
    ScopedTemporary temporary;

    system.resetFromGlobal(DAT_011fe908);
    if (system->GetVersion() < 4)
    {
        AssignStageFromPool(temporary.ptr);
        ConfigureBeamStage(temporary.ptr, 0, 1, 2, 1);
        system->NiD3DPass_SetStage(system->m_uiCurrentStage, temporary.ptr);
        AssignStageFromPool(temporary.ptr);
        ConfigureBeamStage(temporary.ptr, 1, 1, 2, 1);
        system->NiD3DPass_SetStage(system->m_uiCurrentStage, temporary.ptr);
        AssignStageFromPool(temporary.ptr);
        ConfigureBeamStage(temporary.ptr, 2, 1, 2, 1);
        system->NiD3DPass_SetStage(system->m_uiCurrentStage, temporary.ptr);
        AssignStageFromPool(temporary.ptr);
        ConfigureBeamStage(temporary.ptr, 3, 1, 2, 1);
        system->NiD3DPass_SetStage(system->m_uiCurrentStage, temporary.ptr);
    }
    system->material5c = DAT_011fddd4;
    system->material44 = DAT_011fdac8;
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(27, 1, 1);
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(19, 2, 1);
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(20, 2, 1);
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(15, 0, 1);
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(7, 1, 1);
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(23, 3, 1);
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(14, 0, 1);
    BSBatchPass::vertexEnable[580] = 1028;
    BSBatchPass::pixelEnable[580] = 36;
    BSBatchPass::pixelDisable[580] = 4;

    system.resetFromGlobal(DAT_011fe90c);
    if (system->GetVersion() < 4)
    {
        AssignStageFromPool(temporary.ptr);
        ConfigureBeamStage(temporary.ptr, 0, 1, 2, 1);
        system->NiD3DPass_SetStage(system->m_uiCurrentStage, temporary.ptr);
        AssignStageFromPool(temporary.ptr);
        ConfigureBeamStage(temporary.ptr, 1, 1, 2, 1);
        system->NiD3DPass_SetStage(system->m_uiCurrentStage, temporary.ptr);
        AssignStageFromPool(temporary.ptr);
        ConfigureBeamStage(temporary.ptr, 2, 1, 2, 1);
        system->NiD3DPass_SetStage(system->m_uiCurrentStage, temporary.ptr);
        AssignStageFromPool(temporary.ptr);
        ConfigureBeamStage(temporary.ptr, 3, 1, 2, 1);
        system->NiD3DPass_SetStage(system->m_uiCurrentStage, temporary.ptr);
    }
    system->material5c = DAT_011fddd4;
    system->material44 = DAT_011fdacc;
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(27, 1, 1);
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(19, 2, 1);
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(20, 2, 1);
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(15, 0, 1);
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(7, 1, 1);
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(23, 3, 1);
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(14, 0, 1);
    BSBatchPass::vertexEnable[581] = 1028;
    BSBatchPass::pixelEnable[581] = 36;
    BSBatchPass::pixelDisable[581] = 4;

    system.resetFromGlobal(DAT_011fe910);
    if (system->GetVersion() < 4)
    {
        AssignStageFromPool(temporary.ptr);
        ConfigureBeamStage(temporary.ptr, 0, 1, 2, 1);
        system->NiD3DPass_SetStage(system->m_uiCurrentStage, temporary.ptr);
        AssignStageFromPool(temporary.ptr);
        ConfigureBeamStage(temporary.ptr, 1, 1, 2, 1);
        system->NiD3DPass_SetStage(system->m_uiCurrentStage, temporary.ptr);
        AssignStageFromPool(temporary.ptr);
        ConfigureBeamStage(temporary.ptr, 2, 1, 2, 1);
        system->NiD3DPass_SetStage(system->m_uiCurrentStage, temporary.ptr);
        AssignStageFromPool(temporary.ptr);
        ConfigureBeamStage(temporary.ptr, 3, 1, 2, 1);
        system->NiD3DPass_SetStage(system->m_uiCurrentStage, temporary.ptr);
    }
    system->material5c = DAT_011fde48;
    system->material44 = DAT_011fdac8;
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(27, 1, 1);
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(19, 2, 1);
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(20, 2, 1);
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(15, 0, 1);
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(7, 1, 1);
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(23, 3, 1);
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(14, 0, 1);
    BSBatchPass::vertexEnable[582] = 3076;
    BSBatchPass::pixelEnable[582] = 36;
    BSBatchPass::pixelDisable[582] = 4;

    system.resetFromGlobal(DAT_011fe914);
    if (system->GetVersion() < 4)
    {
        AssignStageFromPool(temporary.ptr);
        ConfigureBeamStage(temporary.ptr, 0, 1, 2, 1);
        system->NiD3DPass_SetStage(system->m_uiCurrentStage, temporary.ptr);
        AssignStageFromPool(temporary.ptr);
        ConfigureBeamStage(temporary.ptr, 1, 1, 2, 1);
        system->NiD3DPass_SetStage(system->m_uiCurrentStage, temporary.ptr);
        AssignStageFromPool(temporary.ptr);
        ConfigureBeamStage(temporary.ptr, 2, 1, 2, 1);
        system->NiD3DPass_SetStage(system->m_uiCurrentStage, temporary.ptr);
        AssignStageFromPool(temporary.ptr);
        ConfigureBeamStage(temporary.ptr, 3, 1, 2, 1);
        system->NiD3DPass_SetStage(system->m_uiCurrentStage, temporary.ptr);
    }
    system->material5c = DAT_011fde48;
    system->material44 = DAT_011fdacc;
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(27, 1, 1);
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(19, 2, 1);
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(20, 2, 1);
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(15, 0, 1);
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(7, 1, 1);
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(23, 3, 1);
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(14, 0, 1);
    BSBatchPass::vertexEnable[583] = 3076;
    BSBatchPass::pixelEnable[583] = 36;
    BSBatchPass::pixelDisable[583] = 4;
}

namespace fnv_00beb070 {
struct RefObject
{
    virtual void slot0();
    virtual void DeleteThis();
    long m_iObjectReferenceCount;
};
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(volatile long*);
extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(volatile long*);
struct ShaderRefPointer
{
    RefObject* object;
    __forceinline void operator=(RefObject* value)
    {
        RefObject* old = object;
        if (old != value)
        {
            if (old && InterlockedDecrement(&old->m_iObjectReferenceCount) == 0)
                old->DeleteThis();
            object = value;
            if (value)
                InterlockedIncrement(&value->m_iObjectReferenceCount);
        }
    }
};
struct RenderStateBlock
{
    void SetNodeValue(unsigned int, unsigned int, bool);
};
RenderStateBlock* FUN_00e7f5d0();
struct ShaderStage
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int texture;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5c;
    int references;
    void NiD3DTextureStage_ReturnStageToPool();
    __forceinline void Release()
    {
        --references;
        if (references == 0)
            NiD3DTextureStage_ReturnStageToPool();
    }
};
struct ShaderStagePointer
{
    ShaderStage* object;
    ShaderStagePointer() : object(0)
    {}
    ~ShaderStagePointer()
    {
        if (object)
            object->Release();
    }
};
void AssignStageFromPool(ShaderStagePointer*);
void ConfigureBeamStage(ShaderStage*, unsigned int, unsigned int, unsigned int, bool);
struct ShaderPass
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int stageCount;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    RenderStateBlock* state;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    ShaderRefPointer pixelShader;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    ShaderRefPointer vertexShader;
    unsigned int unk60;
    int references;
    __forceinline unsigned int Count()
    {
        return stageCount;
    }
    void FUN_00e80190();
    void NiD3DPass_SetStage(unsigned int, ShaderStage*);
    __forceinline void SetState(unsigned int key, unsigned int value, bool save)
    {
        if (!state)
            state = FUN_00e7f5d0();
        state->SetNodeValue(key, value, save);
    }
    __forceinline RenderStateBlock* GetState()
    {
        if (!state)
            state = FUN_00e7f5d0();
        return state;
    }
};
struct ShaderPassPointer
{
    ShaderPass* object;
    ShaderPassPointer() : object(0)
    {}
    ~ShaderPassPointer()
    {
        if (object && --object->references == 0)
            object->FUN_00e80190();
    }
    __forceinline void operator=(ShaderPass* const& value)
    {
        if (object != value)
        {
            if (object && --object->references == 0)
                object->FUN_00e80190();
            object = value;
            if (object)
                ++object->references;
        }
    }
    __forceinline ShaderPass* operator->()
    {
        return object;
    }
};
extern ShaderPass* DAT_011fdffc;
extern ShaderPass* DAT_011fe000;
extern ShaderPass* DAT_011fe004;
extern ShaderPass* DAT_011fe008;
extern ShaderPass* DAT_011fe00c;
extern RefObject* DAT_011fdd88;
extern RefObject* DAT_011fde04;
extern RefObject* DAT_011fda48;
extern float DAT_01200458;
// @fnv 0x00beb070
// src: COMMUNITY 0x00beb070
// pdb: ShadowLightShader::PresetZOnlyPasses_1x | ShadowLightShader_Preset_1x.obj | retail, upstream name already matches, high
// pdb locals: sppass, spstage
void ShadowLightShader_PresetZOnlyPasses_1x()
{
    ShaderPassPointer pass;
    ShaderStagePointer stage;
    pass = DAT_011fdffc;
    pass->vertexShader = DAT_011fdd88;
    pass->pixelShader = DAT_011fda48;
    pass->GetState()->SetNodeValue(27, 0, 1);
    pass->GetState()->SetNodeValue(15, 0, 1);
    pass->GetState()->SetNodeValue(7, 1, 1);
    pass->GetState()->SetNodeValue(23, 4, 1);
    pass->GetState()->SetNodeValue(14, 1, 1);
    pass->GetState()->SetNodeValue(168, 0, 1);
    BSBatchPass::vertexEnable[1] = 0;
    BSBatchPass::pixelEnable[1] = 0;
    pass = DAT_011fe000;
    pass->vertexShader = DAT_011fdd88;
    pass->pixelShader = DAT_011fda48;
    AssignStageFromPool(&stage);
    ConfigureBeamStage(stage.object, 0, 1, 2, true);
    pass->NiD3DPass_SetStage(pass->unk14, stage.object);
    pass->GetState()->SetNodeValue(27, 0, 1);
    pass->GetState()->SetNodeValue(15, 1, 1);
    pass->GetState()->SetNodeValue(7, 1, 1);
    pass->GetState()->SetNodeValue(23, 4, 1);
    pass->GetState()->SetNodeValue(14, 1, 1);
    pass->GetState()->SetNodeValue(168, 0, 1);
    BSBatchPass::vertexEnable[2] = 0;
    BSBatchPass::pixelEnable[2] = 0;
    pass = DAT_011fe004;
    pass->vertexShader = DAT_011fde04;
    pass->pixelShader = DAT_011fda48;
    pass->GetState()->SetNodeValue(27, 0, 1);
    pass->GetState()->SetNodeValue(15, 0, 1);
    pass->GetState()->SetNodeValue(7, 1, 1);
    pass->GetState()->SetNodeValue(23, 4, 1);
    pass->GetState()->SetNodeValue(14, 1, 1);
    pass->GetState()->SetNodeValue(168, 0, 1);
    BSBatchPass::vertexEnable[3] = 2048;
    BSBatchPass::pixelEnable[3] = 0;
    pass = DAT_011fe008;
    if (pass->Count() < 1)
    {
        AssignStageFromPool(&stage);
        ConfigureBeamStage(stage.object, 0, 1, 2, true);
        pass->NiD3DPass_SetStage(pass->unk14, stage.object);
    }
    pass->vertexShader = DAT_011fdd88;
    pass->pixelShader = DAT_011fda48;
    pass->GetState()->SetNodeValue(27, 0, 1);
    pass->GetState()->SetNodeValue(15, 1, 1);
    pass->GetState()->SetNodeValue(7, 1, 1);
    pass->GetState()->SetNodeValue(23, 4, 1);
    pass->GetState()->SetNodeValue(14, 1, 1);
    pass->GetState()->SetNodeValue(168, 0, 1);
    {
        float bias = DAT_01200458;
        pass->SetState(195, *(unsigned int*)&bias, 1);
    }
    BSBatchPass::vertexEnable[4] = 0;
    BSBatchPass::pixelEnable[4] = 0;
    pass = DAT_011fe00c;
    if (pass->Count() < 1)
    {
        AssignStageFromPool(&stage);
        ConfigureBeamStage(stage.object, 0, 1, 2, true);
        pass->NiD3DPass_SetStage(pass->unk14, stage.object);
    }
    pass->vertexShader = DAT_011fde04;
    pass->pixelShader = DAT_011fda48;
    pass->GetState()->SetNodeValue(27, 0, 1);
    pass->GetState()->SetNodeValue(15, 1, 1);
    pass->GetState()->SetNodeValue(7, 1, 1);
    pass->GetState()->SetNodeValue(23, 4, 1);
    pass->GetState()->SetNodeValue(14, 1, 1);
    pass->GetState()->SetNodeValue(168, 0, 1);
    {
        float bias = DAT_01200458;
        pass->SetState(195, *(unsigned int*)&bias, 1);
    }
    BSBatchPass::vertexEnable[5] = 2048;
    BSBatchPass::pixelEnable[5] = 0;
}
}  // namespace fnv_00beb070

extern float DAT_01200458;

// @fnv 0x00bf0720
// src: XBOX_RETAIL_PDB 0x00bf0720
// pdb: ShadowLightShader::PresetADTSPasses_2x | ShadowLightShader_Preset_2x.obj | retail, object-file gap fill, high
// pdb locals: sppass, spstage
void __cdecl ShadowLightShader_PresetADTSPasses_2x()
{
    using namespace BSBatchPass;
    // PC pass/VS/PS indices, not separate per-program globals. No write
    // to an existing mask is different from explicitly writing zero.
    constexpr unsigned Keep = ~0u;
    struct Preset
    {
        unsigned slot, vs, ps, enableVS, enablePS, disableVS, disablePS;
    };
    static constexpr Preset presets[] = {
        {149,  65,  65,   0x780,    0x2c,   0x300,     0x8},
        {150,  65,  66,   0x780,    0x3c,   0x300,     0xc},
        {151,  65,  67,   0x780,    0x3c,   0x300,     0xc},
        {155,  66,  65,   0xf80,    0x2c,   0x300,     0x8},
        {156,  66,  66,   0xf80,    0x3c,   0x300,     0xc},
        {157,  66,  67,   0xf80,    0x3c,   0x300,     0xc},
        {160,  67,  68,   0x7f0,    0x2c,   0x360,     0x8},
        {161,  67,  69,   0x7f0,    0x3c,   0x360,     0xc},
        {162,  67,  70,   0x7f0,    0x3c,   0x360,     0xc},
        {166,  68,  68,   0xff0,    0x2c,   0x360,     0x8},
        {167,  68,  69,   0xff0,    0x3c,   0x360,     0xc},
        {168,  68,  70,   0xff0,    0x3c,   0x360,     0xc},
        {171,  69,  71,   0x780,    0x2c,   0x300,     0x0},
        {172,  69,  72,   0x780,    0x3c,   0x300,     0x4},
        {173,  69,  73,   0x780,    0x3c,   0x300,     0x4},
        {177,  70,  71,   0xf80,    0x2c,   0x300,     0x0},
        {178,  70,  72,   0xf80,    0x3c,   0x300,     0x4},
        {179,  70,  73,   0xf80,    0x3c,   0x300,     0x4},
        {182,  71,  74,   0x7f0,    0x2c,   0x360,     0x8},
        {183,  71,  75,   0x7f0,    0x3c,   0x360,     0xc},
        {184,  71,  76,   0x7f0,    0x3c,   0x360,     0xc},
        {188,  72,  74,   0xff0,    0x2c,   0x360,     0x8},
        {189,  72,  75,   0xff0,    0x3c,   0x360,     0xc},
        {190,  72,  76,   0xff0,    0x3c,   0x360,     0xc},
        {195,  73,  77, 0x80380,   0x13c,   0x300,     0x0},
        {196,  73,  78, 0x80380,   0x13c,   0x300,     0x0},
        {198,  74,  77, 0x80b80,   0x13c,   0x300,     0x0},
        {199,  74,  78, 0x80b80,   0x13c,   0x300,     0x0},
        {201,  75,  79, 0x80380,   0x13c,   0x300,     0x0},
        {202,  76,  80, 0x80380,   0x13c,   0x300,     0x0},
        {203,  75,  81, 0x80380,   0x13c,   0x300,     0x0},
        {205,  77,  79, 0x80b80,   0x13c,   0x300,     0x0},
        {206,  77,  81, 0x80b80,   0x13c,   0x300,     0x0},
        {208,  78,  82, 0x80780,   0x13c,   0x300,     0x0},
        {209,  79,  83, 0x80780,   0x13c,   0x300,     0x0},
        {210,  78,  84, 0x80780,   0x13c,   0x300,     0x0},
        {212,  80,  82, 0x80f80,   0x13c,   0x300,     0x0},
        {213,  80,  84, 0x80f80,   0x13c,   0x300,     0x0},
        {561, 142, 200,   0x184,     0x8,   0x100,    Keep},
        {562, 143, 200,   0x984,     0x8,   0x100,    Keep},
        {563, 144, 200,   0x184,     0x8,   0x100,    Keep},
    };

    NiPointer<NiD3DPass> pass;
    NiPointer<StageReturn> stage;
    for (const auto& row : presets)
    {
        const auto slot = row.slot;
        pass = shadowPasses[slot];
        if (pass->GetStageCount() < 8)
        {
            for (unsigned i = 0; i < 8; ++i)
            {
                AssignStageFromPool(stage.m_pObject);
                const bool clamp = i == 5 || i == 7;
                ConfigureBeamStage(stage.m_pObject, i, clamp ? 3 : 1, clamp ? 0 : 2, true);
                if (i == 5)
                {
                    stage->m_pkTexture = ::DAT_011f9534.m_pObject;
                    stage->m_uiTextureFormat = 1;
                }
                if (slot == 563 && i == 6)
                    stage->ApplyPairToState(0);
                pass->NiD3DPass_SetStage(i, stage.m_pObject);
            }
        }
        const bool shadow = slot >= 561;
        if (shadow)
        {
            const bool point = BSShaderLevels::shadowMode == 1 || BSShaderLevels::shadowMode == 2;
            pass->m_kStages.m_pBase[6].m_pObject->NiD3DTextureStage_SetFilterMode(point ? 0 : 1);
        }
        pass->SetVertexShader(shadowVertexShaders[row.vs].m_pObject);
        // The shader variants at 011FDD68 are spaced two program slots apart.
        const unsigned variant = shadow && BSShaderLevels::shadowMode == 3 ? 2 * BSShaderLevels::shadowFilter : 0;
        pass->SetPixelShader(shadowPixelShaders[row.ps + variant].m_pObject);
        if (shadow)
        {
            pass->SetRenderState(27, 1, true);
            pass->SetRenderState(19, 9, true);
            pass->SetRenderState(20, 1, true);
            pass->SetRenderState(14, 0, true);
            if (slot == 561)
                pass->SetRenderState(152, 63, true);
            unsigned bias;
            memcpy(&bias, &DAT_01200458, sizeof(bias));
            pass->SetRenderState(195, bias, true);
            if (slot != 561)
                pass->SetRenderState(152, 63, true);
        }
        else if (slot != 202 && slot != 209)
        {
            pass->SetRenderState(27, 0, true);
            pass->SetRenderState(15, 0, true);
            pass->SetRenderState(7, 1, true);
            pass->SetRenderState(23, 4, true);
            pass->SetRenderState(14, 1, true);
        }
        vertexEnable[slot] = row.enableVS;
        pixelEnable[slot] = row.enablePS;
        vertexDisable[slot] = row.disableVS;
        if (row.disablePS != Keep)
            pixelDisable[slot] = row.disablePS;
    }
}

// @fnv 0x00bf66c0
// src: COMMUNITY 0x00bf66c0
// pdb: ShadowLightShader::PresetADPasses_2x | ShadowLightShader_Preset_2x.obj | retail, upstream name already matches, high
// pdb locals: sppass, spstage
void __cdecl ShadowLightShader_PresetADPasses_2x()
{
    using namespace BSBatchPass;
    struct Preset
    {
        unsigned slot, vertexProgram, pixelProgram;
        unsigned enableVS, enablePS, disableVS, disablePS;
    };
    // Indices relative to the SLS2 vertex and pixel partitions.
    static constexpr Preset presets[] = {
        {215, 28, 37, 0x480,  0xc,  0x0, 0x0},
        {216, 28, 38, 0x480, 0x1c,  0x0, 0x4},
        {220, 29, 37, 0xc80,  0xc,  0x0, 0x0},
        {221, 29, 38, 0xc80, 0x1c,  0x0, 0x4},
        {224, 30, 39, 0x4f0,  0xc, 0x60, 0x0},
        {225, 30, 40, 0x4f0, 0x1c, 0x60, 0x4},
        {229, 31, 39, 0xcf0,  0xc, 0x60, 0x0},
        {230, 31, 40, 0xcf0, 0x1c, 0x60, 0x4},
        {233, 32, 41, 0x480,  0xc,  0x0, 0x0},
        {234, 32, 42, 0x480, 0x1c,  0x0, 0x4},
        {238, 33, 41, 0xc80,  0xc,  0x0, 0x0},
        {239, 33, 42, 0xc80, 0x1c,  0x0, 0x4},
        {242, 34, 43, 0x4f0,  0xc, 0x60, 0x0},
        {243, 34, 44, 0x4f0, 0x1c, 0x60, 0x4},
        {247, 35, 43, 0xcf0,  0xc, 0x60, 0x0},
        {248, 35, 44, 0xcf0, 0x1c, 0x60, 0x4},
    };

    NiPointer<NiD3DPass> pass;
    NiPointer<StageReturn> stage;
    for (const auto& preset : presets)
    {
        const unsigned slot = preset.slot;
        pass = shadowPasses[slot];
        if (pass->GetStageCount() < 7)
        {
            for (unsigned index = 0; index < 7; ++index)
            {
                AssignStageFromPool(stage.m_pObject);
                const bool clamp = index == 4 || index == 6;
                ConfigureBeamStage(stage.m_pObject, index, clamp ? 3 : 1, clamp ? 0 : 2, true);
                if (index == 4)
                {
                    stage->m_pkTexture = ::DAT_011f9534.m_pObject;
                    stage->m_uiTextureFormat = 1;
                }
                pass->NiD3DPass_SetStage(index, stage.m_pObject);
            }
        }
        pass->SetVertexShader(shadowVertexShaders[model2VertexStart + preset.vertexProgram].m_pObject);
        pass->SetPixelShader(shadowPixelShaders[model2PixelStart + preset.pixelProgram].m_pObject);
        pass->SetRenderState(27, 0, true);
        pass->SetRenderState(15, 0, true);
        pass->SetRenderState(7, 1, true);
        pass->SetRenderState(23, 4, true);
        pass->SetRenderState(14, 1, true);

        // PC 0x00bf785b..79 changes only vertexEnable for slot 229;
        // the other three stores still target slot 225.
        vertexEnable[slot] = preset.enableVS;
        const unsigned maskSlot = slot == 229 ? 225 : slot;
        pixelEnable[maskSlot] = preset.enablePS;
        if (preset.disableVS)
            vertexDisable[maskSlot] = preset.disableVS;
        pixelDisable[maskSlot] = preset.disablePS;
    }
}

extern GraphicsSystem* DAT_011fe4c0;
extern GraphicsSystem* DAT_011fe4cc;
extern GraphicsSystem* DAT_011fe4f0;
extern GraphicsSystem* DAT_011fe4fc;
extern GraphicsResource* DAT_011fdeec;
extern GraphicsResource* DAT_011fdef0;
extern GraphicsResource* DAT_011fdef4;
extern GraphicsResource* DAT_011fdef8;
extern GraphicsResource* DAT_011fdbbc;
extern GraphicsResource* DAT_011fdbc0;
// @fnv 0x00bf8f70
// src: COMMUNITY 0x00bf8f70
// pdb: ShadowLightShader::PresetDiffusePtPasses_2x | ShadowLightShader_Preset_2x.obj | retail, object-file gap fill, high
// pdb locals: sppass, spstage
void FUN_00b78980_shell::ShadowLightShader_PresetDiffusePasses_2x()
{
    ScopedSystem system;
    ScopedTemporary temporary;
    system.resetFromGlobal(DAT_011fe4c0);
    if (system->GetVersion() < 4)
    {
        AssignStageFromPool(temporary.ptr);
        ConfigureBeamStage(temporary.ptr, 0, 1, 2, 1);
        system->NiD3DPass_SetStage(0, temporary.ptr);
        AssignStageFromPool(temporary.ptr);
        ConfigureBeamStage(temporary.ptr, 1, 1, 2, 1);
        system->NiD3DPass_SetStage(1, temporary.ptr);
        AssignStageFromPool(temporary.ptr);
        ConfigureBeamStage(temporary.ptr, 2, 1, 2, 1);
        system->NiD3DPass_SetStage(2, temporary.ptr);
        AssignStageFromPool(temporary.ptr);
        temporary.ptr->m_pkTexture = DAT_011f9534.m_pObject;
        temporary.ptr->m_uiTextureFormat = 1;
        ConfigureBeamStage(temporary.ptr, 3, 3, 0, 1);
        system->NiD3DPass_SetStage(3, temporary.ptr);
    }
    system->material5c = DAT_011fdeec;
    system->material44 = DAT_011fdbbc;
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(19, 2, 1);
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(20, 2, 1);
    BSBatchPass::vertexEnable[306] = 128;
    BSBatchPass::pixelEnable[306] = 8;
    system.resetFromGlobal(DAT_011fe4cc);
    if (system->GetVersion() < 4)
    {
        AssignStageFromPool(temporary.ptr);
        ConfigureBeamStage(temporary.ptr, 0, 1, 2, 1);
        system->NiD3DPass_SetStage(0, temporary.ptr);
        AssignStageFromPool(temporary.ptr);
        ConfigureBeamStage(temporary.ptr, 1, 1, 2, 1);
        system->NiD3DPass_SetStage(1, temporary.ptr);
        AssignStageFromPool(temporary.ptr);
        ConfigureBeamStage(temporary.ptr, 2, 1, 2, 1);
        system->NiD3DPass_SetStage(2, temporary.ptr);
        AssignStageFromPool(temporary.ptr);
        temporary.ptr->m_pkTexture = DAT_011f9534.m_pObject;
        temporary.ptr->m_uiTextureFormat = 1;
        ConfigureBeamStage(temporary.ptr, 3, 3, 0, 1);
        system->NiD3DPass_SetStage(3, temporary.ptr);
    }
    system->material5c = DAT_011fdef0;
    system->material44 = DAT_011fdbbc;
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(19, 2, 1);
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(20, 2, 1);
    BSBatchPass::vertexEnable[309] = 2176;
    BSBatchPass::pixelEnable[309] = 8;
    system.resetFromGlobal(DAT_011fe4f0);
    if (system->GetVersion() < 4)
    {
        AssignStageFromPool(temporary.ptr);
        ConfigureBeamStage(temporary.ptr, 0, 1, 2, 1);
        system->NiD3DPass_SetStage(0, temporary.ptr);
        AssignStageFromPool(temporary.ptr);
        ConfigureBeamStage(temporary.ptr, 1, 1, 2, 1);
        system->NiD3DPass_SetStage(1, temporary.ptr);
        AssignStageFromPool(temporary.ptr);
        ConfigureBeamStage(temporary.ptr, 2, 1, 2, 1);
        system->NiD3DPass_SetStage(2, temporary.ptr);
        AssignStageFromPool(temporary.ptr);
        temporary.ptr->m_pkTexture = DAT_011f9534.m_pObject;
        temporary.ptr->m_uiTextureFormat = 1;
        ConfigureBeamStage(temporary.ptr, 3, 3, 0, 1);
        system->NiD3DPass_SetStage(3, temporary.ptr);
    }
    system->material5c = DAT_011fdef4;
    system->material44 = DAT_011fdbc0;
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(19, 2, 1);
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(20, 2, 1);
    BSBatchPass::vertexEnable[318] = 128;
    BSBatchPass::pixelEnable[318] = 8;
    system.resetFromGlobal(DAT_011fe4fc);
    if (system->GetVersion() < 4)
    {
        AssignStageFromPool(temporary.ptr);
        ConfigureBeamStage(temporary.ptr, 0, 1, 2, 1);
        system->NiD3DPass_SetStage(0, temporary.ptr);
        AssignStageFromPool(temporary.ptr);
        ConfigureBeamStage(temporary.ptr, 1, 1, 2, 1);
        system->NiD3DPass_SetStage(1, temporary.ptr);
        AssignStageFromPool(temporary.ptr);
        ConfigureBeamStage(temporary.ptr, 2, 1, 2, 1);
        system->NiD3DPass_SetStage(2, temporary.ptr);
        AssignStageFromPool(temporary.ptr);
        temporary.ptr->m_pkTexture = DAT_011f9534.m_pObject;
        ConfigureBeamStage(temporary.ptr, 3, 3, 0, 1);
        system->NiD3DPass_SetStage(3, temporary.ptr);
    }
    system->material5c = DAT_011fdef8;
    system->material44 = DAT_011fdbc0;
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(19, 2, 1);
    if (!system->manager30)
        system->manager30 = FUN_00e7f5d0();
    system->manager30->SetNodeValue(20, 2, 1);
    BSBatchPass::vertexEnable[321] = 2176;
    BSBatchPass::pixelEnable[321] = 8;
}

// @fnv 0x00bf96b0
// src: COMMUNITY 0x00bf96b0
// pdb: ShadowLightShader::PresetSpecularPasses_2x | ShadowLightShader_Preset_2x.obj | retail, upstream name already matches, high
// pdb locals: sppass, spstage
void __cdecl ShadowLightShader_PresetSpecularPasses_2x()
{
    using namespace BSBatchPass;
    struct Preset
    {
        unsigned slot, vertexProgram, pixelProgram;
        unsigned enableVS, disableSlot;
        bool clampLast;
    };
    // PC 0x00bfa31a and 0x00bfa73a write the preceding disable slot.
    // A zero here means no disable write, not a mask reset.
    static constexpr Preset presets[] = {
        {346, 40, 47, 0x480,   0, true},
        {347, 40, 48, 0x480,   0, true},
        {349, 41, 47, 0xc80,   0, true},
        {350, 41, 48, 0xc80,   0, true},
        {352, 42, 49, 0x4f0, 352, true},
        {353, 42, 50, 0x4f0, 352, true},
        {355, 43, 49, 0xcf0, 355, true},
        {356, 43, 50, 0xcf0, 355, true},
        {358, 44, 51, 0x480,   0, false},
        {359, 44, 52, 0x480,   0, false},
        {361, 45, 51, 0xc80,   0, false},
        {362, 45, 52, 0xc80,   0, false},
        {364, 46, 53, 0x480,   0, false},
        {365, 46, 54, 0x480,   0, false},
        {367, 47, 53, 0xc80,   0, false},
        {368, 47, 54, 0xc80,   0, false},
        {370, 48, 55, 0x480,   0, false},
        {371, 48, 56, 0x480,   0, false},
        {373, 49, 55, 0xc80,   0, false},
        {374, 49, 56, 0xc80,   0, false},
    };

    NiPointer<NiD3DPass> pass;
    NiPointer<StageReturn> stage;
    for (const auto& preset : presets)
    {
        pass = shadowPasses[preset.slot];
        if (pass->GetStageCount() < 6)
        {
            for (unsigned index = 0; index < 6; ++index)
            {
                AssignStageFromPool(stage.m_pObject);
                // Unlike ADT, the borrowed texture is set before stage setup.
                if (index == 3)
                {
                    stage->m_pkTexture = ::DAT_011f9534.m_pObject;
                    stage->m_uiTextureFormat = 1;
                }
                const bool clamp = index == 3 || (index == 5 && preset.clampLast);
                ConfigureBeamStage(stage.m_pObject, index, clamp ? 3 : 1, clamp ? 0 : 2, true);
                if (index == 0)
                    pass->AppendStage(stage.m_pObject);
                else
                    pass->NiD3DPass_SetStage(index, stage.m_pObject);
            }
        }
        pass->SetVertexShader(shadowVertexShaders[model2VertexStart + preset.vertexProgram].m_pObject);
        pass->SetPixelShader(shadowPixelShaders[model2PixelStart + preset.pixelProgram].m_pObject);
        pass->SetRenderState(19, 2, true);
        pass->SetRenderState(20, 2, true);
        vertexEnable[preset.slot] = preset.enableVS;
        pixelEnable[preset.slot] = 0x28;
        if (preset.disableSlot)
            vertexDisable[preset.disableSlot] = 0x60;
    }
}

// @fnv 0x00be39e0
// pdb: ShadowLightShader::PresetAmbDiffTexPasses_1x | ShadowLightShader_Preset_1x.obj | debug, object-file gap fill, medium
// pdb locals: sppass, spstage
void __cdecl ShadowLightShader_PresetAmbDiffTexPasses_1x()
{
    using namespace BSBatchPass;
    enum AlphaMode { Opaque, AlphaTest, BlendOnly, BlendAndTest };
    struct Preset
    {
        unsigned slot, vertexProgram, pixelProgram, stages;
        AlphaMode alpha;
        unsigned enableVS, enablePS, disableVS, disablePS;
    };
    // Absolute shader indices span both the regular and skinned SLS1
    // vertex partitions. Zero disable values here mean no store.
    static constexpr Preset presets[] = {
        {100, 10,  9, 2, Opaque,  0x80,  0xc,   0x0, 0x0},
        {101, 12, 13, 2, Opaque,  0x80,  0xc,   0x0, 0x0},
        {127, 11, 10, 2, Opaque, 0x380,  0xc, 0x300, 0x0},
        {128, 13, 14, 2, Opaque, 0x380,  0xc, 0x300, 0x0},
        {102, 10, 21, 3, Opaque,  0x80, 0x1c,   0x0, 0x4},
        {103, 12, 25, 3, Opaque,  0x80, 0x1c,   0x0, 0x4},
        {129, 11, 22, 3, Opaque, 0x380,  0xc, 0x300, 0x0},
        {130, 13, 26, 3, Opaque, 0x380,  0xc, 0x300, 0x0},
        {104, 14, 17, 4, Opaque,  0x80,  0xc,   0x0, 0x0},
        {105, 10, 11, 2, BlendAndTest,  0x80,  0xc,   0x0, 0x0},
        {106, 12, 15, 2, BlendAndTest,  0x80,  0xc,   0x0, 0x0},
        {131, 11, 12, 2, AlphaTest, 0x380,  0xc, 0x300, 0x0},
        {132, 13, 16, 2, AlphaTest, 0x380,  0xc, 0x300, 0x0},
        {107, 10, 23, 3, BlendAndTest,  0x80, 0x1c,   0x0, 0x4},
        {108, 12, 27, 3, BlendAndTest,  0x80, 0x1c,   0x0, 0x4},
        {133, 15, 18, 4, Opaque, 0x380,  0xc, 0x300, 0x0},
        {109, 14, 19, 4, BlendOnly,  0x80,  0xc,   0x0, 0x0},
        {111, 41,  9, 2, Opaque, 0x880,  0xc,   0x0, 0x0},
        {112, 42, 13, 2, Opaque, 0x880,  0xc,   0x0, 0x0},
        {137, 43, 10, 2, Opaque, 0xb80,  0xc, 0x300, 0x0},
        {138, 44, 14, 2, Opaque, 0xb80,  0xc, 0x300, 0x0},
        {113, 41, 21, 3, Opaque, 0x880, 0x1c,   0x0, 0x4},
        {139, 43, 22, 3, Opaque, 0xb80, 0x1c, 0x300, 0x4},
        {140, 44, 26, 3, Opaque, 0xb80, 0x1c, 0x300, 0x4},
        {115, 45, 17, 4, Opaque, 0x880,  0xc,   0x0, 0x0},
        {143, 46, 18, 4, Opaque, 0xb80,  0xc, 0x300, 0x0},
        {116, 41, 11, 2, BlendAndTest, 0x880,  0xc,   0x0, 0x0},
        {117, 42, 15, 2, BlendAndTest, 0x880,  0xc,   0x0, 0x0},
        {141, 43, 12, 2, AlphaTest, 0xb80,  0xc, 0x300, 0x0},
        {142, 44, 16, 2, AlphaTest, 0xb80,  0xc, 0x300, 0x0},
        {118, 41, 23, 3, BlendAndTest, 0x880, 0x1c,   0x0, 0x4},
        {119, 42, 27, 3, BlendAndTest, 0x880, 0x1c,   0x0, 0x4},
        {120, 45, 19, 4, BlendAndTest, 0x880,  0xc,   0x0, 0x4},
        {144, 43, 24, 3, BlendAndTest, 0xb80, 0x1c, 0x300, 0x4},
        {145, 44, 28, 3, BlendAndTest, 0xb80, 0x1c, 0x300, 0x4},
    };

    NiPointer<NiD3DPass> pass;
    NiPointer<StageReturn> stage;
    for (const auto& preset : presets)
    {
        const unsigned slot = preset.slot;
        pass = shadowPasses[slot];
        // PC 0x00be6e8a compares against three but appends four stages.
        if (pass->GetStageCount() < (slot == 120 ? 3 : preset.stages))
        {
            for (unsigned index = 0; index < preset.stages; ++index)
            {
                AssignStageFromPool(stage.m_pObject);
                ConfigureBeamStage(stage.m_pObject, index, 1, 2, true);
                pass->AppendStage(stage.m_pObject);
            }
        }
        pass->SetVertexShader(shadowVertexShaders[preset.vertexProgram].m_pObject);
        pass->SetPixelShader(shadowPixelShaders[preset.pixelProgram].m_pObject);
        pass->SetRenderState(27, preset.alpha == BlendOnly || preset.alpha == BlendAndTest, true);
        if (preset.alpha != Opaque)
        {
            pass->SetRenderState(19, 5, true);
            pass->SetRenderState(20, 6, true);
        }
        pass->SetRenderState(15, preset.alpha == AlphaTest || preset.alpha == BlendAndTest, true);
        pass->SetRenderState(7, 1, true);
        pass->SetRenderState(23, 4, true);
        pass->SetRenderState(14, 1, true);

        // The second store sequence at 0x00be620a also targets slot 139.
        const unsigned maskSlot = slot == 140 ? 139 : slot;
        if (slot == 145)
            pixelDisable[maskSlot] = preset.disablePS;
        vertexEnable[maskSlot] = preset.enableVS;
        pixelEnable[maskSlot] = preset.enablePS;
        if (preset.disableVS)
            vertexDisable[maskSlot] = preset.disableVS;
        if (preset.disablePS && slot != 145)
            pixelDisable[maskSlot] = preset.disablePS;

        // Release unused table references at the two original boundaries.
        if (slot == 109)
        {
            shadowPasses[110] = nullptr;
            shadowPasses[136] = nullptr;
        }
        else if (slot == 145)
        {
            shadowPasses[121] = nullptr;
            shadowPasses[146] = nullptr;
        }
    }
}

namespace fnv_00c01020 {
struct StageReturn
{
    int m_00;
    int m_04;
    int m_08;
    int m_0c;
    int m_10;
    int m_14;
    int m_18;
    int m_1c;
    int m_20;
    int m_24;
    int m_28;
    int m_2c;
    int m_30;
    int m_34;
    int m_38;
    int m_3c;
    int m_40;
    int m_44;
    int m_48;
    int m_4c;
    int m_50;
    int m_54;
    int m_58;
    int m_5c;
    int m_60;
    void ReturnToPool();
    void Release60()
    {
        if (--m_60 == 0)
            ReturnToPool();
    }
};
void AssignStageFromPool(StageReturn*& sr);
class Sub30
{
  public:
    void SetNodeValue(int a, int b, int c);
};
Sub30* FUN_00e7f5d0();
void ConfigureBeamStage(StageReturn* apStage, int aiStageNum, int aiAddressValue, int aiMipFilter, int abAniso);
class NIPtr
{
  public:
    NiRefObject* m_pObject;
    NIPtr() : m_pObject(0)
    {}
    NIPtr& operator=(NiRefObject* p)
    {
        if (m_pObject != p)
        {
            if (m_pObject != 0)
                m_pObject->DecRefCount();
            m_pObject = p;
            if (m_pObject != 0)
                m_pObject->IncRefCount();
        }
        return *this;
    }
};
class ObjC
{
  public:
    int m_00;
    int m_04;
    int m_08;
    int m_0c;
    int m_10;
    int m_14;
    unsigned int m_18;
    unsigned int GetM18()
    {
        return m_18;
    }
    int m_1c;
    int m_20;
    int m_24;
    int m_28;
    int m_2c;
    Sub30* m_30;
    int m_34;
    int m_38;
    int m_3c;
    int m_40;
    NIPtr m_44;
    int m_48;
    int m_4c;
    int m_50;
    int m_54;
    int m_58;
    NIPtr m_5c;
    int m_60;
    int m_64;
    void FUN_00e80190();
    inline void IncRefCount() { m_64++; }
    inline void DecRefCount() { if (--m_64 == 0) FUN_00e80190(); }
    void NiD3DPass_SetStage(int a, StageReturn* sr);
};
// Exe ObjC ownership uses its reference counter at +0x64.
typedef NiPointer<ObjC> ObjPtr;
class SRPtr
{
  public:
    StageReturn* m_pObject;
    SRPtr() : m_pObject(0)
    {}
    ~SRPtr()
    {
        if (m_pObject)
            m_pObject->Release60();
    }
};

extern ObjC* DAT_011fe780;
extern ObjC* DAT_011fe784;
extern ObjC* DAT_011fe788;
extern ObjC* DAT_011fe78c;
extern ObjC* DAT_011fe790;
extern NiRefObject* DAT_011fdf6c;
extern NiRefObject* DAT_011fdf70;
extern NiRefObject* DAT_011fdf74;
extern NiRefObject* DAT_011fdf78;
extern NiRefObject* DAT_011fdf7c;
extern NiRefObject* DAT_011fdc34;
extern NiRefObject* DAT_011fdc38;
extern NiRefObject* DAT_011fdc3c;

class FUN_00b78980_shell
{
  public:
    void ShadowLightShader_PresetRenderNormalsPasses_2x();
};
// @fnv 0x00c01020
// src: XBOX_RETAIL_PDB 0x00c01020
// pdb: ShadowLightShader::PresetRenderNormalsPasses_2x | ShadowLightShader_Preset_2x.obj | retail, object-file gap fill, high
// pdb locals: sppass, spstage
void FUN_00b78980_shell::ShadowLightShader_PresetRenderNormalsPasses_2x()
{
    ObjPtr pObj;
    SRPtr sr;

    if (pObj.m_pObject != DAT_011fe780)
    {
        if (pObj.m_pObject)
        {
            if (--pObj.m_pObject->m_64 == 0)
                pObj.m_pObject->FUN_00e80190();
        }
        pObj.m_pObject = DAT_011fe780;
        if (pObj.m_pObject)
            pObj.m_pObject->m_64++;
    }
    if (pObj->GetM18() < 1)
    {
        AssignStageFromPool(sr.m_pObject);
        ConfigureBeamStage(sr.m_pObject, 0, 1, 2, 1);
        pObj->NiD3DPass_SetStage(pObj->m_14, sr.m_pObject);
    }
    pObj->m_5c = DAT_011fdf6c;
    pObj->m_44 = DAT_011fdc34;
    if (pObj->m_30 == 0)
        pObj->m_30 = FUN_00e7f5d0();
    pObj->m_30->SetNodeValue(27, 0, 1);
    if (pObj->m_30 == 0)
        pObj->m_30 = FUN_00e7f5d0();
    pObj->m_30->SetNodeValue(15, 0, 1);
    if (pObj->m_30 == 0)
        pObj->m_30 = FUN_00e7f5d0();
    pObj->m_30->SetNodeValue(7, 1, 1);
    if (pObj->m_30 == 0)
        pObj->m_30 = FUN_00e7f5d0();
    pObj->m_30->SetNodeValue(23, 4, 1);
    if (pObj->m_30 == 0)
        pObj->m_30 = FUN_00e7f5d0();
    pObj->m_30->SetNodeValue(14, 1, 1);
    if (pObj->m_30 == 0)
        pObj->m_30 = FUN_00e7f5d0();
    pObj->m_30->SetNodeValue(168, 15, 1);
    BSBatchPass::vertexEnable[482] = 16384;
    BSBatchPass::pixelEnable[482] = 131072;
    if (pObj.m_pObject != DAT_011fe784)
    {
        if (pObj.m_pObject)
        {
            if (--pObj.m_pObject->m_64 == 0)
                pObj.m_pObject->FUN_00e80190();
        }
        pObj.m_pObject = DAT_011fe784;
        if (pObj.m_pObject)
            pObj.m_pObject->m_64++;
    }
    if (pObj->GetM18() < 1)
    {
        AssignStageFromPool(sr.m_pObject);
        ConfigureBeamStage(sr.m_pObject, 0, 1, 2, 1);
        pObj->NiD3DPass_SetStage(pObj->m_14, sr.m_pObject);
    }
    pObj->m_5c = DAT_011fdf70;
    pObj->m_44 = DAT_011fdc34;
    if (pObj->m_30 == 0)
        pObj->m_30 = FUN_00e7f5d0();
    pObj->m_30->SetNodeValue(27, 0, 1);
    if (pObj->m_30 == 0)
        pObj->m_30 = FUN_00e7f5d0();
    pObj->m_30->SetNodeValue(15, 0, 1);
    if (pObj->m_30 == 0)
        pObj->m_30 = FUN_00e7f5d0();
    pObj->m_30->SetNodeValue(7, 1, 1);
    if (pObj->m_30 == 0)
        pObj->m_30 = FUN_00e7f5d0();
    pObj->m_30->SetNodeValue(23, 4, 1);
    if (pObj->m_30 == 0)
        pObj->m_30 = FUN_00e7f5d0();
    pObj->m_30->SetNodeValue(14, 1, 1);
    if (pObj->m_30 == 0)
        pObj->m_30 = FUN_00e7f5d0();
    pObj->m_30->SetNodeValue(168, 15, 1);
    BSBatchPass::vertexEnable[483] = 34816;
    BSBatchPass::pixelEnable[483] = 131072;
    if (pObj.m_pObject != DAT_011fe788)
    {
        if (pObj.m_pObject)
        {
            if (--pObj.m_pObject->m_64 == 0)
                pObj.m_pObject->FUN_00e80190();
        }
        pObj.m_pObject = DAT_011fe788;
        if (pObj.m_pObject)
            pObj.m_pObject->m_64++;
    }
    if (pObj->GetM18() < 1)
    {
        AssignStageFromPool(sr.m_pObject);
        ConfigureBeamStage(sr.m_pObject, 0, 1, 2, 1);
        pObj->NiD3DPass_SetStage(pObj->m_14, sr.m_pObject);
    }
    pObj->m_5c = DAT_011fdf74;
    pObj->m_44 = DAT_011fdc38;
    if (pObj->m_30 == 0)
        pObj->m_30 = FUN_00e7f5d0();
    pObj->m_30->SetNodeValue(27, 1, 1);
    if (pObj->m_30 == 0)
        pObj->m_30 = FUN_00e7f5d0();
    pObj->m_30->SetNodeValue(19, 5, 1);
    if (pObj->m_30 == 0)
        pObj->m_30 = FUN_00e7f5d0();
    pObj->m_30->SetNodeValue(20, 6, 1);
    if (pObj->m_30 == 0)
        pObj->m_30 = FUN_00e7f5d0();
    pObj->m_30->SetNodeValue(15, 0, 1);
    if (pObj->m_30 == 0)
        pObj->m_30 = FUN_00e7f5d0();
    pObj->m_30->SetNodeValue(7, 1, 1);
    if (pObj->m_30 == 0)
        pObj->m_30 = FUN_00e7f5d0();
    pObj->m_30->SetNodeValue(23, 4, 1);
    if (pObj->m_30 == 0)
        pObj->m_30 = FUN_00e7f5d0();
    pObj->m_30->SetNodeValue(14, 0, 1);
    if (pObj->m_30 == 0)
        pObj->m_30 = FUN_00e7f5d0();
    pObj->m_30->SetNodeValue(168, 15, 1);
    BSBatchPass::vertexEnable[484] = 82944;
    BSBatchPass::pixelEnable[484] = 131072;
    if (pObj.m_pObject != DAT_011fe78c)
    {
        if (pObj.m_pObject)
        {
            if (--pObj.m_pObject->m_64 == 0)
                pObj.m_pObject->FUN_00e80190();
        }
        pObj.m_pObject = DAT_011fe78c;
        if (pObj.m_pObject)
            pObj.m_pObject->m_64++;
    }
    pObj->m_5c = DAT_011fdf78;
    pObj->m_44 = DAT_011fdc3c;
    if (pObj->m_30 == 0)
        pObj->m_30 = FUN_00e7f5d0();
    pObj->m_30->SetNodeValue(27, 0, 1);
    if (pObj->m_30 == 0)
        pObj->m_30 = FUN_00e7f5d0();
    pObj->m_30->SetNodeValue(15, 0, 1);
    if (pObj->m_30 == 0)
        pObj->m_30 = FUN_00e7f5d0();
    pObj->m_30->SetNodeValue(7, 0, 1);
    if (pObj->m_30 == 0)
        pObj->m_30 = FUN_00e7f5d0();
    pObj->m_30->SetNodeValue(14, 0, 1);
    if (pObj->m_30 == 0)
        pObj->m_30 = FUN_00e7f5d0();
    pObj->m_30->SetNodeValue(168, 15, 1);
    BSBatchPass::vertexEnable[485] = 0;
    BSBatchPass::pixelEnable[485] = 0;
    if (pObj.m_pObject != DAT_011fe790)
    {
        if (pObj.m_pObject)
        {
            if (--pObj.m_pObject->m_64 == 0)
                pObj.m_pObject->FUN_00e80190();
        }
        pObj.m_pObject = DAT_011fe790;
        if (pObj.m_pObject)
            pObj.m_pObject->m_64++;
    }
    pObj->m_5c = DAT_011fdf7c;
    pObj->m_44 = DAT_011fdc3c;
    if (pObj->m_30 == 0)
        pObj->m_30 = FUN_00e7f5d0();
    pObj->m_30->SetNodeValue(27, 0, 1);
    if (pObj->m_30 == 0)
        pObj->m_30 = FUN_00e7f5d0();
    pObj->m_30->SetNodeValue(15, 0, 1);
    if (pObj->m_30 == 0)
        pObj->m_30 = FUN_00e7f5d0();
    pObj->m_30->SetNodeValue(7, 0, 1);
    if (pObj->m_30 == 0)
        pObj->m_30 = FUN_00e7f5d0();
    pObj->m_30->SetNodeValue(14, 0, 1);
    if (pObj->m_30 == 0)
        pObj->m_30 = FUN_00e7f5d0();
    pObj->m_30->SetNodeValue(168, 15, 1);
    BSBatchPass::vertexEnable[486] = 2048;
    BSBatchPass::pixelEnable[486] = 0;
}
}  // namespace fnv_00c01020

struct P3_bbb890
{
    float x, y, z;
};
struct M_bbb890
{
    float m[4][4];
};
struct Quad119
{
    float x, y, z, w;
    Quad119& operator*=(float f)
    {
        x *= f;
        y *= f;
        z *= f;
        w *= f;
        return *this;
    }
};
struct Light119
{
    unsigned int unk0;
    unsigned int unk4;
    unsigned int unk8;
    unsigned int unkc;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5c;
    unsigned int unk60;
    unsigned int unk64;
    unsigned int unk68;
    unsigned int unk6c;
    unsigned int unk70;
    unsigned int unk74;
    unsigned int unk78;
    unsigned int unk7c;
    unsigned int unk80;
    unsigned int unk84;
    unsigned int unk88;
    unsigned int unk8c;
    unsigned int unk90;
    unsigned int unk94;
    unsigned int unk98;
    unsigned int unk9c;
    unsigned int unka0;
    unsigned int unka4;
    unsigned int unka8;
    unsigned int unkac;
    unsigned int unkb0;
    unsigned int unkb4;
    unsigned int unkb8;
    unsigned int unkbc;
    unsigned int unkc0;
    unsigned int unkc4;
    unsigned int unkc8;
    unsigned int unkcc;
    unsigned int unkd0;
    unsigned int unkd4;
    unsigned int unkd8;
    unsigned int unkdc;
    unsigned int unke0;
    unsigned int unke4;
    unsigned int unke8;
    unsigned int unkec;
    unsigned int unkf0;
    unsigned char kind;
};
#if defined(_M_IX86)
static_assert(offsetof(BSShaderLightingProperty, fForcedDarkness) == 0x6c, "PC light scale");
static_assert(offsetof(BSShaderProperty, ulFlags) == 0x20, "PC light flags");
static_assert(offsetof(ShadowSceneLight, bPointLight) == 0xf4, "PC point-light flag");
#endif
struct Pass119
{
    unsigned int unk0;
    unsigned short type;
    unsigned short unk6;
    unsigned char unk8;
    unsigned char count;
    unsigned short unka;
    Light119** lights;
};
struct Scale119
{
    unsigned int unk0;
    unsigned int unk4;
    unsigned int unk8;
    unsigned int unkc;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    float scale;
};
struct Scene119
{
    unsigned int unk0;
    unsigned int unk4;
    unsigned int unk8;
    unsigned int unkc;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5c;
    unsigned int unk60;
    unsigned int unk64;
    unsigned int unk68;
    unsigned int unk6c;
    unsigned int unk70;
    unsigned int unk74;
    unsigned int unk78;
    unsigned int unk7c;
    unsigned int unk80;
    unsigned int unk84;
    unsigned int unk88;
    unsigned int unk8c;
    unsigned int unk90;
    unsigned int unk94;
    unsigned int unk98;
    unsigned int unk9c;
    unsigned int unka0;
    unsigned int unka4;
    unsigned int unka8;
    unsigned int unkac;
    unsigned int unkb0;
    unsigned int unkb4;
    unsigned int unkb8;
    unsigned int unkbc;
    unsigned int unkc0;
    unsigned int unkc4;
    unsigned int unkc8;
    unsigned int unkcc;
    unsigned int unkd0;
    unsigned int unkd4;
    unsigned int unkd8;
    unsigned int unkdc;
    unsigned int unke0;
    unsigned int unke4;
    unsigned int unke8;
    unsigned int unkec;
    unsigned int unkf0;
    unsigned int unkf4;
    unsigned int unkf8;
    unsigned int unkfc;
    unsigned int unk100;
    unsigned int unk104;
    unsigned int unk108;
    unsigned int unk10c;
    unsigned int unk110;
    unsigned int unk114;
    unsigned int unk118;
    unsigned int unk11c;
    unsigned int unk120;
    unsigned int unk124;
    unsigned int unk128;
    unsigned int unk12c;
    unsigned int unk130;
    unsigned int unk134;
    unsigned int unk138;
    unsigned int unk13c;
    unsigned int unk140;
    unsigned int unk144;
    unsigned int unk148;
    unsigned int unk14c;
    unsigned int unk150;
    unsigned int unk154;
    unsigned int unk158;
    unsigned int unk15c;
    unsigned int unk160;
    unsigned int unk164;
    unsigned int unk168;
    unsigned int unk16c;
    unsigned int unk170;
    unsigned int unk174;
    unsigned int unk178;
    unsigned int unk17c;
    unsigned int unk180;
    unsigned int unk184;
    unsigned int unk188;
    unsigned int unk18c;
    unsigned int unk190;
    unsigned int unk194;
    unsigned int unk198;
    unsigned int unk19c;
    unsigned int unk1a0;
    unsigned int unk1a4;
    unsigned int unk1a8;
    unsigned int unk1ac;
    unsigned int unk1b0;
    unsigned int unk1b4;
    unsigned int unk1b8;
    unsigned int unk1bc;
    unsigned int unk1c0;
    unsigned int unk1c4;
    unsigned int unk1c8;
    unsigned int unk1cc;
    unsigned int unk1d0;
    unsigned int unk1d4;
    unsigned int unk1d8;
    unsigned int unk1dc;
    unsigned int unk1e0;
    P3_bbb890 position;
};

extern unsigned int DAT_011f91b8;
extern Scene119* DAT_011f91c8;
extern bool DAT_011f941e;
extern Quad119 DAT_011fa170[];
extern float DAT_011fa1f0[];
// 0x00b4f5d0 returns DAT_011f95f0; its +0x154 color is BSShaderAccumulator::kSilhouetteColor.
BSShaderAccumulator* __cdecl BSShaderManager_GetCurrentAccumulator();
void __cdecl UpdateWaterTint(unsigned int, Light119*, float);
P3_bbb890* __stdcall D3DXVec3TransformCoord_00ee6df8(P3_bbb890*, const P3_bbb890*, const M_bbb890*);
P3_bbb890* __stdcall D3DXVec3TransformNormal_00ee6df2(P3_bbb890*, const P3_bbb890*, const M_bbb890*);
P3_bbb890* __stdcall D3DXVec3Normalize_00ee6dec(P3_bbb890*, const P3_bbb890*);
static inline void Scl(P3_bbb890& v, float f)
{
    v.x *= f;
    v.y *= f;
    v.z *= f;
}
static inline Quad119 QMul(const Quad119& v, float f)
{
    Quad119 r = v;
    r *= f;
    return r;
}
// Updates shader light constants for a pass: writes light positions/radii or directions, adjusts diffuse color, and handles the id 0x24b case.
// @fnv 0x00b78a90
// pdb: ShadowLightShader::InitPass | ShadowLightShader.obj | debug, object-file run extension, low
// pdb params: auiCurrentPass
void __stdcall UpdateLightPass(BSShaderLightingProperty* pProperty, Pass119* pass, M_bbb890 matrix, Scale119* scale, unsigned int id,
                               unsigned int world)
{
    const float forcedDarkness = pProperty->fForcedDarkness;
    if (DAT_011f91b8 == 15)
    {
        BSShaderAccumulator* renderer = BSShaderManager_GetCurrentAccumulator();
        unsigned int* color = reinterpret_cast<unsigned int*>(const_cast<unsigned char*>(DAT_011FA0C0));
        color[0] = reinterpret_cast<const unsigned int*>(&renderer->kSilhouetteColor)[0];
        color[1] = reinterpret_cast<const unsigned int*>(&renderer->kSilhouetteColor)[1];
        color[2] = reinterpret_cast<const unsigned int*>(&renderer->kSilhouetteColor)[2];
        color[3] = reinterpret_cast<const unsigned int*>(&renderer->kSilhouetteColor)[3];
        return;
    }
    if (ShadowConstantEnabled(BSBatchPass::vertexConstants[6]))
    {
        if (pass->type >= 16 && pass->type <= 19)
            BSBatchPass::vertexConstants[6]->m_uiRegisterCount = 1;
        else
            BSBatchPass::vertexConstants[6]->m_uiRegisterCount = pass->count;
    }
    if (ShadowConstantEnabled(BSBatchPass::pixelConstants[2]))
        BSBatchPass::pixelConstants[2]->m_uiRegisterCount = pass->count;
    if (ShadowConstantEnabled(BSBatchPass::pixelConstants[7]))
        BSBatchPass::pixelConstants[7]->m_uiRegisterCount = pass->count - 1;
    for (unsigned char i = 0; i < pass->count; ++i)
    {
        if (i >= 10)
            break;
        Light119* light = pass->lights[i];
        UpdateWaterTint(i, light, forcedDarkness);
        unsigned int index = i;
        if (pass->type >= 16 && pass->type <= 19)
        {
            reinterpret_cast<Quad119*>(const_cast<float*>(DAT_011fd9a8))[index] = DAT_011fa170[index];
            reinterpret_cast<Quad119*>(const_cast<float*>(DAT_011fd9a8))[index].w =
                reinterpret_cast<const Quad119*>(DAT_011fa1f0)[index].x;
        }
        else if (light)
        {
            if (light->kind)
            {
                P3_bbb890 position;
                position.x = DAT_011fa170[index].x;
                position.y = DAT_011fa170[index].y;
                position.z = DAT_011fa170[index].z;
                P3_bbb890 sceneOffset = DAT_011f91c8->position;
                position.x = sceneOffset.x + position.x;
                position.y = sceneOffset.y + position.y;
                position.z = sceneOffset.z + position.z;
                P3_bbb890 transformedPos;
                D3DXVec3TransformCoord_00ee6df8(&transformedPos, &position, &matrix);
                float radius = reinterpret_cast<const Quad119*>(DAT_011fa1f0)[index].x;
                if (!world)
                {
                    if (pass->type >= 0x231 && pass->type <= 0x233)
                    {
                        Scl(transformedPos, scale->scale);
                    }
                    else
                        radius /= scale->scale;
                }
                reinterpret_cast<Quad119*>(const_cast<float*>(DAT_011fd9a8))[index].x = transformedPos.x;
                reinterpret_cast<Quad119*>(const_cast<float*>(DAT_011fd9a8))[index].y = transformedPos.y;
                reinterpret_cast<Quad119*>(const_cast<float*>(DAT_011fd9a8))[index].z = transformedPos.z;
                reinterpret_cast<Quad119*>(const_cast<float*>(DAT_011fd9a8))[index].w = radius;
            }
            else
            {
                P3_bbb890 lightDirection;
                lightDirection.x = -reinterpret_cast<const Quad119*>(DAT_011fa1f0)[index].x;
                lightDirection.y = -reinterpret_cast<const Quad119*>(DAT_011fa1f0)[index].y;
                lightDirection.z = -reinterpret_cast<const Quad119*>(DAT_011fa1f0)[index].z;
                P3_bbb890 transformedPos;
                D3DXVec3TransformNormal_00ee6df2(&transformedPos, &lightDirection, &matrix);
                D3DXVec3Normalize_00ee6dec(&lightDirection, &transformedPos);
                reinterpret_cast<Quad119*>(const_cast<float*>(DAT_011fd9a8))[index].x = lightDirection.x;
                reinterpret_cast<Quad119*>(const_cast<float*>(DAT_011fd9a8))[index].y = lightDirection.y;
                reinterpret_cast<Quad119*>(const_cast<float*>(DAT_011fd9a8))[index].z = lightDirection.z;
                reinterpret_cast<Quad119*>(const_cast<float*>(DAT_011fd9a8))[index].w =
                    reinterpret_cast<const Quad119*>(DAT_011fa1f0)[index].w;
            }
        }
    }
    Quad119& diffuseColor = *reinterpret_cast<Quad119*>(const_cast<unsigned char*>(DAT_011FA0D0));
    if (DAT_011f941e && (pProperty->ulFlags[0] & 0x400) && pass->count > 0 && !pass->lights[0]->kind)
    {
        diffuseColor = QMul(diffuseColor, ImageSpaceLighting::lighting);
    }
    if (id == 0x24b)
    {
        // The PC reuses the dead scale argument's stack slot for the list cursor.
        const bool useGray = DAT_011f91b8 == 10;
        void* cursor = nullptr;
        const ShadowSceneLight* light = pProperty->GetFirstActiveLight(cursor);
        if (!light || !light->bPointLight)
        {
            if (useGray)
                diffuseColor = Quad119{0.5f, 0.5f, 0.5f, 1.0f}; // 0x01016248
            else
                memcpy(&diffuseColor, DAT_011FA0C0, sizeof(diffuseColor));
        }
    }
}

namespace fnv_00bfbf60 {
struct StageReturn
{
    char m_acPad00[0x8];
    NiTexture* texture;
    unsigned int m_uiUnk0c;
    char m_acPad10[0x50];
    unsigned int m_uiRefCount;
    void ReturnToPool();
    void DecRefCount()
    {
        --m_uiRefCount;
        if (m_uiRefCount == 0)
            ReturnToPool();
    }
};
void AssignStageFromPool(StageReturn*& rpkStage);
void ConfigureBeamStage(StageReturn* apStage, unsigned int aiStageNum, unsigned int aiAddressValue, unsigned int aiMipFilter,
                        unsigned int abAniso);

struct StagePtr_bfbf60
{
    StageReturn* m_pObject;
    StagePtr_bfbf60() : m_pObject(0)
    {}
    ~StagePtr_bfbf60()
    {
        if (m_pObject != 0)
            m_pObject->DecRefCount();
    }
};

extern NiD3DVertexShader* DAT_011fdf24;
extern NiD3DVertexShader* DAT_011fdf28;
extern NiD3DVertexShader* DAT_011fdf2c;
extern NiD3DPixelShader* DAT_011fdbec;
extern NiD3DPixelShader* DAT_011fdbf0;
extern NiD3DPixelShader* DAT_011fdbf4;

// For each of four global passes, fills missing stages, assigns shader programs, sets render states and writes per-pass constants.
// @fnv 0x00bfbf60
// src: COMMUNITY 0x00bfbf60
// pdb: ShadowLightShader::PresetEnvMapPasses_2x | ShadowLightShader_Preset_2x.obj | retail, upstream name already matches, high
// pdb locals: sppass, spstage
void ShadowLightShader_PresetEnvMapPasses_2x()
{
    NiPointer<NiD3DPass> spRenderPass;
    StagePtr_bfbf60 spStage;

    spRenderPass = BSBatchPass::shadowPasses[584];
    unsigned int uiStageCount = spRenderPass->m_uiStageCount;
    if (uiStageCount < 4)
    {
        AssignStageFromPool(spStage.m_pObject);
        ConfigureBeamStage(spStage.m_pObject, 0, 1, 2, 1);
        spRenderPass->NiD3DPass_SetStage(spRenderPass->m_uiCurrentStage, reinterpret_cast<::BeamStage*>(spStage.m_pObject));
        AssignStageFromPool(spStage.m_pObject);
        ConfigureBeamStage(spStage.m_pObject, 1, 1, 2, 1);
        spRenderPass->NiD3DPass_SetStage(spRenderPass->m_uiCurrentStage, reinterpret_cast<::BeamStage*>(spStage.m_pObject));
        AssignStageFromPool(spStage.m_pObject);
        ConfigureBeamStage(spStage.m_pObject, 2, 1, 2, 1);
        spRenderPass->NiD3DPass_SetStage(spRenderPass->m_uiCurrentStage, reinterpret_cast<::BeamStage*>(spStage.m_pObject));
        AssignStageFromPool(spStage.m_pObject);
        ConfigureBeamStage(spStage.m_pObject, 3, 1, 2, 1);
        spRenderPass->NiD3DPass_SetStage(spRenderPass->m_uiCurrentStage, reinterpret_cast<::BeamStage*>(spStage.m_pObject));
    }
    spRenderPass->m_spVertexShader = DAT_011fdf24;
    spRenderPass->m_spPixelShader = DAT_011fdbec;
    spRenderPass->GetRenderStateGroup()->SetRenderState(0x1b, 1, true);
    spRenderPass->GetRenderStateGroup()->SetRenderState(0x13, 2, true);
    spRenderPass->GetRenderStateGroup()->SetRenderState(0x14, 2, true);
    spRenderPass->GetRenderStateGroup()->SetRenderState(0xf, 0, true);
    spRenderPass->GetRenderStateGroup()->SetRenderState(7, 1, true);
    spRenderPass->GetRenderStateGroup()->SetRenderState(0x17, 3, true);
    spRenderPass->GetRenderStateGroup()->SetRenderState(0xe, 0, true);
    BSBatchPass::vertexEnable[584] = 0x704;
    BSBatchPass::pixelEnable[584] = 0x24;

    spRenderPass = BSBatchPass::shadowPasses[585];
    if (spRenderPass->m_uiStageCount < 4)
    {
        AssignStageFromPool(spStage.m_pObject);
        ConfigureBeamStage(spStage.m_pObject, 0, 1, 2, 1);
        spRenderPass->NiD3DPass_SetStage(spRenderPass->m_uiCurrentStage, reinterpret_cast<::BeamStage*>(spStage.m_pObject));
        AssignStageFromPool(spStage.m_pObject);
        ConfigureBeamStage(spStage.m_pObject, 1, 1, 2, 1);
        spRenderPass->NiD3DPass_SetStage(spRenderPass->m_uiCurrentStage, reinterpret_cast<::BeamStage*>(spStage.m_pObject));
        AssignStageFromPool(spStage.m_pObject);
        ConfigureBeamStage(spStage.m_pObject, 2, 1, 2, 1);
        spRenderPass->NiD3DPass_SetStage(spRenderPass->m_uiCurrentStage, reinterpret_cast<::BeamStage*>(spStage.m_pObject));
        AssignStageFromPool(spStage.m_pObject);
        ConfigureBeamStage(spStage.m_pObject, 3, 1, 2, 1);
        spRenderPass->NiD3DPass_SetStage(spRenderPass->m_uiCurrentStage, reinterpret_cast<::BeamStage*>(spStage.m_pObject));
    }
    spRenderPass->m_spVertexShader = DAT_011fdf28;
    spRenderPass->m_spPixelShader = DAT_011fdbec;
    spRenderPass->GetRenderStateGroup()->SetRenderState(0x1b, 1, true);
    spRenderPass->GetRenderStateGroup()->SetRenderState(0x13, 2, true);
    spRenderPass->GetRenderStateGroup()->SetRenderState(0x14, 2, true);
    spRenderPass->GetRenderStateGroup()->SetRenderState(0xf, 0, true);
    spRenderPass->GetRenderStateGroup()->SetRenderState(7, 1, true);
    spRenderPass->GetRenderStateGroup()->SetRenderState(0x17, 3, true);
    spRenderPass->GetRenderStateGroup()->SetRenderState(0xe, 0, true);
    BSBatchPass::vertexEnable[585] = 0x2f00;
    BSBatchPass::pixelEnable[585] = 0x24;

    spRenderPass = BSBatchPass::shadowPasses[586];
    if (spRenderPass->m_uiStageCount < 4)
    {
        AssignStageFromPool(spStage.m_pObject);
        ConfigureBeamStage(spStage.m_pObject, 0, 1, 2, 1);
        spRenderPass->NiD3DPass_SetStage(spRenderPass->m_uiCurrentStage, reinterpret_cast<::BeamStage*>(spStage.m_pObject));
        AssignStageFromPool(spStage.m_pObject);
        ConfigureBeamStage(spStage.m_pObject, 1, 1, 2, 1);
        spRenderPass->NiD3DPass_SetStage(spRenderPass->m_uiCurrentStage, reinterpret_cast<::BeamStage*>(spStage.m_pObject));
        AssignStageFromPool(spStage.m_pObject);
        ConfigureBeamStage(spStage.m_pObject, 2, 1, 2, 1);
        spRenderPass->NiD3DPass_SetStage(spRenderPass->m_uiCurrentStage, reinterpret_cast<::BeamStage*>(spStage.m_pObject));
        AssignStageFromPool(spStage.m_pObject);
        ConfigureBeamStage(spStage.m_pObject, 3, 1, 2, 1);
        spRenderPass->NiD3DPass_SetStage(spRenderPass->m_uiCurrentStage, reinterpret_cast<::BeamStage*>(spStage.m_pObject));
    }
    spRenderPass->m_spVertexShader = DAT_011fdf24;
    spRenderPass->m_spPixelShader = DAT_011fdbf0;
    spRenderPass->GetRenderStateGroup()->SetRenderState(0x1b, 1, true);
    spRenderPass->GetRenderStateGroup()->SetRenderState(0x13, 2, true);
    spRenderPass->GetRenderStateGroup()->SetRenderState(0x14, 2, true);
    spRenderPass->GetRenderStateGroup()->SetRenderState(0xf, 0, true);
    spRenderPass->GetRenderStateGroup()->SetRenderState(7, 1, true);
    spRenderPass->GetRenderStateGroup()->SetRenderState(0x17, 3, true);
    spRenderPass->GetRenderStateGroup()->SetRenderState(0xe, 0, true);
    BSBatchPass::vertexEnable[586] = 0x704;
    BSBatchPass::pixelEnable[586] = 0x24;

    spRenderPass = BSBatchPass::shadowPasses[587];
    if (spRenderPass->m_uiStageCount < 2)
    {
        AssignStageFromPool(spStage.m_pObject);
        ConfigureBeamStage(spStage.m_pObject, 0, 1, 2, 1);
        spRenderPass->NiD3DPass_SetStage(spRenderPass->m_uiCurrentStage, reinterpret_cast<::BeamStage*>(spStage.m_pObject));
        AssignStageFromPool(spStage.m_pObject);
        ConfigureBeamStage(spStage.m_pObject, 1, 1, 2, 1);
        spStage.m_pObject->texture = ::DAT_011f9544.m_pObject;
        spStage.m_pObject->m_uiUnk0c = 1;
        spRenderPass->NiD3DPass_SetStage(spRenderPass->m_uiCurrentStage, reinterpret_cast<::BeamStage*>(spStage.m_pObject));
    }
    spRenderPass->m_spVertexShader = DAT_011fdf2c;
    spRenderPass->m_spPixelShader = DAT_011fdbf4;
    spRenderPass->GetRenderStateGroup()->SetRenderState(0x1b, 1, true);
    spRenderPass->GetRenderStateGroup()->SetRenderState(0x13, 2, true);
    spRenderPass->GetRenderStateGroup()->SetRenderState(0x14, 2, true);
    spRenderPass->GetRenderStateGroup()->SetRenderState(0xf, 0, true);
    spRenderPass->GetRenderStateGroup()->SetRenderState(7, 1, true);
    spRenderPass->GetRenderStateGroup()->SetRenderState(0x17, 3, true);
    spRenderPass->GetRenderStateGroup()->SetRenderState(0xe, 0, true);
    BSBatchPass::vertexEnable[587] = 0x40704;
    BSBatchPass::pixelEnable[587] = 0x2c;
}
}  // namespace fnv_00bfbf60

namespace fnv_00c01c20 {
class FNVConfigMap
{
  public:
    void SetNodeValue(unsigned int id, unsigned int value, unsigned int enabled);
};
FNVConfigMap* __cdecl FUN_00e7f5d0();
struct FNVConfigObject
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    FNVConfigMap* m_pConfig;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    NiPointer<NiD3DShaderConstantMap> m_spAlpha;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    NiPointer<NiD3DShaderConstantMap> m_spBeta;
    unsigned int unk60;
    unsigned int m_uiReferences;
    void FUN_00e80190();
    void IncRefCount()
    {
        ++m_uiReferences;
    }
    void DecRefCount()
    {
        if (--m_uiReferences == 0)
            FUN_00e80190();
    }
};
extern NiPointer<FNVConfigObject> DAT_011fe7a0;
extern NiPointer<FNVConfigObject> DAT_011fe7a4;
extern NiD3DShaderConstantMap* DAT_011fdf8c;
extern NiD3DShaderConstantMap* DAT_011fdf90;
extern NiD3DShaderConstantMap* DAT_011fdc44;
extern const float DAT_01200458;

// Assigns shader constant maps and config values to two FNVConfigObject instances and sets four global constants.
// @fnv 0x00c01c20
// src: XBOX_RETAIL_PDB 0x00c01c20
// pdb: ShadowLightShader::PresetVelocityPasses_2x | ShadowLightShader_Preset_2x.obj | retail, object-file gap fill, high
// pdb locals: sppass, spstage
void __cdecl ShadowLightShader_PresetVelocityPasses_2x()
{
    NiPointer<FNVConfigObject> p;
    NiPointer<FNVConfigObject> unused;
    p = DAT_011fe7a0;
    p->m_spBeta = DAT_011fdf8c;
    p->m_spAlpha = DAT_011fdc44;
    if (!p->m_pConfig)
        p->m_pConfig = FUN_00e7f5d0();
    p->m_pConfig->SetNodeValue(27, 0, 1);
    if (!p->m_pConfig)
        p->m_pConfig = FUN_00e7f5d0();
    p->m_pConfig->SetNodeValue(15, 0, 1);
    if (!p->m_pConfig)
        p->m_pConfig = FUN_00e7f5d0();
    p->m_pConfig->SetNodeValue(7, 1, 1);
    if (!p->m_pConfig)
        p->m_pConfig = FUN_00e7f5d0();
    p->m_pConfig->SetNodeValue(23, 4, 1);
    if (!p->m_pConfig)
        p->m_pConfig = FUN_00e7f5d0();
    p->m_pConfig->SetNodeValue(14, 1, 1);
    union FNVBits
    {
        float f;
        unsigned int u;
    } floatBits;
    floatBits.f = DAT_01200458;
    if (!p->m_pConfig)
        p->m_pConfig = FUN_00e7f5d0();
    p->m_pConfig->SetNodeValue(195, floatBits.u, 1);
    if (!p->m_pConfig)
        p->m_pConfig = FUN_00e7f5d0();
    p->m_pConfig->SetNodeValue(22, 1, 1);
    BSBatchPass::vertexEnable[490] = 0x384000;
    BSBatchPass::pixelEnable[490] = 0;
    p = DAT_011fe7a4;
    {
        p->m_spBeta = DAT_011fdf90;
        p->m_spAlpha = DAT_011fdc44;
        if (!p->m_pConfig)
            p->m_pConfig = FUN_00e7f5d0();
        p->m_pConfig->SetNodeValue(27, 0, 1);
        if (!p->m_pConfig)
            p->m_pConfig = FUN_00e7f5d0();
        p->m_pConfig->SetNodeValue(15, 0, 1);
        if (!p->m_pConfig)
            p->m_pConfig = FUN_00e7f5d0();
        p->m_pConfig->SetNodeValue(7, 1, 1);
        if (!p->m_pConfig)
            p->m_pConfig = FUN_00e7f5d0();
        p->m_pConfig->SetNodeValue(23, 4, 1);
        if (!p->m_pConfig)
            p->m_pConfig = FUN_00e7f5d0();
        p->m_pConfig->SetNodeValue(14, 1, 1);
        union FNVBits
        {
            float f;
            unsigned int u;
        } floatBits;
        floatBits.f = DAT_01200458;
        if (!p->m_pConfig)
            p->m_pConfig = FUN_00e7f5d0();
        p->m_pConfig->SetNodeValue(195, floatBits.u, 1);
        if (!p->m_pConfig)
            p->m_pConfig = FUN_00e7f5d0();
        p->m_pConfig->SetNodeValue(22, 1, 1);
    }
    BSBatchPass::vertexEnable[491] = 0x389800;
    BSBatchPass::pixelEnable[491] = 0;
}
}  // namespace fnv_00c01c20

namespace fnv_00c01f60 {





class StageReturn
{
  public:
    int unk00;
    void ReturnToPool();
};

class DummyStage
{
  public:
    StageReturn* m_pObject;
    DummyStage() : m_pObject(0)
    {}
    __forceinline ~DummyStage()
    {
        if (m_pObject)
        {
            m_pObject->ReturnToPool();
        }
    }
};


extern NiD3DVertexShader* DAT_011fdfac;
extern NiD3DVertexShader* DAT_011fdfb0;
extern NiD3DVertexShader* DAT_011fdfb4;

extern NiD3DPixelShader* DAT_011fdc64;
extern NiD3DPixelShader* DAT_011fdc68;



// @fnv 0x00c01f60
// src: COMMUNITY 0x00c01f60
// pdb: ShadowLightShader::PresetLocalMapPasses_2x | ShadowLightShader_Preset_2x.obj | retail, upstream name already matches, high
// pdb locals: sppass, spstage
void ShadowLightShader_PresetLocalMapPasses_2x()
{
    NiPointer<NiD3DPass> spRenderPass;
    DummyStage spStage;

    spRenderPass = BSBatchPass::shadowPasses[492];
    spRenderPass->m_spVertexShader = DAT_011fdfac;
    spRenderPass->m_spPixelShader = DAT_011fdc64;
    spRenderPass->GetRenderStateGroup()->SetRenderState(0x1b, 0, true);
    spRenderPass->GetRenderStateGroup()->SetRenderState(0xf, 0, true);
    spRenderPass->GetRenderStateGroup()->SetRenderState(7, 1, true);
    spRenderPass->GetRenderStateGroup()->SetRenderState(0x17, 4, true);
    spRenderPass->GetRenderStateGroup()->SetRenderState(0xe, 1, true);
    BSBatchPass::vertexEnable[492] = 0x4000;
    BSBatchPass::pixelEnable[492] = 0;

    spRenderPass = BSBatchPass::shadowPasses[493];
    spRenderPass->m_spVertexShader = DAT_011fdfb0;
    spRenderPass->m_spPixelShader = DAT_011fdc64;
    spRenderPass->GetRenderStateGroup()->SetRenderState(0x1b, 0, true);
    spRenderPass->GetRenderStateGroup()->SetRenderState(0xf, 0, true);
    spRenderPass->GetRenderStateGroup()->SetRenderState(7, 1, true);
    spRenderPass->GetRenderStateGroup()->SetRenderState(0x17, 4, true);
    spRenderPass->GetRenderStateGroup()->SetRenderState(0xe, 1, true);
    BSBatchPass::vertexEnable[493] = 0x8800;
    BSBatchPass::pixelEnable[493] = 0;

    spRenderPass = BSBatchPass::shadowPasses[494];
    spRenderPass->m_spVertexShader = DAT_011fdfb4;
    spRenderPass->m_spPixelShader = DAT_011fdc68;
    spRenderPass->GetRenderStateGroup()->SetRenderState(0x1b, 0, true);
    spRenderPass->GetRenderStateGroup()->SetRenderState(0xf, 0, true);
    spRenderPass->GetRenderStateGroup()->SetRenderState(7, 1, true);
    spRenderPass->GetRenderStateGroup()->SetRenderState(0x17, 8, true);
    spRenderPass->GetRenderStateGroup()->SetRenderState(0xe, 1, true);
    BSBatchPass::vertexEnable[494] = 0;
    BSBatchPass::pixelEnable[494] = 0;
}
}  // namespace fnv_00c01f60

// @fnv 0x00b7a2c0
// pdb: ShadowLightShader::SetupBoneMatrices. This PC shader can also
// enter through map equality, independently of the current pass.
unsigned int ShadowLightShader::SetupBoneMatrices(NiGeometry*, const NiSkinInstance* skin,
    const NiSkinPartition::Partition* partition, NiGeometryBufferData*, const NiPropertyState*,
    const NiDynamicEffectState*, const NiTransform& world, const NiBound&)
{
    const auto& bone = BSBatchPass::vertexConstants[10];
    if ((partition && m_uiCurrentPass == 0 && bone.m_pObject && ShadowConstantEnabled(bone)) ||
        m_spSecondShaderConstantMap.m_pObject == spTexEffectVConstantMap.m_pObject)
    {
        static_cast<NiDX9Renderer*>(::DAT_011f9508)->CalculateBoneMatrices(
            const_cast<NiSkinInstance*>(skin), world, false, 3, true);
        auto* map = spTexEffectVConstantMap.m_pObject;
        auto* shader = ::DAT_0126f74c->m_spVertexShader.m_pObject;
        auto* matrices = skin->m_pBoneMatrices;
        const unsigned count = partition->m_usBones;
        auto* order = partition->m_pusBones;
        // Only the string is consumed by GetEntry. The four earlier
        // pushes belong to the following SetShaderConstantArray call.
        auto* entry = m_spSecondShaderConstantMap.m_pObject == map
            ? GetConstantMapEntry(map, "BoneMatrix3") : bone.m_pObject;
        shader->SetShaderConstantArray(entry, matrices, count, 3, order);
    }
    return 0;
}

namespace fnv_00beac70 {
struct StageReturn : public NiMemObject
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
    int unk50;
    int unk54;
    int unk58;
    int unk5C;
    int m_uiRefCount;
    void ReturnToPool();
    void DecRefCount()
    {
        if (--m_uiRefCount == 0)
        {
            ReturnToPool();
        }
    }
};

class StageReturnHolder
{
  public:
    StageReturn* m_pObject;
    StageReturnHolder() : m_pObject(0)
    {}
    ~StageReturnHolder()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }
};

class PassSubObject
{
  public:
    void SetNodeValue(unsigned int a, unsigned int b, unsigned int c);
};

class Pass : public NiMemObject
{
  public:
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    void* unk14;
    unsigned int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    PassSubObject* unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    NiPointer<NiD3DShaderConstantMap> unk44;
    int unk48;
    int unk4C;
    int unk50;
    int unk54;
    int unk58;
    NiPointer<NiD3DShaderConstantMap> unk5c;
    int unk60;
    unsigned int m_uiRefCount;

    void NiD3DPass_SetStage(void* a, StageReturn* b);
    void Release();
};

class PassPointer
{
  public:
    Pass* m_pObject;
    PassPointer() : m_pObject(0)
    {}
    ~PassPointer()
    {
        if (m_pObject)
        {
            if (--m_pObject->m_uiRefCount == 0)
            {
                m_pObject->Release();
            }
        }
    }
    PassPointer& operator=(const PassPointer& other)
    {
        if (m_pObject != other.m_pObject)
        {
            if (m_pObject)
            {
                if (--m_pObject->m_uiRefCount == 0)
                {
                    m_pObject->Release();
                }
            }
            m_pObject = other.m_pObject;
            if (m_pObject)
            {
                ++m_pObject->m_uiRefCount;
            }
        }
        return *this;
    }
    operator Pass*() const
    {
        return m_pObject;
    }
    Pass* operator->() const
    {
        return m_pObject;
    }
};

extern PassPointer DAT_011fe930;
extern PassPointer DAT_011fe934;
extern NiD3DShaderConstantMap* DAT_011fde00;
extern NiD3DShaderConstantMap* DAT_011fde58;
extern NiD3DShaderConstantMap* DAT_011fdb00;

extern void AssignStageFromPool(StageReturn*&);
extern int ConfigureBeamStage(void*, int, int, int, int);
extern PassSubObject* FUN_00e7f5d0();

// Configures two beam render passes by assigning stages, setting shader constant maps, and updating sub-object node values.
// @fnv 0x00beac70
// pdb: ShadowLightShader::PresetTextureEffectPasses_1x | ShadowLightShader_Preset_1x.obj | debug, object-file gap fill, medium
// pdb locals: sppass, spstage
void ConfigureBeamPasses()
{
    PassPointer spRenderPass;
    StageReturnHolder stageReturn;

    spRenderPass = DAT_011fe930;

    unsigned int type = spRenderPass->unk18;
    if (type < 2)
    {
        AssignStageFromPool(stageReturn.m_pObject);
        ConfigureBeamStage(stageReturn.m_pObject, 0, 1, 2, 1);
        spRenderPass->NiD3DPass_SetStage(spRenderPass->unk14, stageReturn.m_pObject);
        AssignStageFromPool(stageReturn.m_pObject);
        ConfigureBeamStage(stageReturn.m_pObject, 1, 1, 2, 1);
        spRenderPass->NiD3DPass_SetStage(spRenderPass->unk14, stageReturn.m_pObject);
    }

    spRenderPass->unk5c = DAT_011fde00;
    spRenderPass->unk44 = DAT_011fdb00;

    if (!spRenderPass->unk30)
    {
        spRenderPass->unk30 = FUN_00e7f5d0();
    }
    spRenderPass->unk30->SetNodeValue(0x1b, 1, 1);

    if (!spRenderPass->unk30)
    {
        spRenderPass->unk30 = FUN_00e7f5d0();
    }
    spRenderPass->unk30->SetNodeValue(0x13, 5, 1);

    if (!spRenderPass->unk30)
    {
        spRenderPass->unk30 = FUN_00e7f5d0();
    }
    spRenderPass->unk30->SetNodeValue(0x14, 6, 1);

    if (!spRenderPass->unk30)
    {
        spRenderPass->unk30 = FUN_00e7f5d0();
    }
    spRenderPass->unk30->SetNodeValue(0xf, 0, 1);

    if (!spRenderPass->unk30)
    {
        spRenderPass->unk30 = FUN_00e7f5d0();
    }
    spRenderPass->unk30->SetNodeValue(7, 1, 1);

    if (!spRenderPass->unk30)
    {
        spRenderPass->unk30 = FUN_00e7f5d0();
    }
    spRenderPass->unk30->SetNodeValue(0x17, 3, 1);

    if (!spRenderPass->unk30)
    {
        spRenderPass->unk30 = FUN_00e7f5d0();
    }
    spRenderPass->unk30->SetNodeValue(0xe, 0, 1);

    BSBatchPass::vertexEnable[590] = 0;
    BSBatchPass::pixelEnable[590] = 0;

    spRenderPass = DAT_011fe934;

    if (spRenderPass->unk18 < 2)
    {
        AssignStageFromPool(stageReturn.m_pObject);
        ConfigureBeamStage(stageReturn.m_pObject, 0, 1, 2, 1);
        spRenderPass->NiD3DPass_SetStage(spRenderPass->unk14, stageReturn.m_pObject);
        AssignStageFromPool(stageReturn.m_pObject);
        ConfigureBeamStage(stageReturn.m_pObject, 1, 1, 2, 1);
        spRenderPass->NiD3DPass_SetStage(spRenderPass->unk14, stageReturn.m_pObject);
    }

    spRenderPass->unk5c = DAT_011fde58;
    spRenderPass->unk44 = DAT_011fdb00;

    if (!spRenderPass->unk30)
    {
        spRenderPass->unk30 = FUN_00e7f5d0();
    }
    spRenderPass->unk30->SetNodeValue(0x1b, 1, 1);

    if (!spRenderPass->unk30)
    {
        spRenderPass->unk30 = FUN_00e7f5d0();
    }
    spRenderPass->unk30->SetNodeValue(0x13, 5, 1);

    if (!spRenderPass->unk30)
    {
        spRenderPass->unk30 = FUN_00e7f5d0();
    }
    spRenderPass->unk30->SetNodeValue(0x14, 6, 1);

    if (!spRenderPass->unk30)
    {
        spRenderPass->unk30 = FUN_00e7f5d0();
    }
    spRenderPass->unk30->SetNodeValue(0xf, 0, 1);

    if (!spRenderPass->unk30)
    {
        spRenderPass->unk30 = FUN_00e7f5d0();
    }
    spRenderPass->unk30->SetNodeValue(7, 1, 1);

    if (!spRenderPass->unk30)
    {
        spRenderPass->unk30 = FUN_00e7f5d0();
    }
    spRenderPass->unk30->SetNodeValue(0x17, 3, 1);

    if (!spRenderPass->unk30)
    {
        spRenderPass->unk30 = FUN_00e7f5d0();
    }
    spRenderPass->unk30->SetNodeValue(0xe, 0, 1);

    BSBatchPass::vertexEnable[591] = 0;
    BSBatchPass::pixelEnable[591] = 0;
}
}  // namespace fnv_00beac70


// @fnv 0x00bfc860
// src: XBOX_RETAIL_PDB 0x00bfc860
// pdb: ShadowLightShader::PresetLandscape_2x | ShadowLightShader_Preset_2x.obj | retail, object-file gap fill, high
// pdb locals: sppass, spstage, i
void __cdecl ShadowLightShader_PresetLandscape_2x()
{
    using namespace BSBatchPass;
    constexpr unsigned Keep = ~0u;
    struct Preset
    {
        unsigned slot, vs, ps, gate, maskSlot;
        unsigned enableVS, enablePS, disableVS, disablePS;
    };
    // The second visit to pass 548 writes the masks for 550 (00BFFF36).
    static constexpr Preset presets[] = {
        {147, 131, 128,   2, 147,    0x80,     0xc,    0x80,     0x4},
        {498, 132, 129,   2, 498,    0x80,     0xc,    0x80,     0x4},
        {560, 133, 130,   2, 560, 0x400380,     0xc,    0x80,   0x304},
        {497, 134, 131,   2, 497,     0x0,     0x8,    Keep,    Keep},
        {500, 134, 132,   2, 500,     0x0,     0x8,    Keep,    Keep},
        {495, 135, 133,   2, 495,    0x80,     0x8,    Keep,     0x0},
        {501, 136, 134,   2, 501,    0x80,    0x1c,    Keep,     0x0},
        {148, 106, 108,   4, 148,    0xf0,     0xc,    0xe0,     0x4},
        {503, 153, 140,  14, 503,   0x300,    0xac,   0x300,    0x84},
        {505, 153, 142,  14, 505,   0x300,    0xac,   0x300,    0x84},
        {504, 154, 141,  16, 504,   0x370,    0xac,   0x360,    0x84},
        {506, 154, 143,  16, 506,   0x370,    0xac,   0x360,    0x84},
        {507, 153, 144,  14, 507,   0x300,   0xfac,   0x300,    0x84},
        {509, 153, 146,  14, 509,   0x300,   0xfac,   0x300,    0x84},
        {508, 154, 145,  16, 508,   0x370,   0x7ac,   0x360,    0x84},
        {510, 154, 147,  16, 510,   0x370,   0x7ac,   0x360,    0x84},
        {511, 153, 148,  14, 511,   0x300,    0xac,   0x300,    0x84},
        {513, 153, 150,  14, 513,   0x300,    0xac,   0x300,    0x84},
        {512, 154, 149,  16, 512,   0x370,    0xac,   0x360,    0x84},
        {514, 154, 151,  16, 514,   0x370,    0xac,   0x360,    0x84},
        {515, 153, 152,  14, 515,   0x300,   0xfac,   0x300,    0x84},
        {517, 153, 154,  14, 517,   0x300,   0xfac,   0x300,    0x84},
        {516, 154, 153,  16, 516,   0x370,   0x7ac,   0x360,    0x84},
        {518, 154, 155,  16, 518,   0x370,   0x7ac,   0x360,    0x84},
        {519, 153, 156,  14, 519,   0x300,    0xac,   0x300,    0x84},
        {521, 153, 158,  14, 521,   0x300,    0xac,   0x300,    0x84},
        {520, 154, 157,  16, 520,   0x370,    0xac,   0x360,    0x84},
        {522, 154, 159,  16, 522,   0x370,    0xac,   0x360,    0x84},
        {523, 153, 160,  14, 523,   0x300,   0xfac,   0x300,    0x84},
        {525, 153, 162,  14, 525,   0x300,   0xfac,   0x300,    0x84},
        {524, 154, 161,  16, 524,   0x370,   0x7ac,   0x360,    0x84},
        {526, 154, 163,  16, 526,   0x370,   0x7ac,   0x360,    0x84},
        {527, 153, 164,  14, 527,   0x300,    0xac,   0x300,    0x84},
        {529, 153, 166,  14, 529,   0x300,    0xac,   0x300,    0x84},
        {528, 154, 165,  16, 528,   0x370,    0xac,   0x360,    0x84},
        {530, 154, 167,  16, 530,   0x370,    0xac,   0x360,    0x84},
        {531, 153, 168,  14, 531,   0x300,   0xfac,   0x300,    0x84},
        {533, 153, 170,  14, 533,   0x300,   0xfac,   0x300,    0x84},
        {532, 154, 169,  16, 532,   0x370,   0x7ac,   0x360,    0x84},
        {534, 154, 171,  16, 534,   0x370,   0x7ac,   0x360,    0x84},
        {535, 153, 172,  14, 535,   0x300,    0xac,   0x300,    0x84},
        {537, 153, 174,  14, 537,   0x300,    0xac,   0x300,    0x84},
        {536, 154, 173,  16, 536,   0x370,    0xac,   0x360,    0x84},
        {538, 154, 175,  16, 538,   0x370,    0xac,   0x360,    0x84},
        {539, 153, 176,  14, 539,   0x300,   0xfac,   0x300,    0x84},
        {541, 153, 178,  14, 541,   0x300,   0xfac,   0x300,    0x84},
        {540, 154, 177,  16, 540,   0x370,   0x7ac,   0x360,    0x84},
        {542, 154, 179,  16, 542,   0x370,   0x7ac,   0x360,    0x84},
        {543, 153, 180,  14, 543,   0x300,    0xac,   0x300,    0x84},
        {545, 153, 182,  14, 545,   0x300,    0xac,   0x300,    0x84},
        {544, 154, 181,  16, 544,   0x370,    0xac,   0x360,    0x84},
        {546, 154, 183,  16, 546,   0x370,    0xac,   0x360,    0x84},
        {547, 153, 184,  14, 547,   0x300,   0xfac,   0x300,    0x84},
        {549, 153, 186,  14, 549,   0x300,   0xfac,   0x300,    0x84},
        {548, 154, 185,  16, 548,   0x370,   0x7ac,   0x360,    0x84},
        {548, 154, 187,  16, 550,   0x370,   0x7ac,   0x360,    0x84},
        {551, 153, 188,  14, 551,   0x300,    0xac,   0x300,    0x84},
        {553, 153, 190,  14, 553,   0x300,    0xac,   0x300,    0x84},
        {552, 154, 189,  16, 552,   0x370,    0xac,   0x360,    0x84},
        {554, 154, 191,  16, 554,   0x370,    0xac,   0x360,    0x84},
        {555, 153, 192,  14, 555,   0x300,   0xfac,   0x300,    0x84},
        {557, 153, 194,  14, 557,   0x300,   0xfac,   0x300,    0x84},
        {556, 154, 193,  16, 556,   0x370,   0x7ac,   0x360,    0x84},
        {558, 154, 195,  16, 558,   0x370,   0x7ac,   0x360,    0x84},
        {559, 153, 196,   0, 559,   0x300,     0x4,   0x300,     0x4},
        {499, 107, 109,   4, 499,    0xf0,     0xc,    0xe0,     0x4},
        {496, 108, 110,   3, 496,    0x80,     0xc,    Keep,     0x4},
        {502, 111, 113,   3, 502,    0x80,    0x1c,    Keep,     0x0},
    };

    NiPointer<NiD3DPass> pass;
    NiPointer<StageReturn> stage;
    for (const auto& row : presets)
    {
        const auto slot = row.slot;
        pass = shadowPasses[slot];
        if (row.gate && pass->GetStageCount() < row.gate)
        {
            // 560 checks for two existing stages but appends three when short.
            const unsigned count = slot == 560 ? 3 : row.gate;
            for (unsigned i = 0; i < count; ++i)
            {
                AssignStageFromPool(stage.m_pObject);
                const bool clamp = (row.gate == 4 && i == 3) || (row.gate == 3 && i == 2);
                ConfigureBeamStage(stage.m_pObject, i, clamp ? 3 : 1, clamp ? 0 : 2, true);
                if (slot == 560)
                {
                    if (i == 2)
                    {
                        stage->m_pkTexture = BSShaderLevels::useNoiseMap
                            ? ::DAT_011f953c.m_pObject : ::DAT_011f9540.m_pObject;
                        stage->m_uiTextureFormat = 1;
                    }
                    stage->ApplyPairToState(i == 2 ? 3 : 0);
                }
                else if (row.gate == 3 && i == 2)
                {
                    stage->m_pkTexture = ::DAT_011f9534.m_pObject;
                    stage->m_uiTextureFormat = 1;
                }
                pass->AppendStage(stage.m_pObject);
            }
        }
        pass->SetVertexShader(shadowVertexShaders[row.vs].m_pObject);
        pass->SetPixelShader(shadowPixelShaders[row.ps].m_pObject);
        if (row.gate < 14)
        {
            const bool opaque = slot == 147 || slot == 148 || slot == 559;
            if (slot != 497 && slot != 495 && slot != 496)
                pass->SetRenderState(27, !opaque, true);
            if (!opaque)
            {
                pass->SetRenderState(19, 5, true);
                pass->SetRenderState(20, slot == 498 || slot == 560 || slot == 499 ? 6 : 2, true);
            }
            const bool test = !opaque && slot != 496;
            pass->SetRenderState(15, test, true);
            if (test)
            {
                pass->SetRenderState(25, 5, true);
                pass->SetRenderState(24, 0, true);
            }
            pass->SetRenderState(7, 1, true);
            pass->SetRenderState(23, 4, true);
            pass->SetRenderState(14, opaque, true);
        }
        const auto mask = row.maskSlot;
        if (slot == 496)
            pixelEnable[mask] = row.enablePS;
        vertexEnable[mask] = row.enableVS;
        if (slot != 496)
            pixelEnable[mask] = row.enablePS;
        if (row.disableVS != Keep)
            vertexDisable[mask] = row.disableVS;
        if (row.disablePS != Keep)
            pixelDisable[mask] = row.disablePS;
    }
}

class ObjectArray : public NiTObjectArray<NiPointer<NiRefObject> >
{
  public:
    void NiTObjectArray_NiPointer_NiShaderConstantMapEntry_RemoveAll();
};

// Clears each active pointer entry, then sets the array's size and ESize fields to zero.
// @fnv 0x00b799c0
// src: COMMUNITY 0x00b799c0
void ObjectArray::NiTObjectArray_NiPointer_NiShaderConstantMapEntry_RemoveAll()
{
    for (unsigned short i = 0; i < m_usSize; i++)
    {
        m_pBase[i] = NiPointer<NiRefObject>();
    }
    m_usSize = 0;
    m_usESize = 0;
}

namespace fnv_00b79de0 {
struct FUN_00be0f10
{
    int unk04, unk08, unk0c, unk10, unk14, unk18, unk1c, unk20, unk24;
    NiPointer<NiRefObject> resource28;
    int unk2c, unk30, unk34, unk38, unk3c, unk40, unk44, unk48;
    int unk4c, unk50, unk54, unk58, unk5c, unk60, unk64;
    virtual ~FUN_00be0f10();
};
extern void* DAT_010af2f8;
struct FUN_00b79de0 : FUN_00be0f10
{
    int mode;
    NiPointer<NiRefObject> resource6c, resource70, resource74, resource78;
    NiPointer<NiRefObject> resource7c, resource80, resource84, resource88;
    ~FUN_00b79de0();
};
// Destructor that zeroes global NiPointer arrays and member resource pointers.
// @fnv 0x00b79de0
// pdb: ShadowLightShader::~ShadowLightShader | ShadowLightShader.obj | retail, object-file run extension, low
// pdb locals: i
FUN_00b79de0::~FUN_00b79de0()
{
    BSBatchPass::ClearShadowPrograms();
    BSBatchPass::ClearShadowPasses();
    BSBatchPass::ClearShadowConstants();
    resource28 = 0;
    resource6c = 0;
    resource70 = 0;
    resource74 = 0;
    resource78 = 0;
    resource80 = 0;
    resource7c = 0;
    resource88 = 0;
    resource84 = 0;
}
}  // namespace fnv_00b79de0

namespace ShaderBias {
struct RefObject
{
    virtual void slot0();
    virtual void DeleteThis();
    long m_iObjectReferenceCount;
};
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(volatile long*);
extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(volatile long*);
struct ShaderRefPointer
{
    RefObject* object;
    __forceinline void operator=(RefObject* value)
    {
        RefObject* old = object;
        if (old != value)
        {
            if (old && InterlockedDecrement(&old->m_iObjectReferenceCount) == 0)
                old->DeleteThis();
            object = value;
            if (value)
                InterlockedIncrement(&value->m_iObjectReferenceCount);
        }
    }
};
struct RenderStateBlock
{
    void SetNodeValue(unsigned int, unsigned int, bool);
};
RenderStateBlock* FUN_00e7f5d0();
struct ShaderStage
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int texture;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5c;
    int references;
    void NiD3DTextureStage_ReturnStageToPool();
    __forceinline void Release()
    {
        --references;
        if (references == 0)
            NiD3DTextureStage_ReturnStageToPool();
    }
};
struct ShaderStagePointer
{
    ShaderStage* object;
    ShaderStagePointer() : object(0)
    {}
    ~ShaderStagePointer()
    {
        if (object)
            object->Release();
    }
};
void AssignStageFromPool(ShaderStagePointer*);
void ConfigureBeamStage(ShaderStage*, unsigned int, unsigned int, unsigned int, bool);
struct ShaderPass
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int stageCount;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    RenderStateBlock* state;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    ShaderRefPointer pixelShader;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    ShaderRefPointer vertexShader;
    unsigned int unk60;
    int references;
    __forceinline unsigned int Count()
    {
        return stageCount;
    }
    void FUN_00e80190();
    void NiD3DPass_SetStage(unsigned int, ShaderStage*);
    __forceinline RenderStateBlock* const& GetState()
    {
        if (!state)
            state = FUN_00e7f5d0();
        return state;
    }
};
struct ShaderPassPointer
{
    ShaderPass* object;
    ShaderPassPointer() : object(0)
    {}
    ~ShaderPassPointer()
    {
        if (object && --object->references == 0)
            object->FUN_00e80190();
    }
    __forceinline void operator=(ShaderPass* const& value)
    {
        if (object != value)
        {
            if (object && --object->references == 0)
                object->FUN_00e80190();
            object = value;
            if (object)
                ++object->references;
        }
    }
    __forceinline ShaderPass* operator->()
    {
        return object;
    }
};
extern float DAT_01200458;
extern RefObject* DAT_011fdc40;
extern ShaderPass* DAT_011fe794;
extern RefObject* DAT_011fdf80;
extern ShaderPass* DAT_011fe798;
extern RefObject* DAT_011fdf84;
extern ShaderPass* DAT_011fe79c;
extern RefObject* DAT_011fdf88;
// Returns the 32-bit value read from the address of the float parameter as an unsigned integer.
// @fnv 0x00c017c0
// pdb: ShadowLightShader::PresetDepthPasses_2x | ShadowLightShader_Preset_2x.obj | retail, upstream name already matches, high
// pdb locals: sppass, spstage
inline unsigned int FloatBits(float value)
{
    return *(unsigned int*)&value;
}
// src: COMMUNITY 0x00c017c0
void ShadowLightShader_PresetDepthPasses_2x()
{
    ShaderPassPointer pass;
    ShaderStagePointer stage;
    pass = DAT_011fe794;
    pass->vertexShader = DAT_011fdf80;
    pass->pixelShader = DAT_011fdc40;
    pass->GetState()->SetNodeValue(27, 0, 1);
    pass->GetState()->SetNodeValue(15, 0, 1);
    pass->GetState()->SetNodeValue(7, 1, 1);
    pass->GetState()->SetNodeValue(23, 4, 1);
    pass->GetState()->SetNodeValue(14, 1, 1);
    pass->GetState()->SetNodeValue(195, FloatBits(DAT_01200458), 1);
    BSBatchPass::vertexEnable[487] = 540672;
    BSBatchPass::pixelEnable[487] = 0;
    pass = DAT_011fe798;
    pass->vertexShader = DAT_011fdf84;
    pass->pixelShader = DAT_011fdc40;
    pass->GetState()->SetNodeValue(27, 0, 1);
    pass->GetState()->SetNodeValue(15, 0, 1);
    pass->GetState()->SetNodeValue(7, 1, 1);
    pass->GetState()->SetNodeValue(23, 4, 1);
    pass->GetState()->SetNodeValue(14, 1, 1);
    pass->GetState()->SetNodeValue(195, FloatBits(DAT_01200458), 1);
    BSBatchPass::vertexEnable[488] = 559104;
    BSBatchPass::pixelEnable[488] = 0;
    pass = DAT_011fe79c;
    pass->vertexShader = DAT_011fdf88;
    pass->pixelShader = DAT_011fdc40;
    pass->GetState()->SetNodeValue(27, 0, 1);
    pass->GetState()->SetNodeValue(15, 0, 1);
    pass->GetState()->SetNodeValue(7, 1, 1);
    pass->GetState()->SetNodeValue(23, 4, 1);
    pass->GetState()->SetNodeValue(14, 1, 1);
    pass->GetState()->SetNodeValue(195, FloatBits(DAT_01200458), 1);
    BSBatchPass::vertexEnable[489] = 540672;
    BSBatchPass::pixelEnable[489] = 0;
}
}


struct ShaderCompiler : BSShader
{
    void ShadowLightShader_LoadPixelShaders();
};

// Literal paths and macro text used only by the pixel program descriptors.
// Each matches the corresponding PC string referenced from 0x00b74210.
static constexpr char shader_lighting_2x_p_ADTS_p_hlsl[] = "lighting\\2x\\p\\ADTS.p.hlsl";
static constexpr char shader_OPT[] = "OPT";
static constexpr char shader_empty[] = "";
static constexpr char shader_LOD[] = "LOD";
static constexpr char shader_lighting_2x_p_landlod_p_hlsl[] = "lighting\\2x\\p\\landlod.p.hlsl";
static constexpr char shader_MODELSPACENORM[] = "MODELSPACENORM";
static constexpr char shader_LODLANDCLIP[] = "LODLANDCLIP";
static constexpr char shader_LODLANDNOISE[] = "LODLANDNOISE";
static constexpr char shader_SI[] = "SI";
static constexpr char shader_PROJ_SHADOW[] = "PROJ_SHADOW";
static constexpr char shader_STBB[] = "STBB";
static constexpr char shader_HAIR[] = "HAIR";
static constexpr char shader_LIGHTS[] = "LIGHTS";
static constexpr char shader_2[] = "2";
static constexpr char shader_SPECULAR[] = "SPECULAR";
static constexpr char shader_lighting_2x_p_ADTS10_p_hlsl[] = "lighting\\2x\\p\\ADTS10.p.hlsl";
static constexpr char shader_9[] = "9";
static constexpr char shader_4[] = "4";
static constexpr char shader_lighting_2x_p_AD_p_hlsl[] = "lighting\\2x\\p\\AD.p.hlsl";
static constexpr char shader_3[] = "3";
static constexpr char shader_lighting_2x_p_DiffusePt_p_hlsl[] = "lighting\\2x\\p\\DiffusePt.p.hlsl";
static constexpr char shader_lighting_2x_p_Specular_p_hlsl[] = "lighting\\2x\\p\\Specular.p.hlsl";
static constexpr char shader_POINT[] = "POINT";
static constexpr char shader_NUM_PT_LIGHTS[] = "NUM_PT_LIGHTS";
static constexpr char shader_lighting_2x_p_EnvMap_p_hlsl[] = "lighting\\2x\\p\\EnvMap.p.hlsl";
static constexpr char shader_WINDOW[] = "WINDOW";
static constexpr char shader_EYE[] = "EYE";
static constexpr char shader_lighting_2x_p_land_p_hlsl[] = "lighting\\2x\\p\\land.p.hlsl";
static constexpr char shader_LANDALPHA[] = "LANDALPHA";
static constexpr char shader_lighting_2x_p_landlighting_p_hlsl[] = "lighting\\2x\\p\\landlighting.p.hlsl";
static constexpr char shader_DIFF[] = "DIFF";
static constexpr char shader_PTLIGHT[] = "PTLIGHT";
static constexpr char shader_lighting_2x_p_depthmap_p_hlsl[] = "lighting\\2x\\p\\depthmap.p.hlsl";
static constexpr char shader_DEPTHMAP[] = "DEPTHMAP";
static constexpr char shader_SHADOWMODE[] = "SHADOWMODE";
static constexpr char shader_ALPHATEST[] = "ALPHATEST";
static constexpr char shader_SKIN[] = "SKIN";
static constexpr char shader_WATERDEPTH[] = "WATERDEPTH";
static constexpr char shader_lighting_2x_p_renderNormals_p_hlsl[] = "lighting\\2x\\p\\renderNormals.p.hlsl";
static constexpr char shader_FIRE[] = "FIRE";
static constexpr char shader_CLEAR[] = "CLEAR";
static constexpr char shader_lighting_2x_p_renderDepth_p_hlsl[] = "lighting\\2x\\p\\renderDepth.p.hlsl";
static constexpr char shader_lighting_2x_p_renderVelocity_p_hlsl[] = "lighting\\2x\\p\\renderVelocity.p.hlsl";
static constexpr char shader_LANDLO[] = "LANDLO";
static constexpr char shader_FOG[] = "FOG";
static constexpr char shader_lighting_2x_p_localMap_p_hlsl[] = "lighting\\2x\\p\\localMap.p.hlsl";
static constexpr char shader_lighting_1x_p_texEffect_p_hlsl[] = "lighting\\1x\\p\\texEffect.p.hlsl";
static constexpr char shader_HQ[] = "HQ";
static constexpr char shader_lighting_2x_p_WaterFog_p_hlsl[] = "lighting\\2x\\p\\WaterFog.p.hlsl";
static constexpr char shader_ALPHATESTING[] = "ALPHATESTING";
static constexpr char shader_lighting_2x_p_LandO_p_hlsl[] = "lighting\\2x\\p\\LandO.p.hlsl";
static constexpr char shader_TEXCOUNT[] = "TEXCOUNT";
static constexpr char shader_1[] = "1";
static constexpr char shader_HIGHQUAL[] = "HIGHQUAL";
static constexpr char shader_IGNORE_NORMALS[] = "IGNORE_NORMALS";
static constexpr char shader_PTLIGHTS[] = "PTLIGHTS";
static constexpr char shader_5[] = "5";
static constexpr char shader_6[] = "6";
static constexpr char shader_7[] = "7";
static constexpr char shader_lighting_2x_p_Lando_p_hlsl[] = "lighting\\2x\\p\\Lando.p.hlsl";
static constexpr char shader_SILHOUETTE[] = "SILHOUETTE";
static constexpr char shader_lighting_1x_p_base_p_hlsl[] = "lighting\\1x\\p\\base.p.hlsl";
static constexpr char shader_FOGANDAMBIENT[] = "FOGANDAMBIENT";
static constexpr char shader_lighting_2x_p_adts_p_hlsl[] = "lighting\\2x\\p\\adts.p.hlsl";
static constexpr char shader_0[] = "0";
static constexpr char shader_lighting_2x_p_SimpleShadow_p_hlsl[] = "lighting\\2x\\p\\SimpleShadow.p.hlsl";
static constexpr char shader_SHADOWMAP[] = "SHADOWMAP";
static constexpr char shader_DEPTHBIAS[] = "DEPTHBIAS";
static constexpr char shader_0_1[] = "-0.1";
static constexpr char shader_SAMPLE[] = "SAMPLE";
static constexpr char shader_PASSES[] = "PASSES";
static constexpr char shader_SRT_EYE[] = "SRT_EYE";
static constexpr char shader_SRT_HEIGHT[] = "SRT_HEIGHT";
static constexpr char shader_lighting_1x_p_diffusePt_p_hlsl[] = "lighting\\1x\\p\\diffusePt.p.hlsl";
static constexpr char shader_lighting_1x_p_diffuseDir_p_hlsl[] = "lighting\\1x\\p\\diffuseDir.p.hlsl";
static constexpr char shader_TEX[] = "TEX";
static constexpr char shader_VC[] = "VC";
static constexpr char shader_FACEGENBLEND[] = "FACEGENBLEND";
static constexpr char shader_lighting_1x_p_specularPt_p_hlsl[] = "lighting\\1x\\p\\specularPt.p.hlsl";
static constexpr char shader_SPECMULT[] = "SPECMULT";
static constexpr char shader_lighting_1x_p_specularDir_p_hlsl[] = "lighting\\1x\\p\\specularDir.p.hlsl";
static constexpr char shader_lighting_1x_p_ambDiffDirTexture_p_hlsl[] = "lighting\\1x\\p\\ambDiffDirTexture.p.hlsl";
static constexpr char shader_ALPHA[] = "ALPHA";
static constexpr char shader_lighting_1x_p_ambDiffDirAndPt_p_hlsl[] = "lighting\\1x\\p\\ambDiffDirAndPt.p.hlsl";
static constexpr char shader_lighting_1x_p_envmap_p_hlsl[] = "lighting\\1x\\p\\envmap.p.hlsl";
static constexpr char shader_lighting_1x_p_vertDir_p_hlsl[] = "lighting\\1x\\p\\vertDir.p.hlsl";
static constexpr char shader_lighting_1x_p_vertDirAndPt_p_hlsl[] = "lighting\\1x\\p\\vertDirAndPt.p.hlsl";
static constexpr char shader_lighting_1x_p_SI_p_hlsl[] = "lighting\\1x\\p\\SI.p.hlsl";
static constexpr char shader_AMBIENT[] = "AMBIENT";
static constexpr char shader_EMMITMULT[] = "EMMITMULT";
static constexpr char shader_SIBLOCK[] = "SIBLOCK";
static constexpr char shader_lighting_1x_p_land_p_hlsl[] = "lighting\\1x\\p\\land.p.hlsl";
static constexpr char shader_CONSTALPHA[] = "CONSTALPHA";

// Builds shader definition tables, resolves source paths, and calls Compile with index-based .pso filenames for selected entries.
// @fnv 0x00b74210
// src: COMMUNITY 0x00b74210
// pdb: ShadowLightShader::LoadPixelShaders | ShadowLightShader.obj | retail, upstream name already matches, high
// pdb locals: emitMult, ptempFName, specMult, elevel, pps2Filename, pcacheFName, i, pps1Shader, pc5, cpShadowMode, pc2, shadowbiasX
void ShaderCompiler::ShadowLightShader_LoadPixelShaders()

{

    char toneA[349];
    char toneB[349];

    _gcvt(g_imageSpaceBlurTable.shaderToneA, 12, toneA);

    _gcvt(g_imageSpaceBlurTable.shaderToneB, 12, toneB);

    const char* shaderModel1Defs[48][19] = {

        {shader_lighting_1x_p_base_p_hlsl, 0},

        {shader_lighting_1x_p_diffusePt_p_hlsl, 0},

        {shader_lighting_1x_p_diffuseDir_p_hlsl, 0},

        {shader_lighting_1x_p_base_p_hlsl, shader_TEX, shader_empty, 0},

        {shader_lighting_1x_p_base_p_hlsl, shader_TEX, shader_empty, shader_VC, shader_empty, 0},

        {shader_lighting_1x_p_base_p_hlsl, shader_TEX, shader_empty, shader_FACEGENBLEND, shader_empty, 0},

        {shader_lighting_1x_p_base_p_hlsl, shader_TEX, shader_empty, shader_HAIR, shader_empty, 0},

        {shader_lighting_1x_p_specularPt_p_hlsl, shader_SPECMULT, toneA, 0},

        {shader_lighting_1x_p_specularDir_p_hlsl, shader_SPECMULT, toneA, 0},

        {shader_lighting_1x_p_ambDiffDirTexture_p_hlsl, 0},

        {shader_lighting_1x_p_ambDiffDirTexture_p_hlsl, shader_FOG, shader_empty, 0},

        {shader_lighting_1x_p_ambDiffDirTexture_p_hlsl, shader_ALPHA, shader_empty, 0},

        {shader_lighting_1x_p_ambDiffDirTexture_p_hlsl, shader_ALPHA, shader_empty, shader_FOG, shader_empty, 0},

        {shader_lighting_1x_p_ambDiffDirTexture_p_hlsl, shader_VC, shader_empty, 0},

        {shader_lighting_1x_p_ambDiffDirTexture_p_hlsl, shader_VC, shader_empty, shader_FOG, shader_empty, 0},

        {shader_lighting_1x_p_ambDiffDirTexture_p_hlsl, shader_VC, shader_empty, shader_ALPHA, shader_empty, 0},

        {shader_lighting_1x_p_ambDiffDirTexture_p_hlsl, shader_VC, shader_empty, shader_ALPHA, shader_empty, shader_FOG,
         shader_empty, 0},

        {shader_lighting_1x_p_ambDiffDirTexture_p_hlsl, shader_FACEGENBLEND, shader_empty, 0},

        {shader_lighting_1x_p_ambDiffDirTexture_p_hlsl, shader_FACEGENBLEND, shader_empty, shader_FOG, shader_empty, 0},

        {shader_lighting_1x_p_ambDiffDirTexture_p_hlsl, shader_FACEGENBLEND, shader_empty, shader_ALPHA, shader_empty,
         0},

        {shader_lighting_1x_p_ambDiffDirTexture_p_hlsl, shader_FACEGENBLEND, shader_empty, shader_FOG, shader_empty,
         shader_ALPHA, shader_empty, 0},

        {shader_lighting_1x_p_ambDiffDirTexture_p_hlsl, shader_SI, shader_empty, 0},

        {shader_lighting_1x_p_ambDiffDirTexture_p_hlsl, shader_SI, shader_empty, shader_FOG, shader_empty, 0},

        {shader_lighting_1x_p_ambDiffDirTexture_p_hlsl, shader_SI, shader_empty, shader_ALPHA, shader_empty, 0},

        {shader_lighting_1x_p_ambDiffDirTexture_p_hlsl, shader_SI, shader_empty, shader_ALPHA, shader_empty, shader_FOG,
         shader_empty, 0},

        {shader_lighting_1x_p_ambDiffDirTexture_p_hlsl, shader_SI, shader_empty, shader_VC, shader_empty, 0},

        {shader_lighting_1x_p_ambDiffDirTexture_p_hlsl, shader_SI, shader_empty, shader_VC, shader_empty, shader_FOG,
         shader_empty, 0},

        {shader_lighting_1x_p_ambDiffDirTexture_p_hlsl, shader_SI, shader_empty, shader_VC, shader_empty, shader_ALPHA,
         shader_empty, 0},

        {shader_lighting_1x_p_ambDiffDirTexture_p_hlsl, shader_SI, shader_empty, shader_VC, shader_empty, shader_ALPHA,
         shader_empty, shader_FOG, shader_empty, 0},

        {shader_lighting_1x_p_ambDiffDirAndPt_p_hlsl, 0},

        {shader_lighting_1x_p_base_p_hlsl, shader_FOG, shader_empty, 0},

        {shader_lighting_1x_p_base_p_hlsl, shader_FOG, shader_empty, shader_TEX, shader_empty, 0},

        {shader_lighting_1x_p_envmap_p_hlsl, 0},

        {shader_lighting_1x_p_envmap_p_hlsl, shader_VC, shader_empty, 0},

        {shader_lighting_1x_p_vertDir_p_hlsl, 0},

        {shader_lighting_1x_p_vertDirAndPt_p_hlsl, 0},

        {shader_lighting_1x_p_SI_p_hlsl, shader_AMBIENT, shader_empty, shader_EMMITMULT, toneB, 0},

        {shader_lighting_1x_p_SI_p_hlsl, shader_EMMITMULT, toneB, 0},

        {shader_lighting_1x_p_SI_p_hlsl, shader_SIBLOCK, 0, 0},

        {shader_lighting_1x_p_base_p_hlsl, 0},

        {shader_lighting_1x_p_land_p_hlsl, 0},

        {shader_lighting_1x_p_land_p_hlsl, shader_LANDALPHA, shader_empty, 0},

        {shader_lighting_1x_p_land_p_hlsl, shader_SI, shader_empty, 0},

        {shader_lighting_1x_p_land_p_hlsl, shader_LANDALPHA, shader_empty, shader_SI, shader_empty, 0},

        {shader_lighting_1x_p_land_p_hlsl, shader_PTLIGHT, shader_empty, 0},

        {shader_lighting_1x_p_land_p_hlsl, shader_LANDALPHA, shader_empty, shader_PTLIGHT, shader_empty, 0},

        {0},

        {shader_lighting_1x_p_base_p_hlsl, shader_CONSTALPHA, shader_empty, 0},

    };

    const char* shaderModel2Defs[160][19] = {

        {shader_lighting_2x_p_ADTS_p_hlsl, 0},

        {shader_lighting_2x_p_ADTS_p_hlsl, shader_OPT, shader_empty, 0},

        {shader_lighting_2x_p_ADTS_p_hlsl, shader_OPT, shader_empty, shader_LOD, shader_empty, 0},

        {shader_lighting_2x_p_landlod_p_hlsl, shader_MODELSPACENORM, shader_empty, shader_LODLANDCLIP, shader_empty,
         shader_LODLANDNOISE, shader_empty, 0},

        {shader_lighting_2x_p_ADTS_p_hlsl, shader_SI, shader_empty, 0},

        {shader_lighting_2x_p_ADTS_p_hlsl, shader_PROJ_SHADOW, shader_empty, 0},

        {shader_lighting_2x_p_landlod_p_hlsl, shader_MODELSPACENORM, shader_empty, shader_PROJ_SHADOW, shader_empty,
         shader_LODLANDCLIP, shader_empty, 0},

        {shader_lighting_2x_p_ADTS_p_hlsl, shader_SI, shader_empty, shader_PROJ_SHADOW, shader_empty, 0},

        {shader_lighting_2x_p_ADTS_p_hlsl, shader_STBB, shader_empty, 0},

        {shader_lighting_2x_p_ADTS_p_hlsl, shader_HAIR, shader_empty, 0},

        {shader_lighting_2x_p_ADTS_p_hlsl, shader_HAIR, shader_empty, shader_PROJ_SHADOW, shader_empty, 0},

        {shader_lighting_2x_p_ADTS_p_hlsl, shader_LIGHTS, shader_2, 0},

        {shader_lighting_2x_p_ADTS_p_hlsl, shader_LIGHTS, shader_2, shader_SI, shader_empty, 0},

        {shader_lighting_2x_p_ADTS_p_hlsl, shader_LIGHTS, shader_2, shader_HAIR, shader_empty, 0},

        {shader_lighting_2x_p_ADTS_p_hlsl, shader_LIGHTS, shader_2, shader_PROJ_SHADOW, shader_empty, 0},

        {shader_lighting_2x_p_ADTS_p_hlsl, shader_LIGHTS, shader_2, shader_SI, shader_empty, shader_PROJ_SHADOW,
         shader_empty, 0},

        {shader_lighting_2x_p_ADTS_p_hlsl, shader_LIGHTS, shader_2, shader_HAIR, shader_empty, shader_PROJ_SHADOW,
         shader_empty, 0},

        {shader_lighting_2x_p_ADTS_p_hlsl, shader_SPECULAR, shader_empty, 0},

        {shader_lighting_2x_p_ADTS_p_hlsl, shader_SPECULAR, shader_empty, shader_SI, shader_empty, 0},

        {shader_lighting_2x_p_ADTS_p_hlsl, shader_SPECULAR, shader_empty, shader_HAIR, shader_empty, 0},

        {shader_lighting_2x_p_ADTS_p_hlsl, shader_SPECULAR, shader_empty, shader_PROJ_SHADOW, shader_empty, 0},

        {shader_lighting_2x_p_ADTS_p_hlsl, shader_SPECULAR, shader_empty, shader_SI, shader_empty, shader_PROJ_SHADOW,
         shader_empty, 0},

        {shader_lighting_2x_p_ADTS_p_hlsl, shader_SPECULAR, shader_empty, shader_HAIR, shader_empty, shader_PROJ_SHADOW,
         shader_empty, 0},

        {shader_lighting_2x_p_ADTS_p_hlsl, shader_SPECULAR, shader_empty, shader_LIGHTS, shader_2, 0},

        {shader_lighting_2x_p_ADTS_p_hlsl, shader_SPECULAR, shader_empty, shader_LIGHTS, shader_2, shader_SI,
         shader_empty, 0},

        {0},

        {shader_lighting_2x_p_ADTS_p_hlsl, shader_SPECULAR, shader_empty, shader_LIGHTS, shader_2, shader_PROJ_SHADOW,
         shader_empty, 0},

        {shader_lighting_2x_p_ADTS_p_hlsl, shader_SPECULAR, shader_empty, shader_LIGHTS, shader_2, shader_SI,
         shader_empty, shader_PROJ_SHADOW, shader_empty, 0},

        {0},

        {shader_lighting_2x_p_ADTS10_p_hlsl, shader_LIGHTS, shader_9, 0},

        {shader_lighting_2x_p_ADTS10_p_hlsl, shader_LIGHTS, shader_9, shader_SI, 0, 0},

        {shader_lighting_2x_p_ADTS10_p_hlsl, shader_LIGHTS, shader_4, 0},

        {shader_lighting_2x_p_ADTS10_p_hlsl, shader_OPT, shader_empty, shader_LIGHTS, shader_4, 0},

        {shader_lighting_2x_p_ADTS10_p_hlsl, shader_LIGHTS, shader_4, shader_SI, 0, 0},

        {shader_lighting_2x_p_ADTS10_p_hlsl, shader_SPECULAR, shader_empty, shader_LIGHTS, shader_4, 0},

        {shader_lighting_2x_p_ADTS10_p_hlsl, shader_OPT, shader_empty, shader_SPECULAR, shader_empty, shader_LIGHTS,
         shader_4, 0},

        {shader_lighting_2x_p_ADTS10_p_hlsl, shader_SPECULAR, shader_empty, shader_LIGHTS, shader_4, shader_SI, 0, 0},

        {shader_lighting_2x_p_AD_p_hlsl, shader_LIGHTS, shader_2, 0},

        {shader_lighting_2x_p_AD_p_hlsl, shader_LIGHTS, shader_2, shader_SI, shader_empty, 0},

        {shader_lighting_2x_p_AD_p_hlsl, shader_LIGHTS, shader_2, shader_PROJ_SHADOW, shader_empty, 0},

        {shader_lighting_2x_p_AD_p_hlsl, shader_LIGHTS, shader_2, shader_SI, shader_empty, shader_PROJ_SHADOW,
         shader_empty, 0},

        {shader_lighting_2x_p_AD_p_hlsl, shader_LIGHTS, shader_3, 0},

        {shader_lighting_2x_p_AD_p_hlsl, shader_LIGHTS, shader_3, shader_SI, shader_empty, 0},

        {shader_lighting_2x_p_AD_p_hlsl, shader_LIGHTS, shader_3, shader_PROJ_SHADOW, shader_empty, 0},

        {shader_lighting_2x_p_AD_p_hlsl, shader_LIGHTS, shader_3, shader_SI, shader_empty, shader_PROJ_SHADOW,
         shader_empty, 0},

        {shader_lighting_2x_p_DiffusePt_p_hlsl, shader_LIGHTS, shader_2, 0},

        {shader_lighting_2x_p_DiffusePt_p_hlsl, shader_LIGHTS, shader_3, 0},

        {shader_lighting_2x_p_Specular_p_hlsl, 0},

        {shader_lighting_2x_p_Specular_p_hlsl, shader_HAIR, shader_empty, 0},

        {shader_lighting_2x_p_Specular_p_hlsl, shader_PROJ_SHADOW, shader_empty, 0},

        {shader_lighting_2x_p_Specular_p_hlsl, shader_PROJ_SHADOW, shader_empty, shader_HAIR, shader_empty, 0},

        {shader_lighting_2x_p_Specular_p_hlsl, shader_POINT, shader_empty, 0},

        {shader_lighting_2x_p_Specular_p_hlsl, shader_POINT, shader_empty, shader_HAIR, shader_empty, 0},

        {shader_lighting_2x_p_Specular_p_hlsl, shader_NUM_PT_LIGHTS, shader_2, shader_POINT, shader_empty, 0},

        {shader_lighting_2x_p_Specular_p_hlsl, shader_NUM_PT_LIGHTS, shader_2, shader_POINT, shader_empty, shader_HAIR,
         shader_empty, 0},

        {shader_lighting_2x_p_Specular_p_hlsl, shader_NUM_PT_LIGHTS, shader_3, shader_POINT, shader_empty, 0},

        {shader_lighting_2x_p_Specular_p_hlsl, shader_NUM_PT_LIGHTS, shader_3, shader_POINT, shader_empty, shader_HAIR,
         shader_empty, 0},

        {shader_lighting_2x_p_EnvMap_p_hlsl, 0},

        {shader_lighting_2x_p_EnvMap_p_hlsl, shader_WINDOW, shader_empty, 0},

        {shader_lighting_2x_p_EnvMap_p_hlsl, shader_EYE, shader_empty, 0},

        {shader_lighting_2x_p_land_p_hlsl, shader_PROJ_SHADOW, shader_empty, 0},

        {shader_lighting_2x_p_land_p_hlsl, shader_PROJ_SHADOW, shader_empty, shader_LANDALPHA, shader_empty, 0},

        {shader_lighting_2x_p_landlighting_p_hlsl, shader_DIFF, shader_empty, shader_PTLIGHT, shader_empty, 0},

        {shader_lighting_2x_p_landlighting_p_hlsl, shader_SPECULAR, shader_empty, 0},

        {0},

        {shader_lighting_2x_p_landlighting_p_hlsl, shader_LANDALPHA, shader_empty, shader_DIFF, shader_empty,
         shader_PTLIGHT, shader_empty, 0},

        {shader_lighting_2x_p_landlighting_p_hlsl, shader_LANDALPHA, shader_empty, shader_SPECULAR, shader_empty, 0},

        {0},

        {shader_lighting_2x_p_landlighting_p_hlsl, shader_SPECULAR, shader_empty, shader_PROJ_SHADOW, shader_empty, 0},

        {shader_lighting_2x_p_landlighting_p_hlsl, shader_LANDALPHA, shader_empty, shader_SPECULAR, shader_empty,
         shader_PROJ_SHADOW, shader_empty, 0},

        {shader_lighting_2x_p_depthmap_p_hlsl, shader_DEPTHMAP, shader_empty, shader_SHADOWMODE, shader_3, 0},

        {shader_lighting_2x_p_depthmap_p_hlsl, shader_DEPTHMAP, shader_empty, shader_SHADOWMODE, shader_3,
         shader_ALPHATEST, shader_empty, 0},

        {shader_lighting_2x_p_depthmap_p_hlsl, shader_DEPTHMAP, shader_empty, shader_SHADOWMODE, shader_3, shader_SKIN,
         shader_empty, 0},

        {shader_lighting_2x_p_depthmap_p_hlsl, shader_DEPTHMAP, shader_empty, shader_SHADOWMODE, shader_3, shader_SKIN,
         shader_empty, shader_ALPHATEST, shader_empty, 0},

        {shader_lighting_2x_p_depthmap_p_hlsl, shader_DEPTHMAP, shader_empty, shader_WATERDEPTH, shader_empty, 0},

        {shader_lighting_2x_p_renderNormals_p_hlsl, 0},

        {shader_lighting_2x_p_renderNormals_p_hlsl, shader_FIRE, shader_empty, 0},

        {shader_lighting_2x_p_renderNormals_p_hlsl, shader_CLEAR, shader_empty, 0},

        {shader_lighting_2x_p_renderDepth_p_hlsl, 0},

        {shader_lighting_2x_p_renderVelocity_p_hlsl, 0},

        {shader_lighting_2x_p_land_p_hlsl, 0},

        {shader_lighting_2x_p_land_p_hlsl, shader_LANDALPHA, shader_empty, 0},

        {shader_lighting_2x_p_land_p_hlsl, shader_LANDLO, shader_empty, shader_FOG, shader_empty, 0},

        {shader_lighting_2x_p_land_p_hlsl, shader_SI, shader_empty, 0},

        {shader_lighting_2x_p_land_p_hlsl, shader_LANDALPHA, shader_empty, shader_SI, shader_empty, 0},

        {shader_lighting_2x_p_land_p_hlsl, shader_PTLIGHT, shader_empty, 0},

        {shader_lighting_2x_p_land_p_hlsl, shader_LANDALPHA, shader_empty, shader_PTLIGHT, shader_empty, 0},

        {shader_lighting_2x_p_localMap_p_hlsl, 0},

        {shader_lighting_2x_p_localMap_p_hlsl, shader_CLEAR, shader_empty, 0},

        {shader_lighting_1x_p_texEffect_p_hlsl, shader_HQ, shader_empty, 0},

        {shader_lighting_2x_p_WaterFog_p_hlsl, 0},

        {shader_lighting_2x_p_WaterFog_p_hlsl, shader_ALPHATESTING, shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_1, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_1, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_PROJ_SHADOW, shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_1, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_IGNORE_NORMALS, shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_1, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_IGNORE_NORMALS, shader_empty, shader_PROJ_SHADOW, shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_1, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_PTLIGHTS, shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_1, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_PTLIGHTS, shader_empty, shader_PROJ_SHADOW, shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_1, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_PTLIGHTS, shader_empty, shader_IGNORE_NORMALS, shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_1, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_PTLIGHTS, shader_empty, shader_IGNORE_NORMALS, shader_empty, shader_PROJ_SHADOW,
         shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_2, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_2, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_PROJ_SHADOW, shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_2, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_IGNORE_NORMALS, shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_2, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_IGNORE_NORMALS, shader_empty, shader_PROJ_SHADOW, shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_2, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_PTLIGHTS, shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_2, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_PTLIGHTS, shader_empty, shader_PROJ_SHADOW, shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_2, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_PTLIGHTS, shader_empty, shader_IGNORE_NORMALS, shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_2, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_PTLIGHTS, shader_empty, shader_IGNORE_NORMALS, shader_empty, shader_PROJ_SHADOW,
         shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_3, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_3, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_PROJ_SHADOW, shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_3, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_IGNORE_NORMALS, shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_3, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_IGNORE_NORMALS, shader_empty, shader_PROJ_SHADOW, shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_3, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_PTLIGHTS, shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_3, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_PTLIGHTS, shader_empty, shader_PROJ_SHADOW, shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_3, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_PTLIGHTS, shader_empty, shader_IGNORE_NORMALS, shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_3, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_PTLIGHTS, shader_empty, shader_IGNORE_NORMALS, shader_empty, shader_PROJ_SHADOW,
         shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_4, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_4, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_PROJ_SHADOW, shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_4, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_IGNORE_NORMALS, shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_4, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_IGNORE_NORMALS, shader_empty, shader_PROJ_SHADOW, shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_4, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_PTLIGHTS, shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_4, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_PTLIGHTS, shader_empty, shader_PROJ_SHADOW, shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_4, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_PTLIGHTS, shader_empty, shader_IGNORE_NORMALS, shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_4, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_PTLIGHTS, shader_empty, shader_IGNORE_NORMALS, shader_empty, shader_PROJ_SHADOW,
         shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_5, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_5, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_PROJ_SHADOW, shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_5, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_IGNORE_NORMALS, shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_5, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_IGNORE_NORMALS, shader_empty, shader_PROJ_SHADOW, shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_5, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_PTLIGHTS, shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_5, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_PTLIGHTS, shader_empty, shader_PROJ_SHADOW, shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_5, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_PTLIGHTS, shader_empty, shader_IGNORE_NORMALS, shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_5, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_PTLIGHTS, shader_empty, shader_IGNORE_NORMALS, shader_empty, shader_PROJ_SHADOW,
         shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_6, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_6, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_PROJ_SHADOW, shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_6, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_IGNORE_NORMALS, shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_6, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_IGNORE_NORMALS, shader_empty, shader_PROJ_SHADOW, shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_6, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_PTLIGHTS, shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_6, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_PTLIGHTS, shader_empty, shader_PROJ_SHADOW, shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_6, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_PTLIGHTS, shader_empty, shader_IGNORE_NORMALS, shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_6, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_PTLIGHTS, shader_empty, shader_IGNORE_NORMALS, shader_empty, shader_PROJ_SHADOW,
         shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_7, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_7, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_PROJ_SHADOW, shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_7, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_IGNORE_NORMALS, shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_7, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_IGNORE_NORMALS, shader_empty, shader_PROJ_SHADOW, shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_7, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_PTLIGHTS, shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_7, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_PTLIGHTS, shader_empty, shader_PROJ_SHADOW, shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_7, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_PTLIGHTS, shader_empty, shader_IGNORE_NORMALS, shader_empty, 0},

        {shader_lighting_2x_p_LandO_p_hlsl, shader_TEXCOUNT, shader_7, shader_FOG, shader_empty, shader_HIGHQUAL,
         shader_empty, shader_PTLIGHTS, shader_empty, shader_IGNORE_NORMALS, shader_empty, shader_PROJ_SHADOW,
         shader_empty, 0},

        {shader_lighting_2x_p_Lando_p_hlsl, shader_FOG, shader_empty, shader_SILHOUETTE, shader_empty},

        {shader_lighting_2x_p_landlod_p_hlsl, shader_MODELSPACENORM, shader_empty, shader_LODLANDCLIP, shader_empty,
         shader_LODLANDNOISE, shader_empty, shader_SILHOUETTE, shader_empty, 0},

        {shader_lighting_1x_p_base_p_hlsl, shader_FOG, shader_empty, shader_FOGANDAMBIENT, shader_empty, 0},

        {shader_lighting_2x_p_adts_p_hlsl, shader_LIGHTS, shader_0, shader_SILHOUETTE, shader_empty, 0},

        {shader_lighting_2x_p_SimpleShadow_p_hlsl, shader_SHADOWMAP, shader_empty, shader_DEPTHBIAS, shader_0_1,
         shader_SAMPLE, shader_1, shader_PASSES, shader_1, shader_SHADOWMODE, shader_3, 0},

        {shader_lighting_2x_p_SimpleShadow_p_hlsl, shader_SHADOWMAP, shader_empty, shader_DEPTHBIAS, shader_0_1,
         shader_SAMPLE, shader_1, shader_PASSES, shader_1, shader_ALPHATEST, shader_empty, shader_SHADOWMODE, shader_3,
         0},

        {shader_lighting_2x_p_SimpleShadow_p_hlsl, shader_SHADOWMAP, shader_empty, shader_DEPTHBIAS, shader_0_1,
         shader_SAMPLE, shader_4, shader_PASSES, shader_1, shader_SHADOWMODE, shader_3, 0},

        {shader_lighting_2x_p_SimpleShadow_p_hlsl, shader_SHADOWMAP, shader_empty, shader_DEPTHBIAS, shader_0_1,
         shader_SAMPLE, shader_4, shader_PASSES, shader_1, shader_ALPHATEST, shader_empty, shader_SHADOWMODE, shader_3,
         0},

        {shader_lighting_2x_p_SimpleShadow_p_hlsl, shader_SHADOWMAP, shader_empty, shader_DEPTHBIAS, shader_0_1,
         shader_SAMPLE, shader_4, shader_PASSES, shader_2, shader_SHADOWMODE, shader_3, 0},

        {shader_lighting_2x_p_SimpleShadow_p_hlsl, shader_SHADOWMAP, shader_empty, shader_DEPTHBIAS, shader_0_1,
         shader_SAMPLE, shader_4, shader_PASSES, shader_2, shader_ALPHATEST, shader_empty, shader_SHADOWMODE, shader_3,
         0},

        {shader_lighting_2x_p_WaterFog_p_hlsl, shader_SRT_EYE, shader_empty, 0},

        {shader_lighting_2x_p_WaterFog_p_hlsl, shader_SRT_HEIGHT, shader_empty, 0},

    };

    char fileName[260];
    char sourcePath[260];

    for (int i = 0; i < 48; ++i)
    {

        if (shaderModel1Defs[i][0])
        {

            BSShader::GetShaderPath(shaderModel1Defs[i][0], sourcePath);

            sprintf_s(fileName, 260, "SLS1%03i.pso", i);

            ShadowShaderMacros macros(shaderModel1Defs[i]);
            BSBatchPass::shadowPixelShaders[i] = CompilePixelShader(sourcePath, macros.entries, "ps_2_0", fileName);
        }
    }

    const int iShaderModel = BSShaderLevels::renderer;

    if (iShaderModel >= 2)
    {

        char depthBias[] = "-0.6";

        if (BSShaderLevels::pixel == 6 || BSShaderLevels::pixel == 4)
        {

            shaderModel2Defs[152][4] = depthBias;
            shaderModel2Defs[153][4] = depthBias;
            shaderModel2Defs[154][4] = depthBias;

            shaderModel2Defs[155][4] = depthBias;
            shaderModel2Defs[156][4] = depthBias;
            shaderModel2Defs[157][4] = depthBias;
        }

        const int shaderPassCount = static_cast<int>(BSShaderLevels::shadowMode);
        char passes[12];
        sprintf_s(passes, sizeof(passes), "%i", shaderPassCount);

        shaderModel2Defs[152][10] = passes;
        shaderModel2Defs[153][12] = passes;

        shaderModel2Defs[70][4] = passes;
        shaderModel2Defs[71][4] = passes;
        shaderModel2Defs[72][4] = passes;
        shaderModel2Defs[73][4] = passes;

        for (int i = 0; i < 160; ++i)
        {

            if (!shaderModel2Defs[i][0])
                BSBatchPass::shadowPixelShaders[BSBatchPass::model2PixelStart + i] = nullptr;

            else if (i <= 153 || iShaderModel >= 5)
            {

                BSShader::GetShaderPath(shaderModel2Defs[i][0], sourcePath);

                sprintf_s(fileName, 260, "SLS2%03i.pso", i);

                if ((i >= 152 && i <= 152) || (i >= 70 && i <= 73))
                    sprintf_s(fileName, 260, "SLS2%03is%01i.pso", i, shaderPassCount);

                ShadowShaderMacros macros(shaderModel2Defs[i]);
                BSBatchPass::shadowPixelShaders[BSBatchPass::model2PixelStart + i] =
                    CompilePixelShader(sourcePath, macros.entries, "ps_2_0", fileName);
            }
        }
    }
}

namespace fnv_00b7dab0 {
struct MatX
{
    float _11, _12, _13, _14, _21, _22, _23, _24, _31, _32, _33, _34, _41, _42, _43, _44;
};
struct Flg
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    unsigned char f;
};
struct PropX
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    unsigned int m20;
};
struct ArgX
{
    Flg* m0;
    int m4;
    int m8;
    PropX* mC;
    Flg* m10;
};
struct Sub
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int m34;
};

struct GeoX
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    NiBound* worldBound;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    NiTransform m68;
    int unk9c;
    int unka0;
    int unka4;
    int unka8;
    int unkac;
    int unkb0;
    int unkb4;
    Sub* mB8;
    void* mBC;
};
struct StX
{
    GeoX* m0;
};
extern StX* DAT_011f91e0;
extern int DAT_011f91e4;
class LstX
{
  public:
    virtual void a0(), a1(), a2(), a3(), a4(), a5(), a6(), a7(), a8(), a9(), a10(), a11(), a12(), a13(), a14(), a15(),
        a16(), a17(), a18(), a19(), a20(), a21(), a22(), a23(), a24(), a25(), a26(), a27(), a28(), a29();
    virtual void Fn(void* p, GeoX* g, void* q, int z0, int c, ArgX* a, int z1, void* t, void* n, int z2, int one);
};
class OutX
{
  public:
    virtual void b0(), b1(), b2(), b3(), b4(), b5(), b6(), b7(), b8();
    virtual void Fn(Flg* f);
};
void __cdecl BSUtilities_GetInverseWorldMatrix(void* aWorld, void* apSkin, MatX* aOut);
void __cdecl BSRenderState_SetZWriteEnable(int abEnabled, int aeLock);
void __cdecl FUN_00b98380(int auiMask, int aeLock);
void __cdecl UpdatePlaneFromPoint();
class RX
{
  public:
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    OutX* m1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    LstX* m30;
    LstX* m34;
    void ShadowLightShader_SetupGeometryOpt_WorldViewProj(GeoX* apGeometry, void* aWorld);
    void ShadowLightShader_UpdatePipelineZOnlyTexEffect(GeoX* apGeometry, PropX* apBSSProp, StX* apPass);
    void UpdateLightPass(PropX* p, StX* s, MatX m, void* t, int type, void* q);
    void ShadowLightShader_SetupGeometryConstants_AmbientEmittance(PropX* pprop, StX* apRenderPass, GeoX* pgeometry, int pmat);
    void ShadowLightShader_SetupGeometryConstants_ObjToCube(StX* apRenderPass, int epass, void* apSkin, void* aWorld);
    void UpdateWorldMatrix(ArgX* a, void* q, void* t);
    void UpdateEyePosition(int type, void* t, MatX m);
    void ResetTransform(void* q);
    void UpdateScaledValue(PropX* p);
    void ShadowLightShader_SetupGeometryConstants_WorldBoundCenter(GeoX* g);
    void ShadowLightShader_SetupGeometryConstants_HighDetailRange(GeoX* apGeometry);
    void ShadowLightShader_SetupGeometryConstants_LODLandParams(int epass, PropX* pprop, GeoX* pgeometry);
    void ShadowLightShader_SetupGeometryConstants_LandTextureMask(int epass, StX* apRenderPass);
    void ApplyFogAndAlpha(int type, GeoX* g, PropX* p, int c, StX* s, Flg* f);
    void ShadowLightShader_SetupGeometryConstants_RefractionPower(PropX* pprop);
    void ShadowLightShader_SetupGeometryConstants_SimpleShadowClipPlanes(int epass);
    void ShadowLightShader_SetupGeometryConstants_LODTexParams(PropX* pprop);
    void UpdateRenderPass(ArgX* a);
};
#if defined(_M_IX86)
// 0x00b7dab0 still uses local views for the non-effect paths. Verify the
// shared members before handing the original objects to the typed path.
static_assert(offsetof(RX, m1c) == offsetof(BSShader, m_pkD3DRenderState), "Shader render state");
static_assert(offsetof(RX, m30) == offsetof(BSShader, m_spPixelConstantMap), "Pixel constants");
static_assert(offsetof(RX, m34) == offsetof(BSShader, m_spVertexConstantMap), "Vertex constants");
static_assert(offsetof(GeoX, m68) == offsetof(NiAVObject, m_kWorld), "Geometry transform");
static_assert(offsetof(PropX, m20) == offsetof(BSShaderPPLightingProperty, ulFlags), "Property flags");
static_assert(offsetof(StX, m0) == offsetof(BSShaderProperty::ShaderPassEntry, m_pShaderGeometry), "Pass geometry");
static_assert(offsetof(ArgX, mC) == 0x0c, "Effect property");
#endif
// @fnv 0x00b7dab0
// pdb: ShadowLightShader::SetupGeometryConstants | ShadowLightShader.obj | debug, object-file run extension, low
// pdb params: apState
// pdb locals: pgeometry, apSkin, epass, d3dInvWorld, pmaterialProperty, palphaProp, apRenderPass, aWorld, worldBound, pprop, pbufferData
void RX::UpdateRenderPass(ArgX* apArg)
{
    StX* s = DAT_011f91e0;
    GeoX* g = s->m0;
    int type = DAT_011f91e4;
    NiTransform* t = &g->m68;
    NiBound* bound = g->worldBound ? g->worldBound : &::DAT_011f4288;
    int c18 = g->mB8->m34;
    void* q = g->mBC;
    PropX* p = apArg->mC;
    int c = apArg->m8;
    Flg* f = apArg->m0;
    if ((type == 6 || type == 8) && (p->m20 & 0x40000) > 0 && (f->f & 1))
    {
        BSRenderState_SetZWriteEnable(0, 1);
        FUN_00b98380(0, 1);
    }
    MatX m;
    BSUtilities_GetInverseWorldMatrix(t, q, &m);
    if (!q)
        ShadowLightShader_SetupGeometryOpt_WorldViewProj(g, t);
    if (type == 0x250 || type == 0x251)
    {
        // 0x00b7dca4: the pass, property and geometry are borrowed unchanged.
        BSBatchPass::SetupTextureEffect(*reinterpret_cast<BSShader*>(this),
            reinterpret_cast<NiGeometry*>(g), reinterpret_cast<BSShaderPPLightingProperty*>(p),
            reinterpret_cast<BSShaderProperty::ShaderPassEntry*>(s));
    }
    else if (type == 4 || type == 5)
    {
        ShadowLightShader_UpdatePipelineZOnlyTexEffect(g, p, s);
    }
    else
    {
        UpdateLightPass(p, s, m, t, type, q);
        ShadowLightShader_SetupGeometryConstants_AmbientEmittance(p, s, g, c);
        ShadowLightShader_SetupGeometryConstants_ObjToCube(s, type, q, t);
        UpdateWorldMatrix(apArg, q, t);
        UpdateEyePosition(type, t, m);
        ResetTransform(q);
        UpdateScaledValue(p);
        ShadowLightShader_SetupGeometryConstants_WorldBoundCenter(g);
        ShadowLightShader_SetupGeometryConstants_HighDetailRange(g);
        ShadowLightShader_SetupGeometryConstants_LODLandParams(type, p, g);
        ShadowLightShader_SetupGeometryConstants_LandTextureMask(type, s);
        ApplyFogAndAlpha(type, g, p, c, s, f);
        ShadowLightShader_SetupGeometryConstants_RefractionPower(p);
        UpdatePlaneFromPoint();
        ShadowLightShader_SetupGeometryConstants_SimpleShadowClipPlanes(type);
        ShadowLightShader_SetupGeometryConstants_LODTexParams(p);
    }
    LstX* l30 = m30;
    if (l30)
    {
        auto* d = ::DAT_0126f74c->m_spPixelShader.m_pObject;
        if (d)
            l30->Fn(d, g, q, 0, c18, apArg, 0, t, bound, 0, 1);
    }
    LstX* l34 = m34;
    if (l34)
    {
        auto* d = ::DAT_0126f74c->m_spVertexShader.m_pObject;
        if (d)
            l34->Fn(d, g, q, 0, c18, apArg, 0, t, bound, 0, 1);
    }
    if (apArg->m10 && (apArg->m10->f & 1))
        m1c->Fn(apArg->m10);
}
}  // namespace fnv_00b7dab0

namespace fnv_00be9920 {
struct StageReturn
{
    int unk00;
    long unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int refs;
    void __thiscall ReturnToPool();
    __forceinline void IncRefCount()
    {
        ++refs;
    }
    __forceinline void DecRefCount()
    {
        --refs;
        if (refs == 0)
            ReturnToPool();
    }
};
void __cdecl AssignStageFromPool(StageReturn*&);
typedef NiPointer<StageReturn> StagePtr;
int __cdecl ConfigureBeamStage(void* apStage, int aiStageNum, int aiAddressValue, int aiMipFilter, int abAniso);
struct RendObj;
struct StageSub
{
    void __thiscall SetNodeValue(int a, int b, int c);
};
void* __cdecl FUN_00e7f5d0();
struct RendVtbl
{
    void* f0;
    void(__thiscall* release)(RendObj*);
};
typedef long(__stdcall* ImpFn)(volatile long*);
struct RendObj
{
    RendVtbl* vtbl;
    long unk04;
    int unk08;
    int unk0c;
    int unk10;
    void* f14;
    int f18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    StageSub* f30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    RendObj* f44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    RendObj* f5c;
    int unk60;
    int refs;
    __forceinline void SetPixelShader(RendObj* replacement, ImpFn decrement)
    {
        RendObj* old = f5c;
        if (old != replacement)
        {
            if (old && !decrement(&old->unk04))
                old->vtbl->release(old);
            f5c = replacement;
            if (replacement)
                InterlockedIncrement(&replacement->unk04);
        }
    }
    __forceinline void SetVertexShader(RendObj* replacement, ImpFn decrement)
    {
        RendObj* old = f44;
        if (old != replacement)
        {
            if (old && !decrement(&old->unk04))
                old->vtbl->release(old);
            f44 = replacement;
            if (replacement)
                InterlockedIncrement(&replacement->unk04);
        }
    }
    void FUN_00e80190();
    __forceinline void IncRefCount()
    {
        ++refs;
    }
    __forceinline void DecRefCount()
    {
        if (--refs == 0)
            FUN_00e80190();
    }
    __forceinline unsigned int GetStageCount() const
    {
        return f18;
    }
    __forceinline void SetState(int state, int value, int enabled)
    {
        if (!f30)
            f30 = (StageSub*)FUN_00e7f5d0();
        f30->SetNodeValue(state, value, enabled);
    }
};

struct RendObj2
{
    void __thiscall NiD3DPass_SetStage(void* a, void* b);
    void __thiscall FUN_00e80190();
    void __thiscall NiD3DPass_SetPixelShader(RendObj* a);
    void __thiscall NiD3DPass_SetVertexShader(RendObj* a);
};
typedef NiPointer<RendObj> SPtr;
struct PassObj : RendObj
{
    __forceinline void DecRefCount()
    {
        int& r = refs;
        if (--r == 0)
            FUN_00e80190();
    }
};
typedef NiPointer<PassObj> PassPtr;

extern SPtr DAT_011fe940;
extern SPtr DAT_011fe944;
extern SPtr DAT_011fe948;
extern SPtr DAT_011fe94c;
extern RendObj* DAT_011fddcc;
extern RendObj* DAT_011fddd0;
extern RendObj* DAT_011fde08;
extern RendObj* DAT_011fde0c;
extern RendObj* DAT_011fdac0;
extern RendObj* DAT_011fdac4;

// Configures four global render objects by adding a stage if needed, setting pixel/vertex shaders, render states, and associated global values.
// @fnv 0x00be9920
// src: COMMUNITY 0x00be9920
// pdb: ShadowLightShader::PresetFogPasses_1x | ShadowLightShader_Preset_1x.obj | retail, upstream name already matches, high
// pdb locals: sppass, spstage
void __cdecl ShadowLightShader_PresetFogPasses_1x()
{
    SPtr pRendObj;
    StagePtr stage;
    pRendObj = DAT_011fe940;
    if (pRendObj->GetStageCount() < 1)
    {
        AssignStageFromPool(stage.m_pObject);
        ConfigureBeamStage(stage.m_pObject, 0, 1, 2, 1);
        ((RendObj2*)pRendObj.m_pObject)->NiD3DPass_SetStage(pRendObj->f14, stage.m_pObject);
    }
    pRendObj->SetPixelShader(DAT_011fddcc, InterlockedDecrement);
    pRendObj->SetVertexShader(DAT_011fdac0, InterlockedDecrement);
    pRendObj->SetState(27, 1, 1);
    pRendObj->SetState(19, 5, 1);
    pRendObj->SetState(20, 6, 1);
    pRendObj->SetState(15, 0, 1);
    pRendObj->SetState(7, 1, 1);
    pRendObj->SetState(23, 3, 1);
    pRendObj->SetState(14, 0, 1);
    BSBatchPass::vertexEnable[594] = 768;
    BSBatchPass::pixelEnable[594] = 0;
    BSBatchPass::vertexDisable[594] = 0x300;

    pRendObj = DAT_011fe944;
    if (pRendObj->GetStageCount() < 1)
    {
        AssignStageFromPool(stage.m_pObject);
        ConfigureBeamStage(stage.m_pObject, 0, 1, 2, 1);
        ((RendObj2*)pRendObj.m_pObject)->NiD3DPass_SetStage(pRendObj->f14, stage.m_pObject);
    }
    pRendObj->SetPixelShader(DAT_011fddd0, InterlockedDecrement);
    pRendObj->SetVertexShader(DAT_011fdac4, InterlockedDecrement);
    pRendObj->SetState(27, 1, 1);
    pRendObj->SetState(19, 5, 1);
    pRendObj->SetState(20, 6, 1);
    pRendObj->SetState(15, 0, 1);
    pRendObj->SetState(7, 1, 1);
    pRendObj->SetState(23, 3, 1);
    pRendObj->SetState(14, 0, 1);
    BSBatchPass::vertexEnable[595] = 768;
    BSBatchPass::pixelEnable[595] = 0;
    BSBatchPass::vertexDisable[595] = 0x300;

    pRendObj = DAT_011fe948;
    if (pRendObj->GetStageCount() < 1)
    {
        AssignStageFromPool(stage.m_pObject);
        ConfigureBeamStage(stage.m_pObject, 0, 1, 2, 1);
        ((RendObj2*)pRendObj.m_pObject)->NiD3DPass_SetStage(pRendObj->f14, stage.m_pObject);
    }
    pRendObj->SetPixelShader(DAT_011fde08, InterlockedDecrement);
    pRendObj->SetVertexShader(DAT_011fdac0, InterlockedDecrement);
    pRendObj->SetState(27, 1, 1);
    pRendObj->SetState(19, 5, 1);
    pRendObj->SetState(20, 6, 1);
    pRendObj->SetState(15, 0, 1);
    pRendObj->SetState(7, 1, 1);
    pRendObj->SetState(23, 3, 1);
    pRendObj->SetState(14, 0, 1);
    BSBatchPass::vertexEnable[596] = 2816;
    BSBatchPass::pixelEnable[596] = 0;
    BSBatchPass::vertexDisable[596] = 0x300;

    pRendObj = DAT_011fe94c;
    if (pRendObj->GetStageCount() < 1)
    {
        AssignStageFromPool(stage.m_pObject);
        ConfigureBeamStage(stage.m_pObject, 0, 1, 2, 1);
        ((RendObj2*)pRendObj.m_pObject)->NiD3DPass_SetStage(pRendObj->f14, stage.m_pObject);
    }
    pRendObj->SetPixelShader(DAT_011fde0c, InterlockedDecrement);
    pRendObj->SetVertexShader(DAT_011fdac4, InterlockedDecrement);
    pRendObj->SetState(27, 1, 1);
    pRendObj->SetState(19, 5, 1);
    pRendObj->SetState(20, 6, 1);
    pRendObj->SetState(15, 0, 1);
    pRendObj->SetState(7, 1, 1);
    pRendObj->SetState(23, 3, 1);
    pRendObj->SetState(14, 0, 1);
    BSBatchPass::vertexEnable[597] = 2816;
    BSBatchPass::pixelEnable[597] = 0;
    BSBatchPass::vertexDisable[597] = 0x300;
}
}  // namespace fnv_00be9920
