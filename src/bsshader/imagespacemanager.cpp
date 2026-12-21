#include "../../include/ImageSpaceLighting.h"
#include "NiShaderRTTI.h"
#include "../../include/NiTMapItem.h"
// bsshader/imagespacemanager.cpp: ImageSpaceManager and image-space helpers (60 functions)

#define FNV64_NIPOINTER_INLINE_BODIES
#include "../../include/NiPointer.h"
#include "../../include/NiD3DDefaultShader.h"
#include "../../include/NiTMallocInterface.h"
#include "../../include/NiTNewInterface.h"
#include "../../include/NiTArray.h"
#include "../../include/NiTPrimitiveArray.h"
#include "../../include/AutoMemContext.h"
#include "../../include/ImageSpaceManager.h"
#include "../../include/ImageSpaceTexture.h"
#include "../../include/NiGlobalStringTable.h"
#include "../../include/BSTextureManager.h"
#include "../../include/ImageSpaceModifierParameterData.h"
#include <cstring>
#include "../../include/NiPoint2.h"
#include "../../include/NiScreenElements.h"
#include "../../include/NiScreenElementsData.h"
#include "../../include/NiUpdateData.h"
#include "../../include/NiColorA.h"
#include "NiObject.h"
#include "NiRefObject_inline.h"
#include "../../include/MemoryManager.h"
#include "../../include/NiCamera.h"
#include "../../include/BSShaderCamera.h"
#include "../../include/ImageSpaceBlur.h"
#include "../../include/NiPoint3.h"
#include "../../include/Vec4.h"

#include <math.h>
#include <stddef.h>

inline NiUpdateData::NiUpdateData() {}
inline NiUpdateData::NiUpdateData(float time)
    : fTime(time), pad1(false), pad2(false), pad3(false), pad4(false), pad5(false)
{}

inline NiScreenElementsData* NiScreenElements::GetData()
{
    return static_cast<NiScreenElementsData*>(m_spModelData.m_pObject);
}

inline void NiAVObject::IncRefCount()
{
    NiRefObject::IncRefCount();
}

inline void NiAVObject::DecRefCount()
{
    NiRefObject::DecRefCount();
}

__forceinline NiPoint3 NiPoint3::operator-(const NiPoint3& o) const
{
    NiPoint3 r;
    r.x = x - o.x;
    r.y = y - o.y;
    r.z = z - o.z;
    return r;
}


// ImageSpaceManager keeps several fields opaque in the shared layout. Cast those
// fields to their shared value types at use sites without introducing local layouts.
#include "imagespacemanager_geometry.h"
#include "imagespacemanager_types_ImageSpaceManager.h"
#include "imagespacemanager_effect.h"
#include "imagespacemanager_globals.h"

// Only the two ramps are initialized in PC data. The shader manager
// sets the other four to one during construction.
float ImageSpaceLighting::luminanceRamp = 1.0f;
float ImageSpaceLighting::skyTransitionRamp = 1.0f;
float ImageSpaceLighting::lighting;
float ImageSpaceLighting::grassDimmer;
float ImageSpaceLighting::treeDimmer;
float ImageSpaceLighting::sunlightDimmer;

// @fnv 0x00b8b000
void ImageSpaceManager::SetRadialBlurParameters(float strength, float rampUp, float start, float rampDown,
                                                float downStart, const NiPoint2& arCenter)
{
    if (strength > fHighestRadialBlurStrengthValue)
    {
        fHighestRadialBlurStrengthValue = strength;
        fCurrentRadialBlurRampupValue = rampUp;
        fCurrentRadialBlurStartValue = start;
        fCurrentRadialBlurRampDownValue = rampDown;
        fCurrentRadialBlurDownStartValue = downStart;
        fCurrentRadialBlurCenter = arCenter;
    }
}

// If strength exceeds the stored maximum, records the new strength, mode, distance, range and mask constant for depth of field.
// @fnv 0x00b8b0d0
void ImageSpaceManager::SetDepthOfFieldParameters(float strength, unsigned int mode, float maskConst, float distance,
                                                  float range)
{
    if (strength > fHighestDOFStrengthValue)
    {
        fHighestDOFStrengthValue = strength;
        bCurrentDOFUseMask = false;
        if (mode > 2)
        {
            bCurrentDOFUseMask = true;
            mode -= 3;
        }
        fCurrentDOFMode = (ImageSpaceEffectDepthOfField__DepthOfFieldMode)mode;
        fCurrentDOFDistanceValue = distance;
        fCurrentDOFRangeValue = range;
        fCurrentDOFMaskConst = maskConst;
    }
}

extern ImageSpaceManager* DAT_011f91ac;
#pragma optimize("", off)
// @fnv 0x004e3270
// src: XBOX_PDB 0x004e3270
ImageSpaceManager* ImageSpaceManager::BSShaderManager_GetImageSpaceManager()
{
    return DAT_011f91ac;
}
#pragma optimize("", on)

// Creates a NiScreenElementsData and NiScreenElements, configures its data, names it "Imagespace Effect Geometry", and updates it with zero time.
// @fnv 0x00b8c170
// src: XBOX_RETAIL_PDB 0x00b8c170
// pdb: ImageSpaceManager::InitGeometry | ImageSpaceManager.obj | retail, string-set bridge, high
// pdb locals: UpdateData
void ImageSpaceManager::InitGeometry()
{
    (*reinterpret_cast<NiPointer<NiScreenElementsData>*>(spScreenTriShapeData)) = new NiScreenElementsData(false, false, 1, 1, 1, 4, 1, 2, 1);
    (*reinterpret_cast<NiPointer<NiScreenElements>*>(spScreenTriShape)) = new NiScreenElements((*reinterpret_cast<NiPointer<NiScreenElementsData>*>(spScreenTriShapeData)));
    (*reinterpret_cast<NiPointer<NiScreenElements>*>(spScreenTriShape))->GetData()->Insert(4, 0, 0);
    (*reinterpret_cast<NiPointer<NiScreenElements>*>(spScreenTriShape))->GetData()->SetRectangleBounds(0, DAT_01012054, 1.0f, DAT_010162c0, DAT_0104a494);
    (*reinterpret_cast<NiPointer<NiScreenElements>*>(spScreenTriShape))->GetData()->FUN_00a88130(0, 0, 0.0f, 0.0f, 1.0f, 1.0f);
    (*reinterpret_cast<NiPointer<NiScreenElements>*>(spScreenTriShape))->GetData()->NiScreenElementsData_UpdateBound();
    (*reinterpret_cast<NiPointer<NiScreenElements>*>(spScreenTriShape))->NiAVObject::SetName(::NiFixedString("Imagespace Effect Geometry"));
    (*reinterpret_cast<NiPointer<NiScreenElements>*>(spScreenTriShape))->NiAVObject::UpdateProperties();
    NiUpdateData update;
    update.fTime = 0.0f;
    update.pad1 = false;
    update.pad2 = false;
    update.pad3 = false;
    update.pad4 = false;
    update.pad5 = false;
    (*reinterpret_cast<NiPointer<NiScreenElements>*>(spScreenTriShape))->NiAVObject::Update(update);
}

// @fnv 0x00b8b200
// src: COMMUNITY 0x00b8b200
void __stdcall ImageSpaceManager_SetUseSunbeams(bool value)
{
    DAT_012023f0 = value;
}

// @fnv 0x00b8b130
void ImageSpaceManager::ApplyDepthOfFieldParamModifierWeather(float strength, unsigned int mode, float maskConst,
                                                              float distance, float range)
{
    bWeatherDOFUseMask = false;
    fWeatherDOFStrengthValue += strength;
    fWeatherDOFMode = (ImageSpaceEffectDepthOfField__DepthOfFieldMode)mode;
    fWeatherDOFDistanceValue += distance;
    fWeatherDOFRangeValue += range;
    fWeatherDOFMaskConst += maskConst;
}

// Adds the r, g, b and a components of color to the tint color stored in the manager.
// @fnv 0x00b8b5c0
// pdb: ImageSpaceManager::ApplyTintColorParamModifierWeather | ImageSpaceManager.obj | debug, upstream name already matches, high
// pdb params: akColor
void ImageSpaceManager::ApplyTintColorParamModifierWeather(NiColorA& akColor)
{
    NiColorA& tint = kWeatherTintColor;
    tint.r += akColor.r;
    tint.g += akColor.g;
    tint.b += akColor.b;
    tint.a += akColor.a;
}

// Adds the r, g, b and a components of color to the fade color stored in the manager.
// @fnv 0x00b8b690
// pdb: ImageSpaceManager::ApplyFadeColorParamModifierWeather | ImageSpaceManager.obj | debug, upstream name already matches, high
// pdb params: akColor
void ImageSpaceManager::ApplyFadeColorParamModifierWeather(NiColorA& akColor)
{
    NiColorA* fade = &kWeatherFadeColor;
    fade->r += akColor.r;
    fade->g += akColor.g;
    fade->b += akColor.b;
    fade->a += akColor.a;
}

// Accumulates the alpha-weighted RGB of color into a running tint sum and tracks the maximum alpha seen.
// @fnv 0x00b8b540
// pdb: ImageSpaceManager::ApplyTintColorParamModifier | ImageSpaceManager.obj | debug, upstream name already matches, high
// pdb params: akColor
void ImageSpaceManager::ApplyTintColorParamModifier(NiColorA& akColor)
{
    if (akColor.a > fHighestTintValue)
        fHighestTintValue = akColor.a;
    float r = akColor.r * akColor.a;
    akColor.r = r;
    akColor.g = akColor.g * akColor.a;
    akColor.b = akColor.b * akColor.a;
    kTintColor.r += r;
    kTintColor.g += akColor.g;
    kTintColor.b += akColor.b;
    kTintColor.a += akColor.a;
}

// Tracks the maximum alpha seen and adds the alpha-premultiplied color into the accumulator, scaling r, g and b by a.
// @fnv 0x00b8b610
// pdb: ImageSpaceManager::ApplyFadeColorParamModifier | ImageSpaceManager.obj | debug, call graph, high
// pdb params: akColor
void ImageSpaceManager::SetFadeColorParamModifier(NiColorA& akColor)
{
    if (akColor.a > fHighestFadeValue)
        fHighestFadeValue = akColor.a;
    float r = akColor.r * akColor.a;
    akColor.r = r;
    akColor.g = akColor.g * akColor.a;
    akColor.b = akColor.b * akColor.a;
    kFadeColor.r += r;
    kFadeColor.g += akColor.g;
    kFadeColor.b += akColor.b;
    kFadeColor.a += akColor.a;
}

// Adds the given radial blur parameters and center offset into the manager's accumulated weather values.
// @fnv 0x00b8b6e0
// pdb: ImageSpaceManager::ApplyRadialBlurParamModifierWeather | ImageSpaceManager.obj | debug, upstream name already matches, high
// pdb params: afStrength, afRampup, afStart, afRampDown, afDownStart, aCenter
void ImageSpaceManager::ApplyRadialBlurParamModifierWeather(float afStrength, float afRampup, float afStart, float afRampDown,
                                                            float afDownStart, const NiPoint2& aCenter)
{
    fWeatherRadialBlurStrengthValue += afStrength;
    fWeatherRadialBlurRampupValue += afRampup;
    fWeatherRadialBlurStartValue += afStart;
    fWeatherRadialBlurRampDownValue += afRampDown;
    fWeatherRadialBlurDownStartValue += afDownStart;
    NiPoint2& weather = fWeatherRadialBlurCenter;
    weather.x += aCenter.x;
    weather.y += aCenter.y;
}

// Iterates the effect list up to EFFECT_TOP_LEVEL_END and calls Setup(this, 0) on each non-null ImageSpaceEffect.
// @fnv 0x00b8b360
// pdb: ImageSpaceManager::SetupEffects | ImageSpaceManager.obj | retail, upstream name already matches, high
// pdb locals: i, peffect
void ImageSpaceManager::SetupEffects()
{
    for (int i = 0; i < ImageSpaceManager__ImageSpaceEffectEnum_EFFECT_TOP_LEVEL_END; i++)
    {
        ImageSpaceEffect* effect = (*reinterpret_cast<NiTPrimitiveArray<ImageSpaceEffect*>*>(pEffectList)).m_pBase[i];
        if (effect)
            effect->Setup(this, 0);
    }
}

// @fnv 0x00b8b390
// pdb: ImageSpaceManager::IsEffectActive | ImageSpaceManager.obj | debug, upstream name already matches, high
// pdb params: aiEffect
// pdb locals: peffect
bool ImageSpaceManager::IsEffectActive(ImageSpaceManager__ImageSpaceEffectEnum aiEffect)
{
    ImageSpaceEffect* effect = (*reinterpret_cast<NiTPrimitiveArray<ImageSpaceEffect*>*>(pEffectList)).m_pBase[aiEffect];
    if (effect)
        return effect->IsActive();
    return false;
}

// Scans the effect list up to EFFECT_ENDOFFRAME_END, counts active effects and records the last active effect's enum index.
// @fnv 0x00b8b3f0
// pdb: ImageSpaceManager::PrepareEndOfFrameEffects | ImageSpaceManager.obj | retail, upstream name already matches, high
// pdb locals: i, peffect
void ImageSpaceManager::PrepareEndOfFrameEffects()
{
    iLastEffect = ImageSpaceManager__ImageSpaceEffectEnum_EFFECT_NONE;
    iActiveEffectsCount = 0;
    if (m_bHasEndOfFrameEffects)
    {
        for (int i = 0; i < ImageSpaceManager__ImageSpaceEffectEnum_EFFECT_ENDOFFRAME_END; i++)
        {
            ImageSpaceEffect* effect = (*reinterpret_cast<NiTPrimitiveArray<ImageSpaceEffect*>*>(pEffectList)).m_pBase[i];
            if (!effect)
                continue;
            if (!effect->IsActive())
                continue;
            iActiveEffectsCount++;
            iLastEffect = (ImageSpaceManager__ImageSpaceEffectEnum)i;
        }
    }
}

#include "imagespacemanager_array.h"

// @fnv 0x00b8b270
// pdb: NiTArray<bool,NiTMallocInterface<bool> >::SetAt | ImageSpaceManager.obj | debug, call graph, medium
// pdb params: uiIndex, element
template <>
void NiTArray<bool, NiTMallocInterface<bool> >::SetAt(unsigned int index, const bool& value)
{
    if (index >= m_usSize)
    {
        m_usSize = (unsigned short)(index + 1);
        if (value)
            ++m_usESize;
    }
    else
    {
        if (value)
        {
            if (!m_pBase[index])
                ++m_usESize;
        }
        else if (m_pBase[index])
            --m_usESize;
    }
    m_pBase[index] = value;
}

// @fnv 0x00b8b190
// pdb: ImageSpaceManager::GetDepthRenderedTexture | ImageSpaceManager.obj | retail, upstream name already matches, high
BSRenderedTexture* ImageSpaceManager::GetDepthRenderedTexture()
{
    const ImageSpaceTexture& depth = (*reinterpret_cast<ImageSpaceTexture*>(DepthTexture));
    if (!depth.GetTexture())
        (*reinterpret_cast<ImageSpaceTexture*>(DepthTexture)).CreateRenderTargetTexture(BSTextureManager::BSTM_RT_SCENE_DEPTH_BUFFER);
    return depth.GetRenderedTexture();
}

extern "C" void* __cdecl fnv_zlib_memset(void*, int, unsigned int);

// @fnv 0x00b8b9a0
// pdb: ImageSpaceManager::BeginParamModifiers | ImageSpaceManager.obj | retail, upstream name already matches, high
void ImageSpaceManager::BeginParamModifiers()
{
    float alpha = CurrentParameterData.m_afColorAndAlphaParameters[7];
    fHighestTintValue = alpha;
    kTintColor.r = CurrentParameterData.m_afColorAndAlphaParameters[4] * alpha;
    kTintColor.g = CurrentParameterData.m_afColorAndAlphaParameters[5] * alpha;
    kTintColor.b = CurrentParameterData.m_afColorAndAlphaParameters[6] * alpha;
    kTintColor.a = CurrentParameterData.m_afColorAndAlphaParameters[7];
    {
        NiColorA clear;
        clear.r = 0.0f;
        clear.g = 0.0f;
        clear.b = 0.0f;
        clear.a = 0.0f;
        kWeatherTintColor = clear;
    }
    fHighestFadeValue = 0.0f;
    kFadeColor.r = 0.0f;
    kFadeColor.g = 0.0f;
    kFadeColor.b = 0.0f;
    kFadeColor.a = 0.0f;
    kWeatherFadeColor.r = 0.0f;
    kWeatherFadeColor.g = 0.0f;
    kWeatherFadeColor.b = 0.0f;
    kWeatherFadeColor.a = 0.0f;
    fHighestBlurValue = 0.0f;
    fHighestDoubleValue = 0.0f;
    fHighestRadialBlurStrengthValue = 0.0f;
    fCurrentRadialBlurRampupValue = 0.0f;
    fCurrentRadialBlurStartValue = 0.0f;
    fCurrentRadialBlurRampDownValue = 0.0f;
    fCurrentRadialBlurDownStartValue = 0.0f;
    {
        NiPoint2 clear;
        clear.x = 0.0f;
        clear.y = 0.0f;
        fCurrentRadialBlurCenter = clear;
    }
    fHighestDOFStrengthValue = 0.0f;
    fCurrentDOFDistanceValue = 0.0f;
    fCurrentDOFRangeValue = 0.0f;
    fCurrentDOFMaskConst = 0.0f;
    fCurrentDOFMode = (ImageSpaceEffectDepthOfField__DepthOfFieldMode)3;
    bCurrentDOFUseMask = false;
    fHighestDepthRadialBlurStrengthValue = 0.0f;
    fHighestMotionBlurStrengthValue = 0.0f;
    fWeatherBlurValue = 0.0f;
    fWeatherDoubleValue = 0.0f;
    fWeatherRadialBlurStrengthValue = 0.0f;
    fWeatherRadialBlurRampupValue = 0.0f;
    fWeatherRadialBlurStartValue = 0.0f;
    fWeatherRadialBlurRampDownValue = 0.0f;
    fWeatherRadialBlurDownStartValue = 0.0f;
    {
        NiPoint2 clear;
        clear.x = 0.0f;
        clear.y = 0.0f;
        fWeatherRadialBlurCenter = clear;
    }
    fWeatherDOFStrengthValue = 0.0f;
    fWeatherDOFDistanceValue = 0.0f;
    fWeatherDOFRangeValue = 0.0f;
    fWeatherDOFMaskConst = 0.0f;
    fWeatherDOFMode = (ImageSpaceEffectDepthOfField__DepthOfFieldMode)3;
    bWeatherDOFUseMask = false;
    fWeatherMotionBlurStrengthValue = 0.0f;
    std::memset(WeatherParameterData, 0, sizeof(WeatherParameterData));
}


// If afBlurRadius exceeds the stored highest blur value at offset 0x25c, it stores afBlurRadius there.
// @fnv 0x00b8af10
void ImageSpaceManager::RaiseHighestBlurRadius(float afBlurRadius)
{
    float& fHighestBlur = *reinterpret_cast<float*>(reinterpret_cast<char*>(this) + 0x25c);
    if (afBlurRadius > fHighestBlur)
        fHighestBlur = afBlurRadius;
}


// @fnv 0x00b8af40
// src: COMMUNITY 0x00b8af40
void ImageSpaceManager::ApplyBlurRadiusParamModifierWeather_00b8af40(float afBlurRadius)
{
    fWeatherBlurValue += afBlurRadius;
}


// Raises the float at offset 0x2f0 to afBlurRadius if afBlurRadius is greater than its current value.
// @fnv 0x00b8af60
void ImageSpaceManager::RaiseBlurRadius(float afBlurRadius)
{
    float& val = *reinterpret_cast<float*>(reinterpret_cast<char*>(this) + 0x2f0);
    if (afBlurRadius > val)
        val = afBlurRadius;
}


// @fnv 0x00b8af90
// src: COMMUNITY 0x00b8af90
void ImageSpaceManager::ApplyMotionBlurStrengthParamModifierWeather_00b8af90(float afBlurRadius)
{
    *(float*)((char*)this + 0x2f4) += afBlurRadius;
}


// Raises the stored double-vision value to afDoubleVision when the new value is greater.
// @fnv 0x00b8afb0
// src: COMMUNITY 0x00b8afb0
void ImageSpaceManager::ApplyDoubleVisionParamModifier_00b8afb0(float afDoubleVision)
{
    if (afDoubleVision > fHighestDoubleValue)
        fHighestDoubleValue = afDoubleVision;
}


// @fnv 0x00b8afe0
void ImageSpaceManager::AddDoubleVision(float afDoubleVision)
{
    *(float*)((char*)this + 0x268) += afDoubleVision;
}

// Dispatch view only; concrete effects supply the virtual methods.
struct ImageSpaceParameterSink
{
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual void v7() = 0;
    virtual void v8(void*) = 0;
    virtual void v9(void*, int) = 0;
    virtual void v10(void*) = 0;
};


// @fnv 0x00b8b440
// pdb: ImageSpaceManager::ApplyCurrentParameterData | ImageSpaceManager.obj | retail, upstream name already matches, high
// pdb params: abSkyTransition
void ImageSpaceManager::ApplyCurrentParameterData(bool abSkyTransition)
{
    auto& data = CurrentParameterData;
    // The manager stores the array header inline. Reload m_pBase after
    // each callback as the PC does, without aliasing its byte storage.
    auto effect = [this](unsigned slot) {
        unsigned char* entries;
        std::memcpy(&entries, pEffectList + sizeof(void*), sizeof(entries));
        ImageSpaceParameterSink* object;
        std::memcpy(&object, entries + slot * sizeof(object), sizeof(object));
        return object;
    };
    if (auto* current = effect(0))
    {
        current->v8(data.m_afSecondParameterSet);
    }
    if (auto* current = effect(1))
    {
        current->v8(data.m_afFirstParameterSet);
    }
    if (auto* current = effect(8))
    {
        current->v8(data.m_afThirdParameterSet);
    }
    if (auto* current = effect(3))
    {
        current->v9(data.m_afColorAndAlphaParameters, static_cast<int>(data.ShaderConstantData));
        effect(3)->v10(data.m_afFourthParameterSet);
    }
    const auto& parameters = data.m_afFirstParameterSet;
    if (!abSkyTransition)
    {
        ImageSpaceLighting::luminanceRamp = parameters[8];
        ImageSpaceLighting::skyTransitionRamp = 1.0f;
    }
    else
    {
        ImageSpaceLighting::skyTransitionRamp = parameters[8];
    }
    ImageSpaceLighting::sunlightDimmer = parameters[11];
    ImageSpaceLighting::treeDimmer = parameters[13];
    ImageSpaceLighting::grassDimmer = parameters[12];
    ImageSpaceLighting::lighting = parameters[2];
}

class D3DRenderStateGroup
{
  public:
    void SetRenderState(unsigned int, unsigned int, bool);
    static D3DRenderStateGroup* __cdecl GetCurrentRenderStateGroup(void);
};

// Ensures the render state object exists, then sets render states 0x34, 0x38, 0x39 and 0x37 to 1, 7, 0x80 and 1.
// @fnv 0x00b8bfe0
// src: COMMUNITY 0x00b8bfe0
void __fastcall ImageSpaceShaderSunbeams_PresetRenderStages(char* pThis, int)
{
    char* pPass = *(char**)(pThis + 0x5c);
    if (*(D3DRenderStateGroup**)(pPass + 0x30) == 0)
        *(D3DRenderStateGroup**)(pPass + 0x30) = D3DRenderStateGroup::GetCurrentRenderStateGroup();
    (*(D3DRenderStateGroup**)(pPass + 0x30))->SetRenderState(0x34, 1, true);

    pPass = *(char**)(pThis + 0x5c);
    if (*(D3DRenderStateGroup**)(pPass + 0x30) == 0)
        *(D3DRenderStateGroup**)(pPass + 0x30) = D3DRenderStateGroup::GetCurrentRenderStateGroup();
    (*(D3DRenderStateGroup**)(pPass + 0x30))->SetRenderState(0x38, 7, true);

    pPass = *(char**)(pThis + 0x5c);
    if (*(D3DRenderStateGroup**)(pPass + 0x30) == 0)
        *(D3DRenderStateGroup**)(pPass + 0x30) = D3DRenderStateGroup::GetCurrentRenderStateGroup();
    (*(D3DRenderStateGroup**)(pPass + 0x30))->SetRenderState(0x39, 0x80, true);

    pPass = *(char**)(pThis + 0x5c);
    if (*(D3DRenderStateGroup**)(pPass + 0x30) == 0)
        *(D3DRenderStateGroup**)(pPass + 0x30) = D3DRenderStateGroup::GetCurrentRenderStateGroup();
    (*(D3DRenderStateGroup**)(pPass + 0x30))->SetRenderState(0x37, 1, true);
}

struct ShaderInitBlock_00b8c0e0
{
    const char* name;
    int zero;
    int pad[17];
};

struct Vtable_00b8c0e0
{
    char pad0[0x13c];
    void(__thiscall* fn_13c)(void*, ShaderInitBlock_00b8c0e0*, ShaderInitBlock_00b8c0e0*, const char*, const char*,
                             const char*);
    char pad1[0x14c - 0x140];
    void(__thiscall* fn_14c)(void*);
};

struct Obj_00b8c0e0
{
    Vtable_00b8c0e0* vt;
};

// Fills vertex and pixel shader init blocks with the TV shader paths, calls the vtable init with "TV", "vs_1_1", "ps_2_0", then the vtable finalize.
// @fnv 0x00b8c0e0
// src: XBOX_RETAIL_PDB 0x00b8c0e0
// pdb: ImageSpaceShaderTV::ReloadShaders | ImageSpaceManager.obj | retail, string-set bridge, high
// pdb locals: vshader, pcvtarget, pcptarget, pshader, pcname
void __fastcall ImageSpaceShaderTV_ReloadShaders(Obj_00b8c0e0* pObj, int)
{
    ShaderInitBlock_00b8c0e0 vsBlock;
    ShaderInitBlock_00b8c0e0 psBlock;
    vsBlock.name = "imagespace\\1x\\v\\base.v.hlsl";
    vsBlock.zero = 0;
    fnv_zlib_memset(vsBlock.pad, 0, 0x44);
    psBlock.name = "imagespace\\2x\\p\\tv.p.hlsl";
    psBlock.zero = 0;
    fnv_zlib_memset(psBlock.pad, 0, 0x44);
    pObj->vt->fn_13c(pObj, &vsBlock, &psBlock, "TV", "vs_1_1", "ps_2_0");
    pObj->vt->fn_14c(pObj);
}

int __cdecl ImageSpaceEffectRadialBlur_GetBoundParams(int, int, int*);
// @fnv 0x00b8b1c0
// src: GUESS 0x00b8b1c0 (confidence: medium)
// pdb: ImageSpaceManager::GetRadialBlurCenterFromWorldBound | ImageSpaceManager.obj | retail, object-file run extension, low
// pdb params: aWorldBound, aCenter
// pdb locals: ftemp
int __stdcall Object_ImageSpaceEffectRadialBlur_GetBoundParams_Thunk(int a, int b)
{
    return ImageSpaceEffectRadialBlur_GetBoundParams(a, b, &b);
}

extern float DAT_012023f4;
extern float DAT_012023f8;
// @fnv 0x00b8b1e0
// src: COMMUNITY 0x00b8b1e0
void __stdcall ImageSpaceManager_SetSunPosition(const int* aiValues)
{
    *reinterpret_cast<int*>(&DAT_012023f4) = aiValues[0];
    *reinterpret_cast<int*>(&DAT_012023f8) = aiValues[1];
}

extern ImageSpaceManager* DAT_011f91ac;

void __stdcall ImageSpaceManager_SetUseSunbeams(bool value);

extern "C" void* __cdecl fnv_zlib_memset(void*, int, unsigned int);

ImageSpaceModifierParameterData DAT_011ff940{};
// PC BSS: the full-screen blur constructor seeds only the direction.
unsigned char ImageSpaceBlur::enabled;
float ImageSpaceBlur::hdrScale;
bool ImageSpaceBlur::cameraChanged;
float ImageSpaceBlur::amount;
NiPoint3 ImageSpaceBlur::direction;
NiPoint3 ImageSpaceBlur::location;
float ImageSpaceBlur::doubleVision;

// PC +AC and +B0 are borrowed pointers. The script override wins until cleared.
static_assert(sizeof(ImageSpaceModifierParameterData) == 0x98);
#if defined(_M_IX86)
static_assert(offsetof(ImageSpaceManager, CurrentParameterData) == 0x14);
static_assert(offsetof(ImageSpaceManager, pBaseParameterData) == 0xac);
static_assert(offsetof(ImageSpaceManager, pOverRideBaseParameterData) == 0xb0);
static_assert(offsetof(ImageSpaceManager, WeatherParameterData) == 0xb4);
static_assert(offsetof(ImageSpaceManager, bIsReady) == 0x1e4);
#endif

// @fnv 0x00b8b500
void ImageSpaceManager::ResetToBaseParameterData()
{
    const auto* source = pOverRideBaseParameterData ? pOverRideBaseParameterData : pBaseParameterData;
    std::memmove(&CurrentParameterData, source ? source : &DAT_011ff940, sizeof(CurrentParameterData));
    ImageSpaceBlur::doubleVision = 0.0f;
    ImageSpaceBlur::amount = 0.0f;
}

struct ImageSpaceEffectShader
{
    ImageSpaceEffectShader();
    ~ImageSpaceEffectShader();
};

// These shader receivers expose storage already initialized by ImageSpaceEffectShader's
// constructor. A by-value NiTPrimitiveArray<ImageSpaceTexture*> adds a second array
// construction and cleanup: rebind reports 118 bytes instead of the original 98 at
// 0x00b8bce0, 0x00b8bea0 and 0x00b8c070. Keep passive storage and use the shared
// template for every array operation.
struct ShaderTextureArrayStorage
{
    unsigned char bytes[sizeof(NiTPrimitiveArray<ImageSpaceTexture*>)];
};

extern int DAT_010affa0;
extern int DAT_010affc0;

struct ScanlineShaderSecondary
{
    void* table;
    void* Destroy(unsigned int flags);
};

struct FUN_00b8bce0 : ImageSpaceEffectShader
{
    void* m_vtbl;
    char pad1[0x68];
    ScanlineShaderSecondary secondary;
    char pad2[0x24];
    ShaderTextureArrayStorage m_ppData;
    FUN_00b8bce0();
    void* FUN_00b8bd50(unsigned int flags);
};

// @fnv 0x00b8bce0
// pdb: ImageSpaceShaderVATSScanlinesBlend::`scalar deleting destructor' | ImageSpaceManager.obj | retail, object-file run extension, low
// pdb note: debug build links it to NiPointer<NiD3DTextureStage>::operator=
FUN_00b8bce0::FUN_00b8bce0()
{
    m_vtbl = &DAT_010affc0;
    secondary.table = &DAT_010affa0;
    reinterpret_cast<NiTPrimitiveArray<ImageSpaceTexture*>*>(&m_ppData)->SetSize(5);
}

// @fnv 0x00b8bd90
const NiRTTI* NiD3DDefaultShader::GetRTTI() const
{
    return &NiShaderTypes::NiD3DDefaultShader;
}

extern int DAT_010b0174;
extern int DAT_010b0198;
namespace fnv_00b8bea0 {

struct ImageSpaceEffectShader
{
    ImageSpaceEffectShader();
    ~ImageSpaceEffectShader();
};
using ::DAT_010b0174;
using ::DAT_010b0198;
struct FUN_00b8bea0 : ImageSpaceEffectShader
{
    int* v0;
    char pad1[0x68];
    int* v6c;
    char pad2[0x24];
    ShaderTextureArrayStorage arr;
    FUN_00b8bea0();
};
// Initializes the object's two pointers to DAT_010b0198 and DAT_010b0174 and sets the texture array size to 2.
// @fnv 0x00b8bea0
FUN_00b8bea0::FUN_00b8bea0()
{
    v0 = &DAT_010b0198;
    v6c = &DAT_010b0174;
    reinterpret_cast<NiTPrimitiveArray<ImageSpaceTexture*>*>(&arr)->SetSize(2);
}
}  // namespace fnv_00b8bea0

struct FUN_00b8bf10_Desc
{
    const char* file;
    int flags;
    int r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14, r15, r16;
};
struct FUN_00b8bf10_Obj;
typedef void(__thiscall* FUN_00b8bf10_Add)(FUN_00b8bf10_Obj*, FUN_00b8bf10_Desc*, FUN_00b8bf10_Desc*, const char*,
                                           const char*, const char*);
typedef void(__thiscall* FUN_00b8bf10_Fin)(FUN_00b8bf10_Obj*);
struct FUN_00b8bf10_Obj
{
    void** vt;
};
// Registers the Sunbeams shader with vertex shader base.v.hlsl and pixel shader sunbeams.p.hlsl, then finalizes it.
// @fnv 0x00b8bf10
// src: XBOX_RETAIL_PDB 0x00b8bf10
// pdb: ImageSpaceShaderSunbeams::ReloadShaders | ImageSpaceManager.obj | retail, string-set bridge, high
// pdb locals: vshader, pcvtarget, pcptarget, pshader, pcname
void __fastcall ImageSpaceShaderSunbeams_ReloadShaders(FUN_00b8bf10_Obj* self, int unused)
{
    FUN_00b8bf10_Desc a;
    FUN_00b8bf10_Desc b;
    a.file = "imagespace\\1x\\v\\base.v.hlsl";
    a.flags = 0;
    fnv_zlib_memset(&a.r0, 0, 0x44);
    b.file = "imagespace\\2x\\p\\sunbeams.p.hlsl";
    b.flags = 0;
    fnv_zlib_memset(&b.r0, 0, 0x44);
    reinterpret_cast<FUN_00b8bf10_Add>(self->vt[0x13c / 4])(self, &a, &b, "Sunbeams", "vs_1_1", "ps_2_a");
    reinterpret_cast<FUN_00b8bf10_Fin>(self->vt[0x14c / 4])(self);
}

namespace fnv_00b8c070 {
extern int DAT_010b0318;
extern int DAT_010b0338;

struct ImageSpaceEffectShader
{
    ImageSpaceEffectShader();
    ~ImageSpaceEffectShader();
    char pad[0x94];
};


struct FUN_00b8c070 : ImageSpaceEffectShader
{
    ShaderTextureArrayStorage m;
    FUN_00b8c070();
};

// @fnv 0x00b8c070
// pdb: ImageSpaceShaderTV::ImageSpaceShaderTV | ImageSpaceManager.obj | debug, object-file run extension, low
FUN_00b8c070::FUN_00b8c070()
{
    *(int**)this = &DAT_010b0338;
    *(int**)((char*)this + 0x6c) = &DAT_010b0318;
    reinterpret_cast<NiTPrimitiveArray<ImageSpaceTexture*>*>(&m)->SetSize(4);
}
}  // namespace fnv_00b8c070

extern int DAT_010affa0;
extern int DAT_010affc0;
struct H_00c03a20
{
    void __thiscall FUN_00c03a20();
};
void __cdecl _delete(void*, unsigned int);
// @fnv 0x00b8bd50
// The two PC tables are the ones installed by FUN_00b8bce0.
void* FUN_00b8bce0::FUN_00b8bd50(unsigned int flags)
{
    m_vtbl = &DAT_010affc0;
    secondary.table = &DAT_010affa0;
    ((H_00c03a20*)this)->FUN_00c03a20();
    if (flags & 1)
        _delete(this, 0xd0);
    return this;
}

struct Obj
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual void f23();
    virtual void f24();
    virtual void f25();
    virtual void f26();
    virtual void f27();
    virtual void f28();
    virtual void f29();
    virtual void f30();
    virtual void f31();
    virtual void f32();
    virtual void f33();
    virtual void f34();
    virtual void f35();
    virtual void f36();
    virtual void f37();
    virtual void f38();
    virtual void f39();
    virtual void f40();
    virtual void f41();
    virtual void f42();
    virtual void f43();
    virtual void f44();
    virtual void f45();
    virtual void f46();
    virtual void f47();
    virtual void f48();
    virtual void f49();
    virtual void f50();
    virtual void f51();
    virtual void f52();
    virtual void f53();
    virtual void f54();
    virtual void f55();
    virtual void f56();
    virtual void f57();
    virtual void f58();
    virtual void f59();
    virtual void f60();
    virtual void f61();
    virtual void f62();
    virtual void f63();
    virtual void f64();
    virtual void f65();
    virtual void f66();
    virtual void f67();
    virtual void f68();
    virtual void f69();
    virtual void f70();
    virtual void f71();
    virtual void f72();
};
// @fnv 0x00b8b3b0
// pdb: ImageSpaceManager::ReloadShaders | ImageSpaceManager.obj | debug, object-file gap fill, medium
// pdb locals: i
void ImageSpaceManager::SetupShader()
{
    for (unsigned int i = 0x88; i < 0x1D0; i += 4)
    {
        if (*(char**)((char*)(*reinterpret_cast<NiTPrimitiveArray<ImageSpaceEffect*>*>(pEffectList)).m_pBase + i))
        {
            char* pEntry = *(char**)((char*)(*reinterpret_cast<NiTPrimitiveArray<ImageSpaceEffect*>*>(pEffectList)).m_pBase + i);
            Obj* o = pEntry ? (Obj*)(pEntry - 0x6C) : 0;
            o->f72();
        }
    }
}

extern int DAT_010b0198;
extern int DAT_010b0174;
void __cdecl _delete(void*, unsigned int);
struct UnkClass
{
    void FUN_00c03a20();
    void* DestroyIfFlagged(unsigned int);
};
// Resets two vtable pointers, calls FUN_00c03a20, and deletes this with size 0xd0 when flag bit 0 is set, returning this.
// @fnv 0x00b8bfa0
void* UnkClass::DestroyIfFlagged(unsigned int auiFlags)
{
    *(int**)this = &DAT_010b0198;
    *(int**)((char*)this + 0x6c) = &DAT_010b0174;
    FUN_00c03a20();
    if (auiFlags & 1)
        _delete(this, 0xd0);
    return this;
}

// @fnv 0x00b8aea0
// No weather modifiers: multiply by one, add zero. The PC does not
// reset the third/fourth sets or the shader constant in either record.
void ImageSpaceManager::ResetWeatherData()
{
    for (int i = 0; i != 2; ++i)
    {
        auto& data = WeatherParameterData[i];
        const float identity = i == 0 ? 1.0f : 0.0f;
        for (float& v : data.m_afFirstParameterSet)
            v = identity;
        for (float& v : data.m_afSecondParameterSet)
            v = identity;
        for (float& v : data.m_afColorAndAlphaParameters)
            v = identity;
    }
}

extern "C" unsigned long __cdecl _byteswap_ulong(unsigned long ulValue);


// Swap the header from big-endian.
// @fnv 0x00b8ad00
// pdb: ImageSpaceParameterData::Endian | ImageSpaceManager.obj | debug, call graph (shared callers), medium
// pdb locals: j
void ImageSpaceModifierParameterData::Endian()
{
    for (int i = 0; i < 15; i++)
        reinterpret_cast<unsigned int*>(m_afFirstParameterSet)[i] = _byteswap_ulong(reinterpret_cast<unsigned int*>(m_afFirstParameterSet)[i]);
    for (int j = 0; j < 3; j++)
        reinterpret_cast<unsigned int*>(m_afSecondParameterSet)[j] = _byteswap_ulong(reinterpret_cast<unsigned int*>(m_afSecondParameterSet)[j]);
    for (int j = 0; j < 3; j++)
        reinterpret_cast<unsigned int*>(m_afThirdParameterSet)[j] = _byteswap_ulong(reinterpret_cast<unsigned int*>(m_afThirdParameterSet)[j]);
    for (int j = 0; j < 12; j++)
        reinterpret_cast<unsigned int*>(m_afColorAndAlphaParameters)[j] = _byteswap_ulong(reinterpret_cast<unsigned int*>(m_afColorAndAlphaParameters)[j]);
    ShaderConstantData = _byteswap_ulong(ShaderConstantData);
}

// Called from ImageSpaceManager::Initialize at B9785C. The PC initializer
// writes 36 floats; it does not clear slot 14 or the trailing shader word.
// @fnv 0x00b8ad70
void ImageSpaceManager::InitDefaultParameter()
{
    DAT_011ff940.m_afFirstParameterSet[0] = 0.5f;
    DAT_011ff940.m_afFirstParameterSet[1] = 7.0f;
    DAT_011ff940.m_afFirstParameterSet[3] = 1.0f;
    DAT_011ff940.m_afFirstParameterSet[4] = 1.0f;
    DAT_011ff940.m_afFirstParameterSet[5] = 1.0f;
    DAT_011ff940.m_afFirstParameterSet[6] = 2.25f;
    DAT_011ff940.m_afFirstParameterSet[7] = 0.225f;
    DAT_011ff940.m_afFirstParameterSet[8] = 1.0f;
    DAT_011ff940.m_afFirstParameterSet[9] = 0.0f;
    DAT_011ff940.m_afFirstParameterSet[10] = 0.0f;
    DAT_011ff940.m_afFirstParameterSet[11] = 1.5f;
    DAT_011ff940.m_afFirstParameterSet[12] = 1.5f;
    DAT_011ff940.m_afFirstParameterSet[13] = 1.0f;
    DAT_011ff940.m_afFirstParameterSet[2] = 1.0f;
    DAT_011ff940.m_afSecondParameterSet[0] = 0.03f;
    DAT_011ff940.m_afSecondParameterSet[2] = 0.2f;
    DAT_011ff940.m_afSecondParameterSet[1] = 0.7f;
    DAT_011ff940.m_afThirdParameterSet[0] = 0.5f;
    DAT_011ff940.m_afThirdParameterSet[1] = 0.5f;
    DAT_011ff940.m_afThirdParameterSet[2] = 0.02f;
    DAT_011ff940.m_afFourthParameterSet[3] = 2.5f;
    DAT_011ff940.m_afFourthParameterSet[0] = 0.21f;
    DAT_011ff940.m_afFourthParameterSet[1] = 0.5f;
    DAT_011ff940.m_afFourthParameterSet[2] = 0.78f;
    DAT_011ff940.m_afColorAndAlphaParameters[3] = 1.0f;
    DAT_011ff940.m_afColorAndAlphaParameters[2] = 1.0f;
    DAT_011ff940.m_afColorAndAlphaParameters[0] = 1.0f;
    DAT_011ff940.m_afColorAndAlphaParameters[4] = 1.0f;
    DAT_011ff940.m_afColorAndAlphaParameters[5] = 1.0f;
    DAT_011ff940.m_afColorAndAlphaParameters[6] = 1.0f;
    DAT_011ff940.m_afColorAndAlphaParameters[8] = 1.0f;
    DAT_011ff940.m_afColorAndAlphaParameters[9] = 1.0f;
    DAT_011ff940.m_afColorAndAlphaParameters[10] = 1.0f;
    DAT_011ff940.m_afColorAndAlphaParameters[1] = 0.5f;
    DAT_011ff940.m_afColorAndAlphaParameters[7] = 0.0f;
    DAT_011ff940.m_afColorAndAlphaParameters[11] = 0.0f;
}


// If fPriority exceeds the stored priority, stores the priority, type, four float parameters and the pair.
// @fnv 0x00b8b060
void ImageSpaceManager::SetIfHigherPriority(float fPriority, unsigned int iType, float fA, float fB, float fC, float fD,
                                           const NiPoint2& kPair)
{
    if (fPriority > fHighestDepthRadialBlurStrengthValue)
    {
        fHighestDepthRadialBlurStrengthValue = fPriority;
        fCurrentDepthRadialBlurRampupValue = fC;
        fCurrentDepthRadialBlurStartValue = fD;
        fCurrentDepthRadialBlurCenter = kPair;
        fCurrentDepthRadialBlurDistance = fA;
        fCurrentDepthRadialBlurMode = iType;
        fCurrentDepthRadialBlurRange = fB;
    }
}

using ::sqrt;

int __cdecl ImageSpaceEffectRadialBlur_GetBoundParams(int, int, int*);


// @fnv 0x00b8b7d0
// pdb: ImageSpaceManager::ApplyDepthRadialBlurParamModifier | ImageSpaceManager.obj | debug, object-file gap fill, medium
// pdb params: afStrength, auiMode, afRampup, afStart, aBound
// pdb locals: lookat, fstartbias, fdistance, frange, apCamera, eye, center
void ImageSpaceManager::ApplyDepthOfFieldModifier(float afParam0, unsigned int aiParam1, float afParam2, float afParam3,
                                                 const NiBound& bound)
{
    const ::NiPoint3* pPosition = reinterpret_cast<const ::NiPoint3*>(&bound);
    const ::NiPoint3 gp = BSShaderCamera::current->m_kWorld.m_Translate;
    ::NiPoint3 pos = *pPosition;
    ::NiPoint3 d = pos;
    d.x = pos.x - gp.x;
    d.y = pos.y - gp.y;
    d.z = pos.z - gp.z;
    float t = d.x * d.x + d.y * d.y + d.z * d.z;
    t = (float)sqrt((double)t);
    float dist = t;
    ImageSpaceEffectRadialBlur_GetBoundParams((int)pPosition, (int)&pos, (int*)&t);
    t = t + afParam3;
    SetIfHigherPriority(afParam0, aiParam1, dist, dist, afParam2, t, *reinterpret_cast<const NiPoint2*>(&pos));
}

extern "C" void FUN_00ec61c0(void* a, unsigned int b, unsigned int c);
extern "C" void* FUN_00e7f5d0();

class ISPassCore
{
  public:
    void SetNodeValue(unsigned int a, unsigned int b, unsigned int c);
};

class ISPassHolder
{
  public:
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0C;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1C;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2C;
    ISPassCore* m_30;
};

struct FUN_00b8bdb0_cls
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
    virtual void vf4();
    virtual void vf8();
    virtual void vfc();
    virtual void v100();
    virtual void v104();
    virtual void v108();
    virtual void v10c();
    virtual void v110();
    virtual void v114();
    virtual void v118();
    virtual void v11c();
    virtual void v120();
    virtual void v124();
    virtual void v128();
    virtual void v12c();
    virtual void v130();
    virtual void v134();
    virtual void v138();
    virtual void v13c(void* a, void* b, const char* c, const char* d, const char* e);
    virtual void v140();
    virtual void v144();
    virtual void v148();
    virtual void v14c();
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0C;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1C;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2C;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3C;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4C;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    ISPassHolder* m_5c;
    void ImageSpaceShaderVATSScanlinesBlend_ReloadShaders();
};

// Sets up the IFVATSSCANBLEND shader with its vertex/pixel sources and configures three pass core entries on m_5c.
// @fnv 0x00b8bdb0
// src: XBOX_RETAIL_PDB 0x00b8bdb0
// pdb: ImageSpaceShaderVATSScanlinesBlend::ReloadShaders | ImageSpaceManager.obj | retail, string-set bridge, high
// pdb locals: vshader, pcvtarget, pcptarget, pshader, pcname
void FUN_00b8bdb0_cls::ImageSpaceShaderVATSScanlinesBlend_ReloadShaders()
{
    unsigned int f[0x26];
    f[0x13] = (unsigned int)"imagespace\\1x\\v\\base.v.hlsl";
    f[0x14] = 0;
    FUN_00ec61c0(&f[0x15], 0, 0x44);
    f[0] = (unsigned int)"imagespace\\2x\\p\\scanlines_blend.p.hlsl";
    f[1] = (unsigned int)"BLURSRC1";
    f[2] = 0;
    f[3] = (unsigned int)"VATS";
    f[4] = 0;
    f[5] = 0;
    FUN_00ec61c0(&f[6], 0, 0x34);
    this->v13c((void*)&f[0x13], (void*)&f[0], "IFVATSSCANBLEND", "vs_1_1", "ps_2_0");
    this->v14c();
    ISPassHolder* a = (ISPassHolder*)this->m_5c;
    if (a->m_30 == 0)
        a->m_30 = (ISPassCore*)FUN_00e7f5d0();
    a->m_30->SetNodeValue(0x1b, 1, 1);
    ISPassHolder* b = (ISPassHolder*)this->m_5c;
    if (b->m_30 == 0)
        b->m_30 = (ISPassCore*)FUN_00e7f5d0();
    b->m_30->SetNodeValue(0x13, 5, 1);
    if (b->m_30 == 0)
        b->m_30 = (ISPassCore*)FUN_00e7f5d0();
    b->m_30->SetNodeValue(0x14, 6, 1);
}

extern ::MemoryManager _g_memoryManager;
inline void MemFree(void* p)
{
    _g_memoryManager.Deallocate(p);
}

class CachedEntry : public NiRefObject
{
  public:
    NiPointer<NiRefObject> spObj08;
    int unk0C;
    void* pData10;
    int unk14;
    NiPointer<NiRefObject> spObj18;
    NiPointer<NiRefObject> spObj1C;
    NiPointer<NiRefObject> spObj20;
    NiPointer<NiRefObject> spObj24;
};



class CachedEntryMap
{
  public:
    void** m_ppVirtualMethodTable;
    unsigned int m_uiHashSize;
    NiTMapItem<const char*, NiPointer<CachedEntry> >** m_ppkHashTable;
    unsigned int m_uiCount;

    void* GetFirstPos() const
    {
        for (unsigned int i = 0; i < m_uiHashSize; i++)
        {
            if (m_ppkHashTable[i])
                return m_ppkHashTable[i];
        }
        return 0;
    }
    unsigned int GetCount() const
    {
        return m_uiCount;
    }
    __declspec(noinline) void GetNext(void*& pos, const char*& key, NiPointer<CachedEntry>& val) const
    {
        NiTMapItem<const char*, NiPointer<CachedEntry> >* pItem = (NiTMapItem<const char*, NiPointer<CachedEntry> >*)pos;
        key = pItem->m_key;
        val = pItem->m_val;
        pos = pItem->m_pkNext;
    }
    void RemoveAll();
};

CachedEntryMap* __cdecl GetCachedEntryMap();
void __cdecl DistantLODShaderProperty_RemoveAllDistantLOD();

// Clears another cached map, then walks the cached entry map releasing each entry's pointers and data, and removes all entries.
// @fnv 0x00b59940
// src: XBOX_RETAIL_PDB 0x00b59940
// pdb: DistantLODShaderProperty::ClearStaticMaps | DistantLODShaderProperty.obj | retail, call graph, high
// pdb locals: pcache, kiter, iignore
void __cdecl DistantLODShaderProperty_ClearStaticMaps()
{
    DistantLODShaderProperty_RemoveAllDistantLOD();
    void* pos = GetCachedEntryMap()->GetFirstPos();
    const char* key;
    NiPointer<CachedEntry> spEntry;
    if (GetCachedEntryMap()->GetCount() > 0)
    {
        while (pos)
        {
            GetCachedEntryMap()->GetNext(pos, key, spEntry);
            if (spEntry)
            {
                spEntry->spObj08 = 0;
                MemFree(spEntry->pData10);
                spEntry->pData10 = 0;
                spEntry->spObj18 = 0;
                spEntry->spObj20 = 0;
                spEntry->spObj1C = 0;
                spEntry->spObj24 = 0;
            }
        }
        GetCachedEntryMap()->RemoveAll();
    }
}

typedef NiTArray<ImageSpaceEffectParam*, NiTMallocInterface<ImageSpaceEffectParam*> > ParamArray_b8b;


// Shuts down and destroys each effect, clears the array entries, and resets its size counters.
// @fnv 0x00b8b2e0
// pdb: ImageSpaceManager::ShutdownEffects | ImageSpaceManager.obj | retail, upstream name already matches, high
// pdb locals: i, peffect
void ImageSpaceManager::ShutdownEffects()
{
    for (int i = 0; i < ImageSpaceManager__ImageSpaceEffectEnum_EFFECT_COUNT; i++)
    {
        ImageSpaceEffect* pkEffect = (*reinterpret_cast<NiTPrimitiveArray<ImageSpaceEffect*>*>(pEffectList)).m_pBase[i];
        if (pkEffect)
        {
            pkEffect->Shutdown();
            delete pkEffect;
            ImageSpaceEffectParam* pkNull = 0;
            ((ParamArray_b8b*)&(*reinterpret_cast<NiTPrimitiveArray<ImageSpaceEffect*>*>(pEffectList)))->SetAt(i, pkNull);
        }
    }
    for (unsigned short j = 0; j < (*reinterpret_cast<NiTPrimitiveArray<ImageSpaceEffect*>*>(pEffectList)).m_usSize; j++)
        (*reinterpret_cast<NiTPrimitiveArray<ImageSpaceEffect*>*>(pEffectList)).m_pBase[j] = 0;
    (*reinterpret_cast<NiTPrimitiveArray<ImageSpaceEffect*>*>(pEffectList)).m_usSize = 0;
    (*reinterpret_cast<NiTPrimitiveArray<ImageSpaceEffect*>*>(pEffectList)).m_usESize = 0;
}


struct ImageSpaceShaderParamGlobal
{
    void Init(int, int);
};
extern ImageSpaceShaderParamGlobal g_01202410;

extern ::BSTextureManager* DAT_011f91a8;
extern int DAT_011f4748;

// Initializes shaders, textures, effects, params and a rendered texture once, guarded by a TLS alloc-state guard and a one-time flag.
// @fnv 0x00b977d0
// pdb: ImageSpaceManager::Initialize | ImageSpaceManager.obj | retail, upstream name already matches, high
// pdb locals: tempMemContext
void ImageSpaceManager::Initialize()
{
    ::AutoMemContext kGuard(0x27);
    if (!bIsReady)
    {
        InitEffects();
        InitGeometry();
        bIsReady = true;
        SetupEffects();
        g_01202410.Init(0, 0);
        InitDefaultParameter();
        NiColorA kTint;
        kTint.b = kTint.g = kTint.r = 0.0f;
        kTint.a = 0.3f;
        kRefractionTint = kTint;
        (*reinterpret_cast<NiRect<float>*>(CustomViewPort)).m_fMinimumU = 0.0f;
        (*reinterpret_cast<NiRect<float>*>(CustomViewPort)).m_fMaximumU = 1.0f;
        (*reinterpret_cast<NiRect<float>*>(CustomViewPort)).m_fMinimumV = 1.0f;
        (*reinterpret_cast<NiRect<float>*>(CustomViewPort)).m_fMaximumV = 0.0f;
        pEOFDest = 0;
        pSwapTarget = reinterpret_cast<BSRenderedTexture*>(
            DAT_011f91a8->CreateRenderTargetTexture(reinterpret_cast<::NiRenderer*>(DAT_011f4748), 3, 0, 0, 0));
    }
}

// 0x00b8bda0  mov al,[ecx+4]; ret
struct C00b8bda0
{
    char pad00[0x4];
    unsigned char m4;
    unsigned char ImageSpaceEffect_IsActive();
};

// @fnv 0x00b8bda0
// src: COMMUNITY 0x00b8bda0
unsigned char C00b8bda0::ImageSpaceEffect_IsActive()
{
    return m4;
}

// Blends weather values into image-space settings and raises blur, radial blur, depth-of-field and motion-blur strengths to their maxima.
// @fnv 0x00b8ccb0
// pdb: ImageSpaceManager::EndWeatherModifiers | ImageSpaceManager.obj | retail, upstream name already matches, high
// pdb locals: i, fval
void ImageSpaceManager::EndWeatherModifiers()
{
    for (int i = 0; i < 15; i++)
    {
        float afWeatherValues[2];
        afWeatherValues[0] = WeatherParameterData[0].m_afFirstParameterSet[i];
        afWeatherValues[1] = WeatherParameterData[1].m_afFirstParameterSet[i];
        ::AutoMemContext ctx(0x27);
        float val = CurrentParameterData.m_afFirstParameterSet[i];
        for (int j = 0; j < 2; j++)
        {
            float elem = afWeatherValues[j];
            float result = 0.0f;
            switch (j)
            {
            case 0:
                result = elem * val;
                break;
            case 1:
                result = elem + val;
                break;
            }
            val = result;
        }
        float diff = CurrentParameterData.m_afFirstParameterSet[i] - val;
        CurrentParameterData.m_afFirstParameterSet[i] -= diff;
    }

    for (int i = 0; i < 3; i++)
    {
        float afWeatherValues[2];
        afWeatherValues[0] = WeatherParameterData[0].m_afSecondParameterSet[i];
        afWeatherValues[1] = WeatherParameterData[1].m_afSecondParameterSet[i];
        ::AutoMemContext ctx(0x27);
        float val = CurrentParameterData.m_afSecondParameterSet[i];
        for (int j = 0; j < 2; j++)
        {
            float elem = afWeatherValues[j];
            float result = 0.0f;
            switch (j)
            {
            case 0:
                result = elem * val;
                break;
            case 1:
                result = elem + val;
                break;
            }
            val = result;
        }
        float diff = CurrentParameterData.m_afSecondParameterSet[i] - val;
        CurrentParameterData.m_afSecondParameterSet[i] -= diff;
    }

    for (int i = 0; i < 12; i++)
    {
        float afWeatherValues[2];
        afWeatherValues[0] = WeatherParameterData[0].m_afColorAndAlphaParameters[i];
        afWeatherValues[1] = WeatherParameterData[1].m_afColorAndAlphaParameters[i];
        ::AutoMemContext ctx(0x27);
        float val = CurrentParameterData.m_afColorAndAlphaParameters[i];
        for (int j = 0; j < 2; j++)
        {
            float elem = afWeatherValues[j];
            float result = 0.0f;
            switch (j)
            {
            case 0:
                result = elem * val;
                break;
            case 1:
                result = elem + val;
                break;
            }
            val = result;
        }
        float diff = CurrentParameterData.m_afColorAndAlphaParameters[i] - val;
        CurrentParameterData.m_afColorAndAlphaParameters[i] -= diff;
    }

    ApplyTintColorParamModifier(kWeatherTintColor);
    SetFadeColorParamModifier(kWeatherFadeColor);

    float fBlurStrength = fWeatherBlurValue;
    if (fBlurStrength > fHighestBlurValue)
    {
        fHighestBlurValue = fBlurStrength;
    }

    float fWeatherDouble = fWeatherDoubleValue;
    if (fWeatherDouble > fHighestDoubleValue)
    {
        fHighestDoubleValue = fWeatherDouble;
    }

    float fWeatherRadialBlurStrength = fWeatherRadialBlurStrengthValue;
    if (fWeatherRadialBlurStrength > fHighestRadialBlurStrengthValue)
    {
        fHighestRadialBlurStrengthValue = fWeatherRadialBlurStrength;
        fCurrentRadialBlurRampupValue = fWeatherRadialBlurRampupValue;
        fCurrentRadialBlurStartValue = fWeatherRadialBlurStartValue;
        fCurrentRadialBlurRampDownValue = fWeatherRadialBlurRampDownValue;
        fCurrentRadialBlurDownStartValue = fWeatherRadialBlurDownStartValue;
        fCurrentRadialBlurCenter = fWeatherRadialBlurCenter;
    }

    float fDOFStrength = fWeatherDOFStrengthValue;
    float fDOFDistance = fWeatherDOFDistanceValue;
    float fDOFRange = fWeatherDOFRangeValue;
    unsigned int dofMode = fWeatherDOFMode;

    if (fDOFStrength > fHighestDOFStrengthValue)
    {
        fHighestDOFStrengthValue = fDOFStrength;
        bCurrentDOFUseMask = false;
        if (dofMode > 2)
        {
            bCurrentDOFUseMask = true;
            dofMode -= 3;
        }
        fCurrentDOFMode = (ImageSpaceEffectDepthOfField__DepthOfFieldMode)dofMode;
        fCurrentDOFDistanceValue = fDOFDistance;
        fCurrentDOFRangeValue = fDOFRange;
        fCurrentDOFMaskConst = 0.0f;
    }

    float fMotionBlurStrength = fWeatherMotionBlurStrengthValue;
    if (fMotionBlurStrength > fHighestMotionBlurStrengthValue)
    {
        fHighestMotionBlurStrengthValue = fMotionBlurStrength;
    }
}

struct ImageSpaceModifierRampState
{
    void* vtable;
    bool unk04;
    bool bActive;
    bool unk06;
    bool unk07;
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
    float fWaterLevelItem;
    float m_fRampUp;
    float fStart;
    float fRampDown;
    float m_fRampDownStart;
    NiPoint2 m_kCenter;

    void SetParams(float strength, float rampup, float start, float rampDown, float downStart, const NiPoint2& center)
    {
        fWaterLevelItem = strength;
        m_fRampUp = rampup;
        fStart = start;
        fRampDown = rampDown;
        m_fRampDownStart = downStart;
        m_kCenter = center;
    }
};

struct ImageSpaceEffectDepthOfFieldParams
{
    void* vtable;
    bool bIsActive;
    bool bParamsChanged;
    // Remaining ImageSpaceEffect storage, including its five array headers.
    unsigned char effectData[sizeof(ImageSpaceEffect) - sizeof(void*) - 2];
    NiTArray<bool, NiTMallocInterface<bool> > passes;
    float fDistance;
    float fRange;
    float fStrength;
    int eMode;
    float m_fMaskConstant;

    void SetStrength(float strength)
    {
        bParamsChanged = true;
        fStrength = strength;
    }
    void SetDistance(float distance)
    {
        bParamsChanged = true;
        fDistance = distance;
    }
    void SetRange(float range)
    {
        fRange = range;
        bParamsChanged = true;
    }
    void SetMode(int mode)
    {
        if (mode != eMode)
        {
            bParamsChanged = true;
            eMode = mode;
        }
    }
    void DoStandardMask();
    void DoStandard();
};

struct ImageSpaceEffectDepthRadialBlurParams
{
    void* vtable;
    bool bIsActive;
    bool bParamsChanged;
    // Remaining ImageSpaceEffect storage, including its five array headers.
    unsigned char effectData[sizeof(ImageSpaceEffect) - sizeof(void*) - 2];
    int iMode;
    int unk5C;
    int unk60;
    int unk64;
    int unk68;
    float fStrength;
    float fFront;
    float fBack;
    int unk78;
    float fNear;
    float fFar;
    float fDistance;
    int unk88;
    float fRadialStrength;
    float m_fRampUp;
    float fStart;
    int unk98;
    float fRange;

    void SetStrength(float strength)
    {
        bParamsChanged = true;
        fStrength = strength;
    }
    void SetDistance(float dist)
    {
        float r = fRange;
        if (fRange < dist)
        {
            r = dist;
        }
        fDistance = dist;
        bParamsChanged = true;
        fNear = dist - r;
        fFar = dist + r;
    }
    void SetRange(float range)
    {
        bParamsChanged = true;
        fRange = range;
        fNear = fDistance - range;
        fFar = fDistance + range;
    }
    void SetParams(float strength, float rampup, float start)
    {
        fRadialStrength = strength;
        m_fRampUp = rampup;
        fStart = start;
    }
    void SetMode(int mode);
};

#ifndef _WIN64
static_assert(offsetof(ImageSpaceEffectDepthOfFieldParams, bParamsChanged) == 5, "PC dirty flag");
static_assert(offsetof(ImageSpaceEffectDepthOfFieldParams, passes) == 0x58, "PC DOF pass array");
static_assert(offsetof(ImageSpaceEffectDepthOfFieldParams, fDistance) == 0x68, "PC DOF distance");
static_assert(offsetof(ImageSpaceEffectDepthOfFieldParams, m_fMaskConstant) == 0x78, "PC DOF mask");
static_assert(offsetof(ImageSpaceEffectDepthRadialBlurParams, iMode) == 0x58, "PC radial mode");
static_assert(offsetof(ImageSpaceEffectDepthRadialBlurParams, fFront) == 0x70, "PC radial weights");
static_assert(offsetof(ImageSpaceEffectDepthRadialBlurParams, fRange) == 0x9c, "PC radial range");
#endif

// @fnv 0x00b8b210
// src: COMMUNITY 0x00b8b210
void ImageSpaceEffectDepthRadialBlurParams::SetMode(int mode)
{
    if (mode == iMode)
        return;
    bParamsChanged = true;
    iMode = mode;
    fFront = (mode == 1 || mode == 0) ? 1.0f : 0.0f;
    fBack = (mode == 2 || mode == 0) ? 1.0f : 0.0f;
}

// @fnv 0x00b8bc20
// src: COMMUNITY 0x00b8bc20
// pdb: ImageSpaceEffectDepthOfField::DoStandard | ImageSpaceManager.obj | retail, upstream name already matches, high
void ImageSpaceEffectDepthOfFieldParams::DoStandard()
{
    passes.SetAt(0, true);
    passes.SetAt(1, true);
    passes.SetAt(2, true);
    passes.SetAt(3, false);
}

// @fnv 0x00b8bc80
// src: XBOX_RETAIL_PDB 0x00b8bc80 (was COMMUNITY)
// pdb: ImageSpaceEffectDepthOfField::DoStandardMask | ImageSpaceManager.obj | retail, call graph, high
void ImageSpaceEffectDepthOfFieldParams::DoStandardMask()
{
    passes.SetAt(0, true);
    passes.SetAt(1, true);
    passes.SetAt(2, false);
    passes.SetAt(3, true);
}

struct ImageSpaceModifierStrengthState
{
    void* vtable;
    bool unk04;
    bool bActive;
    bool unk06;
    bool unk07;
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
    float fWaterLevelItem;

    void SetStrength(float strength)
    {
        bActive = true;
        fWaterLevelItem = strength;
    }
};


// @fnv 0x00b8d020
// pdb: ImageSpaceManager::EndParamModifiers | ImageSpaceManager.obj | retail, upstream name already matches, high
// pdb locals: pmbeffect, pdofeffect, pdrbeffect, prbeffect
void ImageSpaceManager::EndParamModifiers()
{
    if (kTintColor.a > 0.0f)
    {
        float a = kTintColor.a;
        kTintColor.r /= a;
        kTintColor.g /= a;
        kTintColor.b /= a;
        kTintColor.a /= a;
    }
    float tint = fHighestTintValue;
    kTintColor.a = tint;
    CurrentParameterData.m_afColorAndAlphaParameters[4] = kTintColor.r;
    CurrentParameterData.m_afColorAndAlphaParameters[5] = kTintColor.g;
    CurrentParameterData.m_afColorAndAlphaParameters[6] = kTintColor.b;
    CurrentParameterData.m_afColorAndAlphaParameters[7] = tint;

    if (kFadeColor.a > 0.0f)
    {
        float a = kFadeColor.a;
        kFadeColor.r /= a;
        kFadeColor.g /= a;
        kFadeColor.b /= a;
        kFadeColor.a /= a;
    }
    float fade = fHighestFadeValue;
    kFadeColor.a = fade;
    CurrentParameterData.m_afColorAndAlphaParameters[8] = kFadeColor.r;
    CurrentParameterData.m_afColorAndAlphaParameters[9] = kFadeColor.g;
    CurrentParameterData.m_afColorAndAlphaParameters[10] = kFadeColor.b;
    CurrentParameterData.m_afColorAndAlphaParameters[11] = fade;

    ImageSpaceBlur::doubleVision = fHighestDoubleValue;
    ImageSpaceBlur::amount = fHighestBlurValue;

    ImageSpaceModifierRampState* pRadialBlur =
        (ImageSpaceModifierRampState*)(*reinterpret_cast<NiTPrimitiveArray<ImageSpaceEffect*>*>(pEffectList)).m_pBase[ImageSpaceManager__ImageSpaceEffectEnum_EFFECT_RADIAL_BLUR];
    pRadialBlur->SetParams(fHighestRadialBlurStrengthValue, fCurrentRadialBlurRampupValue, fCurrentRadialBlurStartValue, fCurrentRadialBlurRampDownValue,
                           fCurrentRadialBlurDownStartValue, fCurrentRadialBlurCenter);

    ImageSpaceEffectDepthOfFieldParams* pDOF =
        (ImageSpaceEffectDepthOfFieldParams*)
            (*reinterpret_cast<NiTPrimitiveArray<ImageSpaceEffect*>*>(pEffectList)).m_pBase[ImageSpaceManager__ImageSpaceEffectEnum_EFFECT_DEPTH_OF_FIELD];
    pDOF->SetStrength(fHighestDOFStrengthValue);
    pDOF->SetDistance(fCurrentDOFDistanceValue);
    pDOF->SetRange(fCurrentDOFRangeValue);
    pDOF->m_fMaskConstant = fCurrentDOFMaskConst;
    pDOF->SetMode(fCurrentDOFMode);
    if (bCurrentDOFUseMask)
    {
        pDOF->DoStandardMask();
    }
    else
    {
        pDOF->DoStandard();
    }

    ImageSpaceEffectDepthRadialBlurParams* pDepthRadialBlur =
        (ImageSpaceEffectDepthRadialBlurParams*)
            (*reinterpret_cast<NiTPrimitiveArray<ImageSpaceEffect*>*>(pEffectList)).m_pBase[ImageSpaceManager__ImageSpaceEffectEnum_EFFECT_DEPTH_RADIAL_BLUR];
    pDepthRadialBlur->SetStrength(fHighestDepthRadialBlurStrengthValue);
    pDepthRadialBlur->SetDistance(fCurrentDepthRadialBlurDistance);
    pDepthRadialBlur->SetRange(fCurrentDepthRadialBlurRange);
    pDepthRadialBlur->SetMode(fCurrentDepthRadialBlurMode);
    pDepthRadialBlur->SetParams(fHighestDepthRadialBlurStrengthValue, fCurrentDepthRadialBlurRampupValue, fCurrentDepthRadialBlurStartValue);

    ImageSpaceModifierStrengthState* pMotionBlur =
        (ImageSpaceModifierStrengthState*)
            (*reinterpret_cast<NiTPrimitiveArray<ImageSpaceEffect*>*>(pEffectList)).m_pBase[ImageSpaceManager__ImageSpaceEffectEnum_EFFECT_MOTION_BLUR];
    pMotionBlur->SetStrength(fHighestMotionBlurStrengthValue);
}

#include <math.h>
using ::sqrt;
using ::fabs;

extern "C" void* __cdecl memmove(void*, const void*, unsigned);

struct Vec2
{
    float x, y;
    Vec2(float a, float b) : x(a), y(b)
    {}
    Vec2 operator-(const Vec2& b) const
    {
        return Vec2(x - b.x, y - b.y);
    }
    Vec2& operator-=(const Vec2& b)
    {
        x -= b.x;
        y -= b.y;
        return *this;
    }
    float Length() const
    {
        return sqrt(x * x + y * y);
    }
};
struct Matrix
{
    float m[4][4];
};
extern ::NiCamera* DAT_011f9684;
// Transforms a 3D position with the camera matrix, maps it through the viewport, and computes a capped radius from the input r offset.
// @fnv 0x00b59d30
// src: COMMUNITY 0x00b59d30
// pdb: ImageSpaceEffectRadialBlur::GetBoundParams | ImageSpaceEffectRadialBlur.obj | retail, upstream name already matches, high
// pdb params: aBound, aCenter, afStartBias
// pdb locals: m_aafWorldToCam, buseedge, fInvW, apCamera, kPt, fBy, fBx, fW, m_kPort, center, between, fW2, fBx2, kcenter, fBy2, kfar
NiPoint2* ImageSpaceEffectRadialBlur_GetBoundParams(::Vec4* aBound, NiPoint2* aCenter, float* afStartBias)
{
    ::NiCamera* camera = DAT_011f9684;
    ::NiPoint3 position = *(::NiPoint3*)aBound;
    NiRect<float> vViewport = camera->m_kPort;
    bool bBehindCamera = false;
    Matrix matrix;
    memmove(&matrix, &camera->m_aafWorldToCam, sizeof(matrix));
    float w = position.x * matrix.m[3][0] + position.y * matrix.m[3][1] + position.z * matrix.m[3][2] + matrix.m[3][3];
    if (w < 0.0f)
        bBehindCamera = true;
    w = fabs(w);
    float fInvW = 1.0f / w;
    float x = position.x * matrix.m[0][0] + position.y * matrix.m[0][1] + position.z * matrix.m[0][2] + matrix.m[0][3];
    x *= fInvW;
    float y = position.x * matrix.m[1][0] + position.y * matrix.m[1][1] + position.z * matrix.m[1][2] + matrix.m[1][3];
    y *= fInvW;
    if ((x >= -1.0f && x <= 1.0f && y >= -1.0f && y <= 1.0f) || !bBehindCamera)
    {
        position.z += aBound->w;
        float newW =
            position.x * matrix.m[3][0] + position.y * matrix.m[3][1] + position.z * matrix.m[3][2] + matrix.m[3][3];
        Vec2 vInitial(x, 1.0f - y);
        float nextX =
            position.x * matrix.m[0][0] + position.y * matrix.m[0][1] + position.z * matrix.m[0][2] + matrix.m[0][3];
        nextX /= newW;
        float nextY =
            position.x * matrix.m[1][0] + position.y * matrix.m[1][1] + position.z * matrix.m[1][2] + matrix.m[1][3];
        nextY /= newW;
        Vec2 vNext(nextX, 1.0f - nextY);
        Vec2 vDifference = vInitial;
        vDifference -= vNext;
        float size = vDifference.Length();
        size = size * 0.5;
        *afStartBias = size;
        if (*afStartBias > 0.5f)
            *afStartBias = 0.5f;
    }
    else
    {
        *afStartBias = 0.3f;
    }
    position.x = (vViewport.m_fMaximumU - vViewport.m_fMinimumU) * 0.5 * x;
    NiPoint2 result;
    result.x = position.x + (vViewport.m_fMaximumU + vViewport.m_fMinimumU) * 0.5;
    position.x = (vViewport.m_fMinimumV - vViewport.m_fMaximumV) * 0.5 * y;
    result.y = position.x + (vViewport.m_fMinimumV + vViewport.m_fMaximumV) * 0.5;
    result.y = 1.0f - result.y;
    if (result.x > 1.0f)
        result.x = 1.0f;
    else if (result.x < 0.0f)
        result.x = 0.0f;
    if (result.y > 1.0f)
        result.y = 1.0f;
    else if (result.y < 0.0f)
        result.y = 0.0f;
    if (bBehindCamera)
    {
        if (result.x <= 0.0f)
            result.x = 0.0f;
        else if (result.x > 0.0f)
            result.x = 1.0f;
    }
    *aCenter = result;
    return aCenter;
}

void __cdecl ImageSpaceEffectRadialBlur_GetBoundParams(int aBound, int* aCenter, float* afStartBias);
// Projects the bound and applies its projected radius to the radial-blur start and down-start.
// The original reuses the bound argument slot for the radius output.
// @fnv 0x00b8b760
// src: XBOX_PDB 0x00b8b760
// pdb: ImageSpaceManager::ApplyRadialBlurParamModifier | ImageSpaceManager.obj | retail, upstream name already matches, high
// pdb params: afStrength, afRampup, afStart, afRampDown, afDownStart, aBound
// pdb locals: fstartbias, center
void ImageSpaceManager::ApplyRadialBlurParamModifier(float afStrength, float afRampup, float afStart, float afRampDown, float afDownStart, const NiBound& aBound)
{
    int local[2];
    ImageSpaceEffectRadialBlur_GetBoundParams(reinterpret_cast<int>(&aBound), local, &afDownStart + 1);
    SetRadialBlurParameters(afStrength, afRampup, *(&afDownStart + 1) + afStart, afRampDown, *(&afDownStart + 1) + afDownStart,
                            *reinterpret_cast<const NiPoint2*>(local));
}

// Computes the distance from the camera world position and passes it as both depth-of-field bounds.
// @fnv 0x00b8b8d0
// pdb: ImageSpaceManager::ApplyDepthOfFieldParamModifier | ImageSpaceManager.obj | debug, object-file gap fill, medium
// pdb params: afStrength, auiMode, afMaskConst, aBound
// pdb locals: lookat, fdistance, frange, apCamera, eye
void ImageSpaceManager::SetDistanceEffect(float strength, unsigned int mode, float duration, const NiBound& bound)
{
    const ::NiPoint3 delta = bound.m_kCenter - BSShaderCamera::current->m_kWorld.m_Translate;
    const float distance = delta.ComputeMagnitude();
    SetDepthOfFieldParameters(strength, mode, duration, distance, distance);
}

namespace fnv_00b8bb70 {

// Computes the distance between the camera position and a given point, storing the result in both elements of the output array.
// @fnv 0x00b8bb70
// src: COMMUNITY 0x00b8bb70
void __stdcall ImageSpaceManager_GetDepthOfFieldParamsFromPoint(::NiPoint3* apPoint, float* out)
{
    // 00B8BB70 rounds the three differences and the sum, not the individual squares.
    const ::NiPoint3 delta = *apPoint - BSShaderCamera::current->m_kWorld.m_Translate;
    const float distance = delta.ComputeMagnitude();
    out[0] = distance;
    out[1] = distance;
}
}  // namespace fnv_00b8bb70


// The PC brackets the parameter blend with allocation context 0x27.
// @fnv 0x00b8cb30
// src: COMMUNITY 0x00b8cb30
// pdb: ImageSpaceManager::ShutdownGeometry | ImageSpaceManager.obj | retail, object-file run extension, low
void ImageSpaceManager::ApplyParamModifier_00b8cb30(int mode, int aiIndex, float* apValues, float afWeight)
{
    ::AutoMemContext context(0x27);

    float* p = 0;
    switch (mode)
    {
    case 0:
        p = (float*)((char*)this + aiIndex * 4 + 0x50);
        break;
    case 1:
        p = (float*)((char*)this + aiIndex * 4 + 0x14);
        break;
    case 3:
        p = (float*)((char*)this + aiIndex * 4 + 0x78);
        break;
    }

    float fValue = *p;
    float fAccum = 0.0f;
    float t = fAccum;
    for (int i = 0; i < 2; i++)
    {
        float a = apValues[i];
        t = fAccum;
        switch (i)
        {
        case 0:
            t = a * fValue;
            break;
        case 1:
            t = a + fValue;
            break;
        }
        fValue = t;
    }

    *p = *p - (float)(*p - t) * afWeight;
}

// @fnv 0x00b8bd80
// Secondary table 010affa0, slot zero: recover the owning shader and
// forward the deleting-destructor flags, not a parameterless virtual call.
void* ScanlineShaderSecondary::Destroy(unsigned int flags)
{
    auto* owner = reinterpret_cast<FUN_00b8bce0*>(
        reinterpret_cast<char*>(this) - offsetof(FUN_00b8bce0, secondary));
    return owner->FUN_00b8bd50(flags);
}

namespace fnv_00b8bfd0 {
// Adjustor thunk: sub ecx,0x6c; jmp <base implementation>
// PrimaryBase = vptr + 26 int fields = 4 + 104 = 0x6c bytes.
struct PrimaryBase
{
    virtual void FUN_00b8bfd0();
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
    int unk60;
    int unk64;
    int unk68;
};

struct SecondaryBase
{
    virtual void FUN_00b8bfd0();
};

struct Derived : PrimaryBase, SecondaryBase
{
    Derived();
// @fnv 0x00b8bfd0
    virtual void FUN_00b8bfd0();
};

Derived::Derived()
{}
}  // namespace fnv_00b8bfd0


// The index overload establishes the allocation context before looking up the effect.
// @fnv 0x00b97550
void ImageSpaceManager::RenderEffect(int index, GraphicsRenderer* renderer, BSRenderedTexture* source,
                                     BSRenderedTexture* destination, ImageSpaceEffectParam* params, bool endFrame)
{
    AutoMemContext context(0x27);
    auto* effects = reinterpret_cast<NiTPrimitiveArray<ImageSpaceEffect*>*>(pEffectList);
    RenderWithTextures(effects->m_pBase[index], renderer, source, destination, params, endFrame);
}


// Creates NiScreenElements, sets rectangle bounds and data using a1 and a2, then assigns the elements to a3.
// @fnv 0x00b8c3b0
// src: XBOX_RETAIL_PDB 0x00b8c3b0
// pdb: ImageSpaceManager::CreatePartialScreenGeometry | ImageSpaceManager.obj | retail, unique string literal, high
// pdb params: afWidthRatio, afHeightRatio, aspScreenElement
// pdb locals: u1, v0, UpdateData, tempMemContext, spPartialScreenTriShapeData, v1, u0, y, h, w
void ImageSpaceManager::CreatePartialScreenGeometry(float afWidthRatio, float afHeightRatio,
                                                 void* aspScreenElement)
{
    NiPointer<NiScreenElements>& apScreenElements = *static_cast<NiPointer<NiScreenElements>*>(aspScreenElement);
    ::AutoMemContext memContext(0x27);
    NiPointer<NiScreenElementsData> spScreenData(new NiScreenElementsData(false, false, 1, 1, 1, 4, 1, 2, 1));
    (*reinterpret_cast<NiPointer<NiScreenElements>*>(spPartialScreenTriShape)) = new NiScreenElements(spScreenData);
    float width = afWidthRatio * 2.0f;
    float height = afHeightRatio * -2.0;
    (*reinterpret_cast<NiPointer<NiScreenElements>*>(spPartialScreenTriShape))->GetData()->Insert(4, 0, 0);
    (*reinterpret_cast<NiPointer<NiScreenElements>*>(spPartialScreenTriShape))->GetData()->SetRectangleBounds(0, DAT_01012054, 1.0f, width, height);
    (*reinterpret_cast<NiPointer<NiScreenElements>*>(spPartialScreenTriShape))->GetData()->NiScreenElementsData_UpdateBound();
    (*reinterpret_cast<NiPointer<NiScreenElements>*>(spPartialScreenTriShape))->GetData()->FUN_00a88130(0, 0, 0.0f, 0.0f, afWidthRatio, afHeightRatio);
    (*reinterpret_cast<NiPointer<NiScreenElements>*>(spPartialScreenTriShape))->NiAVObject::UpdateProperties();
    NiUpdateData updateData(0.0f);
    (*reinterpret_cast<NiPointer<NiScreenElements>*>(spPartialScreenTriShape))->NiAVObject::Update(updateData);
    (*reinterpret_cast<NiPointer<NiScreenElements>*>(spPartialScreenTriShape))->NiAVObject::SetName(::NiFixedString("Interface Effect Partial Screen Trishape"));
    apScreenElements = (*reinterpret_cast<NiPointer<NiScreenElements>*>(spPartialScreenTriShape));
}


