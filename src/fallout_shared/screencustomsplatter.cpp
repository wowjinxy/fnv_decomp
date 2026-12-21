#include "../../include/FnvFloatConstants.h"
#define FNV64_NIPOINTER_INLINE_BODIES
#include "../../include/SettingT.h"
#include "../../include/ScreenCustomSplatter.h"
#include "../../include/NiNode.h"
// fallout_shared/screencustomsplatter.cpp: ScreenCustomSplatter, BSPortal, BSCustomSplatterExtraData (15 functions)

#include "../../include/NiFixedString.h"
#include "../../include/NiRTTI.h"
#include "../../include/NiExtraData.h"
#include "../../include/BSFadeNode.h"
#include "../../include/AutoMemContext.h"
#include "../../include/BSCustomSplatterExtraData.h"
#include "../../include/NiUpdateData.h"
#include "../../include/NiCamera.h"
#include "../../include/NiFrustum.h"
#include "../../include/BSPortal.h"
#include "../../include/SkyTextureManager.h"

#include "../../include/SettingT_GameSettingCollection_.h"
class PortalEntry
{
  public:
    void BSMasterParticleSystem_ResetSystems();
};
unsigned int ScreenCustomSplatter::pieceCount;
unsigned char ScreenCustomSplatter::enabled;
unsigned char ScreenCustomSplatter::useFadeTime;
float ScreenCustomSplatter::fadeStart;
extern SettingT_GameSettingCollection_ DAT_011ce284, DAT_011ce918, DAT_011cede8;
extern bool DAT_011f941e;

#include "../../include/MEM_CONTEXT.h"
class INISettingCollection;
using ::SettingT;
class NiRenderer;
class GraphicsRenderer
{
  public:
    unsigned int GetRenderTargetWidth();
    unsigned int GetRenderTargetHeight();
};
NiRenderer* NiXenonRenderer_GetRenderer();
extern SettingT<INISettingCollection> DAT_011c77f4;
extern SettingT_GameSettingCollection_ DAT_011cfc2c;
extern float DAT_01022960, DAT_0102295c, DAT_01022958, g_fDebrisRangeX, g_fDebrisRangeY;
extern double DAT_01011598, DAT_01011588;

// Releases each non-null portal entry; this is not the complete BSPortal destructor.
// @fnv 0x00c50930
// pdb: BSParticleSystemManager::ClearAllParticles | BSParticleSystemManager.obj | debug, object-file gap fill, medium
// pdb locals: isize, i, pkChild, pmasterPSys
void __fastcall ClearPortalEntries(BSPortal* portal)
{
    unsigned int count = portal->entries.count;
    for (unsigned int uiIndex = 0; uiIndex < count; uiIndex++)
    {
        PortalEntry* value;
        PortalEntry* slot;
        PortalEntry*& entry = portal->entries.data[uiIndex];
        slot = entry;
        value = slot;
        if (value)
            value->BSMasterParticleSystem_ResetSystems();
    }
}
// @fnv 0x004defb0
// pdb: ScreenCustomSplatter::Clear | ScreenCustomSplatter.obj | retail, upstream name already matches, high
void ScreenCustomSplatter::Clear()
{
    if (enabled)
    {
        root->NiNode_RemoveAllChildren();
        pieceCount = 0;
        fadeStart = 0.0f;
        useFadeTime = 0;
        SkyTextureManager::LoadTextureInBackground(&textures[1], DAT_011ce918.String());
        SkyTextureManager::LoadTextureInBackground(&textures[0], DAT_011ce284.String());
        if (DAT_011f941e)
            SkyTextureManager::LoadTextureInBackground(&textures[2], DAT_011cede8.String());
    }
}
// @fnv 0x004deb30
// pdb: ScreenCustomSplatter::Init | ScreenCustomSplatter.obj | retail, upstream name already matches, high
// pdb locals: tempMemContext, faspectratio, frustum, prenderer, UpdateData1, UpdateData2
void ScreenCustomSplatter::Init()
{
    AutoMemContext mem(MEM_CONTEXT_MEM_CONTEXT_EFFECTS_OVERHEAD, true,
                       "D:\\_Fallout3\\Platforms\\Common\\Code\\Fallout Shared\\ScreenCustomSplatter.cpp", 189);
    enabled = DAT_011c77f4.Bool()[0];
    if (enabled)
    {
        GraphicsRenderer* renderer = reinterpret_cast<GraphicsRenderer*>(NiXenonRenderer_GetRenderer());
        float fAspect = static_cast<float>(static_cast<double>(renderer->GetRenderTargetWidth()) /
                                                 renderer->GetRenderTargetHeight());
        camera = new NiCamera;
        camera->NiAVObject::NiAVObject_SetTranslate(NiPoint3(0.0f, 0.0f, DAT_01022960));
        NiUpdateData update1(0.0f, false, false);
        camera->NiAVObject::Update(update1);
        camera->SetLookAt(NiPoint3::ZERO, NiPoint3::UNIT_Y);
        NiFrustum frustum;
        frustum.Init(false);
        frustum.top = DAT_01016248;
        frustum.bottom = DAT_0102295c;
        frustum.left = (float)(fAspect * DAT_01011598);
        frustum.right = (float)(fAspect * DAT_01011588);
        frustum.farPlane = DAT_01022958;
        frustum.nearPlane = 1.0f;
        camera->UpdateViewFrustum(frustum);
        NiUpdateData update2(0.0f, false, false);
        camera->NiAVObject::Update(update2);
        g_fDebrisRangeX = frustum.right;
        g_fDebrisRangeY = frustum.top;
        fadeStart = DAT_011cfc2c.Float()->f;
        useFadeTime = 0;
        root = new NiNode(0);
        pieceCount = 0;
        SkyTextureManager::LoadTextureInBackground(&textures[1], DAT_011ce918.String());
        SkyTextureManager::LoadTextureInBackground(&textures[0], DAT_011ce284.String());
        if (DAT_011f941e)
            SkyTextureManager::LoadTextureInBackground(&textures[2], DAT_011cede8.String());
    }
}

NiFixedString* DAT_011c77e4;
// Allocates the "CSD" extra-data key and stores it in DAT_011c77e4.
// @fnv 0x004de580
// pdb: BSCustomSplatterExtraData::InitSDM | ScreenCustomSplatter.obj | retail, call graph, medium
void CreateCSDFadeNode()
{
    DAT_011c77e4 = new NiFixedString("CSD");
}

// @fnv 0x004de890
// src: COMMUNITY 0x004de890
NiFixedString* BSCustomSplatterExtraData_GetTag()
{
    return DAT_011c77e4;
}

extern float DAT_011feda4;

// @fnv 0x004de8a0
// src: COMMUNITY 0x004de8a0
void BSShaderBloodSplatter_SetFlareOffsetScale(float value)
{
    DAT_011feda4 = value;
}

extern float DAT_011ad874;

// @fnv 0x004de8b0
// src: COMMUNITY 0x004de8b0
void BSShaderBloodSplatter_SetFlareMult(float value)
{
    DAT_011ad874 = value;
}

extern float DAT_011ad878;

// @fnv 0x004de8c0
// src: COMMUNITY 0x004de8c0
void BSShaderBloodSplatter_SetGlobalAlpha(float f)
{
    DAT_011ad878 = f;
}

extern float DAT_011ad878;

// @fnv 0x004de8d0
// src: COMMUNITY 0x004de8d0
float BSShaderBloodSplatter_GetGlobalAlpha()
{
    return DAT_011ad878;
}

extern NiRTTI g_011c7820;

// @fnv 0x004dead0
const NiRTTI* BSCustomSplatterExtraData::GetRTTI() const
{
    return &g_011c7820;
}

// @fnv 0x004deb10
// src: GUESS 0x004deb10 (confidence: low)
// pdb: BSSplatterExtraData::~BSSplatterExtraData | ScreenSplatter.obj | debug, call graph, medium
void BSCustomSplatterExtraData::ForwardCall_004deb10()
{
    DestroyFields_00a7b300();
}

// @fnv 0x004dea80
// pdb: BSCustomSplatterExtraData::BSCustomSplatterExtraData | ScreenCustomSplatter.obj | retail, upstream name already matches, high
// pdb params: aSplatterData
BSCustomSplatterExtraData::BSCustomSplatterExtraData(SplatterWordsView* aSplatterData) : NiExtraData(*BSCustomSplatterExtraData_GetTag())
{
    SplatterData = *aSplatterData;
}

void __cdecl _delete(void*, unsigned int);
// @fnv 0x004deae0
// pdb: BSSplatterExtraData::`scalar deleting destructor' | ScreenSplatter.obj | retail, vtable slot, high
// pdb params: this
void* BSCustomSplatterExtraData::DestroyIfFlagged(unsigned int flags)
{
    ForwardCall_004deb10();
    if (flags & 1)
        _delete(this, 0x1c);
    return this;
}

struct OpacityFadeState
{
    float elapsed;
    float duration;
    float opacity;
    unsigned int count;
};
struct TimeGlobal
{
    float FUN_0084d030();
};
extern TimeGlobal DAT_011f6394;
extern SettingT_GameSettingCollection_ DAT_011ceeb4, DAT_011cf6a8;
float LinearInterpolate(float, float, float, float, float);
float BSMIN(float, float);

// Advances each splatter child's elapsed time, removes expired ones, updates opacity and NiUpdateData, then advances the fade value toward 1.
// @fnv 0x004de600
// src: COMMUNITY 0x004de600
// pdb: ScreenCustomSplatter::Update | ScreenCustomSplatter.obj | retail, upstream name already matches, high
// pdb locals: ui, fglobalAlpha, uichildCount, felapsedtime, pchild, splatterData, ped, UpdateData, fComputedFadePct
void ScreenCustomSplatter::Update()
{
    if (ScreenCustomSplatter::enabled)
    {
        unsigned int uiChildCount = ScreenCustomSplatter::root->GetNumChildren();
        float elapsed = DAT_011f6394.FUN_0084d030();
        for (unsigned int index = 0; index < uiChildCount; ++index)
        {
            NiAVObject* child = ScreenCustomSplatter::root->GetAt(index);
            if (child)
            {
                BSCustomSplatterExtraData* extra = static_cast<BSCustomSplatterExtraData*>(
                    child->FUN_00a5bdd0(*BSCustomSplatterExtraData_GetTag()));
                OpacityFadeState* data = extra->GetOffsetC();
                data->elapsed += elapsed;
                if (data->elapsed >= data->duration)
                {
                    ScreenCustomSplatter::pieceCount -= data->count;
                    ScreenCustomSplatter::root->RemoveNthObject(index);
                }
                else
                {
                    if (!ScreenCustomSplatter::useFadeTime && data->elapsed / data->duration >= ScreenCustomSplatter::fadeStart)
                    {
                        data->opacity = 1.0f - LinearInterpolate(0.0f, 1.0f, DAT_011cfc2c.Float()->f * data->duration,
                                                                 data->duration, data->elapsed);
                    }
                    else if (ScreenCustomSplatter::useFadeTime && data->elapsed >= data->duration - ScreenCustomSplatter::fadeStart)
                    {
                        float fFadeFraction = (data->duration - ScreenCustomSplatter::fadeStart) / data->duration;
                        data->opacity = 1.0f - LinearInterpolate(0.0f, 1.0f, fFadeFraction * data->duration,
                                                                 data->duration, data->elapsed);
                    }
                    NiUpdateData updateData(data->elapsed, true, false);
                    child->Update(updateData);
                }
            }
        }
        BSShaderBloodSplatter_SetFlareOffsetScale(DAT_011ceeb4.Float()->f);
        BSShaderBloodSplatter_SetFlareMult(DAT_011cf6a8.Float()->f);
        float fade = BSShaderBloodSplatter_GetGlobalAlpha();
        if (fade < 1.0)
        {
            fade += elapsed / 0.4;
            fade = BSMIN(1.0f, fade);
            BSShaderBloodSplatter_SetGlobalAlpha(fade);
        }
    }
}


struct SplatterParams
{
    float fStart;
    float fAlpha;
    float fScale;
    unsigned int ItemUpdateArray;
};

struct SplatterGeometry;
extern SettingT_GameSettingCollection_ g_fSplatterDefaultAlpha;
void BSShaderBloodSplatterProperty_SetFadeSourceRecurse(SplatterGeometry* apObject, void* apfAlphaSource);

// @fnv 0x004de8e0
// src: COMMUNITY 0x004de8e0
// pdb: ScreenCustomSplatter::Activate | ScreenCustomSplatter.obj | retail, upstream name already matches, high
// pdb params: auiCount, afDuration, aeType, fSplatScale, fOpacityScale
// pdb locals: uicount, splatterData, UpdateData, pnode, ped
void ScreenCustomSplatter_Activate(unsigned int auiCount, float afDuration, int aeType, float fSplatScale, float fOpacityScale)
{
    if (ScreenCustomSplatter::enabled)
    {
        unsigned int uiNum_2 = auiCount;
        if (uiNum_2 > 0)
        {
            NiNode* pGeom = ScreenCustomSplatter::CreateDebrisNode(uiNum_2, fSplatScale, fOpacityScale);
            ScreenCustomSplatter::pieceCount += uiNum_2;
            SplatterParams kParams2;
            kParams2.fScale = 1.0f;
            kParams2.fStart = 0.0f;
            if (afDuration > 0.0)
            {
                kParams2.fAlpha = afDuration;
            }
            else
            {
                kParams2.fAlpha = g_fSplatterDefaultAlpha.Float()->f;
            }
            kParams2.ItemUpdateArray = uiNum_2;
            BSCustomSplatterExtraData* pExtraData = new BSCustomSplatterExtraData(reinterpret_cast<SplatterWordsView*>(&kParams2));
            pGeom->NiObjectNET::AddExtraData(pExtraData);
            pGeom->SetName(NiFixedString("ScreenSplatterRoot"));
            ScreenCustomSplatter::root->AttachChildInAvailableSlot(static_cast<NiAVObject*>(pGeom), true);
            BSShaderBloodSplatterProperty_SetFadeSourceRecurse(reinterpret_cast<SplatterGeometry*>(pGeom), pExtraData->GetList());
            NiUpdateData kUpdate(0.0f, false, false);
            ScreenCustomSplatter::root->NiAVObject::Update(kUpdate);
        }
    }
}
