#include "../../include/FnvFloatConstants.h"
#include "../../include/BSShaderLevels.h"
#include <cstdio>
#include <cstring>
#include "NiDX9ShaderDeclaration.h"
#include "MEM_CONTEXT.h"
#include "AutoMemContext.h"
#include "NiShaderRTTI.h"
#include "../../include/BSShaderFactories.h"
#include "../../include/NiDefaultBound.h"
#include "../../include/NiCameraOrigin.h"
#include "../../include/NiPointer.h"
#include "bsshadermanager_decls.h"
#include "NiRefObject_inline.h"

#include "watershader_decls.h"
#include "../../include/BSShaderStage.h"
#include "../../include/NiD3DCurrentPass.h"
#include "../../include/BSRenderStateGroup.h"
#include "../../include/WaterPassState.h"

inline void NiTexture::IncRefCount() { NiRefObject::IncRefCount(); }
inline void NiTexture::DecRefCount() { NiRefObject::DecRefCount(); }
inline void NiD3DPass::IncRefCount() { ++m_uiRefCount; }
inline void NiD3DPass::DecRefCount() { if (--m_uiRefCount == 0) DestroyPass(); }
inline void NiD3DVertexShader::IncRefCount() { NiRefObject::IncRefCount(); }
inline void NiD3DVertexShader::DecRefCount() { NiRefObject::DecRefCount(); }
inline void NiD3DPixelShader::IncRefCount() { NiRefObject::IncRefCount(); }
inline void NiD3DPixelShader::DecRefCount() { NiRefObject::DecRefCount(); }
inline void NiD3DShaderConstantMap::IncRefCount() { NiRefObject::IncRefCount(); }
inline void NiD3DShaderConstantMap::DecRefCount() { NiRefObject::DecRefCount(); }
inline void NiShaderConstantMapEntry::IncRefCount() { NiRefObject::IncRefCount(); }
inline void NiShaderConstantMapEntry::DecRefCount() { NiRefObject::DecRefCount(); }

static __forceinline NiShaderConstantMapEntry* LookupWaterConstant(
    NiD3DShaderConstantMap* map, const char* name)
{
    return map->GetEntry(name);
}

// Creates the vertex and pixel shader constant maps once, registers their constants and stores the resulting handles in globals.
struct WaterVec4
{

    float x, y, z, w;

    __forceinline WaterVec4() = default;

    __forceinline WaterVec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d)
    {}
};

namespace WaterPassState
{
    // 011FF4A0 and 011FF4AC. The two maps keep independent references.
    NiPointer<NiShaderConstantMapEntry> vertexEntries[3];
    NiPointer<NiShaderConstantMapEntry> pixelEntries[6];
    unsigned char vertexEnabled[3]{};
    unsigned char pixelEnabled[6]{};
    unsigned int vertexMasks[74]{};
    WaterVec4 vertex[11]{};
    WaterVec4 pixel[31]{};
    const WaterVec4 reset(0, 0, 0, 1);

    void ResetConstants()
    {
        for (auto& row : vertex)
            row = reset;
        for (auto& row : pixel)
            row = reset;
    }
}

#ifndef _WIN64
FNV_STATIC_ASSERT(sizeof(WaterVec4) == 0x10);
FNV_STATIC_ASSERT(offsetof(NiShaderConstantMapEntry, m_bEnabled) == 8);
FNV_STATIC_ASSERT(sizeof(WaterPassState::vertexEntries) == 12);
FNV_STATIC_ASSERT(sizeof(WaterPassState::pixelEntries) == 24);
FNV_STATIC_ASSERT(sizeof(WaterPassState::vertex) == 0xb0);
FNV_STATIC_ASSERT(sizeof(WaterPassState::pixel) == 0x1f0);
#endif

// @fnv 0x00b86f20
// src: XBOX_RETAIL_PDB 0x00b86f20
// pdb: WaterShader::CreateConstantMaps | WaterShader.obj | retail, unique string literal, high
// pdb locals: uiDefinedMatrixFlags, uiConstantPoint4Flags, tempMemContext, uiConstantMatrixFlags, uiConstantPoint8Flags
void WaterShader::InitShaderConstants()
{
    AutoMemContext context(MEM_CONTEXT_MEM_CONTEXT_WATER);
    if (!m_spVertexConstantMap.m_pObject)
    {
        NiD3DShaderConstantMap* vertexMap = new NiD3DShaderConstantMap(m_pkD3DRenderer, 0u);
        m_spVertexConstantMap = vertexMap;
        m_spVertexConstantMap.m_pObject->AddConstant8("WorldViewProjTranspose", 0x20000009, 0, "", 0, 0, 0, false);
        WaterPassState::vertexEntries[0] = LookupWaterConstant(m_spVertexConstantMap.m_pObject, "WorldViewProjTranspose");
        m_spVertexConstantMap.m_pObject->AddConstant8("WorldTranspose", 0x20000009, 4, "", 0, 0, 0, false);
        WaterPassState::vertexEntries[1] = LookupWaterConstant(m_spVertexConstantMap.m_pObject, "WorldTranspose");
        m_spVertexConstantMap.m_pObject->SetConstant("CommonData", 0x10000009, 0, 8, 3, "", 0x30, 4, &WaterPassState::vertex[8],
                                                     false);
        WaterPassState::vertexEntries[2] = LookupWaterConstant(m_spVertexConstantMap.m_pObject, "CommonData");
    }
    if (!m_spPixelConstantMap.m_pObject)
    {
        NiD3DShaderConstantMap* pixelMap = new NiD3DShaderConstantMap(m_pkD3DRenderer, 2u);
        m_spPixelConstantMap = pixelMap;
        m_spPixelConstantMap.m_pObject->SetConstant("CommonData", 0x10000009, 0, 1, 7, "", 0x70, 4, &WaterPassState::pixel[1],
                                                    false);
        WaterPassState::pixelEntries[0] = LookupWaterConstant(m_spPixelConstantMap.m_pObject, "CommonData");
        m_spPixelConstantMap.m_pObject->SetConstant("VarAmounts", 0x10000007, 0, 8, 1, "", 0x10, 4, &WaterPassState::pixel[8],
                                                    false);
        WaterPassState::pixelEntries[1] = LookupWaterConstant(m_spPixelConstantMap.m_pObject, "VarAmounts");
        m_spPixelConstantMap.m_pObject->SetConstant("FogData", 0x1000000c, 0, 9, 2, "", 0x20, 4, &WaterPassState::pixel[9], false);
        WaterPassState::pixelEntries[2] = LookupWaterConstant(m_spPixelConstantMap.m_pObject, "FogData");
        m_spPixelConstantMap.m_pObject->SetConstant("DepthData", 0x10000007, 0, 11, 1, "", 0x10, 4, &WaterPassState::pixel[11],
                                                    false);
        WaterPassState::pixelEntries[3] = LookupWaterConstant(m_spPixelConstantMap.m_pObject, "DepthData");
        m_spPixelConstantMap.m_pObject->SetConstant("SunLightData", 0x1000000c, 0, 12, 2, "", 0x20, 4, &WaterPassState::pixel[12],
                                                    false);
        WaterPassState::pixelEntries[4] = LookupWaterConstant(m_spPixelConstantMap.m_pObject, "SunLightData");
        m_spPixelConstantMap.m_pObject->SetConstant("LightData", 0x10000009, 0, 14, 17, "", 0x110, 4, &WaterPassState::pixel[14],
                                                    false);
        WaterPassState::pixelEntries[5] = LookupWaterConstant(m_spPixelConstantMap.m_pObject, "LightData");
    }
}

// @fnv 0x00b86bd0
// pdb: WaterShader::WaterShader | WaterShader.obj | retail, upstream name already matches, high
WaterShader::WaterShader()
{
    iShaderType = 13;
    m_bUsesNiRenderState = true;
    m_spSecondTexture = 0;
    m_spTexture4 = 0;
    m_spFirstTexture = 0;
    WaterShaderTextures = 0;
    DAT_011ff370 = this;
    DAT_011ff104 = false;
    DAT_011ff103 = false;
    DAT_011ff102 = false;
    DAT_011ff458 = NiColorA(0.0f, 0.0f, 0.0f, 0.0f);
    if (BSShaderLevels::renderer <= 2)
        DAT_011ff100 = false;
    memset(WaterPassState::vertexEnabled, 0, sizeof(WaterPassState::vertexEnabled));
    memset(WaterPassState::pixelEnabled, 0, sizeof(WaterPassState::pixelEnabled));
}

static bool WaterPassIndex(unsigned currentPass, unsigned& index)
{
    // The PC jump table selects offsets in spRenderPass, not a contiguous
    // range of storage indices. In particular index 54 is never selected.
    static constexpr unsigned char slots[] = {
        35, 71, 17, 20, 19, 18, 21, 24, // 648
        23, 22, 25, 28, 27, 26, 29, 32, // 656
        31, 30, 37, 55, 56, 57, 58, 59, // 664
        60, 61, 62, 63, 64, 65, 66, 67, // 672
        68, 69, 70, 73,  0,  3,  2,  1, // 680
         8, 11, 10,  9,  4,  5,  6,  7, // 688
        12, 15, 14, 13, 36, 16, 38, 41, // 696
        40, 39, 46, 49, 48, 47, 42, 43, // 704
        44, 45, 50, 53, 52, 51, 72      // 712
    };
    static_assert(sizeof(slots) == 718 - 648 + 1, "Water pass ID range");
    if (currentPass == 575 || currentPass == 576)
        index = 33 + (currentPass - 575);
    else if (currentPass >= 648 && currentPass <= 718)
        index = slots[currentPass - 648];
    else
        return false;
    return true;
}

// @fnv 0x00b81760
// Slot 60: borrow the selected pass, including null, leaving unknown IDs alone.
void WaterShader::SetRenderPass(unsigned int currentPass)
{
    unsigned index;
    if (WaterPassIndex(currentPass, index))
        DAT_0126f74c = spRenderPass[index].m_pObject;
}

// @fnv 0x00b815e0
// The PC callers pass a second, unused word. Only the low byte of +8 changes.
void __cdecl UpdateWaterInputs(unsigned index, unsigned)
{
    using namespace WaterPassState;
    for (unsigned i = 0; i < 3; ++i)
    {
        if (auto* entry = vertexEntries[i].m_pObject)
            reinterpret_cast<unsigned char*>(&entry->m_bEnabled)[0] = 1;
        vertexEnabled[i] = (vertexMasks[index] >> (i + 1)) & 1;
    }
    for (unsigned i = 0; i < 6; ++i)
    {
        const unsigned char enabled = (pixelMasks[index] >> (i + 1)) & 1;
        if (auto* entry = pixelEntries[i].m_pObject)
            reinterpret_cast<unsigned char*>(&entry->m_bEnabled)[0] = enabled;
        pixelEnabled[i] = enabled;
    }
}

// @fnv 0x00b81d60
// WaterShader::SetupPassConstants (slot 63). Here an unknown ID uses slot 0.
void WaterShader::Func_63(unsigned currentPass)
{
    unsigned index = 0;
    WaterPassIndex(currentPass, index);
    UpdateWaterInputs(index, 0);
}

// @fnv 0x00b81730
void WaterShader::ClearAllTextureStages()
{
    for (const auto& pass : spRenderPass)
        ClearTextureStages(pass.m_pObject);
}

// Builds a vertex declaration with four entries, creates and initializes a WaterShader, assigns the declaration, and returns the shader.
// @fnv 0x00b86de0
// pdb: WaterShader::CreateShader | WaterShader.obj | retail, upstream name already matches, high
// pdb locals: tempMemContext, spShaderDecl, pshader
NiShader* BSShaderFactories::CreateWater()
{
    AutoMemContext context(MEM_CONTEXT_MEM_CONTEXT_WATER);
    NiDX9ShaderDeclaration* declaration = NiDX9ShaderDeclaration::Create(DAT_011f9508, 4, 1);
    declaration->SetEntry(0, 0, (NiShaderDeclaration::ShaderParameter)0, (NiShaderDeclaration::ShaderParameterType)2, 0);
    declaration->SetEntry(1, 3, (NiShaderDeclaration::ShaderParameter)3, (NiShaderDeclaration::ShaderParameterType)2, 0);
    declaration->SetEntry(2, 5, (NiShaderDeclaration::ShaderParameter)4, (NiShaderDeclaration::ShaderParameterType)4, 0);
    declaration->SetEntry(3, 7, (NiShaderDeclaration::ShaderParameter)5, (NiShaderDeclaration::ShaderParameterType)1, 0);
    declaration->GetD3DDeclaration();
    WaterShader* shader = new WaterShader;
    shader->Initialize();
    shader->LoadShaders();
    shader->LoadStagesAndPasses();
    shader->InitShaderConstants();
    shader->UseShaderDeclaration(declaration);
    return shader;
}

// @fnv 0x00b827b0
// src: COMMUNITY 0x00b827b0
const NiRTTI* WaterShader::GetRTTI() const
{
    return &NiShaderTypes::WaterShader;
}

// 00B86DB0 is the compiler-generated deleting destructor of WaterShader.

extern unsigned int DAT_011f91e4;
void __cdecl BSRenderState_SetWireframeEnable(int, int);
void __cdecl _FUN_00b98070(int, int);
struct FUN_00b86b80_inner
{
    unsigned char _0[0x24];
    unsigned int m_flags;
    unsigned char _1[0x38];
    unsigned char m_b60;
};
struct FUN_00b86b80_arg
{
    unsigned char _0[0xc];
    FUN_00b86b80_inner* m_p;
};
// Reads the global mode and the inner object's flags and byte, calling FUN_00b98480 or _FUN_00b98070 depending on the mode and flag checks.
// @fnv 0x00b86b80
// src: COMMUNITY 0x00b86b80
// pdb: WaterShader::PostGeometry | WaterShader.obj | debug, object-file run extension, low
// pdb params: apState
// pdb locals: uiCurrentPass, pprop
void __stdcall WaterShader_SetStencil(FUN_00b86b80_arg* apArg)
{
    FUN_00b86b80_inner* pInner = apArg->m_p;
    unsigned int mode = DAT_011f91e4;
    if (pInner && (pInner->m_flags & 0x10000) > 0)
        BSRenderState_SetWireframeEnable(0, 0);
    if (mode != 0x288 && mode != 0x289 && pInner->m_b60 != 0)
        _FUN_00b98070(0, 0);
}


// PC 011FF120: one mask per pass, zero-initialized before the first load.
unsigned int WaterPassState::pixelMasks[74]{};

// @fnv 0x00b83dd0
// pdb: WaterShader::LoadStagesAndPasses | WaterShader.obj | retail, call graph, high
bool WaterShader::LoadStagesAndPasses()
{
    for (unsigned i = 0; i < 74; ++i)
    {
        auto& slot = spRenderPass[i];
        if (slot.m_pObject)
            continue;
        NiD3DPass::CreateD3DPass(slot);
        StagePtr stage(nullptr);
        constexpr unsigned addresses[] = {3, 3, 1, 1, 3};
        for (unsigned s = 0; s < 5; ++s)
        {
            AssignStageFromPool(stage.m_p);
            ConfigureBeamStage(stage.m_p, s, addresses[s], 2, true);
            stage.m_p->NiD3DTextureStage_SetFilterMode(1);
            slot.m_pObject->NiD3DPass_SetStage(slot.m_pObject->m_uiCurrentStage, stage.m_p);
        }
        const auto save = [&slot](unsigned key, unsigned value) {
            slot.m_pObject->GetRenderStateGroup()->SetRenderState(key, value, true);
        };
        save(15, 1);
        save(24, 0);
        save(25, 5);
        if (i != 33)
        {
            save(27, 1);
            if (i == 36 || i == 37 || i == 72 || i == 73)
            {
                save(19, 5);
                save(20, 2);
            }
            else
                slot.m_pObject->SetAlphaBlendMode(5, 6, false);
        }
        if ((i >= 17 && i <= 28) || (i >= 55 && i <= 66))
            save(52, 1);
        else if (i <= 16 || (i >= 38 && i <= 54) || i == 36 || i == 72)
        {
            save(52, 1);
            save(56, 6);
            save(57, 1);
            save(58, 1);
            save(55, 1);
        }
        if (i == 35 || i == 71)
        {
            save(168, 0);
            save(14, 0);
            save(52, 1);
            save(56, 3);
            save(57, 0xff);
            save(55, 3);
            save(58, 0);
        }
    }

    // Rebind programs even on reused passes. The second bank omits pixel
    // programs 33 and 34, and switches back to the first vertex program at 63.
    static constexpr unsigned char masks[38] = {
        0x3e, 0x3e, 0x3e, 0x3e, 0x2e, 0x2e, 0x2e, 0x2e,
        0x1e, 0x1e, 0x1e, 0x1e, 0x0e, 0x0e, 0x0e, 0x0e, 0x0e,
        0x3e, 0x3e, 0x3e, 0x3e, 0x2e, 0x2e, 0x2e, 0x2e,
        0x1e, 0x1e, 0x1e, 0x1e, 0x0e, 0x0e, 0x0e, 0x0e,
        0x2e, 0x2e, 0, 0x4e, 0x4e
    };
    for (unsigned i = 0; i < 74; ++i)
    {
        const unsigned pixel = i < 38 ? i : (i < 71 ? i - 38 : i - 36);
        auto* vertex = pixel >= 36 ? m_spVertexShader3.m_pObject :
            ((i >= 38 && i <= 62) || i == 71) ? m_spVertexShader2.m_pObject : m_spVertexShader1.m_pObject;
        const auto& slot = spRenderPass[i];
        slot.m_pObject->SetVertexShader(vertex);
        slot.m_pObject->SetPixelShader(m_aspPixelShaders[pixel].m_pObject);
        // PC B8526A/B86095 write the preceding word and leave 29/67 untouched.
        WaterPassState::pixelMasks[pixel == 29 ? i - 1 : i] = masks[pixel];
    }
    return true;
}

struct TextureReceiver
{
    void* BSRenderedTexture_GetTexture(int);
};
#ifndef _WIN64
FNV_STATIC_ASSERT(offsetof(NiD3DPass, m_kStages) == 0x20);
FNV_STATIC_ASSERT(offsetof(NiTObjectArray<NiPointer<BeamStage> >, m_pBase) == 4);
#endif
extern TextureReceiver* DAT_011f943c;
struct MaterialProperties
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
    unsigned char flag60, flag61, flag62, flag63;
    int unk64;
    int unk68;
    int unk6C;
    int unk70;
    int unk74;
    int unk78;
    int unk7C;
    unsigned char flag80, flag81, flag82, flag83;
    int unk84;
    int unk88;
    int unk8C;
    int unk90;
    int unk94;
    int unk98;
    int unk9C;
    int unkA0;
    int unkA4;
    int unkA8;
    int unkAC;
    int unkB0;
    int unkB4;
    int unkB8;
    int unkBC;
    int unkC0;
    int unkC4;
    int unkC8;
    int unkCC;
    int unkD0;
    int unkD4;
    int unkD8;
    int unkDC;
    int unkE0;
    int unkE4;
    int unkE8;
    int unkEC;
    int unkF0;
    int unkF4;
    int unkF8;
    int unkFC;
    int unk100;
    int unk104;
    int unk108;
    int unk10C;
    int unk110;
    int unk114;
    int unk118;
    int unk11C;
    int unk120;
    int unk124;
    int unk128;
    int unk12C;
    int unk130;
    int unk134;
    TextureReceiver* texture138;
    TextureReceiver* texture13C;
    int unk140;
    TextureReceiver* texture144;
    void* texture148;
};
struct ShaderArgument
{
    int unk00, unk04, unk08;
    MaterialProperties* properties;
};
struct MaterialShader
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    void BindMaterialTextures(ShaderArgument* argument);
};
// Clears the five texture slots, then binds textures from the material properties (unless mode is 0x288/0x289) and calls v66.
// @fnv 0x00b863a0
// pdb: WaterShader::SetupGeometryTextures | WaterShader.obj | debug, object-file run extension, low
// pdb params: apState
// pdb locals: uiCurrentPass, ppass, pkWaterProp
void MaterialShader::BindMaterialTextures(ShaderArgument* argument)
{
    unsigned int mode = DAT_011f91e4;
    auto& stages = DAT_0126f74c->m_kStages;
    MaterialProperties* properties = argument->properties;
    for (unsigned int index = 0; index < 5; ++index)
        stages.m_pBase[index].m_pObject->m_pkTexture = nullptr;
    if (mode != 0x288 && mode != 0x289)
    {
        if (properties->texture13C && properties->flag80)
        {
            BeamStage* target = stages.m_pBase[0].m_pObject;
            target->m_pkTexture = properties->texture13C->BSRenderedTexture_GetTexture(0);
        }
        else
            stages.m_pBase[0].m_pObject->m_pkTexture = ::DAT_011f9510.m_pObject;
        if (DAT_011f943c && properties->flag81)
        {
            BeamStage* target = stages.m_pBase[1].m_pObject;
            target->m_pkTexture = DAT_011f943c->BSRenderedTexture_GetTexture(0);
        }
        if (properties->texture138)
        {
            BeamStage* target = stages.m_pBase[2].m_pObject;
            target->m_pkTexture = properties->texture138->BSRenderedTexture_GetTexture(0);
        }
        else
            stages.m_pBase[2].m_pObject->m_pkTexture = ::DAT_011f9510.m_pObject;
        if (properties->flag60 && properties->texture148)
            stages.m_pBase[3].m_pObject->m_pkTexture = properties->texture148;
        if (properties->texture144 && properties->flag63)
        {
            BeamStage* target = stages.m_pBase[4].m_pObject;
            target->m_pkTexture = properties->texture144->BSRenderedTexture_GetTexture(0);
        }
        v66();
    }
}

void WaterShader::ReleaseProgramsAndPasses()
{
    m_spVertexShader1 = nullptr;
    m_spVertexShader2 = nullptr;
    m_spVertexShader3 = nullptr;
    for (auto& slot : spRenderPass)
        slot = nullptr;
    for (auto& shader : m_aspPixelShaders)
        shader = nullptr;
}

// @fnv 0x00b861d0
bool WaterShader::Initialize()
{
    const bool result = BSShader::Initialize();
    ReleaseProgramsAndPasses();
    for (auto& entry : WaterPassState::vertexEntries)
        entry = nullptr;
    for (auto& entry : WaterPassState::pixelEntries)
        entry = nullptr;
    WaterPassState::ResetConstants();
    return result;
}

// @fnv 0x00b824b0
WaterShader::~WaterShader()
{
    ReleaseProgramsAndPasses();
    WaterPassState::ResetConstants();
}

struct WaterShaderDesc
{
    const char* pcFile;
    _D3DXMACRO kMacros[9];
};

struct WaterShaderScratch
{
    WaterShaderDesc kVertexDelta;
    WaterShaderDesc kVertexLighting;
    WaterShaderDesc kVertexVc;
    char acPixelFile[0x100];
    char acName[0x104];
    char acFile[0x104];
    char acLightingFile[0x100];
};

static void InitWaterVertex(WaterShaderDesc& desc, const char* macro)
{
    desc = {};
    desc.pcFile = "water\\2_ab\\v\\water.v.hlsl";
    if (macro)
    {
        desc.kMacros[0].Name = macro;
        desc.kMacros[0].Definition = "";
    }
}

// @fnv 0x00b827c0
// src: COMMUNITY 0x00b827c0
// pdb: WaterShader::LoadShaders | WaterShader.obj | retail, upstream name already matches, high
// pdb locals: pShader, ptempFName, vertexShaderParams_Lighting, vertexShaderParams_Vc, ptarget, tempMemContext, vertexShaderParams, pdir, pcacheFName, plighting, i
void WaterShader::LoadShaders()
{
    AutoMemContext context(MEM_CONTEXT_MEM_CONTEXT_WATER);

    WaterShaderScratch scratch;
    InitWaterVertex(scratch.kVertexDelta, nullptr);
    GetShaderPath(scratch.kVertexDelta.pcFile, scratch.acFile);
    sprintf_s(scratch.acName, 0x104, "WATER000.vso");
    m_spVertexShader1 = CompileVertexShader(scratch.acFile, scratch.kVertexDelta.kMacros, "vs_1_1", scratch.acName);

    InitWaterVertex(scratch.kVertexVc, "VERTEX_COLORS");
    GetShaderPath(scratch.kVertexVc.pcFile, scratch.acFile);
    sprintf_s(scratch.acName, 0x104, "WATER001.vso");
    m_spVertexShader2 = CompileVertexShader(scratch.acFile, scratch.kVertexVc.kMacros, "vs_1_1", scratch.acName);

    InitWaterVertex(scratch.kVertexLighting, "LIGHTING");
    GetShaderPath(scratch.kVertexLighting.pcFile, scratch.acFile);
    sprintf_s(scratch.acName, 0x104, "WATER002.vso");
    m_spVertexShader3 = CompileVertexShader(scratch.acFile, scratch.kVertexLighting.kMacros, "vs_1_1", scratch.acName);

    int iLevel = BSShaderLevels::renderer;
    const char* pcProfile = "ps_2_0";
    if (iLevel >= 7)
        pcProfile = "ps_3_0";
    else if (iLevel >= 6)
        pcProfile = "ps_2_b";
    else if (iLevel >= 5)
        pcProfile = "ps_2_a";
    else if (iLevel >= 2)
        pcProfile = "ps_2_0";

    if (iLevel > 4)
        sprintf_s(scratch.acPixelFile, 0x100, "water\\2_ab\\p\\water.p.hlsl");
    else
        sprintf_s(scratch.acPixelFile, 0x100, "water\\2_0\\p\\water.p.hlsl");
    sprintf_s(scratch.acLightingFile, 0x100, "water\\2_ab\\p\\waterlighting.p.hlsl");

    WaterShaderDesc kPixel[38] = {
        {scratch.acPixelFile, {"WATER", "", "REFLECTIONS", "", "REFRACTIONS", "", "DEPTH", "", "FOG", "", 0}},
        {scratch.acPixelFile, {"WATER", "", "REFRACTIONS", "", "DEPTH", "", "FOG", "", 0}},
        {scratch.acPixelFile, {"WATER", "", "REFLECTIONS", "", "DEPTH", "", "FOG", "", 0}},
        {scratch.acPixelFile, {"WATER", "", "DEPTH", "", "FOG", "", 0}},
        {scratch.acPixelFile, {"WATER", "", "REFLECTIONS", "", "REFRACTIONS", "", "FOG", "", 0}},
        {scratch.acPixelFile, {"WATER", "", "REFRACTIONS", "", "FOG", "", 0}},
        {scratch.acPixelFile, {"WATER", "", "REFLECTIONS", "", "FOG", "", 0}},
        {scratch.acPixelFile, {"WATER", "", "FOG", "", 0}},
        {scratch.acPixelFile,
         {"WATER", "", "INTERIORWATER", "", "REFLECTIONS", "", "REFRACTIONS", "", "DEPTH", "", "FOG", "", 0}},
        {scratch.acPixelFile, {"WATER", "", "INTERIORWATER", "", "REFRACTIONS", "", "DEPTH", "", "FOG", "", 0}},
        {scratch.acPixelFile, {"WATER", "", "INTERIORWATER", "", "REFLECTIONS", "", "DEPTH", "", "FOG", "", 0}},
        {scratch.acPixelFile, {"WATER", "", "INTERIORWATER", "", "DEPTH", "", "FOG", "", 0}},
        {scratch.acPixelFile, {"WATER", "", "INTERIORWATER", "", "REFLECTIONS", "", "REFRACTIONS", "", "FOG", "", 0}},
        {scratch.acPixelFile, {"WATER", "", "INTERIORWATER", "", "REFRACTIONS", "", "FOG", "", 0}},
        {scratch.acPixelFile, {"WATER", "", "INTERIORWATER", "", "REFLECTIONS", "", "DEPTH", "", "FOG", "", 0}},
        {scratch.acPixelFile, {"WATER", "", "INTERIORWATER", "", "FOG", "", 0}},
        {scratch.acPixelFile, {"UNDERWATER", "", "REFRACTIONS", "", "FOG", "", 0}},
        {scratch.acPixelFile,
         {"WATER", "", "REFLECTIONS", "", "REFRACTIONS", "", "WADING", "", "DEPTH", "", "FOG", "", 0}},
        {scratch.acPixelFile, {"WATER", "", "REFRACTIONS", "", "WADING", "", "DEPTH", "", "FOG", "", 0}},
        {scratch.acPixelFile, {"WATER", "", "REFLECTIONS", "", "WADING", "", "DEPTH", "", "FOG", "", 0}},
        {scratch.acPixelFile, {"WATER", "", "WADING", "", "DEPTH", "", "FOG", "", 0}},
        {scratch.acPixelFile, {"WATER", "", "REFLECTIONS", "", "REFRACTIONS", "", "WADING", "", "FOG", "", 0}},
        {scratch.acPixelFile, {"WATER", "", "REFRACTIONS", "", "WADING", "", "FOG", "", 0}},
        {scratch.acPixelFile, {"WATER", "", "REFLECTIONS", "", "WADING", "", "DEPTH", "", "FOG", "", 0}},
        {scratch.acPixelFile, {"WATER", "", "WADING", "", "FOG", "", 0}},
        {scratch.acPixelFile,
         {"WATER", "", "INTERIORWATER", "", "REFLECTIONS", "", "REFRACTIONS", "", "WADING", "", "DEPTH", "", "FOG", "",
          0}},
        {scratch.acPixelFile,
         {"WATER", "", "INTERIORWATER", "", "REFRACTIONS", "", "WADING", "", "DEPTH", "", "FOG", "", 0}},
        {scratch.acPixelFile,
         {"WATER", "", "INTERIORWATER", "", "REFLECTIONS", "", "WADING", "", "DEPTH", "", "FOG", "", 0}},
        {scratch.acPixelFile, {"WATER", "", "INTERIORWATER", "", "WADING", "", "DEPTH", "", "FOG", "", 0}},
        {scratch.acPixelFile,
         {"WATER", "", "INTERIORWATER", "", "REFLECTIONS", "", "REFRACTIONS", "", "WADING", "", "FOG", "", 0}},
        {scratch.acPixelFile, {"WATER", "", "INTERIORWATER", "", "REFRACTIONS", "", "WADING", "", "FOG", "", 0}},
        {scratch.acPixelFile, {"WATER", "", "INTERIORWATER", "", "REFLECTIONS", "", "WADING", "", "FOG", "", 0}},
        {scratch.acPixelFile, {"WATER", "", "INTERIORWATER", "", "WADING", "", "FOG", "", 0}},
        {scratch.acPixelFile, {"WATER", "", "REFLECTIONS", "", "LOD", "", "FOG", "", 0}},
        {scratch.acPixelFile, {"WATER", "", "LOD", "", "FOG", "", 0}},
        {scratch.acPixelFile, {"STENCIL", "", 0}},
        {scratch.acLightingFile, {0}},
        {scratch.acLightingFile, {"WADING", "", 0}},
    };

    for (int i = 0; i < 38; i++)
    {
        if (kPixel[i].pcFile)
        {
            GetShaderPath(kPixel[i].pcFile, scratch.acFile);
            sprintf_s(scratch.acName, 0x104, "WATER%03i.pso", i);
            m_aspPixelShaders[i] = CompilePixelShader(scratch.acFile, kPixel[i].kMacros, pcProfile, scratch.acName);
        }
    }
}

// @fnv 0x00b861c0
// src: COMMUNITY 0x00b861c0
// pdb: WaterShader::ReloadShaders | WaterShader.obj | retail, upstream name already matches, high
void WaterShader::Reinitialize()
{
    LoadShaders();
    LoadStagesAndPasses();
}

struct WaterVec3
{

    float x, y, z;

    __forceinline WaterVec3()
    {}

    __forceinline WaterVec3(float a, float b, float c) : x(a), y(b), z(c)
    {}

    __forceinline WaterVec3 operator-(const WaterVec3& v) const
    {
        return WaterVec3(x - v.x, y - v.y, z - v.z);
    }

    __forceinline WaterVec3 operator*(float f) const
    {
        WaterVec3 result = *this;
        result *= f;
        return result;
    }

    __forceinline WaterVec3& operator*=(float f)
    {
        x *= f;
        y *= f;
        z *= f;
        return *this;
    }
};

struct WaterLight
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

    WaterVec3 position;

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

    float intensity;

    int unk0c8;

    int unk0cc;

    int unk0d0;

    WaterVec3 diffuse;

    float radius;
};

struct WaterLightNode
{
    WaterLightNode* next;
    int unk04;
    WaterLight* light;
};

struct WaterMaterial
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

    unsigned char enabled;
    unsigned char unk061, unk062, unk063;

    int unk064;

    int unk068;

    float scaleX;

    float scaleY;

    float fogFactor;

    float fogHeight;

    int unk07c;

    unsigned char unk080, unk081, opacity, unk083;

    unsigned int alpha;

    WaterVec4 color1;

    WaterVec4 color2;

    WaterVec4 color3;

    WaterVec4 color4;

    int unk0c8;

    int unk0cc;

    float reflection;

    float lightScale;

    WaterVec4 color5;

    int unk0e8;

    int unk0ec;

    int unk0f0;

    int unk0f4;

    int unk0f8;

    int unk0fc;

    float amount;

    float refraction;

    int unk108;

    int unk10c;

    int unk110;

    int unk114;

    float height;

    int unk11c;

    float fogAlpha;

    float reflectivity;

    WaterLightNode* lights;

    int unk12c;

    unsigned int lightCount;
};

struct WaterRenderArg
{
    int unk00, unk04, unk08;
    WaterMaterial* material;
};

struct WaterProperties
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

    void* data;
};

struct WaterGeometry
{

    int unk000;

    int unk004;

    int unk008;

    int unk00c;

    int unk010;

    int unk014;

    int unk018;

    int unk01c;

    NiBound* bound;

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

    WaterProperties* properties;

    void* geometryData;
};

struct WaterTransformSink
{
    void NiDX9Renderer_SetModelTransform(void*, int);
};



struct WaterSetup
{

    int unk000;

    int unk004;

    int unk008;

    int unk00c;

    int unk010;

    int unk014;

    WaterTransformSink* transform;

    int unk01c;

    int unk020;

    int unk024;

    int unk028;

    int unk02c;

    NiD3DShaderConstantMap* vertex;

    NiD3DShaderConstantMap* pixel;

    void WaterShader_SetupGeometryConstants(WaterRenderArg*);
};

struct WaterFog
{

    int unk000;

    int unk004;

    int unk008;

    int unk00c;

    int unk010;

    int unk014;

    int unk018;

    int unk01c;

    WaterVec3 color;

    float nearDistance;

    float farDistance;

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

    float power;
};

extern WaterGeometry** DAT_011f91e0;

extern WaterVec4 DAT_011fa2a0;

extern unsigned char DAT_011f91c4;

extern double DAT_01020758;


extern float DAT_011ff108;

WaterFog* BSShaderManager_GetFogProperty(int);

void UpdateRendererStateCount(int, int);

void BSRenderState_SetStencilFunc(int, int, unsigned int, int);

void BSRenderState_SetStencilAction(int, int, int, int);

void BSRenderState_SetStencilWriteMask(unsigned int, int);

extern WaterVec4 DAT_011ff398;
extern WaterVec4 DAT_011ff3a8;

__forceinline void SetWaterAlpha(WaterMaterial* material, unsigned int mode)
{

    if (mode == 0x288 || mode == 0x289)
    {

        BSRenderState_SetStencilWriteMask(material->alpha, 0);

        return;
    }

    if (!material->enabled)
        return;

    if (mode != 0x29a && mode != 0x2ab)
    {

        UpdateRendererStateCount(1, 0);

        BSRenderState_SetStencilFunc(2, 255, material->alpha, 0);

        BSRenderState_SetStencilAction(0, 0, 3, 0);

        BSRenderState_SetStencilWriteMask(255, 0);

        return;
    }

    UpdateRendererStateCount(1, 0);

    BSRenderState_SetStencilFunc(2, 255, material->alpha, 0);

    BSRenderState_SetStencilAction(0, 0, 0, 0);

    BSRenderState_SetStencilWriteMask(255, 0);
}

// Fills global water shader constants from the material, fog and lights, then configures the vertex and pixel shader constant maps.
// @fnv 0x00b864d0
// src: COMMUNITY 0x00b864d0
// pdb: WaterShader::SetupGeometryConstants | WaterShader.obj | retail, upstream name already matches, high
// pdb params: apState
// pdb locals: pgeometry, keyeposcol, kiter, keyepos, uiCurrentPass, qposadjust, worldTransform, pfog, pbsfog, apRenderPass, i, worldBound, pbufferData, pskin, pkWaterProp, kfogcolor, knear, fpower, kfar, plight, lightpos, pcolor
void WaterSetup::WaterShader_SetupGeometryConstants(WaterRenderArg* apState)
{

    WaterSetup* volatile savedSetup = this;

    unsigned int mode = DAT_011f91e4;

    WaterGeometry* geometry = *DAT_011f91e0;

    void* world = &geometry->unk068;

    const NiBound& bound = geometry->bound ? *geometry->bound : ::DAT_011f4288;

    void* properties = geometry->properties->data;

    void* geometryData = geometry->geometryData;

    transform->NiDX9Renderer_SetModelTransform(world, 0);

    WaterVec4 light = DAT_011fa2a0;

    WaterVec3 vDifference(light.x - DAT_011f474c.x, light.y - DAT_011f474c.y, light.z - DAT_011f474c.z);

    WaterPassState::pixel[1] = WaterVec4(vDifference.x, vDifference.y, vDifference.z, 0);

    WaterMaterial* material = apState->material;

    WaterPassState::pixel[2] = material->color1;

    WaterPassState::pixel[3] = material->color2;

    WaterPassState::pixel[4] = material->color3;

    WaterPassState::pixel[5].x = material->height;

    WaterPassState::pixel[5].z = material->amount;

    const float refraction = material->refraction / DAT_01020758;

    WaterPassState::pixel[5].w = refraction < DAT_01012070 ? 1.0f : refraction;

    WaterPassState::pixel[6].x = material->scaleX;

    WaterPassState::pixel[6].y = material->scaleY;

    WaterPassState::pixel[6].z = material->reflection;

    WaterPassState::pixel[6].w = DAT_011ff108;

    const NiPoint3& vCamera = DAT_011f474c;

    WaterPassState::vertex[9].x = WaterPassState::pixel[7].x = vCamera.x;

    WaterPassState::vertex[9].y = WaterPassState::pixel[7].y = vCamera.y;

    WaterPassState::vertex[9].z = WaterPassState::pixel[7].z = vCamera.z;

    WaterPassState::pixel[8] = material->color4;

    WaterFog* fog = BSShaderManager_GetFogProperty(DAT_011f91c4);

    if (fog)
    {

        float farDistance = fog->farDistance;

        float power = fog->power;

        WaterVec3 color = fog->color;

        WaterPassState::pixel[9] =
            WaterVec4(farDistance, farDistance - fog->nearDistance, material->fogFactor, material->fogHeight);

        WaterPassState::pixel[10] = WaterVec4(color.x, color.y, color.z, material->fogAlpha);

        WaterPassState::pixel[5].y = power;
    }

    WaterPassState::pixel[11] = material->color5;

    WaterPassState::pixel[12] = DAT_011ff398;

    WaterPassState::pixel[13] = DAT_011ff3a8;

    float reflectivity = material->reflectivity;

    WaterPassState::vertex[8].x = reflectivity;
    WaterPassState::vertex[8].y = reflectivity;
    WaterPassState::vertex[8].z = reflectivity;
    WaterPassState::vertex[8].w = reflectivity;

    SetWaterAlpha(material, mode);

    float opacity = material->opacity;

    WaterPassState::vertex[10].x = opacity;
    WaterPassState::vertex[10].y = opacity;
    WaterPassState::vertex[10].z = opacity;
    WaterPassState::vertex[10].w = opacity;

    WaterPassState::pixel[14].x = (float)material->lightCount;

    if (material->lights)
    {

        unsigned int index = 0;

        for (WaterLightNode* node = material->lights; node;)
        {

            WaterLight*& entry = node->light;

            node = node->next;

            WaterLight* pointLight = entry;

            if (pointLight)
            {

                WaterVec3 position = pointLight->position;

                WaterPassState::pixel[15 + index] =
                    WaterVec4(position.x, position.y, position.z, pointLight->radius);

                float strength = pointLight->intensity;

                WaterVec3 diffuse = pointLight->diffuse;

                diffuse *= strength;

                WaterVec3 vScaled = diffuse * material->lightScale;

                WaterPassState::pixel[23 + index] = WaterVec4(vScaled.x, vScaled.y, vScaled.z, 1);

                index++;
            }
        }
    }

    WaterSetup* setup = savedSetup;

    NiD3DShaderConstantMap* vertex = setup->vertex;
    if (vertex)
    {
        NiD3DShaderProgram* shader = DAT_0126f74c->m_spPixelShader.m_pObject;
        if (shader)
            vertex->ConfigureShaderConstantMap(shader, reinterpret_cast<NiGeometry*>(geometry),
                static_cast<const NiSkinInstance*>(geometryData), static_cast<const NiSkinPartition::Partition*>(0),
                static_cast<NiGeometryBufferData*>(properties), reinterpret_cast<const NiPropertyState*>(apState),
                static_cast<const NiDynamicEffectState*>(0), *static_cast<const NiTransform*>(world),
                bound, 0, true);
    }

    NiD3DShaderConstantMap* pixel = setup->pixel;
    if (pixel)
    {
        NiD3DShaderProgram* shader = DAT_0126f74c->m_spVertexShader.m_pObject;
        if (shader)
            pixel->ConfigureShaderConstantMap(shader, reinterpret_cast<NiGeometry*>(geometry),
                static_cast<const NiSkinInstance*>(geometryData), static_cast<const NiSkinPartition::Partition*>(0),
                static_cast<NiGeometryBufferData*>(properties), reinterpret_cast<const NiPropertyState*>(apState),
                static_cast<const NiDynamicEffectState*>(0), *static_cast<const NiTransform*>(world),
                bound, 0, true);
    }
}
