#include "../../include/FnvFloatConstants.h"
#include "../../include/ImageSpaceLighting.h"
#include "../../include/BSShaderLevels.h"
// bsshader/lighting30shader.cpp: SM3ShaderLoader, Shadow, Lighting, MapOwner and more (36 functions)

#include "NiShaderRTTI.h"
#include "../../include/BSShaderFactories.h"
#include "bsbatchrenderer_render_state.h"
#include "lighting30shader_masks.h"
#include "lighting30shader_arrays.h"
#include "../../include/NiD3DVertexShader.h"
#include "../../include/NiD3DPixelShader.h"
#include "../../include/NiPointer.h"
#include "bsshadermanager_decls.h"
#include "../../include/BSFogProperty.h"
#include "../../include/BSShader.h"
#include "../../include/BSShaderManager.h"
#include "../../include/BSShaderAccumulator.h"
#include "../../include/NiD3DDefaultShader.h"
#include "../../include/NiD3DPass.h"
#include "../../include/NiD3DShader.h"
#include "../../include/NiD3DShaderDeclaration.h"
#include "../../include/NiD3DShaderInterface.h"
#include "../../include/NiShader.h"
#include "../../include/NiShaderDeclaration.h"
#include "../../include/NiD3DGPUProgramCache.h"
#include "../../include/NiD3DShaderConstantMap.h"
#include "../../include/NiColorA.h"
#include "../../include/NiDefaultBound.h"
#include "../../include/NiPoint4.h"
#include "../../include/NiPoint3.h"
#include "../../include/NiCameraOrigin.h"

inline NiColorA NiColorA::operator*(float fScalar) const
{
    NiColorA out = *this;
    out.r *= fScalar;
    out.g *= fScalar;
    out.b *= fScalar;
    out.a *= fScalar;
    return out;
}


inline NiPoint3::NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ)
{}
inline NiPoint3 NiPoint3::operator-(const NiPoint3& point) const
{
    return NiPoint3(x - point.x, y - point.y, z - point.z);
}

// Unit-private C++03 declaration closure. No authored helper bodies.
// PC layout and ordered virtual declarations: see NOTES and community_virtual_declarations.json.

#include <stddef.h>
#include <stdio.h>
#include <string.h>
class NiTexture;
typedef unsigned int UInt32;
typedef unsigned short UInt16;
#define LIGHTING30_JOIN2(a, b) a##b
#define LIGHTING30_JOIN(a, b) LIGHTING30_JOIN2(a, b)
#define LIGHTING30_ASSERT(x) typedef char LIGHTING30_JOIN(lighting30_assert_, __LINE__)[(x) ? 1 : -1]
LIGHTING30_ASSERT(sizeof(void*) == 4);
class NiRTTI;
class NiNode;
class BSFadeNode;
class BSMultiBoundNode;
class NiGeometry;
class NiTriBasedGeom;
class NiTriStrips;
class NiTriShape;
class BSSegmentedTriShape;
class BSResizableTriShape;
class NiParticles;
class NiLines;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class NiSkinInstance;
class NiGeometryBufferData;
class NiPropertyState;
class NiDynamicEffectState;
class NiTransform;
class NiShaderConstantMap;
class NiGPUProgram;
class NiDX9ShaderDeclaration;

class D3DRenderStateGroup;
class NiShaderConstantMapEntry;
class Lighting30ShaderProperty;
class ShaderPassRenderer;
class NiDX9RenderState;
class NiDX9VertexBufferManager;
class NiVBChip;
class NiGeometryData;
class CloningProcess;
class NiStream;
class NiObjectGroup;
class NiControllerManager;
struct IDirect3DDevice9;
struct IDirect3DVertexDeclaration9;
typedef IDirect3DDevice9* LPDIRECT3DDEVICE9;
typedef IDirect3DVertexDeclaration9* LPDIRECT3DVERTEXDECLARATION9;
template <class T> class NiTPrimitiveArray;

class BSShaderProperty;
#include "../../include/NiMemObject.h"
LIGHTING30_ASSERT(sizeof(NiRefObject) == 8);
LIGHTING30_ASSERT(sizeof(NiObject) == 8);
LIGHTING30_ASSERT(sizeof(NiShader) == 0x14);
LIGHTING30_ASSERT(sizeof(NiD3DShaderInterface) == 0x24);
LIGHTING30_ASSERT(sizeof(NiD3DShader) == 0x3c);
LIGHTING30_ASSERT(sizeof(NiD3DDefaultShader) == 0x5c);
LIGHTING30_ASSERT(sizeof(BSShader) == 0x6c);
LIGHTING30_ASSERT(sizeof(NiD3DShaderDeclaration) == 0x2c);
#include "../../include/NiDX9ShaderDeclaration.h"
#ifndef _WIN64
static_assert(sizeof(NiDX9ShaderDeclaration) == 0x38, "PC DX9 vertex declaration");
#endif
#include "lighting30shader.h"
#include "BSSkinBinding.h"
#include "lighting30shader_textures.h"
#include "../../include/BSShaderStage.h"
#include "../../include/NiPropertyState.h"
#include "../../include/NiStencilProperty.h"
#include "../../include/NiGeometry.h"
#include "../../include/NiGeometryData.h"
#include "../../include/BSShaderProperty.h"
#include "../../include/BSShaderLightingProperty.h"
#ifndef _WIN64
static_assert(offsetof(NiGeometryData, m_pkColor) == 0x28, "PC vertex colors");
static_assert(offsetof(BSShaderProperty, ulFlags) == 0x20, "PC shader flags");
#endif
LIGHTING30_ASSERT(sizeof(Lighting30Shader) == 0xa4);
LIGHTING30_ASSERT(offsetof(Lighting30Shader, m_spFillColorConstantMap) == 0x6c);
LIGHTING30_ASSERT(offsetof(Lighting30Shader, m_spSecondPassConstantMap) == 0x78);
LIGHTING30_ASSERT(offsetof(Lighting30Shader, m_pVertexDeclaration1) == 0x7c);
LIGHTING30_ASSERT(offsetof(Lighting30Shader, m_pVertexDeclaration2) == 0x80);
LIGHTING30_ASSERT(offsetof(Lighting30Shader, m_pVertexDeclaration3) == 0x84);
LIGHTING30_ASSERT(offsetof(Lighting30Shader, m_pVertexDeclaration4) == 0x88);
LIGHTING30_ASSERT(offsetof(Lighting30Shader, m_pVertexDeclaration5) == 0x8c);
LIGHTING30_ASSERT(offsetof(Lighting30Shader, m_pVertexDeclaration6) == 0x90);
LIGHTING30_ASSERT(offsetof(Lighting30Shader, m_pVertexDeclaration7) == 0x94);
LIGHTING30_ASSERT(offsetof(Lighting30Shader, m_pVertexDeclaration8) == 0x98);
LIGHTING30_ASSERT(offsetof(Lighting30Shader, m_pGeometryBufferData) == 0x9c);
LIGHTING30_ASSERT(offsetof(Lighting30Shader, m_uiShaderOptions) == 0xa0);
extern NiRenderer* DAT_011f9508;
extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(volatile long*);
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(volatile long*);

// Natural new-expression exception cleanup; no fabricated lifetime helpers.
// PC virtual slots and cross-platform names are documented in NOTES.md.
// Builds eight shader declarations with vertex entries, creates a Lighting30Shader, assigns the non-color declarations to its slots, and initializes it.
// @fnv 0x00bbd0d0
// pdb: Lighting30Shader::CreateShader | Lighting30Shader.obj | retail, upstream name already matches, high
// pdb locals: pshaderDeclVC, pshaderDecl, pskinnedShaderDecl, pshaderDeclNC, pskinnedShaderDeclVCNC, pskinnedShaderDeclVC, pskinnedShaderDeclNC, ubyte, pshader, pshaderDeclVCNC
NiShader* BSShaderFactories::CreateLighting30()
{
    NiDX9ShaderDeclaration* declaration = NiDX9ShaderDeclaration::Create(::DAT_011f9508, 6, 1);
    NiDX9ShaderDeclaration* declarationNC = NiDX9ShaderDeclaration::Create(::DAT_011f9508, 6, 1);
    NiDX9ShaderDeclaration* skinnedDeclaration = NiDX9ShaderDeclaration::Create(::DAT_011f9508, 8, 1);
    NiDX9ShaderDeclaration* skinnedDeclarationNC = NiDX9ShaderDeclaration::Create(::DAT_011f9508, 8, 1);
    NiDX9ShaderDeclaration* vertexColorDeclaration = NiDX9ShaderDeclaration::Create(::DAT_011f9508, 6, 1);
    NiDX9ShaderDeclaration* vertexColorDeclarationNC = NiDX9ShaderDeclaration::Create(::DAT_011f9508, 6, 1);
    NiDX9ShaderDeclaration* skinnedVertexColorDeclaration = NiDX9ShaderDeclaration::Create(::DAT_011f9508, 8, 1);
    NiDX9ShaderDeclaration* skinnedVertexColorDeclarationNC = NiDX9ShaderDeclaration::Create(::DAT_011f9508, 8, 1);
    declaration->SetEntry(0, 0, (NiShaderDeclaration::ShaderParameter)0, (NiShaderDeclaration::ShaderParameterType)2,
                          0);
    declaration->SetEntry(1, 3, (NiShaderDeclaration::ShaderParameter)3, (NiShaderDeclaration::ShaderParameterType)2,
                          0);
    declaration->SetEntry(2, 7, (NiShaderDeclaration::ShaderParameter)5, (NiShaderDeclaration::ShaderParameterType)1,
                          0);
    declaration->SetEntry(3, 14, (NiShaderDeclaration::ShaderParameter)13, (NiShaderDeclaration::ShaderParameterType)2,
                          0);
    declaration->SetEntry(4, 15, (NiShaderDeclaration::ShaderParameter)14, (NiShaderDeclaration::ShaderParameterType)2,
                          0);
    declarationNC->SetEntry(0, 0, (NiShaderDeclaration::ShaderParameter)0, (NiShaderDeclaration::ShaderParameterType)2,
                            0);
    declarationNC->SetEntry(1, 3, (NiShaderDeclaration::ShaderParameter)3, (NiShaderDeclaration::ShaderParameterType)2,
                            0);
    declarationNC->SetEntry(2, 7, (NiShaderDeclaration::ShaderParameter)5, (NiShaderDeclaration::ShaderParameterType)1,
                            0);
    declarationNC->SetEntry(3, 14, (NiShaderDeclaration::ShaderParameter)13,
                            (NiShaderDeclaration::ShaderParameterType)2, 0);
    declarationNC->SetEntry(4, 15, (NiShaderDeclaration::ShaderParameter)14,
                            (NiShaderDeclaration::ShaderParameterType)2, 0);
    declaration->GetD3DDeclaration();
    declarationNC->GetD3DDeclaration();
    vertexColorDeclaration->SetEntry(0, 0, (NiShaderDeclaration::ShaderParameter)0,
                                     (NiShaderDeclaration::ShaderParameterType)2, 0);
    vertexColorDeclaration->SetEntry(1, 3, (NiShaderDeclaration::ShaderParameter)3,
                                     (NiShaderDeclaration::ShaderParameterType)2, 0);
    vertexColorDeclaration->SetEntry(2, 5, (NiShaderDeclaration::ShaderParameter)4,
                                     (NiShaderDeclaration::ShaderParameterType)3, 0);
    vertexColorDeclaration->SetEntry(3, 7, (NiShaderDeclaration::ShaderParameter)5,
                                     (NiShaderDeclaration::ShaderParameterType)1, 0);
    vertexColorDeclaration->SetEntry(4, 14, (NiShaderDeclaration::ShaderParameter)13,
                                     (NiShaderDeclaration::ShaderParameterType)2, 0);
    vertexColorDeclaration->SetEntry(5, 15, (NiShaderDeclaration::ShaderParameter)14,
                                     (NiShaderDeclaration::ShaderParameterType)2, 0);
    vertexColorDeclarationNC->SetEntry(0, 0, (NiShaderDeclaration::ShaderParameter)0,
                                       (NiShaderDeclaration::ShaderParameterType)2, 0);
    vertexColorDeclarationNC->SetEntry(1, 3, (NiShaderDeclaration::ShaderParameter)3,
                                       (NiShaderDeclaration::ShaderParameterType)2, 0);
    vertexColorDeclarationNC->SetEntry(2, 5, (NiShaderDeclaration::ShaderParameter)4,
                                       (NiShaderDeclaration::ShaderParameterType)3, 0);
    vertexColorDeclarationNC->SetEntry(3, 7, (NiShaderDeclaration::ShaderParameter)5,
                                       (NiShaderDeclaration::ShaderParameterType)1, 0);
    vertexColorDeclarationNC->SetEntry(4, 14, (NiShaderDeclaration::ShaderParameter)13,
                                       (NiShaderDeclaration::ShaderParameterType)2, 0);
    vertexColorDeclarationNC->SetEntry(5, 15, (NiShaderDeclaration::ShaderParameter)14,
                                       (NiShaderDeclaration::ShaderParameterType)2, 0);
    vertexColorDeclaration->GetD3DDeclaration();
    vertexColorDeclarationNC->GetD3DDeclaration();
    skinnedDeclaration->SetEntry(0, 0, (NiShaderDeclaration::ShaderParameter)0,
                                 (NiShaderDeclaration::ShaderParameterType)2, 0);
    skinnedDeclaration->SetEntry(1, 1, (NiShaderDeclaration::ShaderParameter)1,
                                 (NiShaderDeclaration::ShaderParameterType)3, 0);
    skinnedDeclaration->SetEntry(2, 2, (NiShaderDeclaration::ShaderParameter)2,
                                 (NiShaderDeclaration::ShaderParameterType)4, 0);
    skinnedDeclaration->SetEntry(3, 3, (NiShaderDeclaration::ShaderParameter)3,
                                 (NiShaderDeclaration::ShaderParameterType)2, 0);
    skinnedDeclaration->SetEntry(4, 7, (NiShaderDeclaration::ShaderParameter)5,
                                 (NiShaderDeclaration::ShaderParameterType)1, 0);
    skinnedDeclaration->SetEntry(5, 14, (NiShaderDeclaration::ShaderParameter)13,
                                 (NiShaderDeclaration::ShaderParameterType)2, 0);
    skinnedDeclaration->SetEntry(6, 15, (NiShaderDeclaration::ShaderParameter)14,
                                 (NiShaderDeclaration::ShaderParameterType)2, 0);
    skinnedDeclarationNC->SetEntry(0, 0, (NiShaderDeclaration::ShaderParameter)0,
                                   (NiShaderDeclaration::ShaderParameterType)2, 0);
    skinnedDeclarationNC->SetEntry(1, 1, (NiShaderDeclaration::ShaderParameter)1,
                                   (NiShaderDeclaration::ShaderParameterType)3, 0);
    skinnedDeclarationNC->SetEntry(2, 2, (NiShaderDeclaration::ShaderParameter)2,
                                   (NiShaderDeclaration::ShaderParameterType)4, 0);
    skinnedDeclarationNC->SetEntry(3, 3, (NiShaderDeclaration::ShaderParameter)3,
                                   (NiShaderDeclaration::ShaderParameterType)2, 0);
    skinnedDeclarationNC->SetEntry(4, 7, (NiShaderDeclaration::ShaderParameter)5,
                                   (NiShaderDeclaration::ShaderParameterType)1, 0);
    skinnedDeclarationNC->SetEntry(5, 14, (NiShaderDeclaration::ShaderParameter)13,
                                   (NiShaderDeclaration::ShaderParameterType)2, 0);
    skinnedDeclarationNC->SetEntry(6, 15, (NiShaderDeclaration::ShaderParameter)14,
                                   (NiShaderDeclaration::ShaderParameterType)2, 0);
    skinnedDeclaration->GetD3DDeclaration();
    skinnedDeclarationNC->GetD3DDeclaration();
    skinnedVertexColorDeclaration->SetEntry(0, 0, (NiShaderDeclaration::ShaderParameter)0,
                                            (NiShaderDeclaration::ShaderParameterType)2, 0);
    skinnedVertexColorDeclaration->SetEntry(1, 1, (NiShaderDeclaration::ShaderParameter)1,
                                            (NiShaderDeclaration::ShaderParameterType)3, 0);
    skinnedVertexColorDeclaration->SetEntry(2, 2, (NiShaderDeclaration::ShaderParameter)2,
                                            (NiShaderDeclaration::ShaderParameterType)4, 0);
    skinnedVertexColorDeclaration->SetEntry(3, 3, (NiShaderDeclaration::ShaderParameter)3,
                                            (NiShaderDeclaration::ShaderParameterType)2, 0);
    skinnedVertexColorDeclaration->SetEntry(4, 5, (NiShaderDeclaration::ShaderParameter)4,
                                            (NiShaderDeclaration::ShaderParameterType)3, 0);
    skinnedVertexColorDeclaration->SetEntry(5, 7, (NiShaderDeclaration::ShaderParameter)5,
                                            (NiShaderDeclaration::ShaderParameterType)1, 0);
    skinnedVertexColorDeclaration->SetEntry(6, 14, (NiShaderDeclaration::ShaderParameter)13,
                                            (NiShaderDeclaration::ShaderParameterType)2, 0);
    skinnedVertexColorDeclaration->SetEntry(7, 15, (NiShaderDeclaration::ShaderParameter)14,
                                            (NiShaderDeclaration::ShaderParameterType)2, 0);
    skinnedVertexColorDeclarationNC->SetEntry(0, 0, (NiShaderDeclaration::ShaderParameter)0,
                                              (NiShaderDeclaration::ShaderParameterType)2, 0);
    skinnedVertexColorDeclarationNC->SetEntry(1, 1, (NiShaderDeclaration::ShaderParameter)1,
                                              (NiShaderDeclaration::ShaderParameterType)3, 0);
    skinnedVertexColorDeclarationNC->SetEntry(2, 2, (NiShaderDeclaration::ShaderParameter)2,
                                              (NiShaderDeclaration::ShaderParameterType)4, 0);
    skinnedVertexColorDeclarationNC->SetEntry(3, 3, (NiShaderDeclaration::ShaderParameter)3,
                                              (NiShaderDeclaration::ShaderParameterType)2, 0);
    skinnedVertexColorDeclarationNC->SetEntry(4, 5, (NiShaderDeclaration::ShaderParameter)4,
                                              (NiShaderDeclaration::ShaderParameterType)3, 0);
    skinnedVertexColorDeclarationNC->SetEntry(5, 7, (NiShaderDeclaration::ShaderParameter)5,
                                              (NiShaderDeclaration::ShaderParameterType)1, 0);
    skinnedVertexColorDeclarationNC->SetEntry(6, 14, (NiShaderDeclaration::ShaderParameter)13,
                                              (NiShaderDeclaration::ShaderParameterType)2, 0);
    skinnedVertexColorDeclarationNC->SetEntry(7, 15, (NiShaderDeclaration::ShaderParameter)14,
                                              (NiShaderDeclaration::ShaderParameterType)2, 0);
    skinnedVertexColorDeclaration->GetD3DDeclaration();
    skinnedVertexColorDeclarationNC->GetD3DDeclaration();
    Lighting30Shader* shader =
        new Lighting30Shader(declaration, skinnedDeclaration, vertexColorDeclaration, skinnedVertexColorDeclaration);
    shader->Initialize();
    shader->m_pVertexDeclaration2 = declarationNC;
    shader->m_pVertexDeclaration4 = vertexColorDeclarationNC;
    shader->m_pVertexDeclaration6 = skinnedDeclarationNC;
    shader->m_pVertexDeclaration8 = skinnedVertexColorDeclarationNC;
    shader->InitializeShaderData();
    shader->InitShaderConstants();
    shader->ConfigureShaderPass();
    shader->UseShaderDeclaration(declaration);
    return shader;
}

#include "lighting30shader_packet.h"
template <class T> inline NiPointer<T>::NiPointer() : m_pObject(nullptr) {}

extern NiColorA DAT_011a9bd0;
bool DAT_01200bf4, DAT_01200bf5;

namespace Lighting30 {
// 011ae60c: reduced by construction on pre-SM3 renderers.
static int lightLimit = 20;
NiPointer<NiD3DPixelShader> pixelShaders[50], alternatePixelShaders[50];
NiPointer<NiD3DVertexShader> vertexShaders[57];

static void ResetShaders()
{
    for (auto& vertex : vertexShaders)
        vertex = nullptr;
    for (unsigned i = 0; i < sizeof(pixelShaders) / sizeof(pixelShaders[0]); ++i)
    {
        pixelShaders[i] = nullptr;
        alternatePixelShaders[i] = nullptr;
    }
}

NiPointer<NiShaderConstantMapEntry> vertexEntries[17], pixelEntries[10];
bool vertexEnabled[17], pixelEnabled[10];
Lighting30Packet4 vertexData[164], pixelData[63];
bool vertexCacheInitialized;

static Lighting30Packet4 DefaultPacket()
{
    return {DAT_011a9bd0.r, DAT_011a9bd0.g, DAT_011a9bd0.b, DAT_011a9bd0.a};
}

static void ResetConstants()
{
    for (auto& entry : vertexEntries)
        entry = nullptr;
    for (auto& entry : pixelEntries)
        entry = nullptr;
    // PC fills the tables by forward-propagating one float4. Overlapping
    // memcpy is not a portable way to express a repeated register value.
    const auto initial = DefaultPacket();
    for (auto& value : vertexData)
        value = initial;
    for (auto& value : pixelData)
        value = initial;
}

template <size_t N>
static void EnableEntries(NiPointer<NiShaderConstantMapEntry> (&entries)[N], bool (&enabled)[N], unsigned mask)
{
    for (unsigned i = 0; i < N; ++i)
    {
        bool on = (mask & (2u << i)) != 0;
        if (auto* entry = entries[i].m_pObject)
            SetEnabled(entry, on);
        enabled[i] = on;
    }
}
}  // namespace Lighting30

// @fnv 0x00bbb840
// pdb: Lighting30Shader::ResetPerFrameConstantData | Lighting30Shader.obj | retail, call graph, medium
void Lighting30Shader::InvalidateShaderConstants()
{
    Lighting30::pixelData[0] = Lighting30::DefaultPacket();
    Lighting30::SetEnabled(Lighting30::pixelEntries[0].m_pObject, true);
    DAT_01200bf4 = true;
    DAT_01200bf5 = true;
}

// Also emit the first clean packet after a dirty one.
// @fnv 0x00bbb790
void __cdecl ApplyLighting30Packet(const Lighting30Packet4* apPacket, bool param_2)
{
    Lighting30::pixelData[0] = *apPacket;
    Lighting30::SetEnabled(Lighting30::pixelEntries[0].m_pObject, param_2 || DAT_01200bf4);
    DAT_01200bf4 = param_2;
}

extern char* DAT_011f91c8;

// @fnv 0x00bbbcf0
void __stdcall UpdatePositionOffset(const NiPoint3& pos)
{
    if (Lighting30::Enabled(Lighting30::vertexEntries[12].m_pObject))
    {
        NiPoint3 offset = *(NiPoint3*)(DAT_011f91c8 + 0x1e4);
        NiPoint3 diff = pos - DAT_011f474c - offset;
        Lighting30::vertexData[39].x = diff.x;
        Lighting30::vertexData[39].y = diff.y;
        Lighting30::vertexData[39].z = diff.z;
    }
}

// @fnv 0x00bbbda0
// src: COMMUNITY 0x00bbbda0
// pdb: Lighting30Shader::SetupGeometryConstants_HairTint | Lighting30Shader.obj | debug, upstream name already matches, high
// pdb params: pprop
void __stdcall Lighting30Shader_SetupGeometryConstants_HairTint(const char* pprop)
{
    if (Lighting30::Enabled(Lighting30::pixelEntries[2].m_pObject))
    {
        memcpy(&Lighting30::pixelData[2], pprop + 0x84, sizeof(Lighting30Packet4));
    }
}

extern const float g_011c3bb8_arg1;

// @fnv 0x00bbbdf0
// src: COMMUNITY 0x00bbbdf0
// pdb: Lighting30Shader::SetupGeometryConstants_RefractionPower | Lighting30Shader.obj | debug, upstream name already matches, high
// pdb params: pprop
void __fastcall Lighting30Shader_SetupGeometryConstants_RefractionPower(void* this_ptr, int, char* param_1)
{
    if (Lighting30::Enabled(Lighting30::pixelEntries[5].m_pObject))
    {
        Lighting30::pixelData[6].x = *(float*)(param_1 + 0xe0);
        if ((*(unsigned int*)(param_1 + 0x24) & 0x10) > 0)
        {
            Lighting30::pixelData[6].y = g_011c3bb8_arg1;
        }
        else
        {
            Lighting30::pixelData[6].y = 1.0f;
        }
    }
}


struct DummyVTable
{
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5c();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6c();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7c();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8c();
    virtual void v90();
    virtual void v94();
    virtual void v98();
    virtual void v9c();
    virtual void va0();
    virtual void va4();
    virtual void va8();
    virtual void vac();
    virtual void vb0();
    virtual void vb4();
    virtual void vb8();
    virtual void vbc();
    virtual void vc0();
    virtual void vc4();
    virtual void vc8();
    virtual void vcc();
    virtual void vd0();
    virtual void vd4();
    virtual void vd8();
    virtual void vdc();
    virtual void ve0();
    virtual void ve4();
    virtual void ve8();
    virtual void vec();
    virtual void vf0();
    virtual int vf4(int, int);
};

// @fnv 0x00bbbe30
// src: COMMUNITY 0x00bbbe30
// pdb: Lighting30Shader::SetupGeometryConstants_Envmap | Lighting30Shader.obj | retail, upstream name already matches, high
// pdb params: apProp
// pdb locals: pmasktex
void __fastcall Lighting30Shader_SetupGeometryConstants_Envmap(void* this_ptr, int edx_unused, DummyVTable* param_1)
{
    if (Lighting30::Enabled(Lighting30::pixelEntries[7].m_pObject))
    {
        if (param_1->vf4(5, 0) != 0)
            Lighting30::pixelData[11].w = 1.0f;
        else
            Lighting30::pixelData[11].w = 0.0f;
        Lighting30::pixelData[11].z = *(float*)((char*)param_1 + 0x30);
    }
}

extern unsigned int DAT_011f91e4;

// @fnv 0x00bbc5c0
void Lighting30Shader::SetBlendAlpha(NiPropertyState* state)
{
    if ((DAT_011f91e4 < 0x1cc || DAT_011f91e4 > 0x1dc) && (DAT_011f91e4 < 0x1bd || DAT_011f91e4 > 0x1c3) &&
        (DAT_011f91e4 < 0x1e0 || DAT_011f91e4 > 0x1e1) && (DAT_011f91e4 < 0x2d8 || DAT_011f91e4 > 0x2ef))
    {
        BSShader::SetBlendAlpha(state);
    }
}

// @fnv 0x00bbd820
// src: XBOX_PDB 0x00bbd820
// pdb: Lighting30Shader::GetShaderDecl | Lighting30Shader.obj | retail, upstream name already matches, high
// pdb params: apGeometry, apProperty
// pdb locals: bvertexcolors, pniagd, pbsagd
NiDX9ShaderDeclaration* Lighting30Shader::GetShaderDeclaration(NiGeometry* geometry, BSShaderProperty* property)
{
    const bool vertexColors = geometry->m_spModelData.m_pObject->m_pkColor != nullptr ||
                              (property->ulFlags[1] & 0x20) != 0;
    if (property->ulFlags[0] & 2)
        return vertexColors ? m_pVertexDeclaration7.m_pObject : m_pVertexDeclaration5.m_pObject;
    return vertexColors ? m_pVertexDeclaration3.m_pObject : m_pVertexDeclaration1.m_pObject;
}

// @fnv 0x00bbeef0
// src: XBOX_PDB 0x00bbeef0
// pdb: Lighting30Shader::PostGeometry | Lighting30Shader.obj | retail, upstream name already matches, high
// pdb params: apState
// pdb locals: auiCurrentPass
void Lighting30Shader::PostRenderSetup(NiPropertyState* state)
{
    const unsigned pass = DAT_011f91e4;
    if (pass == 0x1e0 || pass == 0x1e1)
        BSRenderState_SetZFunc(3, 0);

    auto* stencil = static_cast<NiStencilProperty*>(state->m_aspProps[NiProperty::STENCIL]);
    if (stencil && (stencil->mode & 1))
        UpdateRendererStateCount(false, 0);

    if (pass - 0x1d3 <= 3)
    {
        auto* alpha = static_cast<NiAlphaProperty*>(state->m_aspProps[NiProperty::ALPHA]);
        if (alpha->m_uFlags & 1)
        {
            --DAT_011ff9d8[1];
            BSRenderState_SetZWriteEnable(1, 0);
        }
    }
}


// @fnv 0x00bbc9b0
// src: XBOX_PDB 0x00bbc9b0
const NiRTTI* Lighting30Shader::GetRTTI() const
{
    return &NiShaderTypes::Lighting30Shader;
}

// @fnv 0x00bbb7f0
void Lighting30Shader::ClearAllTextureStages()
{
    for (auto& pass : Lighting30::passes)
        ClearTextureStages(pass.m_pObject);
}

// Stage textures are borrowed; clearing a binding does not release the source.
// @fnv 0x00bbc610
// src: COMMUNITY 0x00bbc610
// pdb: Lighting30Shader::ClearUnusedStages | Lighting30Shader.obj | debug, upstream name already matches, high
// pdb params: apPass, auiFirstUnusedStage
// pdb locals: pstage, istage
void __stdcall Lighting30Shader_ClearUnusedStages(NiD3DPass* pass, unsigned first)
{
    for (unsigned i = first; i < pass->m_uiStageCount; ++i)
        if (auto* stage = pass->m_kStages.m_pBase[i].m_pObject)
            stage->m_pkTexture = nullptr;
}

struct P4_bbb890
{
    float x, y, z, w;
    P4_bbb890()
    {}
    P4_bbb890(float a, float b, float c, float d)
    {
        x = a;
        y = b;
        z = c;
        w = d;
    }
};
struct M_bbb890
{
    float m[16];
};
struct Obj_bbb890
{
    char pad[0x30];
    float f30;
};
extern char* DAT_011f91c8;
extern P4_bbb890 DAT_011fa2a0;
NiPoint3* __stdcall D3DXVec3TransformCoord_00ee6df8(NiPoint3*, const NiPoint3*, const M_bbb890*);

// @fnv 0x00bbb890
void __stdcall UpdateTransformedPosition(M_bbb890 kMat, Obj_bbb890* pObject)
{
    if (Lighting30::Enabled(Lighting30::vertexEntries[9].m_pObject) || Lighting30::Enabled(Lighting30::pixelEntries[1].m_pObject))
    {
        P4_bbb890 kWorldPosition = DAT_011fa2a0;
        NiPoint3 kPos;
        kPos = NiPoint3(kWorldPosition.x, kWorldPosition.y, kWorldPosition.z);
        NiPoint3 kCam = *(NiPoint3*)(DAT_011f91c8 + 0x1e4);
        kPos += kCam;
        NiPoint3 kIn(kPos.x, kPos.y, kPos.z);
        D3DXVec3TransformCoord_00ee6df8(&kPos, &kIn, &kMat);
        Lighting30::vertexData[40] = {kPos.x, kPos.y, kPos.z, 1.0f};
        Lighting30::pixelData[1] = {kPos.x, kPos.y, kPos.z, pObject->f30};
    }
}

// Calls Initialize, releases all cached objects in the global arrays, clears the packet arrays, and returns true.
// @fnv 0x00bbce70
// src: XBOX_PDB 0x00bbce70
// pdb: Lighting30Shader::Initialize | Lighting30Shader.obj | retail, upstream name already matches, high
// pdb locals: i
bool Lighting30Shader::Initialize()
{
    BSShader::Initialize();
    Lighting30::ResetShaders();
    Lighting30::ResetPasses();
    Lighting30::ResetConstants();
    return true;
}


void __cdecl BSRenderState_SetAlphaBlendFunc(int, int, int);
int __cdecl GetTableValue(int);

// Preserve the opaque data also read by the shadow shader. Load the few
// fields used here without assuming alignment or aliasing typed objects.
template <typename T, unsigned Offset>
static T ReadEffect(const Lighting30ShaderProperty::TextureEffectData& data)
{
    static_assert(Offset + sizeof(T) <= sizeof(data.data), "effect field");
    T value;
    memcpy(&value, data.data + Offset, sizeof(value));
    return value;
}

// @fnv 0x00bbdcd0
// pdb: Lighting30Shader::UpdatePipelineTexEffect | Lighting30Shader.obj | retail, object-file gap fill, high
// pdb params: apBSSProp, apPass
// pdb locals: pstage, pdata, pNormalMap
void Lighting30Shader::ApplyTextureStages(Lighting30ShaderProperty* property, NiD3DPass* pass)
{
    const auto* effect = property->spTexEffectData.m_pObject;
    if (!effect)
        return;

    auto* normal = property->spTextures[BSShaderProperty::TEXTYPE_NORMAL][0].m_pObject;
    if (!normal)
        normal = (property->ulFlags[0] & 0x80) ? ::DAT_011f9518.m_pObject : ::DAT_011f9510.m_pObject;
    BeamStage* first = pass->m_kStages.m_pBase[0].m_pObject;
    first->m_pkTexture = normal;
    first->ApplyPairToState(3);

    BeamStage* second = pass->m_kStages.m_pBase[1].m_pObject;
    auto* texture = ReadEffect<NiTexture*, 8>(*effect);
    second->m_pkTexture = texture ? texture : ::DAT_011f952c.m_pObject;
    second->ApplyPairToState(3);
    Lighting30Shader_ClearUnusedStages(pass, 2);

    int dest = GetTableValue(ReadEffect<int, 0x60>(*effect));
    int src = GetTableValue(ReadEffect<int, 0x5c>(*effect));
    BSRenderState_SetAlphaBlendFunc(src, dest, 0);
    ConfigureTextureStages();
}

#include "bsbatchrenderer_pass_state.h"

struct FogColorA
{
    float r, g, b, a;
    FogColorA()
    {}
    FogColorA(float fR, float fG, float fB, float fA) : r(fR), g(fG), b(fB), a(fA)
    {}
};

struct FogQuad
{
    float x, y, z, w;
};

BSFogProperty* __cdecl BSShaderManager_GetFogProperty(int iIndex);

struct ShadowSceneData
{
    int unk00;
    int unk04;
    int unk08;
    FogQuad m_kQuad0;
    FogQuad m_kQuad1;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    float m_f4c;
    float m_f50;
    float m_f54;
};

struct ShadowSceneOwner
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
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
    int unk7c;
    int unk80;
    int unk84;
    int unk88;
    int unk8c;
    int unk90;
    int unk94;
    int unk98;
    int unk9c;
    int unka0;
    int unka4;
    int unka8;
    int unkac;
    int unkb0;
    int unkb4;
    int unkb8;
    int unkbc;
    int unkc0;
    int unkc4;
    int unkc8;
    int unkcc;
    int unkd0;
    int unkd4;
    int unkd8;
    ShadowSceneData* m_pData;
};

extern unsigned char DAT_011f91c4;
FogQuad DAT_01200bf8, DAT_01200c08;
float DAT_01200be8, DAT_01200bec, DAT_01200bf0;
// Vars is one full shader register, even though only x and y are modified.
FogQuad DAT_01200c18;
FogColorA DAT_01200c28, DAT_01200c38;

// @fnv 0x00bbde20
// src: COMMUNITY 0x00bbde20
// pdb: Lighting30Shader::UpdateTexEffectConstants | Lighting30Shader.obj | retail, upstream name already matches, high
// pdb params: apGeometry, apBSSProp, apPass
// pdb locals: pdata, pbsfog, pprop, knear, fpower, kfar, kfogcolor
void __stdcall Lighting30Shader_UpdateTexEffectConstants(int apGeometry, ShadowSceneOwner* apBSSProp, int apPass)
{
    if (!apBSSProp)
        return;

    ShadowSceneData* pData = apBSSProp->m_pData;
    if (pData)
    {
        DAT_01200bf8 = pData->m_kQuad0;
        DAT_01200c08 = pData->m_kQuad1;
        DAT_01200be8 = pData->m_f4c;
        DAT_01200bec = pData->m_f50;
        DAT_01200c18.x = pData->m_f54;
        DAT_01200c18.y = 1.0f;
    }

    DAT_01200c28 = FogColorA(0.0f, 0.0f, 0.0f, 0.0f);
    DAT_01200c38 = FogColorA(0.0f, 0.0f, 0.0f, 0.0f);

    if (!apGeometry)
        return;

    BSFogProperty* pFog = BSShaderManager_GetFogProperty(DAT_011f91c4);
    if (!pFog)
        return;

    float fStart = pFog->nearDepth;
    float fFogEnd = pFog->fEndDistance;
    float m_fAlpha = pFog->density;
    if (fFogEnd != 0.0f || fStart != 0.0f)
    {
        NiColor kFogColor = pFog->color;
        DAT_01200c38 = FogColorA(fFogEnd, fFogEnd - fStart, m_fAlpha, 0.0f);
        DAT_01200c28 = FogColorA(kFogColor.r, kFogColor.g, kFogColor.b, 0.0f);
    }
}

#include <stdlib.h>

extern unsigned short DAT_011f941c;
inline void AssignMap(NiPointer<NiD3DShaderConstantMap>& dst, const NiPointer<NiD3DShaderConstantMap>& src)
{
    NiRefObject* old = reinterpret_cast<NiRefObject*>(dst.m_pObject);
    if (dst.m_pObject != src.m_pObject)
    {
        if (old && !InterlockedDecrement(reinterpret_cast<volatile long*>(&old->m_uiRefCount)))
            old->DeleteThis();
        dst.m_pObject = src.m_pObject;
        if (dst.m_pObject)
            InterlockedIncrement(
                reinterpret_cast<volatile long*>(&reinterpret_cast<NiRefObject*>(dst.m_pObject)->m_uiRefCount));
    }
}
// @fnv 0x00bbd880
// src: XBOX_RETAIL_PDB 0x00bbd880
// pdb: Lighting30Shader::EnableConstantsForPass | Lighting30Shader.obj | retail, object-file gap fill, high
// pdb params: auiPassEnum, abAlphaPass
// pdb locals: ioffset, pkThis, i, pkdefshader
void __cdecl Lighting30Shader_EnableConstantsForPass(unsigned int pass)
{
    auto* shader = reinterpret_cast<Lighting30Shader*>(BSShaderManager::GetShader(29));
    if (shader && (pass == 480 || pass == 481))
    {
        AssignMap(shader->m_spPixelConstantMap, shader->m_spFillColorConstantMap);
        AssignMap(shader->m_spVertexConstantMap, shader->spTexEffectVConstantMap);
        return;
    }
    AssignMap(shader->m_spPixelConstantMap, shader->spDefaultPixelConstantMap);
    AssignMap(shader->m_spVertexConstantMap, shader->m_spSecondPassConstantMap);
    unsigned int index;
    switch (pass)
    {
    case 10:
        index = 1;
        break;
    case 11:
        index = 2;
        break;
    case 12:
        index = 3;
        break;
    case 13:
        index = 4;
        break;
    case 14:
        index = 5;
        break;
    case 15:
        index = 6;
        break;
    case 730:
        index = 104;
        break;
    case 731:
        index = 105;
        break;
    case 736:
        index = 106;
        break;
    case 737:
        index = 107;
        break;
    case 742:
        index = 108;
        break;
    case 743:
        index = 109;
        break;
    case 748:
        index = 110;
        break;
    case 749:
        index = 111;
        break;
    default:
        index = pass - 376;
        break;
    }
    Lighting30::EnableEntries(Lighting30::vertexEntries, Lighting30::vertexEnabled, DAT_01200a28[index]);
    Lighting30::EnableEntries(Lighting30::pixelEntries, Lighting30::pixelEnabled, DAT_01200868[index]);
    unsigned writeMask = 0;
    if (!(pass >= 10 && pass <= 15) && !(DAT_011f941c & 1))
    {
        if (pass >= 467 && pass <= 470)
            writeMask = 3;
        else if (pass >= 460 && pass <= 479)
            writeMask = 15;
        else if (pass >= 377 && pass <= 481)
            writeMask = 7;
    }
    Lighting30::passes[index].m_pObject->SetRenderState(168, writeMask, true);
}

void __cdecl BSRenderState_SetAlphaTestFuncRef(int, int, int);

// @fnv 0x00bbdda0
// pdb: Lighting30Shader::UpdatePipelineZOnlyTexEffect | Lighting30Shader.obj | retail, object-file gap fill, high
// pdb params: apBSSProp, apPass
// pdb locals: pstage, pdata
void Lighting30Shader::SetupTextureStages(Lighting30ShaderProperty* property, NiD3DPass* pass)
{
    const auto* effect = property->spTexEffectData.m_pObject;
    if (!effect)
        return;

    BeamStage* first = pass->m_kStages.m_pBase[0].m_pObject;
    void* texture = effect->spTexture.m_pObject;
    first->m_pkTexture = texture ? texture : ::DAT_011f952c.m_pObject;
    first->ApplyPairToState(3);
    Lighting30Shader_ClearUnusedStages(pass, 1);
    ConfigureTextureStages();
    BSRenderState_SetAlphaTestFuncRef(4, effect->alphaReference, 0);
}

struct Color3
{
    float r, g, b;
    Color3()
    {}
    Color3(float x, float y, float z) : r(x), g(y), b(z)
    {}
    Color3& operator*=(float s)
    {
        r *= s;
        g *= s;
        b *= s;
        return *this;
    }
};

struct LightSource
{
    int unk00, unk04, unk08, unk0c, unk10, unk14, unk18, unk1c, unk20, unk24;
    Color3 color;
    Color3* overrideColor;
    int unk38, unk3c;
    float intensity;
};
struct LightState
{
    int value;
};
struct RenderContext
{
    int unk00, unk04, unk08, unk0c, unk10, unk14, unk18, unk1c, unk20, unk24, unk28, unk2c, unk30, unk34, unk38, unk3c,
        unk40, unk44, unk48, unk4c, unk50, unk54, unk58, unk5c, unk60, unk64, unk68, unk6c, unk70, unk74, unk78, unk7c,
        unk80, unk84, unk88, unk8c, unk90, unk94, unk98, unk9c, unka0, unka4, unka8, unkac, unkb0;
    LightState* state;
};
struct Exposure
{
    int unk00, unk04, unk08;
    float scale;
};
struct ExposureOwner
{
    int unk00, unk04, unk08, unk0c, unk10, unk14, unk18, unk1c, unk20, unk24, unk28, unk2c, unk30, unk34, unk38, unk3c,
        unk40, unk44, unk48, unk4c, unk50, unk54, unk58, unk5c, unk60, unk64, unk68;
    Exposure* data;
};
struct SceneLink
{
    int unk00;
    ExposureOwner* owner;
};
struct SceneRoot
{
    int unk00, unk04;
    SceneLink* link;
};
extern SceneRoot* DAT_011f91ac;
extern bool DAT_011f941e;
extern Color3 DAT_011f4998;
// Computes a light's color (override or base), scales it by exposure and intensity, then clamps and accumulates it into the global color or stores it separately.
// @fnv 0x00bbecd0
void __stdcall ApplyLightSource(LightSource* light, RenderContext* context)
{
    Color3 color = light->overrideColor ? *light->overrideColor : light->color;
    bool separate = context->state->value != 0;
    if (color.r != DAT_011f4998.r || color.g != DAT_011f4998.g || color.b != DAT_011f4998.b || separate)
    {
        if (DAT_011f941e)
        {
            float scale = DAT_011f91ac->link->owner->data->scale * light->intensity;
            color *= scale;
        }
        if (!separate)
        {
            auto& result = Lighting30::pixelData[0];
            result.x += color.r;
            result.y += color.g;
            result.z += color.b;
            if (!DAT_011f941e)
            {
                if (!(result.x < 1.0f))
                    result.x = 1.0f;
                if (!(result.y < 1.0f))
                    result.y = 1.0f;
                if (!(result.z < 1.0f))
                    result.z = 1.0f;
            }
            Lighting30::SetEnabled(Lighting30::pixelEntries[0].m_pObject, true);
            DAT_01200bf4 = true;
        }
        else
        {
            if (!DAT_011f941e)
            {
                if (!(color.r < 1.0f))
                    color.r = 1.0f;
                if (!(color.g < 1.0f))
                    color.g = 1.0f;
                if (!(color.b < 1.0f))
                    color.b = 1.0f;
            }
            Lighting30::pixelData[4] = {color.r, color.g, color.b, 0.0f};
        }
    }
}

// Shared with ShadowLightShader's previous-frame transforms.
extern const float DAT_011fa580[], DAT_011fed08[], DAT_011fed48[];

static NiShaderConstantMapEntry* FindLightingEntry(NiD3DShaderConstantMap* map, const char* name)
{
    return map->GetEntry(name);
}

// @fnv 0x00bbf5a0
// src: XBOX_PDB 0x00bbf5a0
// pdb: Lighting30Shader::CreateConstantMaps | Lighting30Shader.obj | retail, upstream name already matches, high
// pdb locals: uiDefinedMatrixFlags, uiConstantPoint4Flags, uiConstantMatrixFlags, uiConstantPoint8Flags, uiConstantPoint1Flags
void Lighting30Shader::InitShaderConstants()
{
    using namespace Lighting30;
    if (!m_spVertexConstantMap.m_pObject && !vertexCacheInitialized)
    {
        vertexCacheInitialized = true;
        m_spVertexConstantMap = new NiD3DShaderConstantMap(m_pkD3DRenderer, 0u);
        auto* map = m_spVertexConstantMap.m_pObject;
        map->AddConstant8("WorldViewProjTranspose", 0x20000009, 0, "", 0, 0, nullptr, false);
        vertexEntries[0] = FindLightingEntry(map, "WorldViewProjTranspose");
        map->AddConstant8("SkinWorldViewProjTranspose", 0x20000009, 20, "", 0, 0, nullptr, false);
        vertexEntries[1] = FindLightingEntry(map, "SkinWorldViewProjTranspose");
        map->AddConstant8("WorldViewTranspose", 0x20000009, 4, "", 0, 0, nullptr, false);
        vertexEntries[2] = FindLightingEntry(map, "WorldViewTranspose");
        map->AddConstant8("SkinWorldViewTranspose", 0x20000009, 24, "", 0, 0, nullptr, false);
        vertexEntries[3] = FindLightingEntry(map, "SkinWorldViewTranspose");
        map->SetConstant("BoneMatrix3", 0x20000009, 0x120000, 52, 54, nullptr, 0, 0, nullptr, false);
        vertexEntries[4] = FindLightingEntry(map, "BoneMatrix3");
        map->SetConstant("PrevBoneMatrix3", 0x10000009, 0, 108, 54, "", 0x360, 4, DAT_011fa580, false);
        vertexEntries[5] = FindLightingEntry(map, "PrevBoneMatrix3");
        map->SetConstant("ObjToCubeMap", 0x10000009, 0, 8, 4, "", 64, 4, &vertexData[8], false);
        vertexEntries[6] = FindLightingEntry(map, "ObjToCubeMap");
        map->SetConstant("EyePos", 0x10000007, 0, 40, 1, "", 16, 4, &vertexData[40], false);
        vertexEntries[9] = FindLightingEntry(map, "EyePos");
        map->SetConstant("WorldEyePos", 0x10000007, 0, 46, 1, "", 16, 4, &vertexData[46], false);
        vertexEntries[16] = FindLightingEntry(map, "WorldEyePos");
        map->SetConstant("Fog", 0x1000000c, 0, 44, 2, "", 32, 4, &vertexData[44], false);
        vertexEntries[15] = FindLightingEntry(map, "Fog");
        map->SetConstant("DepthData", 0x10000007, 0, 41, 1, "", 16, 4, &vertexData[41], false);
        vertexEntries[10] = FindLightingEntry(map, "DepthData");
        map->SetConstant("Refraction", 0x10000007, 0, 38, 1, "", 16, 4, &vertexData[38], false);
        vertexEntries[11] = FindLightingEntry(map, "Refraction");
        map->SetConstant("WorldBoundCenter", 0x10000007, 0, 39, 1, "", 16, 4, &vertexData[39], false);
        vertexEntries[12] = FindLightingEntry(map, "WorldBoundCenter");
        map->SetConstant("ShadowProjectionData", 0x10000009, 0, 32, 6, "", 96, 4, &vertexData[32], false);
        vertexEntries[13] = FindLightingEntry(map, "ShadowProjectionData");
        map->SetConstant("PrevWorldViewPT", 0x10000009, 0, 12, 4, "", 64, 4, DAT_011fed08, false);
        vertexEntries[7] = FindLightingEntry(map, "PrevWorldViewPT");
        map->SetConstant("PrevWorldViewT", 0x10000009, 0, 16, 4, "", 64, 4, DAT_011fed48, false);
        vertexEntries[8] = FindLightingEntry(map, "PrevWorldViewT");
        map->SetConstant("SkinToCubeMap", 0x10000009, 0, 28, 4, "", 64, 4, &vertexData[28], false);
        vertexEntries[14] = FindLightingEntry(map, "SkinToCubeMap");

        // The PC replaces each registration map with a fresh working map.
        // Cached entries keep their own references when the first map dies.
        m_spVertexConstantMap = new NiD3DShaderConstantMap(m_pkD3DRenderer, 0u);
    }
    if (!m_spPixelConstantMap.m_pObject)
    {
        m_spPixelConstantMap = new NiD3DShaderConstantMap(m_pkD3DRenderer, 2u);
        auto* map = m_spPixelConstantMap.m_pObject;
        map->SetConstant("ambientcolor", 0x10000007, 0, 0, 1, "", 16, 4, &pixelData[0], false);
        pixelEntries[0] = FindLightingEntry(map, "ambientcolor");
        map->SetConstant("eyepos", 0x10000007, 0, 1, 1, "", 16, 4, &pixelData[1], false);
        pixelEntries[1] = FindLightingEntry(map, "eyepos");
        map->SetConstant("hairtint", 0x10000007, 0, 2, 1, "", 16, 4, &pixelData[2], false);
        pixelEntries[2] = FindLightingEntry(map, "hairtint");
        map->SetConstant("matalpha", 0x10000007, 0, 3, 1, "", 16, 4, &pixelData[3], false);
        pixelEntries[3] = FindLightingEntry(map, "matalpha");
        map->SetConstant("matemit", 0x10000007, 0, 4, 1, "", 16, 4, &pixelData[4], false);
        pixelEntries[4] = FindLightingEntry(map, "matemit");
        map->SetConstant("refractpower", 0x10000007, 0, 6, 1, "", 16, 4, &pixelData[6], false);
        pixelEntries[5] = FindLightingEntry(map, "refractpower");
        map->SetConstant("parallaxdata", 0x10000007, 0, 7, 1, "", 16, 4, &pixelData[7], false);
        pixelEntries[6] = FindLightingEntry(map, "parallaxdata");
        map->SetConstant("waterfog", 0x1000000c, 0, 9, 2, "", 32, 4, &pixelData[9], false);
        pixelEntries[8] = FindLightingEntry(map, "waterfog");
        map->SetConstant("envmaptoggles", 0x10000007, 0, 11, 1, "", 16, 4, &pixelData[11], false);
        pixelEntries[7] = FindLightingEntry(map, "envmaptoggles");
        map->SetConstant("lightdata", 0x10000009, 0, 20, 41, "", 0x290, 4, &pixelData[20], false);
        pixelEntries[9] = FindLightingEntry(map, "lightdata");
        m_spPixelConstantMap = new NiD3DShaderConstantMap(m_pkD3DRenderer, 2u);
    }
    AssignMap(m_spSecondPassConstantMap, m_spVertexConstantMap);
    AssignMap(spDefaultPixelConstantMap, m_spPixelConstantMap);

    if (!spTexEffectVConstantMap.m_pObject)
    {
        spTexEffectVConstantMap = new NiD3DShaderConstantMap(m_pkD3DRenderer, 0u);
        auto* map = spTexEffectVConstantMap.m_pObject;
        map->AddConstant8("WorldViewProjTranspose", 0x20000009, 0, "", 0, 0, nullptr, false);
        map->AddConstant8("SkinWorldViewProjTranspose", 0x20000009, 4, "", 0, 0, nullptr, false);
        map->SetConstant("BoneMatrix3", 0x20000009, 0x120000, 14, 54, nullptr, 0, 0, nullptr, false);
        map->SetConstant("EyePosition", 0x10000007, 0, 8, 1, "", 16, 4, &vertexData[40], false);
        map->SetConstant("U Offset", 0x10000004, 0, 9, 1, "", 4, 4, &DAT_01200be8, false);
        map->SetConstant("V Offset", 0x10000004, 0, 10, 1, "", 4, 4, &DAT_01200bec, false);
        map->SetConstant("InvBoundDiameter", 0x10000004, 0, 11, 1, "", 4, 4, &DAT_01200bf0, false);
        map->SetConstant("FogParam", 0x10000007, 0, 12, 1, "", 16, 4, &DAT_01200c38, false);
        map->SetConstant("FogColor", 0x10000007, 0, 13, 1, "", 16, 4, &DAT_01200c28, false);
    }
    if (!m_spFillColorConstantMap.m_pObject)
    {
        m_spFillColorConstantMap = new NiD3DShaderConstantMap(m_pkD3DRenderer, 2u);
        auto* map = m_spFillColorConstantMap.m_pObject;
        map->SetConstant("Fill Color", 0x10000007, 0, 0, 1, "", 16, 4, &DAT_01200bf8, false);
        map->SetConstant("Rim Color", 0x10000007, 0, 1, 1, "", 16, 4, &DAT_01200c08, false);
        map->SetConstant("Vars", 0x10000007, 0, 2, 1, "", 16, 4, &DAT_01200c18, false);
    }
}

namespace fnv_00bbba00 {

struct FogColorA
{
    float r, g, b, a;
    __forceinline FogColorA()
    {}
    __forceinline FogColorA(float r, float g, float b, float a) : r(r), g(g), b(b), a(a)
    {}
};

struct ShaderTransform
{
    float r00, r01, r02, r10, r11, r12, r20, r21, r22;
    NiPoint3 translation;
    float scale;
};
struct ShaderMatrix
{
    __forceinline ShaderMatrix()
    {}
    __forceinline ShaderMatrix(const ShaderTransform& transform, const NiPoint3& camera)
    {
        m00 = transform.r00;
        m01 = transform.r01;
        m02 = transform.r02;
        m03 = transform.translation.x + camera.x;
        m10 = transform.r10;
        m11 = transform.r11;
        m12 = transform.r12;
        m13 = transform.translation.y + camera.y;
        m20 = transform.r20;
        m21 = transform.r21;
        m22 = transform.r22;
        m23 = transform.translation.z + camera.z;
        m30 = 0.0f;
        m31 = 0.0f;
        m32 = 0.0f;
        m33 = transform.scale;
    }
    __forceinline ShaderMatrix(const NiPoint3& translation, const NiPoint3& camera)
    {
        m00 = 1.0f;
        m01 = 0.0f;
        m02 = 0.0f;
        m03 = translation.x + camera.x;
        m10 = 0.0f;
        m11 = 1.0f;
        m12 = 0.0f;
        m13 = translation.y + camera.y;
        m20 = 0.0f;
        m21 = 0.0f;
        m22 = 1.0f;
        m23 = translation.z + camera.z;
        m30 = 0.0f;
        m31 = 0.0f;
        m32 = 0.0f;
        m33 = 1.0f;
    }
    float m00, m01, m02, m03;
    float m10, m11, m12, m13;
    float m20, m21, m22, m23;
    float m30, m31, m32, m33;
};
struct ShaderScene
{
    int unk000;
    int unk004;
    int unk008;
    int unk00c;
    int unk010;
    int unk014;
    int unk018;
    int unk01c;
    int unk020;
    int unk024;
    int unk028;
    int unk02c;
    int unk030;
    int unk034;
    int unk038;
    int unk03c;
    int unk040;
    int unk044;
    int unk048;
    int unk04c;
    int unk050;
    int unk054;
    int unk058;
    int unk05c;
    int unk060;
    int unk064;
    int unk068;
    int unk06c;
    int unk070;
    int unk074;
    int unk078;
    int unk07c;
    int unk080;
    int unk084;
    int unk088;
    int unk08c;
    int unk090;
    int unk094;
    int unk098;
    int unk09c;
    int unk0a0;
    int unk0a4;
    int unk0a8;
    int unk0ac;
    int unk0b0;
    int unk0b4;
    int unk0b8;
    int unk0bc;
    int unk0c0;
    int unk0c4;
    int unk0c8;
    int unk0cc;
    int unk0d0;
    int unk0d4;
    int unk0d8;
    int unk0dc;
    int unk0e0;
    int unk0e4;
    int unk0e8;
    int unk0ec;
    int unk0f0;
    int unk0f4;
    int unk0f8;
    int unk0fc;
    int unk100;
    int unk104;
    int unk108;
    int unk10c;
    int unk110;
    int unk114;
    int unk118;
    int unk11c;
    int unk120;
    int unk124;
    int unk128;
    int unk12c;
    int unk130;
    int unk134;
    int unk138;
    int unk13c;
    int unk140;
    int unk144;
    int unk148;
    int unk14c;
    int unk150;
    int unk154;
    int unk158;
    int unk15c;
    int unk160;
    int unk164;
    int unk168;
    int unk16c;
    int unk170;
    int unk174;
    int unk178;
    int unk17c;
    int unk180;
    int unk184;
    int unk188;
    int unk18c;
    int unk190;
    int unk194;
    int unk198;
    int unk19c;
    int unk1a0;
    int unk1a4;
    int unk1a8;
    int unk1ac;
    int unk1b0;
    int unk1b4;
    int unk1b8;
    int unk1bc;
    int unk1c0;
    int unk1c4;
    int unk1c8;
    int unk1cc;
    int unk1d0;
    int unk1d4;
    int unk1d8;
    int unk1dc;
    int unk1e0;
    NiPoint3 cameraTranslation;
};
extern FogColorA DAT_011fd874, DAT_011fd884;
extern void* DAT_011f91c8;

// @fnv 0x00bbba00
void __stdcall UpdateShaderMatrices(int identity, const ShaderTransform* transform)
{
    if (!Lighting30::Enabled(Lighting30::vertexEntries[13].m_pObject))
        return;
    NiPoint3 camera = reinterpret_cast<ShaderScene*>(DAT_011f91c8)->cameraTranslation;
    ShaderMatrix shaderMatrix;
    if (!identity)
    {
        shaderMatrix = ShaderMatrix(*transform, camera);
    }
    else
    {
        NiPoint3 translation = DAT_011f474c;
        shaderMatrix = ShaderMatrix(translation, camera);
    }
    Lighting30::vertexData[32] = {shaderMatrix.m00, shaderMatrix.m01, shaderMatrix.m02, shaderMatrix.m03};
    Lighting30::vertexData[33] = {shaderMatrix.m10, shaderMatrix.m11, shaderMatrix.m12, shaderMatrix.m13};
    Lighting30::vertexData[34] = {shaderMatrix.m20, shaderMatrix.m21, shaderMatrix.m22, shaderMatrix.m23};
    Lighting30::vertexData[35] = {shaderMatrix.m30, shaderMatrix.m31, shaderMatrix.m32, shaderMatrix.m33};
    Lighting30::vertexData[36] = {DAT_011fd874.r, DAT_011fd874.g, DAT_011fd874.b, DAT_011fd874.a};
    Lighting30::vertexData[37] = {DAT_011fd884.r, DAT_011fd884.g, DAT_011fd884.b, DAT_011fd884.a};
}
}  // namespace fnv_00bbba00

// @fnv 0x00bbd000
// PC slot 25: the texture-effect map resolves its entry by name.
unsigned int Lighting30Shader::SetupTransformationsAlt(NiGeometry*, const NiSkinInstance* skin,
    const NiSkinPartition::Partition* partition, NiGeometryBufferData*, const NiPropertyState*,
    const NiDynamicEffectState*, const NiTransform& world, const NiBound&)
{
    auto* bone = Lighting30::vertexEntries[4].m_pObject;
    if (partition && m_uiCurrentPass == 0 &&
        ((bone && Lighting30::Enabled(bone)) ||
         m_spVertexConstantMap.m_pObject == spTexEffectVConstantMap.m_pObject))
    {
        static_cast<NiDX9Renderer*>(::DAT_011f9508)->CalculateBoneMatrices(
            const_cast<NiSkinInstance*>(skin), world, false, 3, true);
        auto* map = spTexEffectVConstantMap.m_pObject;
        auto* shader = ::DAT_0126f74c->m_spVertexShader.m_pObject;
        auto* matrices = skin->m_pBoneMatrices;
        const auto rows = skin->m_uiRegisterRows;
        auto* entry = m_spVertexConstantMap.m_pObject == map
            ? FindLightingEntry(map, "BoneMatrix3") : Lighting30::vertexEntries[4].m_pObject;
        shader->SetShaderConstantArray(entry, matrices, partition->m_usBones, rows, partition->m_pusBones);
    }
    return 0;
}


extern unsigned char DAT_011f94a4;

// The ordinary table owns all 50 variants. The second, reduced-light
// variant uses the same descriptor after the first compilation.
// @fnv 0x00bba5d0
// src: COMMUNITY 0x00bba5d0
// pdb: Lighting30Shader::LoadPixelShaders | Lighting30Shader.obj | retail, upstream name already matches, high
// pdb locals: ptempFName, cmaxlights2, ptarget, cpShadowMode, pcacheFName, pshader, i, cmaxlights8, cmaxlights20
void Lighting30Shader::InitializePixelShader()
{
    BSShaderManager::BSShaderMacro kDescs[50] = {
        {"lighting\\3x\\SM3Lighting.p.hlsl", "MAXLIGHTS", "9", NULL},
        {"lighting\\3x\\SM3Lighting.p.hlsl", "MAXLIGHTS", "8", "SPECULAR", NULL, NULL},
        {"lighting\\3x\\SM3Lighting.p.hlsl", "MAXLIGHTS", "8", "HAIR", "1", NULL},
        {"lighting\\3x\\SM3Lighting.p.hlsl", "MAXLIGHTS", "7", "HAIR", "1", "SPECULAR", NULL, NULL},
        {"lighting\\3x\\SM3Lighting.p.hlsl", "MAXLIGHTS", "8", "PARALLAX", "", NULL},
        {"lighting\\3x\\SM3Lighting.p.hlsl", "MAXLIGHTS", "8", "PARALLAXOCC", "30", NULL},
        {"lighting\\3x\\SM3Lighting.p.hlsl", "MAXLIGHTS", "8", "PARALLAX", "", "SPECULAR", NULL, NULL},
        {"lighting\\3x\\SM3Lighting.p.hlsl", "MAXLIGHTS", "8", "PARALLAXOCC", "30", "SPECULAR", NULL, NULL},
        {"lighting\\3x\\SM3Lighting.p.hlsl", "MAXLIGHTS", "8", "FACEGENBLEND", "", NULL},
        {"lighting\\3x\\SM3Lighting.p.hlsl", "MAXLIGHTS", "8", "FACEGENBLEND", "", "SPECULAR", NULL, NULL},
        {"lighting\\3x\\SM3Lighting.p.hlsl", "MAXLIGHTS", "8", "GLOW", "", NULL},
        {"lighting\\3x\\SM3Lighting.p.hlsl", "MAXLIGHTS", "8", "GLOW", "", "SPECULAR", NULL, NULL},
        {"lighting\\3x\\SM3Lighting.p.hlsl", "MAXLIGHTS", "8", "PROJSHADOW", "", NULL},
        {"lighting\\3x\\SM3Lighting.p.hlsl", "MAXLIGHTS", "8", "SPECULAR", NULL, "PROJSHADOW", "", NULL},
        {"lighting\\3x\\SM3Lighting.p.hlsl", "MAXLIGHTS", "8", "HAIR", "1", "PROJSHADOW", "", NULL},
        {"lighting\\3x\\SM3Lighting.p.hlsl", "MAXLIGHTS", "7", "HAIR", "1", "SPECULAR", NULL, "PROJSHADOW", "", NULL},
        {"lighting\\3x\\SM3Lighting.p.hlsl", "MAXLIGHTS", "8", "PARALLAX", "", "PROJSHADOW", "", NULL},
        {"lighting\\3x\\SM3Lighting.p.hlsl", "MAXLIGHTS", "8", "PARALLAXOCC", "30", "PROJSHADOW", "", NULL},
        {"lighting\\3x\\SM3Lighting.p.hlsl", "MAXLIGHTS", "8", "PARALLAX", "", "SPECULAR", NULL, "PROJSHADOW", "",
         NULL},
        {"lighting\\3x\\SM3Lighting.p.hlsl", "MAXLIGHTS", "8", "PARALLAXOCC", "30", "SPECULAR", NULL, "PROJSHADOW", "",
         NULL},
        {"lighting\\3x\\SM3Lighting.p.hlsl", "MAXLIGHTS", "8", "FACEGENBLEND", "", "PROJSHADOW", "", NULL},
        {"lighting\\3x\\SM3Lighting.p.hlsl", "MAXLIGHTS", "8", "FACEGENBLEND", "", "SPECULAR", NULL, "PROJSHADOW", "",
         NULL},
        {"lighting\\3x\\SM3Lighting.p.hlsl", "MAXLIGHTS", "8", "GLOW", "", "PROJSHADOW", "", NULL},
        {"lighting\\3x\\SM3Lighting.p.hlsl", "MAXLIGHTS", "8", "GLOW", "", "SPECULAR", NULL, "PROJSHADOW", "", NULL},
        {"lighting\\2x\\p\\EnvMap.p.hlsl", "SM3", "", NULL},
        {"lighting\\2x\\p\\EnvMap.p.hlsl", "SM3", "", "WINDOW", NULL, NULL},
        {"lighting\\2x\\p\\EnvMap.p.hlsl", "SM3", "", "EYE", NULL, NULL},
        {"lighting\\2x\\p\\WaterFog.p.hlsl", "SM3", "", NULL},
        {"lighting\\2x\\p\\WaterFog.p.hlsl", "SM3", "", "ALPHATESTING", "", NULL},
        {"lighting\\3x\\SM3SimpleShadow.p.hlsl", "SOFTSHADOW", "4", "DEPTHBIAS", "-2", "SHADOWMODE", "3", NULL},
        {"lighting\\3x\\SM3DepthMap.p.hlsl", "SHADOWMODE", "3", NULL},
        {"lighting\\3x\\SM3DepthMap.p.hlsl", "SHADOWMODE", "3", NULL},
        {"lighting\\2x\\p\\renderNormals.p.hlsl", "SM3", NULL, NULL},
        {"lighting\\2x\\p\\renderNormals.p.hlsl", "SM3", NULL, NULL},
        {"lighting\\2x\\p\\renderNormals.p.hlsl", "SM3", NULL, "FIRE", "", NULL},
        {"lighting\\2x\\p\\renderNormals.p.hlsl", "SM3", NULL, "CLEAR", "", NULL},
        {"lighting\\2x\\p\\renderNormals.p.hlsl", "SM3", NULL, "CLEAR", "", NULL},
        {"lighting\\3x\\SM3Lighting.p.hlsl", "MAXLIGHTS", "1", "SILHOUETTE", "", NULL},
        {"lighting\\2x\\p\\renderDepth.p.hlsl", "SM3", NULL, NULL},
        {"lighting\\2x\\p\\renderVelocity.p.hlsl", "SM3", NULL, NULL},
        {"lighting\\2x\\p\\localMap.p.hlsl", "SM3", NULL, NULL},
        {"lighting\\2x\\p\\localMap.p.hlsl", "SM3", NULL, "CLEAR", NULL, NULL},
        {"lighting\\1x\\p\\texEffect.p.hlsl", "HQ", "", NULL},
        {"lighting\\1x\\p\\texEffect.p.hlsl", "HQ", "", NULL},
        {"lighting\\3x\\SM3ZOnly.p.hlsl", NULL},
        {"lighting\\3x\\SM3ZOnly.p.hlsl", NULL},
        {"lighting\\3x\\SM3ZOnly.p.hlsl", NULL},
        {"lighting\\3x\\SM3ZOnly.p.hlsl", NULL},
        {"lighting\\3x\\SM3ZOnly.p.hlsl", "CONSTALPHA", "", NULL},
        {"lighting\\3x\\SM3ZOnly.p.hlsl", "CONSTALPHA", "", NULL},
    };
    char szShaderPath[260];
    char szShaderName[260];

    const char* pProfile = NiD3DGPUProgramCache::GetPixelShaderProfile(false);
    char szTwo[3] = "2";
    char szFour[3] = "4";
    char szTwenty[3] = "20";
    char szShadowMode[12];
    sprintf_s(szShadowMode, sizeof(szShadowMode), "%i", static_cast<int>(BSShaderLevels::shadowMode));
    kDescs[29].kMacros[2].Definition = szShadowMode;
    kDescs[30].kMacros[0].Definition = szShadowMode;
    kDescs[31].kMacros[0].Definition = szShadowMode;

    for (int i = 0; i < sizeof(kDescs) / sizeof(kDescs[0]); ++i)
    {
        D3DXMACRO* macros = kDescs[i].kMacros;
        GetShaderPath(kDescs[i].pcPath, szShaderPath);
        sprintf_s(szShaderName, sizeof(szShaderName), "SM3%03i.pso", i);
        const auto level = BSShaderManager::GetSupportedShaderLevel(false);
        const bool highLights = i == 5 || i == 7 || i == 17 || i == 19;
        const char* target = pProfile;
        if (i < 24 && (level == BSShaderManager::BSSM_SV_3_0 ||
                       level == BSShaderManager::BSSM_SV_2_A || level == BSShaderManager::BSSM_SV_2_B))
            macros[0].Definition = szFour;
        if (level == BSShaderManager::BSSM_SV_3_0)
        {
            if (i == 2 || i == 3 || i == 14 || i == 15)
                macros[1].Definition = szTwo;
        }
        else if (highLights)
        {
            if (DAT_011f94a4)
                target = "ps_3_0";
            else
                macros[1].Definition = szTwenty;
        }
        Lighting30::pixelShaders[i] = CompilePixelShader(szShaderPath, macros, target, szShaderName);

        if (i < 24)
        {
            sprintf_s(szShaderName, sizeof(szShaderName), "SM3LL%03i.pso", i);
            macros[0].Definition = szTwo;
            target = pProfile;
            if (highLights)
            {
                if (DAT_011f94a4)
                    target = "ps_3_0";
                else
                    macros[1].Definition = szTwenty;
            }
            Lighting30::alternatePixelShaders[i] = CompilePixelShader(szShaderPath, macros, target, szShaderName);
        }
    }
}

extern float DAT_011f9618;
namespace fnv_00bbbe80 {
extern NiPoint3 DAT_011fa2a0;
extern void* DAT_011f91c8;
struct PlaneVector
{
    NiPoint3 normal;
    float w;
    float Dot(const NiPoint3& p) const
    {
        return normal.Dot(p);
    }
    float Distance(const NiPoint3& p) const
    {
        return Dot(p) - w;
    }
};
struct FogCamera
{
    int unk000;
    int unk004;
    int unk008;
    int unk00c;
    int unk010;
    int unk014;
    int unk018;
    int unk01c;
    int unk020;
    int unk024;
    int unk028;
    int unk02c;
    int unk030;
    int unk034;
    int unk038;
    int unk03c;
    int unk040;
    int unk044;
    int unk048;
    int unk04c;
    int unk050;
    int unk054;
    int unk058;
    int unk05c;
    int unk060;
    int unk064;
    int unk068;
    int unk06c;
    int unk070;
    int unk074;
    int unk078;
    int unk07c;
    int unk080;
    int unk084;
    int unk088;
    int unk08c;
    int unk090;
    int unk094;
    int unk098;
    int unk09c;
    int unk0a0;
    int unk0a4;
    int unk0a8;
    int unk0ac;
    int unk0b0;
    int unk0b4;
    int unk0b8;
    int unk0bc;
    int unk0c0;
    int unk0c4;
    int unk0c8;
    int unk0cc;
    int unk0d0;
    int unk0d4;
    int unk0d8;
    int unk0dc;
    int unk0e0;
    int unk0e4;
    int unk0e8;
    int unk0ec;
    int unk0f0;
    int unk0f4;
    int unk0f8;
    int unk0fc;
    int unk100;
    int unk104;
    int unk108;
    int unk10c;
    int unk110;
    int unk114;
    int unk118;
    int unk11c;
    int unk120;
    int unk124;
    int unk128;
    int unk12c;
    int unk130;
    int unk134;
    int unk138;
    int unk13c;
    int unk140;
    int unk144;
    int unk148;
    int unk14c;
    int unk150;
    int unk154;
    int unk158;
    int unk15c;
    int unk160;
    int unk164;
    int unk168;
    int unk16c;
    int unk170;
    int unk174;
    int unk178;
    int unk17c;
    int unk180;
    int unk184;
    int unk188;
    int unk18c;
    int unk190;
    int unk194;
    int unk198;
    int unk19c;
    int unk1a0;
    int unk1a4;
    int unk1a8;
    int unk1ac;
    int unk1b0;
    int unk1b4;
    int unk1b8;
    int unk1bc;
    int unk1c0;
    int unk1c4;
    int unk1c8;
    int unk1cc;
    int unk1d0;
    int unk1d4;
    int unk1d8;
    int unk1dc;
    int unk1e0;
    NiPoint3 position;
};
extern PlaneVector DAT_011f9604;
extern float DAT_011f9614;
using ::DAT_011f9618;
// @fnv 0x00bbbe80
// pdb: Lighting30Shader::SetupGeometryConstants_WaterFog | Lighting30Shader.obj | debug, object-file gap fill, medium
// pdb locals: knear, waterplane, eyepos, waterplanenormal, feyetoplanedist, kfar
void UpdateFogPlanes()
{
    if (Lighting30::Enabled(Lighting30::pixelEntries[8].m_pObject))
    {
        NiPoint3 position(DAT_011fa2a0.x, DAT_011fa2a0.y, DAT_011fa2a0.z);
        NiPoint3 camera = reinterpret_cast<FogCamera*>(DAT_011f91c8)->position;
        position.x = position.x + camera.x;
        position.y = position.y + camera.y;
        position.z = position.z + camera.z;
        PlaneVector plane = DAT_011f9604;
        NiPoint3 normal = DAT_011f9604.normal;
        Lighting30::pixelData[9] = {normal.x, normal.y, normal.z, plane.Distance(position)};
        float end = DAT_011f9618;
        float start = DAT_011f9614;
        if (end == 0.0f && start == 0.0f)
            Lighting30::pixelData[10] = {0.0f, 0.0f, -1.0f, 0.0f};
        else
            Lighting30::pixelData[10] = {end, end - start, 1.0f, 1.0f};
    }
}
}  // namespace fnv_00bbbe80

namespace fnv_00bbc050 {

struct RenderData
{
    unsigned int unk000;
    unsigned int unk004;
    unsigned int unk008;
    unsigned int unk00c;
    unsigned int unk010;
    unsigned int unk014;
    unsigned int unk018;
    unsigned int unk01c;
    unsigned int unk020;
    unsigned int unk024;
    unsigned int unk028;
    unsigned int unk02c;
    unsigned int unk030;
    unsigned int unk034;
    unsigned int unk038;
    unsigned int unk03c;
    unsigned int unk040;
    unsigned int unk044;
    unsigned int unk048;
    unsigned int unk04c;
    unsigned int unk050;
    unsigned int unk054;
    unsigned int unk058;
    unsigned int unk05c;
    unsigned int unk060;
    unsigned int unk064;
    unsigned int unk068;
    unsigned int unk06c;
    unsigned int unk070;
    unsigned int unk074;
    unsigned int unk078;
    unsigned int unk07c;
    unsigned int unk080;
    unsigned int unk084;
    unsigned int unk088;
    unsigned int unk08c;
    unsigned int unk090;
    unsigned int unk094;
    unsigned int unk098;
    unsigned int unk09c;
    unsigned int unk0a0;
    unsigned int unk0a4;
    unsigned int unk0a8;
    unsigned int unk0ac;
    unsigned int unk0b0;
    unsigned int unk0b4;
    unsigned int unk0b8;
    unsigned int unk0bc;
    unsigned int unk0c0;
    unsigned int unk0c4;
    unsigned int unk0c8;
    unsigned int unk0cc;
    unsigned int unk0d0;
    unsigned int unk0d4;
    unsigned int unk0d8;
    unsigned int unk0dc;
    unsigned int unk0e0;
    unsigned int unk0e4;
    unsigned int unk0e8;
    unsigned int unk0ec;
    unsigned int unk0f0;
    unsigned int unk0f4;
    unsigned int unk0f8;
    unsigned int unk0fc;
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
    Lighting30Packet4 light154;
};
struct LightingSource
{
    unsigned int unk000;
    unsigned int unk004;
    unsigned int unk008;
    unsigned int unk00c;
    unsigned int unk010;
    unsigned int unk014;
    unsigned int unk018;
    unsigned int unk01c;
    unsigned int flags20;
    unsigned int unk024;
    unsigned int unk028;
    unsigned int unk02c;
    unsigned int unk030;
    unsigned int unk034;
    unsigned int unk038;
    unsigned int unk03c;
    unsigned int unk040;
    unsigned int unk044;
    unsigned int unk048;
    unsigned int unk04c;
    unsigned int unk050;
    unsigned int unk054;
    unsigned int unk058;
    unsigned int unk05c;
    unsigned int unk060;
    unsigned int unk064;
    unsigned int unk068;
    float intensity6c;
};
struct EffectOp
{
    unsigned int unk00;
    unsigned short opCode04;
    unsigned short unk06;
    unsigned char unk08;
    unsigned char count09;
    unsigned char unk0a;
    unsigned char unk0b;
    int* indices0c;
};
struct OtherData
{
    unsigned int unk000;
    unsigned int unk004;
    unsigned int unk008;
    unsigned int unk00c;
    unsigned int unk010;
    unsigned int unk014;
    unsigned int unk018;
    unsigned int unk01c;
    unsigned int unk020;
    unsigned int unk024;
    unsigned int unk028;
    unsigned int unk02c;
    unsigned int unk030;
    unsigned int unk034;
    float value38;
};
struct SizeScale
{
    unsigned int unk000;
    unsigned int unk004;
    unsigned int unk008;
    unsigned int unk00c;
    unsigned int unk010;
    unsigned int unk014;
    unsigned int unk018;
    unsigned int unk01c;
    unsigned int unk020;
    unsigned int unk024;
    unsigned int unk028;
    unsigned int unk02c;
    float scale30;
};
struct Matrix;
extern int DAT_011f91b8;
extern unsigned char DAT_011f941e;
extern unsigned char DAT_011f91a7;
extern unsigned char DAT_011f9427;
extern NiColorA DAT_011fa0d0;
struct ActorOrigin
{
    unsigned int unk000;
    unsigned int unk004;
    unsigned int unk008;
    unsigned int unk00c;
    unsigned int unk010;
    unsigned int unk014;
    unsigned int unk018;
    unsigned int unk01c;
    unsigned int unk020;
    unsigned int unk024;
    unsigned int unk028;
    unsigned int unk02c;
    unsigned int unk030;
    unsigned int unk034;
    unsigned int unk038;
    unsigned int unk03c;
    unsigned int unk040;
    unsigned int unk044;
    unsigned int unk048;
    unsigned int unk04c;
    unsigned int unk050;
    unsigned int unk054;
    unsigned int unk058;
    unsigned int unk05c;
    unsigned int unk060;
    unsigned int unk064;
    unsigned int unk068;
    unsigned int unk06c;
    unsigned int unk070;
    unsigned int unk074;
    unsigned int unk078;
    unsigned int unk07c;
    unsigned int unk080;
    unsigned int unk084;
    unsigned int unk088;
    unsigned int unk08c;
    unsigned int unk090;
    unsigned int unk094;
    unsigned int unk098;
    unsigned int unk09c;
    unsigned int unk0a0;
    unsigned int unk0a4;
    unsigned int unk0a8;
    unsigned int unk0ac;
    unsigned int unk0b0;
    unsigned int unk0b4;
    unsigned int unk0b8;
    unsigned int unk0bc;
    unsigned int unk0c0;
    unsigned int unk0c4;
    unsigned int unk0c8;
    unsigned int unk0cc;
    unsigned int unk0d0;
    unsigned int unk0d4;
    unsigned int unk0d8;
    unsigned int unk0dc;
    unsigned int unk0e0;
    unsigned int unk0e4;
    unsigned int unk0e8;
    unsigned int unk0ec;
    unsigned int unk0f0;
    unsigned int unk0f4;
    unsigned int unk0f8;
    unsigned int unk0fc;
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
    NiPoint3 position1e4;
};
extern ActorOrigin* DAT_011f91c8;
RenderData* __cdecl BSShaderManager_GetCurrentAccumulator();
void __cdecl SetLightColor(int i, int v, float amount);
void __cdecl ApplyWaterLighting(int i, int v, float amount);
void __stdcall D3DXVec3TransformNormal_00ee6df2(NiPoint3* dst, const NiPoint3* src, const Matrix* matrix);
void __stdcall D3DXVec3Normalize_00ee6dec(NiPoint3* dst, const NiPoint3* src);
void __stdcall D3DXVec3TransformCoord_00ee6df8(NiPoint3* dst, const NiPoint3* src, const Matrix* matrix);
// Transform each light position in place without disturbing the paired color register.
// @fnv 0x00bbc050
// src: COMMUNITY 0x00bbc050
// pdb: Lighting30Shader::SetupGeometryConstants_Lights | Lighting30Shader.obj | retail, upstream name already matches, high
// pdb params: pprop, apRenderPass, auiCurrentPass, pmaterialProperty, d3dInvWorld, pskin, worldTransform
// pdb locals: psslight, fdarkness, icount, icount1, inumLights, ipdataindex, ilights, i, lightdirin, vLightDir, vLightObjectDir, modelspacedir, lightdir, lightpos, vLightPos, lightposin, koffset, vLightObjectPos, radius, modelspacepos
void __stdcall Lighting30Shader_SetupGeometryConstants_Lights(LightingSource* pprop, EffectOp* apRenderPass, unsigned int auiCurrentPass, OtherData* pmaterialProperty, Matrix* d3dInvWorld,
                            int pskin, SizeScale* worldTransform)
{
    NiPoint3 vPoint, v;
    float amount = pprop->intensity6c;
    if (DAT_011f91b8 == 15)
    {
        RenderData* data = BSShaderManager_GetCurrentAccumulator();
        Lighting30::pixelData[0] = data->light154;
        return;
    }
    unsigned short opcode = apRenderPass->opCode04;
    int count = apRenderPass->count09;
    unsigned short usLo = 0x1c4, usHi = 0x1c7;
    if ((opcode >= (unsigned short)0x1c8 && opcode <= (unsigned short)0x1cb) || (opcode >= usLo && opcode <= usHi))
    {
        SetLightColor(0, apRenderPass->indices0c[0], amount);
    }
    else
    {
        if (count > 0)
            ApplyWaterLighting(0, apRenderPass->indices0c[0], amount);
        for (int i = 1; i < count; ++i)
            SetLightColor(i, apRenderPass->indices0c[i], amount);
    }
    if (DAT_011f941e && (pprop->flags20 & 0x400) > 0)
    {
        DAT_011fa0d0 = DAT_011fa0d0 * ImageSpaceLighting::lighting;
    }
    if (DAT_011f91a7)
        DAT_011fa0d0 = DAT_011a9bd0;
    if (auiCurrentPass < 0x1bd)
    {
        unsigned short cnt;
        if (apRenderPass->count09 > 0)
        {
            int vv = apRenderPass->count09;
            if (Lighting30::lightLimit < vv)
                vv = Lighting30::lightLimit;
            cnt = (unsigned short)(vv - 1);
        }
        else
        {
            cnt = 0;
        }
        Lighting30::pixelData[20].x = 1.0f;
        Lighting30::pixelData[20].y = (float)(int)cnt;
        Lighting30::pixelData[20].z = pmaterialProperty->value38;
        Lighting30::pixelData[20].w = DAT_011f9427 ? 0.0f : 1.0f;
        Lighting30::pixelEntries[9].m_pObject->m_uiRegisterCount = (int)(cnt + cnt + 3);
    }
    else if (auiCurrentPass == 0x1c3)
    {
        if (reinterpret_cast<BSShaderLightingProperty*>(pprop)->GetNumberOfActiveLights() == 0)
        {
            if (DAT_011f91b8 == 10)
            {
                Lighting30::LightColor(0) = {DAT_01016248, DAT_01016248, DAT_01016248, 1.0f};
            }
            else
            {
                Lighting30::LightColor(0) = Lighting30::pixelData[0];
            }
        }
        Lighting30::pixelEntries[9].m_pObject->m_uiRegisterCount = 2;
    }
    else
    {
        if (auiCurrentPass - 0x1c4 <= 3)
        {
            Lighting30::pixelEntries[9].m_pObject->m_uiRegisterCount = 3;
            Lighting30::pixelData[20].x = 0.0f;
            Lighting30::pixelData[20].y = 1.0f;
        }
        else
        {
            Lighting30::pixelEntries[9].m_pObject->m_uiRegisterCount = 3;
            Lighting30::pixelData[20].x = 0.0f;
            Lighting30::pixelData[20].y = 0.0f;
        }
    }
    {
        NiPoint3 vTransformed;
        int offset = 0;
        int primaryCount = (int)Lighting30::pixelData[20].x;
        int secondaryCount = (int)Lighting30::pixelData[20].y;
        if ((auiCurrentPass < 0x1c4 || auiCurrentPass > 0x1c7) && primaryCount > 0)
        {
            while (offset < primaryCount)
            {
                auto& entry = Lighting30::LightPosition(offset);
                vPoint.x = -entry.x;
                vPoint.y = -entry.y;
                vPoint.z = -entry.z;
                D3DXVec3TransformNormal_00ee6df2(&vTransformed, &vPoint, d3dInvWorld);
                D3DXVec3Normalize_00ee6dec(&vPoint, &vTransformed);
                NiPoint3 vTemp(vPoint.x, vPoint.y, vPoint.z);
                v = vTemp;
                v.Unitize_004a0c10();
                entry.x = v.x;
                entry.y = v.y;
                entry.z = v.z;
                ++offset;
            }
        }
        for (int i = 0; i < secondaryCount; ++i)
        {
            auto& refEntry = Lighting30::LightPosition(offset + i);
            const auto vEntryCopy = refEntry;
            v.x = vEntryCopy.x;
            v.y = vEntryCopy.y;
            v.z = vEntryCopy.z;
            NiPoint3 vOrigin = DAT_011f91c8->position1e4;
            v += vOrigin;
            D3DXVec3TransformCoord_00ee6df8(&vTransformed, &v, d3dInvWorld);
            vPoint.x = vTransformed.x;
            vPoint.y = vTransformed.y;
            vPoint.z = vTransformed.z;
            float opacity = vEntryCopy.w;
            if (pskin == 0)
            {
                if (auiCurrentPass == 0x1c4 || auiCurrentPass == 0x1c5)
                {
                    vPoint *= worldTransform->scale30;
                }
                else
                    opacity /= worldTransform->scale30;
            }
            refEntry = {vPoint.x, vPoint.y, vPoint.z, opacity};
        }
    }
}
}  // namespace fnv_00bbc050

// Maps a shader index to a table entry, enables cached entries, and updates fog and position packet data when their states are dirty.
// @fnv 0x00bbe120
// pdb: Lighting30Shader::SetupPassConstants | Lighting30Shader.obj | debug, object-file run extension, low
// pdb params: auiCurrentPass
// pdb locals: ioffset, i, pbsfog, kfogcolor, knear, fpower, kfar, eyepos, eyeposin
void Lighting30Shader::Func_63(unsigned aiShaderIndex)
{
    Lighting30Packet4 t;
    if (aiShaderIndex == 480 || aiShaderIndex == 481)
        return;
    int iTableIndex;
    switch (aiShaderIndex)
    {
    case 467:
        iTableIndex = 89;
        break;
    case 10:
        iTableIndex = 1;
        break;
    case 11:
        iTableIndex = 2;
        break;
    case 12:
        iTableIndex = 3;
        break;
    case 13:
        iTableIndex = 4;
        break;
    case 14:
        iTableIndex = 5;
        break;
    case 15:
        iTableIndex = 6;
        break;
    case 468:
        iTableIndex = 90;
        break;
    case 469:
        iTableIndex = 91;
        break;
    case 470:
        iTableIndex = 92;
        break;
    case 471:
        iTableIndex = 93;
        break;
    case 472:
        iTableIndex = 94;
        break;
    case 473:
        iTableIndex = 95;
        break;
    case 474:
        iTableIndex = 96;
        break;
    case 730:
        iTableIndex = 104;
        break;
    case 731:
        iTableIndex = 105;
        break;
    case 736:
        iTableIndex = 104;
        break;
    case 737:
        iTableIndex = 105;
        break;
    case 742:
        iTableIndex = 104;
        break;
    case 743:
        iTableIndex = 105;
        break;
    case 748:
        iTableIndex = 104;
        break;
    case 749:
        iTableIndex = 105;
        break;
    default:
        iTableIndex = aiShaderIndex - 376;
        break;
    }

    Lighting30::EnableEntries(Lighting30::vertexEntries, Lighting30::vertexEnabled, DAT_01200a28[iTableIndex]);
    Lighting30::EnableEntries(Lighting30::pixelEntries, Lighting30::pixelEnabled, DAT_01200868[iTableIndex]);

    m_spVertexConstantMap.m_pObject->ResetShaderConstantMap();
    m_spPixelConstantMap.m_pObject->ResetShaderConstantMap();

    if (Lighting30::Enabled(Lighting30::vertexEntries[15].m_pObject))
    {
        BSFogProperty* pFogProperty = BSShaderManager_GetFogProperty(DAT_011f91c4);
        if (pFogProperty)
        {
            float v2c = pFogProperty->nearDepth;
            NiColor pt = pFogProperty->color;
            float v30 = pFogProperty->fEndDistance;
            float v60 = pFogProperty->density;
            if (v30 == 0.0f && v2c == 0.0f)
            {
                t.x = 500000.0f;
                t.y = 0.0f;
                t.z = v60;
                t.w = 0.0f;
                Lighting30::vertexData[44] = t;
                Lighting30::vertexData[45] = Lighting30::DefaultPacket();
            }
            else
            {
                Lighting30Packet4 packetFogData;
                packetFogData.x = v30;
                packetFogData.y = v30 - v2c;
                packetFogData.z = v60;
                packetFogData.w = 0.0f;
                Lighting30::vertexData[44] = packetFogData;
                Lighting30Packet4 u;
                u.x = pt.r;
                u.y = pt.g;
                u.z = pt.b;
                u.w = 1.0f;
                Lighting30::vertexData[45] = u;
            }
        }
    }

    if (Lighting30::Enabled(Lighting30::vertexEntries[16].m_pObject))
    {
        P4_bbb890 a = DAT_011fa2a0;
        t.x = a.x - DAT_011f474c.x;
        t.y = a.y - DAT_011f474c.y;
        t.z = a.z - DAT_011f474c.z;
        Lighting30Packet4 packetFogData;
        packetFogData.x = t.x;
        packetFogData.y = t.y;
        packetFogData.z = t.z;
        packetFogData.w = 1.0f;
        Lighting30::vertexData[46] = packetFogData;
    }
}


void __cdecl ShadowLightShader_UpdateFarNear();
namespace fnv_00c0bd40 {
struct BoundGeometry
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
};
extern BoundGeometry** DAT_011f91e0;
struct ImageEffect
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
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    float parameter58;
    float GetParameter();
};
struct ImageRoot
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
    ImageEffect* effect;
};
struct ImageManager
{
    int unk00;
    int unk04;
    ImageRoot* root;
};
extern ImageManager* DAT_011f91ac;


inline const NiPoint3& GetGeomPosition()
{
    const NiBound* bound = (*DAT_011f91e0)->worldBound;
    return (bound ? *bound : ::DAT_011f4288).m_kCenter;
}
}  // namespace fnv_00c0bd40

// Select a pass and bind its per-property textures in the PC call order.
// @fnv 0x00c0bd40
// pdb: Lighting30Shader::GetPass | Lighting30Shader_Update.obj | debug, object-file run extension, low
// pdb params: auiPass
// pdb locals: ppass
NiD3DPass* Lighting30Shader::SetupPass(unsigned kind, Lighting30ShaderProperty* property)
{
    NiD3DPass* pass = 0;
    switch (kind)
    {
    case 10:
        pass = Lighting30::passes[1].m_pObject;
        break;
    case 11:
        pass = Lighting30::passes[2].m_pObject;
        break;
    case 12:
        pass = Lighting30::passes[3].m_pObject;
        break;
    case 13:
        pass = Lighting30::passes[4].m_pObject;
        break;
    case 14:
        pass = Lighting30::passes[5].m_pObject;
        SetupTextureStages(property, pass);
        break;
    case 15:
        pass = Lighting30::passes[6].m_pObject;
        SetupTextureStages(property, pass);
        break;
    case 376:
        pass = Lighting30::passes[0].m_pObject;
        break;
    case 383:
        pass = Lighting30::passes[7].m_pObject;
        break;
    case 384:
        pass = Lighting30::passes[8].m_pObject;
        break;
    case 385:
        pass = Lighting30::passes[9].m_pObject;
        {
            const NiColorA& tint = property->pHairTintColor;
            Lighting30::pixelData[2] = {tint.r, tint.g, tint.b, tint.a};
        }
        Lighting30::SetHairMaps(pass, property);
        break;
    case 386:
        pass = Lighting30::passes[10].m_pObject;
        Lighting30::SetHeightMap(pass, property, 4);
        break;
    case 387:
        pass = Lighting30::passes[11].m_pObject;
        Lighting30::pixelData[6].x = property->fParallaxOccMaxPasses;
        Lighting30::pixelData[6].y = property->fParallaxOccScale;
        Lighting30::SetHeightMap(pass, property, 4);
        break;
    case 388:
        pass = Lighting30::passes[12].m_pObject;
        Lighting30::SetLayerMaps(pass, property, false);
        break;
    case 389:
        pass = Lighting30::passes[13].m_pObject;
        Lighting30::SetLayerMaps(pass, property, true);
        break;
    case 390:
        pass = Lighting30::passes[14].m_pObject;
        pass->m_kStages.m_pBase[6].m_pObject->m_pkTexture = property->spTextures[BSShaderProperty::TEXTYPE_GLOW][0].m_pObject;
        break;
    case 391:
        pass = Lighting30::passes[15].m_pObject;
        pass->m_kStages.m_pBase[6].m_pObject->m_pkTexture = property->spTextures[BSShaderProperty::TEXTYPE_GLOW][0].m_pObject;
        break;
    case 392:
        pass = Lighting30::passes[16].m_pObject;
        break;
    case 393:
        pass = Lighting30::passes[17].m_pObject;
        break;
    case 394:
        pass = Lighting30::passes[18].m_pObject;
        Lighting30::SetHeightMap(pass, property, 4);
        break;
    case 395:
        pass = Lighting30::passes[19].m_pObject;
        Lighting30::pixelData[6].x = property->fParallaxOccMaxPasses;
        Lighting30::pixelData[6].y = property->fParallaxOccScale;
        Lighting30::SetHeightMap(pass, property, 4);
        break;
    case 396:
        pass = Lighting30::passes[20].m_pObject;
        pass->m_kStages.m_pBase[6].m_pObject->m_pkTexture = property->spTextures[BSShaderProperty::TEXTYPE_GLOW][0].m_pObject;
        break;
    case 397:
        pass = Lighting30::passes[21].m_pObject;
        pass->m_kStages.m_pBase[6].m_pObject->m_pkTexture = property->spTextures[BSShaderProperty::TEXTYPE_GLOW][0].m_pObject;
        break;
    case 398:
        pass = Lighting30::passes[22].m_pObject;
        break;
    case 399:
        pass = Lighting30::passes[23].m_pObject;
        break;
    case 400:
        pass = Lighting30::passes[24].m_pObject;
        {
            const NiColorA& tint = property->pHairTintColor;
            Lighting30::pixelData[2] = {tint.r, tint.g, tint.b, tint.a};
        }
        Lighting30::SetHairMaps(pass, property);
        break;
    case 401:
        pass = Lighting30::passes[25].m_pObject;
        Lighting30::SetHeightMap(pass, property, 4);
        break;
    case 402:
        pass = Lighting30::passes[26].m_pObject;
        Lighting30::pixelData[6].x = property->fParallaxOccMaxPasses;
        Lighting30::pixelData[6].y = property->fParallaxOccScale;
        Lighting30::SetHeightMap(pass, property, 4);
        break;
    case 403:
        pass = Lighting30::passes[27].m_pObject;
        Lighting30::SetLayerMaps(pass, property, false);
        break;
    case 404:
        pass = Lighting30::passes[28].m_pObject;
        Lighting30::SetLayerMaps(pass, property, true);
        break;
    case 405:
        pass = Lighting30::passes[29].m_pObject;
        pass->m_kStages.m_pBase[6].m_pObject->m_pkTexture = property->spTextures[BSShaderProperty::TEXTYPE_GLOW][0].m_pObject;
        break;
    case 406:
        pass = Lighting30::passes[30].m_pObject;
        pass->m_kStages.m_pBase[6].m_pObject->m_pkTexture = property->spTextures[BSShaderProperty::TEXTYPE_GLOW][0].m_pObject;
        break;
    case 407:
        pass = Lighting30::passes[31].m_pObject;
        break;
    case 408:
        pass = Lighting30::passes[32].m_pObject;
        break;
    case 409:
        pass = Lighting30::passes[33].m_pObject;
        Lighting30::SetHeightMap(pass, property, 4);
        break;
    case 410:
        pass = Lighting30::passes[34].m_pObject;
        Lighting30::pixelData[6].x = property->fParallaxOccMaxPasses;
        Lighting30::pixelData[6].y = property->fParallaxOccScale;
        Lighting30::SetHeightMap(pass, property, 4);
        break;
    case 411:
        pass = Lighting30::passes[35].m_pObject;
        pass->m_kStages.m_pBase[6].m_pObject->m_pkTexture = property->spTextures[BSShaderProperty::TEXTYPE_GLOW][0].m_pObject;
        break;
    case 412:
        pass = Lighting30::passes[21].m_pObject;
        pass->m_kStages.m_pBase[6].m_pObject->m_pkTexture = property->spTextures[BSShaderProperty::TEXTYPE_GLOW][0].m_pObject;
        break;
    case 413:
        pass = Lighting30::passes[37].m_pObject;
        Lighting30::SetProjShadowMaps(pass);
        break;
    case 414:
        pass = Lighting30::passes[38].m_pObject;
        Lighting30::SetProjShadowMaps(pass);
        break;
    case 415:
        pass = Lighting30::passes[39].m_pObject;
        {
            const NiColorA& tint = property->pHairTintColor;
            Lighting30::pixelData[2] = {tint.r, tint.g, tint.b, tint.a};
        }
        Lighting30::SetHairMaps(pass, property);
        Lighting30::SetProjShadowMaps(pass);
        break;
    case 416:
        pass = Lighting30::passes[40].m_pObject;
        Lighting30::SetProjShadowMaps(pass);
        Lighting30::SetHeightMap(pass, property, 4);
        break;
    case 417:
        pass = Lighting30::passes[41].m_pObject;
        Lighting30::pixelData[6].x = property->fParallaxOccMaxPasses;
        Lighting30::pixelData[6].y = property->fParallaxOccScale;
        Lighting30::SetProjShadowMaps(pass);
        Lighting30::SetHeightMap(pass, property, 4);
        break;
    case 418:
        pass = Lighting30::passes[42].m_pObject;
        Lighting30::SetProjShadowMaps(pass);
        Lighting30::SetLayerMaps(pass, property, false);
        break;
    case 419:
        pass = Lighting30::passes[43].m_pObject;
        Lighting30::SetProjShadowMaps(pass);
        Lighting30::SetLayerMaps(pass, property, true);
        break;
    case 420:
        pass = Lighting30::passes[44].m_pObject;
        pass->m_kStages.m_pBase[6].m_pObject->m_pkTexture = property->spTextures[BSShaderProperty::TEXTYPE_GLOW][0].m_pObject;
        Lighting30::SetProjShadowMaps(pass);
        break;
    case 421:
        pass = Lighting30::passes[45].m_pObject;
        pass->m_kStages.m_pBase[6].m_pObject->m_pkTexture = property->spTextures[BSShaderProperty::TEXTYPE_GLOW][0].m_pObject;
        Lighting30::SetProjShadowMaps(pass);
        break;
    case 422:
        pass = Lighting30::passes[46].m_pObject;
        Lighting30::SetProjShadowMaps(pass);
        break;
    case 423:
        pass = Lighting30::passes[47].m_pObject;
        Lighting30::SetProjShadowMaps(pass);
        break;
    case 424:
        pass = Lighting30::passes[48].m_pObject;
        Lighting30::SetProjShadowMaps(pass);
        Lighting30::SetHeightMap(pass, property, 4);
        break;
    case 425:
        pass = Lighting30::passes[49].m_pObject;
        Lighting30::pixelData[6].x = property->fParallaxOccMaxPasses;
        Lighting30::pixelData[6].y = property->fParallaxOccScale;
        Lighting30::SetProjShadowMaps(pass);
        Lighting30::SetHeightMap(pass, property, 4);
        break;
    case 426:
        pass = Lighting30::passes[50].m_pObject;
        pass->m_kStages.m_pBase[6].m_pObject->m_pkTexture = property->spTextures[BSShaderProperty::TEXTYPE_GLOW][0].m_pObject;
        Lighting30::SetProjShadowMaps(pass);
        break;
    case 427:
        pass = Lighting30::passes[51].m_pObject;
        pass->m_kStages.m_pBase[6].m_pObject->m_pkTexture = property->spTextures[BSShaderProperty::TEXTYPE_GLOW][0].m_pObject;
        Lighting30::SetProjShadowMaps(pass);
        break;
    case 428:
        pass = Lighting30::passes[52].m_pObject;
        Lighting30::SetProjShadowMaps(pass);
        break;
    case 429:
        pass = Lighting30::passes[53].m_pObject;
        Lighting30::SetProjShadowMaps(pass);
        break;
    case 430:
        pass = Lighting30::passes[54].m_pObject;
        {
            const NiColorA& tint = property->pHairTintColor;
            Lighting30::pixelData[2] = {tint.r, tint.g, tint.b, tint.a};
        }
        Lighting30::SetHairMaps(pass, property);
        Lighting30::SetProjShadowMaps(pass);
        break;
    case 431:
        pass = Lighting30::passes[55].m_pObject;
        Lighting30::SetProjShadowMaps(pass);
        Lighting30::SetHeightMap(pass, property, 4);
        break;
    case 432:
        pass = Lighting30::passes[56].m_pObject;
        Lighting30::pixelData[6].x = property->fParallaxOccMaxPasses;
        Lighting30::pixelData[6].y = property->fParallaxOccScale;
        Lighting30::SetProjShadowMaps(pass);
        Lighting30::SetHeightMap(pass, property, 4);
        break;
    case 433:
        pass = Lighting30::passes[57].m_pObject;
        Lighting30::SetProjShadowMaps(pass);
        Lighting30::SetLayerMaps(pass, property, false);
        break;
    case 434:
        pass = Lighting30::passes[58].m_pObject;
        Lighting30::SetProjShadowMaps(pass);
        Lighting30::SetLayerMaps(pass, property, true);
        break;
    case 435:
        pass = Lighting30::passes[59].m_pObject;
        pass->m_kStages.m_pBase[6].m_pObject->m_pkTexture = property->spTextures[BSShaderProperty::TEXTYPE_GLOW][0].m_pObject;
        Lighting30::SetProjShadowMaps(pass);
        break;
    case 436:
        pass = Lighting30::passes[60].m_pObject;
        pass->m_kStages.m_pBase[6].m_pObject->m_pkTexture = property->spTextures[BSShaderProperty::TEXTYPE_GLOW][0].m_pObject;
        Lighting30::SetProjShadowMaps(pass);
        break;
    case 437:
        pass = Lighting30::passes[61].m_pObject;
        Lighting30::SetProjShadowMaps(pass);
        break;
    case 438:
        pass = Lighting30::passes[62].m_pObject;
        Lighting30::SetProjShadowMaps(pass);
        break;
    case 439:
        pass = Lighting30::passes[63].m_pObject;
        Lighting30::SetProjShadowMaps(pass);
        Lighting30::SetHeightMap(pass, property, 4);
        break;
    case 440:
        pass = Lighting30::passes[64].m_pObject;
        Lighting30::pixelData[6].x = property->fParallaxOccMaxPasses;
        Lighting30::pixelData[6].y = property->fParallaxOccScale;
        Lighting30::SetProjShadowMaps(pass);
        Lighting30::SetHeightMap(pass, property, 4);
        break;
    case 441:
        pass = Lighting30::passes[65].m_pObject;
        pass->m_kStages.m_pBase[6].m_pObject->m_pkTexture = property->spTextures[BSShaderProperty::TEXTYPE_GLOW][0].m_pObject;
        Lighting30::SetProjShadowMaps(pass);
        break;
    case 442:
        pass = Lighting30::passes[66].m_pObject;
        pass->m_kStages.m_pBase[6].m_pObject->m_pkTexture = property->spTextures[BSShaderProperty::TEXTYPE_GLOW][0].m_pObject;
        Lighting30::SetProjShadowMaps(pass);
        break;
    case 445:
        pass = Lighting30::passes[69].m_pObject;
        Lighting30::SetEnvironmentMap(pass, property, kind);
        Lighting30::SetEnvironmentMask(pass, property);
        Lighting30::SetNormalMap(pass, property, 0);
        break;
    case 446:
        pass = Lighting30::passes[70].m_pObject;
        Lighting30::SetEnvironmentMap(pass, property, kind);
        Lighting30::SetEnvironmentMask(pass, property);
        Lighting30::SetNormalMap(pass, property, 0);
        break;
    case 447:
        pass = Lighting30::passes[71].m_pObject;
        Lighting30::SetEnvironmentMap(pass, property, kind);
        Lighting30::SetEnvironmentMask(pass, property);
        Lighting30::SetNormalMap(pass, property, 0);
        break;
    case 448:
        pass = Lighting30::passes[72].m_pObject;
        Lighting30::SetEnvironmentMap(pass, property, kind);
        Lighting30::SetEnvironmentMask(pass, property);
        Lighting30::SetNormalMap(pass, property, 0);
        break;
    case 449:
        pass = Lighting30::passes[73].m_pObject;
        Lighting30::SetEnvironmentMap(pass, property, kind);
        Lighting30::SetEnvironmentMask(pass, property);
        Lighting30::SetNormalMap(pass, property, 0);
        break;
    case 450:
        pass = Lighting30::passes[74].m_pObject;
        Lighting30::SetEnvironmentMap(pass, property, kind);
        Lighting30::SetEnvironmentMask(pass, property);
        Lighting30::SetNormalMap(pass, property, 0);
        break;
    case 451:
        pass = Lighting30::passes[75].m_pObject;
        Lighting30::SetEnvironmentMap(pass, property, kind);
        Lighting30::SetEnvironmentMask(pass, property);
        Lighting30::SetNormalMap(pass, property, 0);
        {
            NiPoint3 relative = fnv_00c0bd40::GetGeomPosition() - DAT_011f474c;
            Lighting30::vertexData[39].x = relative.x;
            Lighting30::vertexData[39].y = relative.y;
            Lighting30::vertexData[39].z = relative.z;
        }
        break;
    case 730:
        pass = Lighting30::passes[104].m_pObject;
        break;
    case 731:
        pass = Lighting30::passes[105].m_pObject;
        break;
    case 736:
        pass = Lighting30::passes[106].m_pObject;
        break;
    case 737:
        pass = Lighting30::passes[107].m_pObject;
        break;
    case 742:
        pass = Lighting30::passes[108].m_pObject;
        break;
    case 743:
        pass = Lighting30::passes[109].m_pObject;
        break;
    case 748:
        pass = Lighting30::passes[110].m_pObject;
        break;
    case 749:
        pass = Lighting30::passes[111].m_pObject;
        break;
    case 452:
        pass = Lighting30::passes[76].m_pObject;
        break;
    case 453:
        pass = Lighting30::passes[77].m_pObject;
        break;
    case 454:
        pass = Lighting30::passes[78].m_pObject;
        break;
    case 455:
        pass = Lighting30::passes[79].m_pObject;
        break;
    case 480:
        pass = Lighting30::passes[102].m_pObject;
        ApplyTextureStages(property, pass);
        break;
    case 481:
        pass = Lighting30::passes[103].m_pObject;
        ApplyTextureStages(property, pass);
        break;
    case 467:
        pass = Lighting30::passes[89].m_pObject;
        break;
    case 468:
        pass = Lighting30::passes[90].m_pObject;
        break;
    case 469:
        pass = Lighting30::passes[91].m_pObject;
        break;
    case 470:
        pass = Lighting30::passes[92].m_pObject;
        break;
    case 456:
        pass = Lighting30::passes[80].m_pObject;
        pass->m_kStages.m_pBase[0].m_pObject->m_pkTexture = property->spTextures[BSShaderProperty::TEXTYPE_DIFFUSE][0].m_pObject;
        Lighting30Shader_ClearUnusedStages(pass, 1);
        break;
    case 458:
        pass = Lighting30::passes[82].m_pObject;
        pass->m_kStages.m_pBase[0].m_pObject->m_pkTexture = property->spTextures[BSShaderProperty::TEXTYPE_DIFFUSE][0].m_pObject;
        Lighting30Shader_ClearUnusedStages(pass, 1);
        break;
    case 460:
        pass = Lighting30::passes[84].m_pObject;
        Lighting30::SetNormalOnly(pass, property);
        Lighting30Shader_ClearUnusedStages(pass, 1);
        break;
    case 462:
        pass = Lighting30::passes[85].m_pObject;
        Lighting30::SetNormalOnly(pass, property);
        Lighting30Shader_ClearUnusedStages(pass, 1);
        break;
    case 464:
        pass = Lighting30::passes[86].m_pObject;
        Lighting30::SetNormalOnly(pass, property);
        Lighting30Shader_ClearUnusedStages(pass, 1);
        break;
    case 465:
        pass = Lighting30::passes[87].m_pObject;
        Lighting30Shader_ClearUnusedStages(pass, 0);
        break;
    case 466:
        pass = Lighting30::passes[88].m_pObject;
        Lighting30Shader_ClearUnusedStages(pass, 0);
        break;
    case 443:
        pass = Lighting30::passes[67].m_pObject;
        Lighting30Shader_ClearUnusedStages(pass, 1);
        break;
    case 444:
        pass = Lighting30::passes[68].m_pObject;
        Lighting30Shader_ClearUnusedStages(pass, 1);
        break;
    case 471:
        pass = Lighting30::passes[93].m_pObject;
        Lighting30Shader_ClearUnusedStages(pass, 0);
        break;
    case 472:
        pass = Lighting30::passes[94].m_pObject;
        Lighting30Shader_ClearUnusedStages(pass, 0);
        break;
    case 473:
        pass = Lighting30::passes[95].m_pObject;
        Lighting30Shader_ClearUnusedStages(pass, 0);
        ShadowLightShader_UpdateFarNear();
        break;
    case 474:
        pass = Lighting30::passes[96].m_pObject;
        Lighting30Shader_ClearUnusedStages(pass, 0);
        ShadowLightShader_UpdateFarNear();
        break;
    case 475:
        pass = Lighting30::passes[97].m_pObject;
        Lighting30Shader_ClearUnusedStages(pass, 0);
        Lighting30::vertexData[41].y = fnv_00c0bd40::DAT_011f91ac->root->effect->GetParameter();
        Lighting30::vertexData[41].z = fnv_00c0bd40::DAT_011f91ac->root->effect->parameter58;
        Lighting30::vertexData[41].w = 0.0f;
        ShadowLightShader_UpdateFarNear();
        break;
    case 476:
        pass = Lighting30::passes[98].m_pObject;
        Lighting30Shader_ClearUnusedStages(pass, 0);
        Lighting30::vertexData[41].y = fnv_00c0bd40::DAT_011f91ac->root->effect->GetParameter();
        Lighting30::vertexData[41].z = fnv_00c0bd40::DAT_011f91ac->root->effect->parameter58;
        Lighting30::vertexData[41].w = 0.0f;
        break;
    case 477:
        pass = Lighting30::passes[99].m_pObject;
        Lighting30Shader_ClearUnusedStages(pass, 0);
        break;
    case 478:
        pass = Lighting30::passes[100].m_pObject;
        Lighting30Shader_ClearUnusedStages(pass, 0);
        break;
    case 479:
        pass = Lighting30::passes[101].m_pObject;
        Lighting30Shader_ClearUnusedStages(pass, 0);
        break;
    }
    return pass;
}


// @fnv 0x00bbb820
void Lighting30Shader::SetRenderStatesForPass(unsigned pass, Lighting30ShaderProperty* property)
{
    DAT_0126f74c = SetupPass(pass, property);
    DAT_0126f74c->m_pkRenderStateGroup->ApplyGroupEntries();
}

#include <string.h>
template <class T> inline NiPointer<T>& NiPointer<T>::operator=(T* p)
{
    if (m_pObject != p)
    {
        if (m_pObject && !InterlockedDecrement(reinterpret_cast<volatile long*>(&m_pObject->m_uiRefCount)))
            m_pObject->DeleteThis();
        m_pObject = p;
        if (p)
            InterlockedIncrement(reinterpret_cast<volatile long*>(&p->m_uiRefCount));
    }
    return *this;
}

// @fnv 0x00bbc640
Lighting30Shader::Lighting30Shader(NiDX9ShaderDeclaration* regular, NiDX9ShaderDeclaration* skinned,
                                   NiDX9ShaderDeclaration* color, NiDX9ShaderDeclaration* skinnedColor)
{
    iShaderType = 0x11;
    m_spShaderDecl = regular;
    // Each non-color slot initially shares its declaration. CreateLighting30
    // replaces slots 2/4/6/8 with the separately compiled variants.
    m_pVertexDeclaration1 = regular;
    m_pVertexDeclaration2 = regular;
    m_pVertexDeclaration5 = skinned;
    m_pVertexDeclaration6 = skinned;
    m_pVertexDeclaration3 = color;
    m_pVertexDeclaration4 = color;
    m_pVertexDeclaration7 = skinnedColor;
    m_pVertexDeclaration8 = skinnedColor;
    memset(Lighting30::vertexEnabled, 0, sizeof(Lighting30::vertexEnabled));
    memset(Lighting30::pixelEnabled, 0, sizeof(Lighting30::pixelEnabled));
    if (BSShaderLevels::renderer < 7)
        Lighting30::lightLimit = 5;
    m_pGeometryBufferData = nullptr;
    m_uiShaderOptions = 1;
}

#include <windows.h>
// Select the render pass and bind its vertex declaration.
// @fnv 0x00c0abd0
// src: COMMUNITY 0x00c0abd0
NiD3DPass* Lighting30Shader::SelectPass(unsigned int pass)
{
    NiD3DPass* result = nullptr;
    switch (pass)
    {
    case 10:
        result = Lighting30::passes[1].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration1.m_pObject;
        break;
    case 11:
        result = Lighting30::passes[2].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration5.m_pObject;
        break;
    case 12:
        result = Lighting30::passes[3].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration3.m_pObject;
        break;
    case 13:
        result = Lighting30::passes[4].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration7.m_pObject;
        break;
    case 14:
        result = Lighting30::passes[5].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration1.m_pObject;
        break;
    case 15:
        result = Lighting30::passes[6].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration5.m_pObject;
        break;
    case 376:
        result = Lighting30::passes[0].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration1.m_pObject;
        break;
    case 383:
        result = Lighting30::passes[7].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration1.m_pObject;
        break;
    case 384:
        result = Lighting30::passes[8].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration5.m_pObject;
        break;
    case 385:
        result = Lighting30::passes[9].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration3.m_pObject;
        break;
    case 386:
        result = Lighting30::passes[10].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration1.m_pObject;
        break;
    case 387:
        result = Lighting30::passes[11].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration1.m_pObject;
        break;
    case 388:
        result = Lighting30::passes[12].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration1.m_pObject;
        break;
    case 389:
        result = Lighting30::passes[13].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration5.m_pObject;
        break;
    case 390:
        result = Lighting30::passes[14].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration1.m_pObject;
        break;
    case 391:
        result = Lighting30::passes[15].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration5.m_pObject;
        break;
    case 392:
        result = Lighting30::passes[16].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration3.m_pObject;
        break;
    case 393:
        result = Lighting30::passes[17].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration5.m_pObject;
        break;
    case 394:
        result = Lighting30::passes[18].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration3.m_pObject;
        break;
    case 395:
        result = Lighting30::passes[19].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration3.m_pObject;
        break;
    case 396:
        result = Lighting30::passes[20].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration3.m_pObject;
        break;
    case 397:
        result = Lighting30::passes[21].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration7.m_pObject;
        break;
    case 398:
        result = Lighting30::passes[22].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration1.m_pObject;
        break;
    case 399:
        result = Lighting30::passes[23].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration5.m_pObject;
        break;
    case 400:
        result = Lighting30::passes[24].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration3.m_pObject;
        break;
    case 401:
        result = Lighting30::passes[25].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration1.m_pObject;
        break;
    case 402:
        result = Lighting30::passes[26].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration1.m_pObject;
        break;
    case 403:
        result = Lighting30::passes[27].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration1.m_pObject;
        break;
    case 404:
        result = Lighting30::passes[28].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration5.m_pObject;
        break;
    case 405:
        result = Lighting30::passes[29].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration1.m_pObject;
        break;
    case 406:
        result = Lighting30::passes[30].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration5.m_pObject;
        break;
    case 407:
        result = Lighting30::passes[31].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration3.m_pObject;
        break;
    case 408:
        result = Lighting30::passes[32].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration7.m_pObject;
        break;
    case 409:
        result = Lighting30::passes[33].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration3.m_pObject;
        break;
    case 410:
        result = Lighting30::passes[34].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration3.m_pObject;
        break;
    case 411:
        result = Lighting30::passes[35].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration3.m_pObject;
        break;
    case 412:
        result = Lighting30::passes[36].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration7.m_pObject;
        break;
    case 413:
        result = Lighting30::passes[37].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration1.m_pObject;
        break;
    case 414:
        result = Lighting30::passes[38].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration5.m_pObject;
        break;
    case 415:
        result = Lighting30::passes[39].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration3.m_pObject;
        break;
    case 416:
        result = Lighting30::passes[40].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration1.m_pObject;
        break;
    case 417:
        result = Lighting30::passes[41].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration1.m_pObject;
        break;
    case 418:
        result = Lighting30::passes[42].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration1.m_pObject;
        break;
    case 419:
        result = Lighting30::passes[43].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration5.m_pObject;
        break;
    case 420:
        result = Lighting30::passes[44].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration1.m_pObject;
        break;
    case 421:
        result = Lighting30::passes[45].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration5.m_pObject;
        break;
    case 422:
        result = Lighting30::passes[46].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration3.m_pObject;
        break;
    case 423:
        result = Lighting30::passes[47].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration7.m_pObject;
        break;
    case 424:
        result = Lighting30::passes[48].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration3.m_pObject;
        break;
    case 425:
        result = Lighting30::passes[49].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration3.m_pObject;
        break;
    case 426:
        result = Lighting30::passes[50].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration3.m_pObject;
        break;
    case 427:
        result = Lighting30::passes[51].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration7.m_pObject;
        break;
    case 428:
        result = Lighting30::passes[52].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration1.m_pObject;
        break;
    case 429:
        result = Lighting30::passes[53].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration5.m_pObject;
        break;
    case 430:
        result = Lighting30::passes[54].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration3.m_pObject;
        break;
    case 431:
        result = Lighting30::passes[55].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration1.m_pObject;
        break;
    case 432:
        result = Lighting30::passes[56].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration1.m_pObject;
        break;
    case 433:
        result = Lighting30::passes[57].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration1.m_pObject;
        break;
    case 434:
        result = Lighting30::passes[58].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration5.m_pObject;
        break;
    case 435:
        result = Lighting30::passes[59].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration1.m_pObject;
        break;
    case 436:
        result = Lighting30::passes[60].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration5.m_pObject;
        break;
    case 437:
        result = Lighting30::passes[61].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration3.m_pObject;
        break;
    case 438:
        result = Lighting30::passes[62].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration7.m_pObject;
        break;
    case 439:
        result = Lighting30::passes[63].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration3.m_pObject;
        break;
    case 440:
        result = Lighting30::passes[64].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration3.m_pObject;
        break;
    case 441:
        result = Lighting30::passes[65].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration3.m_pObject;
        break;
    case 442:
        result = Lighting30::passes[66].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration7.m_pObject;
        break;
    case 445:
        result = Lighting30::passes[69].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration1.m_pObject;
        break;
    case 446:
        result = Lighting30::passes[70].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration1.m_pObject;
        break;
    case 447:
        result = Lighting30::passes[71].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration3.m_pObject;
        break;
    case 448:
        result = Lighting30::passes[72].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration3.m_pObject;
        break;
    case 449:
        result = Lighting30::passes[73].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration5.m_pObject;
        break;
    case 450:
        result = Lighting30::passes[74].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration7.m_pObject;
        break;
    case 451:
        result = Lighting30::passes[75].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration1.m_pObject;
        break;
    case 730:
        result = Lighting30::passes[104].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration1.m_pObject;
        break;
    case 731:
        result = Lighting30::passes[105].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration5.m_pObject;
        break;
    case 736:
        result = Lighting30::passes[106].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration1.m_pObject;
        break;
    case 737:
        result = Lighting30::passes[107].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration5.m_pObject;
        break;
    case 742:
        result = Lighting30::passes[108].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration3.m_pObject;
        break;
    case 743:
        result = Lighting30::passes[109].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration7.m_pObject;
        break;
    case 748:
        result = Lighting30::passes[110].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration3.m_pObject;
        break;
    case 749:
        result = Lighting30::passes[111].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration7.m_pObject;
        break;
    case 452:
        result = Lighting30::passes[76].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration1.m_pObject;
        break;
    case 453:
        result = Lighting30::passes[77].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration3.m_pObject;
        break;
    case 454:
        result = Lighting30::passes[78].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration5.m_pObject;
        break;
    case 455:
        result = Lighting30::passes[79].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration5.m_pObject;
        break;
    case 480:
        result = Lighting30::passes[102].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration1.m_pObject;
        break;
    case 481:
        result = Lighting30::passes[103].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration5.m_pObject;
        break;
    case 456:
        m_spShaderDecl = m_pVertexDeclaration1.m_pObject;
        result = Lighting30::passes[80].m_pObject;
        break;
    case 457:
        m_spShaderDecl = m_pVertexDeclaration3.m_pObject;
        result = Lighting30::passes[81].m_pObject;
        break;
    case 458:
        result = Lighting30::passes[82].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration5.m_pObject;
        break;
    case 459:
        result = Lighting30::passes[83].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration7.m_pObject;
        break;
    case 460:
        m_spShaderDecl = m_pVertexDeclaration1.m_pObject;
        result = Lighting30::passes[84].m_pObject;
        break;
    case 461:
        m_spShaderDecl = m_pVertexDeclaration3.m_pObject;
        result = Lighting30::passes[84].m_pObject;
        break;
    case 462:
        result = Lighting30::passes[85].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration5.m_pObject;
        break;
    case 463:
        result = Lighting30::passes[85].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration5.m_pObject;
        break;
    case 464:
        m_spShaderDecl = m_pVertexDeclaration1.m_pObject;
        result = Lighting30::passes[86].m_pObject;
        break;
    case 465:
        m_spShaderDecl = m_pVertexDeclaration1.m_pObject;
        result = Lighting30::passes[87].m_pObject;
        break;
    case 466:
        result = Lighting30::passes[88].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration5.m_pObject;
        break;
    case 443:
        result = Lighting30::passes[67].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration1.m_pObject;
        break;
    case 444:
        result = Lighting30::passes[68].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration3.m_pObject;
        break;
    case 467:
        result = Lighting30::passes[89].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration1.m_pObject;
        break;
    case 468:
        result = Lighting30::passes[90].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration3.m_pObject;
        break;
    case 469:
        result = Lighting30::passes[91].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration5.m_pObject;
        break;
    case 470:
        result = Lighting30::passes[92].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration7.m_pObject;
        break;
    case 471:
        m_spShaderDecl = m_pVertexDeclaration1.m_pObject;
        result = Lighting30::passes[93].m_pObject;
        break;
    case 472:
        m_spShaderDecl = m_pVertexDeclaration3.m_pObject;
        result = Lighting30::passes[94].m_pObject;
        break;
    case 473:
        result = Lighting30::passes[95].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration5.m_pObject;
        break;
    case 474:
        result = Lighting30::passes[96].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration7.m_pObject;
        break;
    case 475:
        result = Lighting30::passes[97].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration1.m_pObject;
        break;
    case 476:
        result = Lighting30::passes[98].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration5.m_pObject;
        break;
    case 477:
        m_spShaderDecl = m_pVertexDeclaration1.m_pObject;
        result = Lighting30::passes[99].m_pObject;
        break;
    case 478:
        result = Lighting30::passes[100].m_pObject;
        m_spShaderDecl = m_pVertexDeclaration5.m_pObject;
        break;
    case 479:
        m_spShaderDecl = m_pVertexDeclaration1.m_pObject;
        result = Lighting30::passes[101].m_pObject;
        break;
    }
    return result;
}

// @fnv 0x00bbe020
void Lighting30Shader::SetRenderPass(unsigned pass)
{
    DAT_0126f74c = SelectPass(pass);
    InvalidateShaderConstants();

    const bool effect = pass == 480 || pass == 481;
    AssignMap(m_spPixelConstantMap, effect ? m_spFillColorConstantMap : spDefaultPixelConstantMap);
    AssignMap(m_spVertexConstantMap, effect ? spTexEffectVConstantMap : m_spSecondPassConstantMap);
}

// Loads 57 vertex shader entries using the selected profile, with four entries that may instead use vs_3_0.
// @fnv 0x00bb96f0
// src: COMMUNITY 0x00bb96f0
// pdb: Lighting30Shader::LoadVertexShaders | Lighting30Shader.obj | retail, upstream name already matches, high
// pdb locals: ptempFName, ptarget, pcacheFName, pshader, i
void Lighting30Shader::InitializeVertexShader()
{
    BSShaderManager::BSShaderMacro shaderEntries[57] = {
        {"lighting\\3x\\SM3Lighting.v.hlsl", 0},
        {"lighting\\3x\\SM3Lighting.v.hlsl", 0},
        {"lighting\\3x\\SM3Lighting.v.hlsl", "SKIN", "", 0},
        {"lighting\\3x\\SM3Lighting.v.hlsl", "VC", "", 0},
        {"lighting\\3x\\SM3Lighting.v.hlsl", "VC", "", 0},
        {"lighting\\3x\\SM3Lighting.v.hlsl", "SKIN", "", "VC", "", 0},
        {"lighting\\3x\\SM3Lighting.v.hlsl", "PROJSHADOW", "", 0},
        {"lighting\\3x\\SM3Lighting.v.hlsl", "PROJSHADOW", "", 0},
        {"lighting\\3x\\SM3Lighting.v.hlsl", "SKIN", "", "PROJSHADOW", "", 0},
        {"lighting\\3x\\SM3Lighting.v.hlsl", "VC", "", "PROJSHADOW", "", 0},
        {"lighting\\3x\\SM3Lighting.v.hlsl", "VC", "", "PROJSHADOW", "", 0},
        {"lighting\\3x\\SM3Lighting.v.hlsl", "SKIN", "", "VC", "", "PROJSHADOW", "", 0},
        {"lighting\\2x\\v\\EnvMap.v.hlsl", "SM3", "", "ENVMAP", 0, 0},
        {"lighting\\2x\\v\\EnvMap.v.hlsl", "SM3", "", "ENVMAP", 0, "VC", "", 0},
        {"lighting\\2x\\v\\EnvMap.v.hlsl", "SM3", "", "ENVMAP", 0, "SKIN", "", 0},
        {"lighting\\2x\\v\\EnvMap.v.hlsl", "SM3", "", "ENVMAP", 0, "SKIN", "", "VC", "", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {"lighting\\2x\\v\\EnvMap.v.hlsl", "SM3", "", "ENVMAP", 0, "EYE", 0, 0},
        {"lighting\\2x\\v\\WaterFog.v.hlsl", "SM3", "", 0},
        {"lighting\\2x\\v\\WaterFog.v.hlsl", "SM3", "", "SKIN", "", 0},
        {"lighting\\2x\\v\\WaterFog.v.hlsl", "SM3", "", "TEXCOORD", "", 0},
        {"lighting\\2x\\v\\WaterFog.v.hlsl", "SM3", "", "SKIN", "", "TEXCOORD", "", 0},
        {"lighting\\2x\\v\\WaterFog.v.hlsl", "SM3", "", "VC", "", 0},
        {"lighting\\2x\\v\\WaterFog.v.hlsl", "SM3", "", "SKIN", "", "VC", "", 0},
        {"lighting\\2x\\v\\WaterFog.v.hlsl", "SM3", "", "TEXCOORD", "", "VC", "", 0},
        {"lighting\\2x\\v\\WaterFog.v.hlsl", "SM3", "", "SKIN", "", "TEXCOORD", "", "VC", "", 0, 0, 0, 0, 0, 0, 0, 0, 0,
         0},
        {"lighting\\3x\\SM3SimpleShadow.v.hlsl", 0},
        {"lighting\\3x\\SM3SimpleShadow.v.hlsl", "VC", 0, 0},
        {"lighting\\3x\\SM3SimpleShadow.v.hlsl", "SKIN", "", 0},
        {"lighting\\3x\\SM3SimpleShadow.v.hlsl", "SKIN", "", "VC", 0, 0},
        {"lighting\\3x\\SM3DepthMap.v.hlsl", 0},
        {"lighting\\3x\\SM3DepthMap.v.hlsl", "VC", "", 0},
        {"lighting\\3x\\SM3DepthMap.v.hlsl", "SKIN", "", 0},
        {"lighting\\3x\\SM3DepthMap.v.hlsl", "VC", "", "SKIN", "", 0},
        {"lighting\\2x\\v\\renderNormals.v.hlsl", "SM3", 0, 0},
        {"lighting\\2x\\v\\renderNormals.v.hlsl", "SM3", 0, "SKIN", "", 0},
        {"lighting\\2x\\v\\renderNormals.v.hlsl", "SM3", 0, "FIRE", "", 0},
        {"lighting\\2x\\v\\renderNormals.v.hlsl", "SM3", 0, "CLEAR", "", 0},
        {"lighting\\2x\\v\\renderNormals.v.hlsl", "SM3", 0, "CLEAR", "", "SKIN", "", 0},
        {"lighting\\2x\\v\\renderDepth.v.hlsl", "SM3", 0, 0},
        {"lighting\\2x\\v\\renderDepth.v.hlsl", "SM3", 0, "VC", 0, 0},
        {"lighting\\2x\\v\\renderDepth.v.hlsl", "SM3", 0, "SKIN", "", 0},
        {"lighting\\2x\\v\\renderDepth.v.hlsl", "SM3", 0, "SKIN", "", "VC", 0, 0},
        {"lighting\\2x\\v\\renderVelocity.v.hlsl", "SM3", 0, 0},
        {"lighting\\2x\\v\\renderVelocity.v.hlsl", "SM3", 0, "SKIN", "", 0},
        {"lighting\\2x\\v\\localMap.v.hlsl", "SM3", 0, 0},
        {"lighting\\2x\\v\\localMap.v.hlsl", "SM3", 0, "SKIN", "", 0},
        {"lighting\\2x\\v\\localMap.v.hlsl", "SM3", 0, "CLEAR", "", 0},
        {"lighting\\1x\\v\\texEffect.v.hlsl", 0},
        {"lighting\\1x\\v\\texEffect.v.hlsl", "SKIN", "", 0},
        {"lighting\\3x\\SM3ZOnly.v.hlsl", 0},
        {"lighting\\3x\\SM3ZOnly.v.hlsl", "SKIN", "", 0},
        {"lighting\\3x\\SM3ZOnly.v.hlsl", "VC", "", 0},
        {"lighting\\3x\\SM3ZOnly.v.hlsl", "VC", "", "SKIN", "", 0},
        {"lighting\\3x\\SM3ZOnly.v.hlsl", 0},
        {"lighting\\3x\\SM3ZOnly.v.hlsl", "SKIN", "", 0},
        {"lighting\\3x\\SM3ZOnly.v.hlsl", 0},
        {"lighting\\3x\\SM3ZOnly.v.hlsl", "SKIN", "", 0},
    };
    char shaderPath[260];
    char name[260];
    const char* shaderProfile = NiD3DGPUProgramCache::GetVertexShaderProfile();
    for (int i = 0; i < sizeof(shaderEntries) / sizeof(shaderEntries[0]); ++i)
    {
        GetShaderPath(shaderEntries[i].pcPath, shaderPath);
        sprintf_s(name, sizeof(name), "SM3%03i.vso", i);
        const bool forceSM3 = (i == 1 || i == 4 || i == 7 || i == 10) && DAT_011f94a4;
        Lighting30::vertexShaders[i] = CompileVertexShader(
            shaderPath, shaderEntries[i].kMacros, forceSM3 ? "vs_3_0" : shaderProfile, name);
    }
}

namespace fnv_00bbef90 {
struct Plane
{
    float a, b, c, d;
};
union Scratch
{
    float vector[3];
    Plane plane;
    Scratch()
    {}
};
struct RawMat
{
    float m[4][4];
};
struct Mat : RawMat
{
    Mat()
    {}
    Mat(const RawMat& o)
    {
        memcpy(this, &o, sizeof(Mat));
    }
};
struct __declspec(align(16)) MatA : Mat
{
};

struct Renderer
{
    int field_000;
    int field_004;
    int field_008;
    int field_00c;
    int field_010;
    int field_014;
    int field_018;
    int field_01c;
    int field_020;
    int field_024;
    int field_028;
    int field_02c;
    int field_030;
    int field_034;
    int field_038;
    int field_03c;
    int field_040;
    int field_044;
    int field_048;
    int field_04c;
    int field_050;
    int field_054;
    int field_058;
    int field_05c;
    int field_060;
    int field_064;
    int field_068;
    int field_06c;
    int field_070;
    int field_074;
    int field_078;
    int field_07c;
    int field_080;
    int field_084;
    int field_088;
    int field_08c;
    int field_090;
    int field_094;
    int field_098;
    int field_09c;
    int field_0a0;
    int field_0a4;
    int field_0a8;
    int field_0ac;
    int field_0b0;
    int field_0b4;
    int field_0b8;
    int field_0bc;
    int field_0c0;
    int field_0c4;
    int field_0c8;
    int field_0cc;
    int field_0d0;
    int field_0d4;
    int field_0d8;
    int field_0dc;
    int field_0e0;
    int field_0e4;
    int field_0e8;
    int field_0ec;
    int field_0f0;
    int field_0f4;
    int field_0f8;
    int field_0fc;
    int field_100;
    int field_104;
    int field_108;
    int field_10c;
    int field_110;
    int field_114;
    int field_118;
    int field_11c;
    int field_120;
    int field_124;
    int field_128;
    int field_12c;
    int field_130;
    int field_134;
    int field_138;
    int field_13c;
    int field_140;
    int field_144;
    int field_148;
    int field_14c;
    int field_150;
    int field_154;
    int field_158;
    int field_15c;
    int field_160;
    int field_164;
    int field_168;
    int field_16c;
    int field_170;
    int field_174;
    int field_178;
    int field_17c;
    int field_180;
    int field_184;
    int field_188;
    int field_18c;
    int field_190;
    int field_194;
    int field_198;
    int field_19c;
    int field_1a0;
    int field_1a4;
    int field_1a8;
    int field_1ac;
    int field_1b0;
    int field_1b4;
    int field_1b8;
    int field_1bc;
    int field_1c0;
    int field_1c4;
    int field_1c8;
    int field_1cc;
    int field_1d0;
    int field_1d4;
    int field_1d8;
    int field_1dc;
    int field_1e0;
    int field_1e4;
    int field_1e8;
    int field_1ec;
    int field_1f0;
    int field_1f4;
    int field_1f8;
    int field_1fc;
    int field_200;
    int field_204;
    int field_208;
    int field_20c;
    int field_210;
    int field_214;
    int field_218;
    int field_21c;
    int field_220;
    int field_224;
    int field_228;
    int field_22c;
    int field_230;
    int field_234;
    int field_238;
    int field_23c;
    int field_240;
    int field_244;
    int field_248;
    int field_24c;
    int field_250;
    int field_254;
    int field_258;
    int field_25c;
    int field_260;
    int field_264;
    int field_268;
    int field_26c;
    int field_270;
    int field_274;
    int field_278;
    int field_27c;
    int field_280;
    int field_284;
    int field_288;
    int field_28c;
    int field_290;
    int field_294;
    int field_298;
    int field_29c;
    int field_2a0;
    int field_2a4;
    int field_2a8;
    int field_2ac;
    int field_2b0;
    int field_2b4;
    int field_2b8;
    int field_2bc;
    int field_2c0;
    int field_2c4;
    int field_2c8;
    int field_2cc;
    int field_2d0;
    int field_2d4;
    int field_2d8;
    int field_2dc;
    int field_2e0;
    int field_2e4;
    int field_2e8;
    int field_2ec;
    int field_2f0;
    int field_2f4;
    int field_2f8;
    int field_2fc;
    int field_300;
    int field_304;
    int field_308;
    int field_30c;
    int field_310;
    int field_314;
    int field_318;
    int field_31c;
    int field_320;
    int field_324;
    int field_328;
    int field_32c;
    int field_330;
    int field_334;
    int field_338;
    int field_33c;
    int field_340;
    int field_344;
    int field_348;
    int field_34c;
    int field_350;
    int field_354;
    int field_358;
    int field_35c;
    int field_360;
    int field_364;
    int field_368;
    int field_36c;
    int field_370;
    int field_374;
    int field_378;
    int field_37c;
    int field_380;
    int field_384;
    int field_388;
    int field_38c;
    int field_390;
    int field_394;
    int field_398;
    int field_39c;
    int field_3a0;
    int field_3a4;
    int field_3a8;
    int field_3ac;
    int field_3b0;
    int field_3b4;
    int field_3b8;
    int field_3bc;
    int field_3c0;
    int field_3c4;
    int field_3c8;
    int field_3cc;
    int field_3d0;
    int field_3d4;
    int field_3d8;
    int field_3dc;
    int field_3e0;
    int field_3e4;
    int field_3e8;
    int field_3ec;
    int field_3f0;
    int field_3f4;
    int field_3f8;
    int field_3fc;
    int field_400;
    int field_404;
    int field_408;
    int field_40c;
    int field_410;
    int field_414;
    int field_418;
    int field_41c;
    int field_420;
    int field_424;
    int field_428;
    int field_42c;
    int field_430;
    int field_434;
    int field_438;
    int field_43c;
    int field_440;
    int field_444;
    int field_448;
    int field_44c;
    int field_450;
    int field_454;
    int field_458;
    int field_45c;
    int field_460;
    int field_464;
    int field_468;
    int field_46c;
    int field_470;
    int field_474;
    int field_478;
    int field_47c;
    int field_480;
    int field_484;
    int field_488;
    int field_48c;
    int field_490;
    int field_494;
    int field_498;
    int field_49c;
    int field_4a0;
    int field_4a4;
    int field_4a8;
    int field_4ac;
    int field_4b0;
    int field_4b4;
    int field_4b8;
    int field_4bc;
    int field_4c0;
    int field_4c4;
    int field_4c8;
    int field_4cc;
    int field_4d0;
    int field_4d4;
    int field_4d8;
    int field_4dc;
    int field_4e0;
    int field_4e4;
    int field_4e8;
    int field_4ec;
    int field_4f0;
    int field_4f4;
    int field_4f8;
    int field_4fc;
    int field_500;
    int field_504;
    int field_508;
    int field_50c;
    int field_510;
    int field_514;
    int field_518;
    int field_51c;
    int field_520;
    int field_524;
    int field_528;
    int field_52c;
    int field_530;
    int field_534;
    int field_538;
    int field_53c;
    int field_540;
    int field_544;
    int field_548;
    int field_54c;
    int field_550;
    int field_554;
    int field_558;
    int field_55c;
    int field_560;
    int field_564;
    int field_568;
    int field_56c;
    int field_570;
    int field_574;
    int field_578;
    int field_57c;
    int field_580;
    int field_584;
    int field_588;
    int field_58c;
    int field_590;
    int field_594;
    int field_598;
    int field_59c;
    int field_5a0;
    int field_5a4;
    int field_5a8;
    int field_5ac;
    int field_5b0;
    int field_5b4;
    int field_5b8;
    int field_5bc;
    int field_5c0;
    int field_5c4;
    int field_5c8;
    int field_5cc;
    int field_5d0;
    int field_5d4;
    int field_5d8;
    int field_5dc;
    int field_5e0;
    int field_5e4;
    int field_5e8;
    int field_5ec;
    int field_5f0;
    int field_5f4;
    int field_5f8;
    int field_5fc;
    int field_600;
    int field_604;
    int field_608;
    int field_60c;
    int field_610;
    int field_614;
    int field_618;
    int field_61c;
    int field_620;
    int field_624;
    int field_628;
    int field_62c;
    int field_630;
    int field_634;
    int field_638;
    int field_63c;
    int field_640;
    int field_644;
    int field_648;
    int field_64c;
    int field_650;
    int field_654;
    int field_658;
    int field_65c;
    int field_660;
    int field_664;
    int field_668;
    int field_66c;
    int field_670;
    int field_674;
    int field_678;
    int field_67c;
    int field_680;
    int field_684;
    int field_688;
    int field_68c;
    int field_690;
    int field_694;
    int field_698;
    int field_69c;
    int field_6a0;
    int field_6a4;
    int field_6a8;
    int field_6ac;
    int field_6b0;
    int field_6b4;
    int field_6b8;
    int field_6bc;
    int field_6c0;
    int field_6c4;
    int field_6c8;
    int field_6cc;
    int field_6d0;
    int field_6d4;
    int field_6d8;
    int field_6dc;
    int field_6e0;
    int field_6e4;
    int field_6e8;
    int field_6ec;
    int field_6f0;
    int field_6f4;
    int field_6f8;
    int field_6fc;
    int field_700;
    int field_704;
    int field_708;
    int field_70c;
    int field_710;
    int field_714;
    int field_718;
    int field_71c;
    int field_720;
    int field_724;
    int field_728;
    int field_72c;
    int field_730;
    int field_734;
    int field_738;
    int field_73c;
    int field_740;
    int field_744;
    int field_748;
    int field_74c;
    int field_750;
    int field_754;
    int field_758;
    int field_75c;
    int field_760;
    int field_764;
    int field_768;
    int field_76c;
    int field_770;
    int field_774;
    int field_778;
    int field_77c;
    int field_780;
    int field_784;
    int field_788;
    int field_78c;
    int field_790;
    int field_794;
    int field_798;
    int field_79c;
    int field_7a0;
    int field_7a4;
    int field_7a8;
    int field_7ac;
    int field_7b0;
    int field_7b4;
    int field_7b8;
    int field_7bc;
    int field_7c0;
    int field_7c4;
    int field_7c8;
    int field_7cc;
    int field_7d0;
    int field_7d4;
    int field_7d8;
    int field_7dc;
    int field_7e0;
    int field_7e4;
    int field_7e8;
    int field_7ec;
    int field_7f0;
    int field_7f4;
    int field_7f8;
    int field_7fc;
    int field_800;
    int field_804;
    int field_808;
    int field_80c;
    int field_810;
    int field_814;
    int field_818;
    int field_81c;
    int field_820;
    int field_824;
    int field_828;
    int field_82c;
    int field_830;
    int field_834;
    int field_838;
    int field_83c;
    int field_840;
    int field_844;
    int field_848;
    int field_84c;
    int field_850;
    int field_854;
    int field_858;
    int field_85c;
    int field_860;
    int field_864;
    int field_868;
    int field_86c;
    int field_870;
    int field_874;
    int field_878;
    int field_87c;
    int field_880;
    int field_884;
    int field_888;
    int field_88c;
    int field_890;
    int field_894;
    int field_898;
    int field_89c;
    int field_8a0;
    int field_8a4;
    int field_8a8;
    int field_8ac;
    int field_8b0;
    int field_8b4;
    int field_8b8;
    int field_8bc;
    int field_8c0;
    int field_8c4;
    int field_8c8;
    int field_8cc;
    int field_8d0;
    int field_8d4;
    int field_8d8;
    int field_8dc;
    int field_8e0;
    int field_8e4;
    int field_8e8;
    int field_8ec;
    int field_8f0;
    int field_8f4;
    int field_8f8;
    int field_8fc;
    int field_900;
    int field_904;
    int field_908;
    int field_90c;
    int field_910;
    int field_914;
    int field_918;
    int field_91c;
    int field_920;
    int field_924;
    int field_928;
    int field_92c;
    int field_930;
    int field_934;
    int field_938;
    int field_93c;
    int field_940;
    int field_944;
    int field_948;
    int field_94c;
    int field_950;
    int field_954;
    int field_958;
    int field_95c;
    int field_960;
    int field_964;
    int field_968;
    int field_96c;
    int field_970;
    int field_974;
    int field_978;
    int field_97c;
    RawMat view;
    RawMat projection;
    void NiDX9Renderer_SetModelTransform(void* p, int z);
};
struct ClipFull
{
    int pad_000;
    int pad_004;
    int pad_008;
    int pad_00c;
    int pad_010;
    int pad_014;
    int pad_018;
    int pad_01c;
    int pad_020;
    int pad_024;
    int pad_028;
    int pad_02c;
    int pad_030;
    int pad_034;
    int pad_038;
    int pad_03c;
    int pad_040;
    int pad_044;
    int pad_048;
    int pad_04c;
    int pad_050;
    int pad_054;
    int pad_058;
    int pad_05c;
    int pad_060;
    int pad_064;
    int pad_068;
    int pad_06c;
    int pad_070;
    int pad_074;
    int pad_078;
    int pad_07c;
    int pad_080;
    int pad_084;
    int pad_088;
    int pad_08c;
    int pad_090;
    int pad_094;
    int pad_098;
    int pad_09c;
    int pad_0a0;
    int pad_0a4;
    int pad_0a8;
    int pad_0ac;
    int pad_0b0;
    int pad_0b4;
    int pad_0b8;
    int pad_0bc;
    int pad_0c0;
    int pad_0c4;
    int pad_0c8;
    int pad_0cc;
    int pad_0d0;
    int pad_0d4;
    int pad_0d8;
    int pad_0dc;
    int pad_0e0;
    int pad_0e4;
    int pad_0e8;
    int pad_0ec;
    int pad_0f0;
    int pad_0f4;
    int pad_0f8;
    int pad_0fc;
    int pad_100;
    int pad_104;
    int pad_108;
    int pad_10c;
    int pad_110;
    int pad_114;
    int pad_118;
    int pad_11c;
    int pad_120;
    int pad_124;
    int pad_128;
    int pad_12c;
    int pad_130;
    int pad_134;
    int pad_138;
    int pad_13c;
    int pad_140;
    Plane planes[6];
    int pad2_000;
    Plane planes2[6];
    char flag208;
    void CopySourceData(Plane* p);
};
struct Cam
{
    void ShadowSceneNode_GetLightingOffset(NiPoint3* out);
};
struct Sink
{
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0c();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1c();
    virtual void f20();
    virtual void f24(void* t);
};
struct Geo
{
    int pad_000;
    int pad_004;
    int pad_008;
    int pad_00c;
    int pad_010;
    int pad_014;
    unsigned char flags;
};
struct Arg
{
    Geo* g0;
    int u4;
    int p8;
    struct P0c* pc;
    Geo* g10;
};
struct P0c
{
    int pad_000;
    int pad_004;
    int pad_008;
    int pad_00c;
    int pad_010;
    int pad_014;
    int pad_018;
    int pad_01c;
    int pad_020;
    int pad_024;
    int pad_028;
    int pad_02c;
    int pad_030;
    int pad_034;
    int pad_038;
    int pad_03c;
    int pad_040;
    int pad_044;
    int pad_048;
    int pad_04c;
    int pad_050;
    int pad_054;
    int pad_058;
    int pad_05c;
    int pad_060;
    int pad_064;
    int pad_068;
    int pad_06c;
    int pad_070;
    int pad_074;
    int pad_078;
    int pad_07c;
    int pad_080;
    int pad_084;
    int pad_088;
    int pad_08c;
    int pad_090;
    int pad_094;
    int pad_098;
    int pad_09c;
    int pad_0a0;
    int pad_0a4;
    int pad_0a8;
    int pad_0ac;
    int pad_0b0;
    int pad_0b4;
    int pad_0b8;
    int pad_0bc;
    int pad_0c0;
    int pad_0c4;
    int pad_0c8;
    int pad_0cc;
    int pad_0d0;
    int pad_0d4;
    int pad_0d8;
    int pad_0dc;
    int pad_0e0;
    int ie4;
    float fe8;
    float fec;
};
struct Obj
{
    int pad_000;
    int pad_004;
    int pad_008;
    int pad_00c;
    int pad_010;
    int pad_014;
    int pad_018;
    int pad_01c;
    const NiBound* worldBound;
    int pad2_000;
    int pad2_004;
    int pad2_008;
    int pad2_00c;
    int pad2_010;
    int pad2_014;
    int pad2_018;
    int pad2_01c;
    int pad2_020;
    int pad2_024;
    int pad2_028;
    int pad2_02c;
    int pad2_030;
    int pad2_034;
    int pad2_038;
    int pad2_03c;
    int pad2_040;
    int sub68_000;
    int sub68_004;
    int sub68_008;
    int sub68_00c;
    int sub68_010;
    int sub68_014;
    int sub68_018;
    int sub68_01c;
    int sub68_020;
    int sub68_024;
    int sub68_028;
    int sub68_02c;
    int sub68_030;
    int sub68_034;
    int sub68_038;
    int sub68_03c;
    int sub68_040;
    int sub68_044;
    int sub68_048;
    int sub68_04c;
    struct
    {
        int pad_000;
        int pad_004;
        int pad_008;
        int pad_00c;
        int pad_010;
        int pad_014;
        int pad_018;
        int pad_01c;
        int pad_020;
        int pad_024;
        int pad_028;
        int pad_02c;
        int pad_030;
        int v;
    }* b8;
    int bc;
};
struct Lst;
struct Glob
{
    int pad_000;
    int pad_004;
    int pad_008;
    int pad_00c;
    int pad_010;
    int pad_014;
    int pad_018;
    int pad_01c;
    int pad_020;
    int pad_024;
    int pad_028;
    int pad_02c;
    int pad_030;
    Lst* l34;
    int u38;
    int u3c;
    int u40;
    int h44;
    Lst* l48;
    int u4c;
    int u50;
    int u54;
    int u58;
    int h5c;
};
struct Lst
{
    virtual void w00();
    virtual void w01();
    virtual void w02();
    virtual void w03();
    virtual void w04();
    virtual void w05();
    virtual void w06();
    virtual void w07();
    virtual void w08();
    virtual void w09();
    virtual void w10();
    virtual void w11();
    virtual void w12();
    virtual void w13();
    virtual void w14();
    virtual void w15();
    virtual void w16();
    virtual void w17();
    virtual void w18();
    virtual void w19();
    virtual void w20();
    virtual void w21();
    virtual void w22();
    virtual void w23();
    virtual void w24();
    virtual void w25();
    virtual void w26();
    virtual void w27();
    virtual void w28();
    virtual void w29();
    virtual void vfn(int h, Obj* o, int b, int z, int a, Arg* arg, int z2, void* sub, const NiBound* worldBound, int z3, int one);
};
struct Root
{
    Obj* obj;
    int u4;
    int u8;
    ClipFull** clip;
};

extern Root* DAT_011f91e0;
extern int DAT_011f91e4;
extern float DAT_011f940c;
extern Glob* DAT_0126f74c;
extern Cam* DAT_011f91c8;
struct PlaneTarget;
struct PlaneTargetHolder
{
    int field_000;
    int field_004;
    int field_008;
    int field_00c;
    int field_010;
    int field_014;
    int field_018;
    int field_01c;
    int field_020;
    int field_024;
    int field_028;
    int field_02c;
    int field_030;
    int field_034;
    int field_038;
    int field_03c;
    int field_040;
    int field_044;
    int field_048;
    int field_04c;
    int field_050;
    int field_054;
    int field_058;
    int field_05c;
    int field_060;
    int field_064;
    int field_068;
    int field_06c;
    int field_070;
    int field_074;
    int field_078;
    int field_07c;
    int field_080;
    int field_084;
    int field_088;
    int field_08c;
    int field_090;
    int field_094;
    int field_098;
    int field_09c;
    int field_0a0;
    int field_0a4;
    int field_0a8;
    int field_0ac;
    int field_0b0;
    int field_0b4;
    int field_0b8;
    int field_0bc;
    int field_0c0;
    int field_0c4;
    int field_0c8;
    int field_0cc;
    int field_0d0;
    int field_0d4;
    int field_0d8;
    int field_0dc;
    int field_0e0;
    int field_0e4;
    int field_0e8;
    int field_0ec;
    int field_0f0;
    int field_0f4;
    int field_0f8;
    int field_0fc;
    int field_100;
    int field_104;
    int field_108;
    int field_10c;
    int field_110;
    int field_114;
    int field_118;
    int field_11c;
    int field_120;
    int field_124;
    int field_128;
    int field_12c;
    int field_130;
    int field_134;
    int field_138;
    int field_13c;
    int field_140;
    int field_144;
    int field_148;
    int field_14c;
    int field_150;
    int field_154;
    int field_158;
    int field_15c;
    int field_160;
    int field_164;
    int field_168;
    int field_16c;
    int field_170;
    int field_174;
    int field_178;
    int field_17c;
    int field_180;
    int field_184;
    int field_188;
    int field_18c;
    int field_190;
    int field_194;
    int field_198;
    int field_19c;
    int field_1a0;
    int field_1a4;
    int field_1a8;
    int field_1ac;
    int field_1b0;
    int field_1b4;
    int field_1b8;
    int field_1bc;
    int field_1c0;
    int field_1c4;
    int field_1c8;
    int field_1cc;
    int field_1d0;
    int field_1d4;
    int field_1d8;
    int field_1dc;
    int field_1e0;
    int field_1e4;
    int field_1e8;
    int field_1ec;
    int field_1f0;
    int field_1f4;
    int field_1f8;
    int field_1fc;
    int field_200;
    int field_204;
    int field_208;
    int field_20c;
    int field_210;
    int field_214;
    int field_218;
    int field_21c;
    int field_220;
    int field_224;
    int field_228;
    int field_22c;
    int field_230;
    int field_234;
    int field_238;
    int field_23c;
    int field_240;
    int field_244;
    int field_248;
    int field_24c;
    int field_250;
    int field_254;
    int field_258;
    int field_25c;
    int field_260;
    int field_264;
    int field_268;
    int field_26c;
    int field_270;
    int field_274;
    int field_278;
    int field_27c;
    int field_280;
    int field_284;
    PlaneTarget* target;
};
extern PlaneTargetHolder* DAT_011f4748;

void BSUtilities_GetInverseWorldMatrix(void* aWorld, int apSkin, Mat* aOut);
Mat* __stdcall D3DXMatrixMultiply_00ee6de0(Mat* o, Mat* a, Mat* b);
Mat* __stdcall D3DXMatrixInverse_00ee6dda(Mat* o, float* det, Mat* a);
Mat* __stdcall D3DXMatrixTranspose_00ee6dd4(Mat* o, Mat* a);
Plane* __stdcall D3DXPlaneNormalize_00ee6dce(Plane* o, Plane* a);
Plane* __stdcall D3DXPlaneTransform_00ee6dc8(Plane* o, Plane* a, Mat* m);
void __stdcall Lighting30Shader_SetupGeometryConstants_Envmap(P0c* p);

struct PlaneTarget
{
    virtual void s00();
    virtual void s01();
    virtual void s02();
    virtual void s03();
    virtual void s04();
    virtual void s05();
    virtual void s06();
    virtual void s07();
    virtual void s08();
    virtual void s09();
    virtual void s0a();
    virtual void s0b();
    virtual void s0c();
    virtual void s0d();
    virtual void s0e();
    virtual void s0f();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s1a();
    virtual void s1b();
    virtual void s1c();
    virtual void s1d();
    virtual void s1e();
    virtual void s1f();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s2a();
    virtual void s2b();
    virtual void s2c();
    virtual void s2d();
    virtual void s2e();
    virtual void s2f();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void __stdcall SetWaterColorParameter(int i, Plane* p);
};

struct Shadow
{
    int pad_000;
    int pad_004;
    int pad_008;
    int pad_00c;
    int pad_010;
    int pad_014;
    Renderer* r18;
    Sink* s1c;
    int pad2_000;
    int pad2_004;
    int pad2_008;
    int pad2_00c;
    int e30;
    int e34;
    void SetupTextureStages(P0c* apBSSProp, Glob* apPass);
    void ApplyTextureStages(P0c* apBSSProp, Glob* apPass);
    void Lighting30Shader_UpdateTexEffectConstants(Obj* apGeometry, P0c* apBSSProp, Glob* apPass);
    void Lighting30Shader_SetupGeometryConstants_Lights(P0c* pprop, Root* apRenderPass, int auiCurrentPass, int pmaterialProperty, Mat* d3dInvWorld, int pskin, void* worldTransform);
    void Lighting30Shader_SetupGeometryConstants_ObjToCubemap(Root* apRenderPass, int auiCurrentPass, int apSkin, void* aWorldTransform);
    void UpdateShaderMatrices(int b, void* sub);
    void UpdateTransformedPosition(Mat m, void* sub);
    void Lighting30Shader_SetupGeometryConstants_HairTint(P0c* pprop);
    void Lighting30Shader_SetupGeometryConstants_MaterialAlpha(const char* aWorldBound, P0c* apProp, Arg* apState, int auiCurrentPass);
    void ApplyLightSource(int p8, P0c* p);
    void Lighting30Shader_SetupGeometryConstants_RefractionPower(P0c* p);
    void UpdateFogPlanes();
    Renderer* GetRenderer() const
    {
        return r18;
    }
    void Lighting30Shader_SetupGeometryConstants(Arg* apState);
    Shadow* UpdateFrustum(ClipFull* clip, Plane* src, Shadow* volatile& owner);
};

static __forceinline Renderer* SetProjectionTranslation(Shadow& object, double value, float& out)
{
    Renderer* r = object.GetRenderer();
    out = (float)value;
    return r;
}

__forceinline Shadow* Shadow::UpdateFrustum(ClipFull* clip, Plane* src, Shadow* volatile& owner)
{
    Scratch one, two;
    Shadow& current = *owner;
    Mat view = current.GetRenderer()->view;
    NiPoint3 cam;
    DAT_011f91c8->ShadowSceneNode_GetLightingOffset(&cam);
    Renderer* projectionRenderer;
    float px, py, pz;
    {
        NiPoint3& pos = *(NiPoint3*)one.vector;
        NiPoint3& col = *(NiPoint3*)two.vector;
        col.x = view.m[0][0];
        col.y = view.m[1][0];
        col.z = view.m[2][0];
        px = cam.x + DAT_011f474c.x;
        pos.x = px;
        py = cam.y + DAT_011f474c.y;
        pos.y = py;
        pz = cam.z + DAT_011f474c.z;
        pos.z = pz;
        view.m[3][0] = -pos.DotProduct(col);
    }
    {
        NiPoint3& pos = *(NiPoint3*)two.vector;
        NiPoint3& col = *(NiPoint3*)one.vector;
        col.x = view.m[0][1];
        col.y = view.m[1][1];
        col.z = view.m[2][1];
        pos.x = px;
        pos.y = py;
        pos.z = pz;
        view.m[3][1] = -pos.DotProduct(col);
    }
    {
        NiPoint3& pos = *(NiPoint3*)two.vector;
        NiPoint3& col = *(NiPoint3*)one.vector;
        col.x = view.m[0][2];
        col.y = view.m[1][2];
        col.z = view.m[2][2];
        pos.x = px;
        pos.y = py;
        pos.z = pz;
        projectionRenderer = SetProjectionTranslation(*owner, -pos.DotProduct(col), view.m[3][2]);
    }
    Mat proj = projectionRenderer->projection;
    MatA vp, inv;
    D3DXMatrixMultiply_00ee6de0(&vp, &view, &proj);
    D3DXMatrixInverse_00ee6dda(&inv, 0, &vp);
    D3DXMatrixTranspose_00ee6dd4(&vp, &inv);
    Plane out[6];
    for (int i = 0; i < 6; i++)
    {
        memcpy(&cam, &src[i], sizeof(cam));
        Plane& p = one.plane;
        Plane& t = two.plane;
        p.a = cam.x;
        p.b = cam.y;
        p.c = cam.z;
        p.d = -src[i].d;
        D3DXPlaneNormalize_00ee6dce(&p, &p);
        D3DXPlaneTransform_00ee6dc8(&t, &p, &vp);
        out[i].a = t.a;
        out[i].b = t.b;
        out[i].c = t.c;
        out[i].d = t.d;
    }
    int i = 0;
    PlaneTarget** pt = &DAT_011f4748->target;
    for (; i < 6; i++)
        (*pt)->SetWaterColorParameter(i, &out[i]);
    clip->CopySourceData(out);
    return owner;
}

// Updates shadow rendering state, applies texture stages and matrices, updates frustum planes, and dispatches callbacks based on mode and flags.
// @fnv 0x00bbef90
// src: XBOX_PDB 0x00bbef90
// pdb: Lighting30Shader::SetupGeometryConstants | Lighting30Shader.obj | retail, upstream name already matches, high
// pdb params: apState
// pdb locals: auiCurrentPass, pgeometry, d3dInvWorld, pmaterialProperty, worldTransform, apRenderPass, worldBound, pprop, pbufferData, pskin, pdevice, plight, prenderpass, pplanes, kD3DView, koffset, kclipplane, kD3DProj, kview, kinv, kprojection, kworldtoclip, i, knormal ...
void Shadow::Lighting30Shader_SetupGeometryConstants(Arg* apState)
{
    Shadow* pShadow = this;
    Shadow* volatile pShadowVolatile = this;
    unsigned mode = DAT_011f91e4;
    Root* root = DAT_011f91e0;
    Obj* obj = root->obj;
    void* sub = &obj->sub68_000;
    const NiBound* worldBound = obj->worldBound ? obj->worldBound : &::DAT_011f4288;
    int a = obj->b8->v;
    int b = obj->bc;
    P0c* pc = apState->pc;
    int p8 = apState->p8;
    Mat mat;
    if ((unsigned)(mode - 0x1d3) <= 3 && (apState->g0->flags & 1))
        BSRenderState_SetZWriteEnable(0, 1);
    BSUtilities_GetInverseWorldMatrix(sub, b, &mat);
    r18->NiDX9Renderer_SetModelTransform(sub, 0);
    if (mode == 0x1e0 || mode == 0x1e1)
    {
        ApplyTextureStages(pc, DAT_0126f74c);
        Lighting30Shader_UpdateTexEffectConstants(obj, pc, DAT_0126f74c);
        UpdateTransformedPosition(mat, sub);
    }
    else
    {
        if (mode == 0xe || mode == 0xf)
            SetupTextureStages(pc, DAT_0126f74c);
        Lighting30Shader_SetupGeometryConstants_Lights(pc, root, mode, p8, &mat, b, sub);
        Lighting30Shader_SetupGeometryConstants_ObjToCubemap(root, mode, b, sub);
        UpdateShaderMatrices(b, sub);
        if (Lighting30::Enabled(Lighting30::vertexEntries[11].m_pObject))
            Lighting30::vertexData[38].x = (float)(DAT_011f940c / 3600.0 * 6.283180236816406 * pc->ie4);
        ::UpdatePositionOffset(worldBound->m_kCenter);
        UpdateTransformedPosition(mat, sub);
        Lighting30Shader_SetupGeometryConstants_HairTint(pc);
        Lighting30Shader_SetupGeometryConstants_MaterialAlpha(reinterpret_cast<const char*>(worldBound), pc, apState, mode);
        ApplyLightSource(p8, pc);
        Lighting30Shader_SetupGeometryConstants_RefractionPower(pc);
        if (Lighting30::Enabled(Lighting30::pixelEntries[6].m_pObject))
        {
            Lighting30::pixelData[7].x = pc->fe8;
            Lighting30::pixelData[7].y = pc->fec;
        }
        Lighting30Shader_SetupGeometryConstants_Envmap(pc);
        UpdateFogPlanes();
        if ((unsigned)(mode - 0x1c4) <= 3)
        {
            ClipFull* clip = *DAT_011f91e0->clip;
            const auto* accumulator = BSShaderManager::GetAccumulator();
            if (!clip->flag208 && !accumulator->bWaterReflection && !accumulator->bWaterRefraction)
            {
                pShadow = UpdateFrustum(clip, clip->planes, pShadowVolatile);
            }
            else if (!accumulator->bWaterReflection && !accumulator->bWaterRefraction)
            {
                Plane(&planes)[6] = clip->planes2;
                int i = 0;
                PlaneTarget** pt = &DAT_011f4748->target;
                for (; i < 6; ++i)
                    (*pt)->SetWaterColorParameter(i, &planes[i]);
            }
        }
    }
    if (pShadow->e30 && DAT_0126f74c->h44)
        DAT_0126f74c->l34->vfn(DAT_0126f74c->h44, obj, b, 0, a, apState, 0, sub, worldBound, 0, 1);
    if (pShadow->e34 && DAT_0126f74c->h5c)
        DAT_0126f74c->l48->vfn(DAT_0126f74c->h5c, obj, b, 0, a, apState, 0, sub, worldBound, 0, 1);
    Geo* t = apState->g10;
    if (t && (t->flags & 1))
        pShadow->s1c->f24(t);
}
}  // namespace fnv_00bbef90

#include <math.h>
namespace fnv_00bbe9c0 {
class SolPosition : public NiMemObject
{
  public:
    float x, y, z;
    inline SolPosition()
    {}
    inline SolPosition(float a, float b, float c)
    {
        x = a;
        y = b;
        z = c;
    }
// src: GUESS 0x00439ef0 (confidence: high)
    inline SolPosition SubtractIntoVector(const SolPosition& rhs) const
    {
        return SolPosition(x - rhs.x, y - rhs.y, z - rhs.z);
    }
    inline float FUN_00457990() const;
};
class SolColor : public NiMemObject
{
  public:
    float r, g, b;
    inline SolColor(float a = 0.f, float green = 0.f, float blue = 0.f)
    {
        r = a;
        g = green;
        b = blue;
    }
    inline SolColor ScaleTo(float factor) const
    {
        SolColor v = *this;
        v.r *= factor;
        v.g *= factor;
        v.b *= factor;
        return v;
    }
    float ComputeWeightedSum() const;
};
extern "C" double __cdecl sqrt(double);
inline float SolPosition::FUN_00457990() const
{
    return (float)sqrt(x * x + y * y + z * z);
}
struct S00bbe9c0_Coef
{
    float ambient, diffuse, specular, emissive;
};
extern S00bbe9c0_Coef DAT_011a9be0;
extern int DAT_011f91b8;
extern char* DAT_011f91c8;
extern double DAT_0101e568;
struct S00bbe9c0_Flags
{
    unsigned int unk00, unk04, unk08, unk0c, unk10, unk14;
    unsigned short flags;
    unsigned char strength, other;
};

struct S00bbe9c0_AV
{
    int unk00, unk04, unk08, unk0c, unk10, unk14, unk18, unk1c;
    int unk20, unk24, unk28, unk2c, unk30, unk34, unk38, unk3c;
    int unk40, unk44, unk48, unk4c, unk50, unk54, unk58, unk5c;
    int unk60, unk64, unk68, unk6c, unk70, unk74, unk78, unk7c;
    int unk80, unk84, unk88;
    SolPosition pos8c;
    int unk98, unk9c, unka0, unka4, unka8, unkac, unkb0, unkb4, unkb8, unkbc, unkc0;
    float radC4;
    int unkc8, unkcc, unkd0;
    SolColor posD4;
};
struct S00bbe9c0_Target : S00bbe9c0_AV
{
    float fE0;
};
struct S00bbe9c0_Node
{
    int unk00, unk04, unk08, unk0c, unk10, unk14, unk18, unk1c;
    int unk20, unk24, unk28, unk2c, unk30, unk34, unk38, unk3c;
    int unk40, unk44, unk48, unk4c, unk50, unk54, unk58, unk5c;
    int unk60, unk64, unk68, unk6c, unk70, unk74, unk78, unk7c;
    int unk80, unk84, unk88, unk8c, unk90, unk94, unk98, unk9c;
    int unka0, unka4, unka8, unkac, unkb0, unkb4, unkb8, unkbc;
    int unkc0, unkc4, unkc8, unkcc, unkd0, unkd4, unkd8, unkdc;
    int unke0, unke4, unke8, unkec, unkf0, unkf4;
    S00bbe9c0_Target* target;
};
struct S00bbe9c0_Holder
{
    int unk00, unk04, unk08, unk0c, unk10, unk14, unk18, unk1c;
    int unk20, unk24, unk28, unk2c, unk30, unk34, unk38, unk3c;
    int unk40, unk44, unk48, unk4c, unk50, unk54, unk58, unk5c;
    int unk60, unk64, unk68, unk6c, unk70, unk74, unk78, unk7c;
    int unk80, unk84, unk88, unk8c, unk90, unk94, unk98, unk9c;
    int unka0, unka4, unka8, unkac, unkb0, unkb4, unkb8, unkbc;
    int unkc0, unkc4, unkc8, unkcc, unkd0, unkd4, unkd8, unkdc;
    S00bbe9c0_Node* listE0;
};
struct S00bbe9c0_Obj;
struct S00bbe9c0_VT
{
    void* vf000;
    void* vf004;
    void* vf008;
    void* vf00c;
    void* vf010;
    void* vf014;
    void* vf018;
    void* vf01c;
    void* vf020;
    void* vf024;
    void* vf028;
    void* vf02c;
    void* vf030;
    void* vf034;
    void* vf038;
    void* vf03c;
    void* vf040;
    void* vf044;
    void* vf048;
    void* vf04c;
    void* vf050;
    void* vf054;
    void* vf058;
    void* vf05c;
    void* vf060;
    void* vf064;
    void* vf068;
    void* vf06c;
    void* vf070;
    void* vf074;
    void* vf078;
    void* vf07c;
    void* vf080;
    void* vf084;
    void* vf088;
    void* vf08c;
    void* vf090;
    void* vf094;
    void* vf098;
    void* vf09c;
    void* vf0a0;
    void* vf0a4;
    void* vf0a8;
    void* vf0ac;
    void* vf0b0;
    void* vf0b4;
    void* vf0b8;
    void* vf0bc;
    void* vf0c0;
    void* vf0c4;
    void* vf0c8;
    void* vf0cc;
    void* vf0d0;
    void* vf0d4;
    void* vf0d8;
    void* vf0dc;
    void* vf0e0;
    void* vf0e4;
    void* vf0e8;
    void* vf0ec;
    void* vf0f0;
    void* vf0f4;
    void* vf0f8;
    void* vf0fc;
    void* vf100;
    void* vf104;
    void* vf108;
    void* vf10c;
    float(__thiscall* GetActorValueModifierAmount)(S00bbe9c0_Obj*);
};
struct S00bbe9c0_Obj
{
    S00bbe9c0_VT* vtable;
    int unk04, unk08, unk0c, unk10, unk14, unk18, unk1c, unk20;
    unsigned int flags;
    float opacity;
};
double BSMAX_0068b050(double, float);
double __hkMinD(double, double);
extern double DAT_010ae8b8, DAT_010ae8c0, DAT_010ae8b0;
__declspec(noinline) float SolColor::ComputeWeightedSum() const
{
    return (float)(r * DAT_010ae8b8 + g * DAT_010ae8c0 + b * DAT_010ae8b0);
}
// Computes ambient, diffuse, specular and emissive coefficients into DAT_01201b60 from lighting, state and render mode, and updates the dim flag.
// @fnv 0x00bbe9c0
// src: XBOX_PDB 0x00bbe9c0
// pdb: Lighting30Shader::SetupGeometryConstants_MaterialAlpha | Lighting30Shader.obj | retail, upstream name already matches, high
// pdb params: aWorldBound, apProp, apState, auiCurrentPass
// pdb locals: boldma, palpha, fam, fenvMapLODFade, flightlum, fsunlum, ksunColor, psslight, pssunlight, itlight, flightatt, vlight, kdiffColor, destBlendMode
void __stdcall Lighting30Shader_SetupGeometryConstants_MaterialAlpha(const SolPosition* aWorldBound, S00bbe9c0_Obj* apProp, S00bbe9c0_Flags** apState,
                            unsigned int auiCurrentPass)
{
    auto& coefficients = Lighting30::pixelData[3];
    coefficients = {DAT_011a9be0.ambient, DAT_011a9be0.diffuse, DAT_011a9be0.specular, DAT_011a9be0.emissive};
    if (DAT_011f91b8 == 8)
    {
        coefficients.x = ((apProp->flags & 0x20000u) > 0u) ? 0.0f : 1.0f;
        S00bbe9c0_Flags* s = *apState;
        if (s && (((*(unsigned char*)&s->flags) & 1u) || ((((unsigned char)(s->flags >> 9)) & 1u) != 0)))
        {
            coefficients.y = 0.0f;
        }
        else
        {
            coefficients.y = 1.0f;
        }
        return;
    }
    if (DAT_011f91b8 == 10 || auiCurrentPass - 0x1bd > 6)
    {
        coefficients.x = apProp->opacity < 1.0f ? apProp->opacity : 1.0f;
    }
    else
    {
        float modifier = apProp->vtable->GetActorValueModifierAmount(apProp);
        float illumination = apProp->opacity * modifier;
        coefficients.x = illumination < 1.0f ? illumination : 1.0f;
        if (((apProp->flags & 0x8000u) > 0u) && !reinterpret_cast<BSShaderProperty*>(apProp)->GetFlag(0x11))
        {
            void* cursor = nullptr;
            illumination = 0.0f;
            auto* node = reinterpret_cast<S00bbe9c0_Node*>(
                reinterpret_cast<BSShaderLightingProperty*>(apProp)->GetFirstActiveNonShadowLight(cursor));
            S00bbe9c0_Target* __restrict cam = ((S00bbe9c0_Holder*)DAT_011f91c8)->listE0->target;
            float alpha;
            {
                SolColor sun = cam->posD4;
                alpha = sun.ComputeWeightedSum();
            }
            if (node)
            {
                S00bbe9c0_Target* t = node->target;
                SolPosition relative = t->pos8c.SubtractIntoVector(*aWorldBound);
                SolColor scaledColor = node->target->posD4.ScaleTo(node->target->radC4);
                float distance = relative.FUN_00457990() / t->fE0;
                double d = BSMAX_0068b050(0.0, distance);
                float vfade = 1.0f - (float)__hkMinD(1.0, d);
                float fade = (float)((double)vfade * 1.0);
                illumination = scaledColor.ComputeWeightedSum() * fade;
            }
            coefficients.x *= (illumination > alpha ? illumination : alpha);
        }
    }
    S00bbe9c0_Flags* s = *apState;
    if (!(((unsigned char)(s->flags >> 9)) & 1))
    {
        coefficients.y = 0.0f;
    }
    else
    {
        coefficients.y = (float)(s->strength / DAT_0101e568);
    }
    coefficients.z = 0.0f;
    coefficients.w = 0.0f;
    unsigned int mode = (s->flags >> 5) & 0xf;
    if (mode == 0)
    {
        coefficients.z = 1.0f;
    }
    else if (mode == 2)
    {
        coefficients.w = 1.0f;
    }
    bool previouslyDim = DAT_01200bf5;
    bool dim = coefficients.x < 1.0f;
    DAT_01200bf5 = dim;
    Lighting30::SetEnabled(Lighting30::pixelEntries[3].m_pObject, previouslyDim || dim);
}
}  // namespace fnv_00bbe9c0

template <class T> NiPointer<T>::~NiPointer()
{
    T* pkNew = *(T* volatile*)&m_pObject;
    if (pkNew && !InterlockedDecrement((volatile long*)&pkNew->m_uiRefCount))
        pkNew->DeleteThis();
}
template <class T> void ReleaseShaderPointer(NiPointer<T>& p)
{
    T* object = p.m_pObject;
    if (object)
    {
        if (!InterlockedDecrement((volatile long*)&object->m_uiRefCount))
            object->DeleteThis();
        p.m_pObject = 0;
    }
}
// MSVC emits the scalar deleting destructor (00bbef60) through NiMemObject.
// @fnv 0x00bbc9c0
// pdb: Lighting30Shader::~Lighting30Shader | Lighting30Shader.obj | retail, object-file run extension, low
// pdb locals: i
Lighting30Shader::~Lighting30Shader()
{
    Lighting30::ResetShaders();
    Lighting30::ResetPasses();
    Lighting30::ResetConstants();
    ReleaseShaderPointer(m_spShaderDecl);
    ReleaseShaderPointer(m_pVertexDeclaration1);
    ReleaseShaderPointer(m_pVertexDeclaration2);
    ReleaseShaderPointer(m_pVertexDeclaration3);
    ReleaseShaderPointer(m_pVertexDeclaration4);
    ReleaseShaderPointer(m_pVertexDeclaration5);
    ReleaseShaderPointer(m_pVertexDeclaration6);
    ReleaseShaderPointer(m_pVertexDeclaration7);
    ReleaseShaderPointer(m_pVertexDeclaration8);
    m_pGeometryBufferData = 0;
}
