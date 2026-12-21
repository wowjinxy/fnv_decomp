#include "layout_support.h"
#include "../../include/NiPointer.h"
#include "../../include/ImageSpaceModifierInstanceForm.h"
#include "../../include/TES.h"
#include "../../include/TESSound.h"
#include "../../include/BSSoundHandle.h"
#include "../../include/ImageSpaceModifierInstanceDRB.h"
#include "../../include/ImageSpaceModifierInstanceDOF.h"
#include "../../include/ImageSpaceManager.h"
#include "../../include/BSAudioManager.h"
#include "../../include/BSAudio.h"
#include "../../include/ImageSpaceModifierInstance.h"
#include "../../include/ImageSpaceModifierInstanceRB.h"
#include "../../include/ImageSpaceModifierInstanceTemp.h"
#include "../../include/NiColorInterpolator.h"
#include "../../include/NiFloatInterpolator.h"
#include "../../include/NiInterpolator.h"
#include "../../include/NiKeyBasedInterpolator.h"
#include "../../include/TESImageSpaceModifier.h"
#include "../../include/GO.h"


#include "../../include/BSFormat.h"

#ifndef _WIN64
static_assert(sizeof(ImageSpaceModifierInstance) == 0x1c, "PC modifier");
static_assert(sizeof(ImageSpaceModifierInstanceForm) == 0x30, "PC form modifier");
static_assert(sizeof(ImageSpaceModifierInstanceTemp) == 0x20, "PC temporary modifier");
static_assert(sizeof(ImageSpaceModifierInstanceDOF) == 0x30, "PC depth of field");
static_assert(sizeof(ImageSpaceModifierInstanceRB) == 0x38, "PC radial blur");
static_assert(sizeof(ImageSpaceModifierInstanceDRB) == 0x44, "PC depth radial blur");
#endif
#include "../../include/BSSimpleList.h"
extern TES* g_TES;
extern float DAT_0102d270;
#include "../../include/ImageSpaceModifierState.h"

// These callers use the original sound-handle return ABI and omit Play's flag.
// Cast the shared declarations to the call signatures emitted by this unit.
typedef BSSoundHandle (BSAudio::*SoundHandleByFormID)(unsigned int, unsigned int, bool);
typedef bool (BSSoundHandle::*SoundHandlePlay)();

// Returns whether the referenced image space modifier is expired, or false when no modifier is set.
// @fnv 0x005297b0
// pdb: ImageSpaceModifierInstanceForm::IsExpired | ImageSpaceModifierInstance.obj | debug, upstream name already matches, high
bool ImageSpaceModifierInstanceForm::IsExpired()
{
    if (pImageSpaceMod)
        return pImageSpaceMod->IsExpired(fStartTime);
    else
        return false;
}

// @fnv 0x005297e0
// pdb: ImageSpaceModifierInstanceForm::Apply | ImageSpaceModifierInstance.obj | debug, upstream name already matches, high
// pdb locals: fcurrentTime, fpercent
void ImageSpaceModifierInstanceForm::Apply()
{
    if (fStrength > 0.0 || fLastStrength > 0.0)
    {
        if (pImageSpaceMod)
        {
            if (fStartTime < -10000.0)
                fStartTime = ImageSpaceModifierInstance::GetTime();
            if (pLastImageSpaceMod)
            {
                float afTime = ImageSpaceModifierInstance::GetTime();
                float afBlendWeight = (afTime - fStartTime) / fTransitionTime;
                if (afBlendWeight < 1.0)
                {
                    TESImageSpaceModifier::BlendModifiers(afBlendWeight, pLastImageSpaceMod,
                                                          pImageSpaceMod, fLastStrength,
                                                          fStrength, spLastTarget, spTarget);
                }
                else
                {
                    pLastImageSpaceMod = NULL;
                    fLastStrength = 0.0f;
                    if (bIsWeather)
                        pImageSpaceMod->EvaluateInterpolators(fStartTime, fStrength);
                    else
                        pImageSpaceMod->Apply(fStartTime, fStrength, spTarget);
                }
            }
            else
            {
                if (bIsWeather)
                    pImageSpaceMod->EvaluateInterpolators(fStartTime, fStrength);
                else
                    pImageSpaceMod->Apply(fStartTime, fStrength, spTarget);
            }
        }
    }
}

// @fnv 0x0052a920
// pdb: ImageSpaceModifierInstanceTemp::IsExpired | ImageSpaceModifierInstance.obj | debug, upstream name already matches, high
// pdb locals: bexpired
bool ImageSpaceModifierInstanceTemp::IsExpired()
{
    bool bExpired = false;
    if (fDuration != 0.0)
        bExpired = ((ImageSpaceModifierInstance::GetTime() - fStartTime) > fDuration) ? 1 : 0;
    return bExpired;
}

// Creates an ImageSpaceModifierInstanceForm for the given modifier, appends it to a list, plays its intro sound, and returns the instance.
// @fnv 0x005299a0
// pdb: ImageSpaceModifierInstanceForm::Trigger | ImageSpaceModifierInstance.obj | retail, upstream name already matches, high
// pdb params: apMod, afStrength, apTarget
// pdb locals: pmod
ImageSpaceModifierInstanceForm* ImageSpaceModifierInstanceForm::Trigger(TESImageSpaceModifier* apMod, float afStrength,
                                                                        NiAVObject* apTarget)
{
    ImageSpaceModifierInstanceForm* instance = NULL;
    if (apMod)
    {
        instance = new ImageSpaceModifierInstanceForm(apMod, DAT_0102d270, afStrength, apTarget);
        g_TES->GetActiveImageSpaceModifierList()->AddTail(instance);
        if (apMod->GetIntroSound())
            ((BSAudio::QInstance()->*reinterpret_cast<SoundHandleByFormID>(static_cast<BSSoundHandle (BSAudio::*)(unsigned int, unsigned int, bool)>(&BSAudio::GetSoundHandleByFormID)))(
                apMod->GetIntroSound()->GetFormID(), 0x200000, false).*reinterpret_cast<SoundHandlePlay>(&BSSoundHandle::Play))();
    }
    return instance;
}


FNV_STATIC_ASSERT(sizeof(ImageSpaceModifierInstanceDRB) == 68);
FNV_STATIC_ASSERT(offsetof(ImageSpaceModifierInstanceDRB, m_fRampUp) == 32);
FNV_STATIC_ASSERT(offsetof(ImageSpaceModifierInstanceDRB, fStart) == 36);
FNV_STATIC_ASSERT(offsetof(ImageSpaceModifierInstanceDRB, m_fRampDown) == 40);
FNV_STATIC_ASSERT(offsetof(ImageSpaceModifierInstanceDRB, m_fRampDownStart) == 44);
FNV_STATIC_ASSERT(offsetof(ImageSpaceModifierInstanceDRB, Center) == 48);
FNV_STATIC_ASSERT(offsetof(ImageSpaceModifierInstanceDRB, fDistance) == 56);
FNV_STATIC_ASSERT(offsetof(ImageSpaceModifierInstanceDRB, fImpulseRadiusSquared) == 60);
FNV_STATIC_ASSERT(offsetof(ImageSpaceModifierInstanceDRB, Mode) == 64);
FNV_STATIC_ASSERT(sizeof(ImageSpaceModifierInstanceDOF) == 48);
FNV_STATIC_ASSERT(offsetof(ImageSpaceModifierInstanceDOF, fDistance) == 32);
FNV_STATIC_ASSERT(offsetof(ImageSpaceModifierInstanceDOF, fImpulseRadiusSquared) == 36);
FNV_STATIC_ASSERT(offsetof(ImageSpaceModifierInstanceDOF, m_fMaskConstant) == 40);
FNV_STATIC_ASSERT(offsetof(ImageSpaceModifierInstanceDOF, Mode) == 44);

// @fnv 0x0052a670
// pdb: ImageSpaceModifierInstanceDRB::Apply | ImageSpaceModifierInstance.obj | retail, upstream name already matches, high
// pdb locals: pmanager
void ImageSpaceModifierInstanceDRB::Apply()
{
    if (fStrength > 0.0)
    {
        if (fStartTime < -10000.0)
            fStartTime = ImageSpaceModifierInstance::GetTime();
        ImageSpaceManager* manager = ImageSpaceManager::BSShaderManager_GetImageSpaceManager();
        if (spTarget)
        {
            ((NiAVObject*)spTarget)->UpdateWorldBound();
            manager->ApplyDepthOfFieldModifier(fStrength, Mode, m_fRampUp, fStart,
                                               ((NiAVObject*)spTarget)->GetBoundingVolume());
        }
        else
            manager->SetIfHigherPriority(fStrength, Mode, fDistance, fImpulseRadiusSquared, m_fRampUp, fStart, Center);
    }
}

// @fnv 0x0052a060
// pdb: ImageSpaceModifierInstanceDOF::Apply | ImageSpaceModifierInstance.obj | retail, upstream name already matches, high
// pdb locals: pmanager
void ImageSpaceModifierInstanceDOF::Apply()
{
    if (fStrength > 0.0)
    {
        if (fStartTime < -10000.0)
            fStartTime = ImageSpaceModifierInstance::GetTime();
        ImageSpaceManager* manager = ImageSpaceManager::BSShaderManager_GetImageSpaceManager();
        if (spTarget)
        {
            ((NiAVObject*)spTarget)->UpdateWorldBound();
            manager->SetDistanceEffect(fStrength, Mode, m_fMaskConstant,
                                       ((NiAVObject*)spTarget)->GetBoundingVolume());
        }
        else
            manager->SetDepthOfFieldParameters(fStrength, Mode, m_fMaskConstant, fDistance, fImpulseRadiusSquared);
    }
}

extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(volatile long* value);
inline unsigned int NiAtomicIncrement(unsigned int& value)
{
    return InterlockedIncrement(reinterpret_cast<volatile long*>(&value));
}
inline void NiRefObject::IncRefCount()
{
    NiAtomicIncrement(m_uiRefCount);
}
// @fnv 0x00529c90
// pdb: ImageSpaceModifierInstanceForm::Stop | ImageSpaceModifierInstance.obj | retail, upstream name already matches, high
// pdb params: apMod
// pdb locals: pkList, bHasPlayed, pinstance
void ImageSpaceModifierInstanceForm::Stop(TESImageSpaceModifier* apMod)
{
    if (!apMod)
        return;
    bool playedSound = false;
    BSSimpleList<NiPointer<ImageSpaceModifierInstance> >* node = g_TES->GetActiveImageSpaceModifierList();
    while (node)
    {
        ImageSpaceModifierInstance* instance = node->GetItem();
        if (instance && instance->GetInstanceForm() && instance->GetInstanceForm()->GetImageSpaceMod() == apMod)
        {
            node->Remove(instance);
            if (apMod->GetOutroSound() && !playedSound)
            {
                playedSound = true;
                ((BSAudio::QInstance()->*reinterpret_cast<SoundHandleByFormID>(static_cast<BSSoundHandle (BSAudio::*)(unsigned int, unsigned int, bool)>(&BSAudio::GetSoundHandleByFormID)))(
                    apMod->GetOutroSound()->GetFormID(), 0x200000, false).*reinterpret_cast<SoundHandlePlay>(&BSSoundHandle::Play))();
            }
        }
        else
            node = node->GetNext();
    }
}

// Creates a new ImageSpaceModifierInstanceDRB with the given parameters, appends it to the image space modifier list, and returns it.
// @fnv 0x0052a780
// pdb: ImageSpaceModifierInstanceDRB::Trigger | ImageSpaceModifierInstance.obj | retail, upstream name already matches, high
// pdb params: afDistance, afRange, aMode, afStrength, afRampup, afStart, afRampdown, afDownStart, aCenter, afDuration
// pdb locals: pinstance
ImageSpaceModifierInstanceDRB* ImageSpaceModifierInstanceDRB::Trigger(float afDistance, float afRange,
                                                                      DepthOfFieldMode aMode, float afStrength,
                                                                      float afRampup, float afStart, float afRampdown,
                                                                      float afDownStart, const NiPoint2& aCenter,
                                                                      float afDuration)
{
    ImageSpaceModifierInstanceDRB* instance = new ImageSpaceModifierInstanceDRB(
        afStrength, DAT_0102d270, NULL, afDuration, aMode, afDistance, afRange, afRampup, afStart, afRampdown, afDownStart, aCenter);
    g_TES->GetActiveImageSpaceModifierList()->AddTail(instance);
    return instance;
}

// Allocates an ImageSpaceModifierInstanceDOF with the given parameters, appends it to the modifier list, and returns it.
// @fnv 0x0052a150
ImageSpaceModifierInstanceDOF* ImageSpaceModifierInstanceDOF::CreateAndRegister(float distance, float range,
                                                                                DepthOfFieldMode mode, float strength,
                                                                                float mask, float duration)
{
    ImageSpaceModifierInstanceDOF* instance =
        new ImageSpaceModifierInstanceDOF(strength, DAT_0102d270, mode, distance, range, mask, NULL, duration);
    g_TES->GetActiveImageSpaceModifierList()->AddTail(instance);
    return instance;
}

// Constructs a depth-of-field modifier instance, initializing the base temp instance and storing ramp, center, distance, range and mode values.
// @fnv 0x0052a590
// pdb: ImageSpaceModifierInstanceDRB::ImageSpaceModifierInstanceDRB | ImageSpaceModifierInstance.obj | retail, upstream name already matches, high
// pdb params: afStrength, afStartTime, apTarget, afDuration, aMode, afDistance, afRange, afRampup, afStart, afRampdown, afDownStart, aCenter
ImageSpaceModifierInstanceDRB::ImageSpaceModifierInstanceDRB(float afStrength, float afStartTime, NiAVObject* apTarget,
                                                             float afDuration, DepthOfFieldMode aMode, float afDistance,
                                                             float afRange, float afRampup, float afStart, float afRampdown,
                                                             float afDownStart, const NiPoint2& aCenter)
    : ImageSpaceModifierInstanceTemp(afStartTime, afStrength, apTarget, afDuration),
      m_fRampUp(afRampup), fStart(afStart), m_fRampDown(afRampdown), m_fRampDownStart(afDownStart), Center(aCenter)
{
    fDistance = afDistance;
    fImpulseRadiusSquared = afRange;
    Mode = aMode;
}

// Constructs a DOF modifier instance: forwards startTime, strength, target and duration to the temp base, then stores distance, range, mask and mode.
// @fnv 0x00529fb0
// pdb: ImageSpaceModifierInstanceDOF::ImageSpaceModifierInstanceDOF | ImageSpaceModifierInstance.obj | retail, upstream name already matches, high
// pdb params: afStrength, afStartTime, aMode, afDistance, afRange, afMaskConst, apTarget, afDuration
ImageSpaceModifierInstanceDOF::ImageSpaceModifierInstanceDOF(float afStrength, float afStartTime, DepthOfFieldMode aMode,
                                                             float afDistance, float afRange, float afMaskConst,
                                                             NiAVObject* apTarget, float afDuration)
    : ImageSpaceModifierInstanceTemp(afStartTime, afStrength, apTarget, afDuration)
{
    fDistance = afDistance;
    fImpulseRadiusSquared = afRange;
    m_fMaskConstant = afMaskConst;
    Mode = aMode;
}

// Constructs a temporary image space modifier instance, forwarding strength, start time and target to the base and storing the duration.
// @fnv 0x0052a8b0
// pdb: ImageSpaceModifierInstanceTemp::ImageSpaceModifierInstanceTemp | ImageSpaceModifierInstance.obj | debug, upstream name already matches, high
// pdb params: afStartTime, afStrength, apTarget, afDuration
ImageSpaceModifierInstanceTemp::ImageSpaceModifierInstanceTemp(float afStartTime, float afStrength, NiAVObject* apTarget,
                                                               float afDuration)
    : ImageSpaceModifierInstance(afStrength, afStartTime, apTarget)
{
    fDuration = afDuration;
}

// @fnv 0x0052a650
ImageSpaceModifierInstanceDOF::~ImageSpaceModifierInstanceDOF() = default;

// @fnv 0x0052a040
// pdb: ImageSpaceModifierInstanceTemp::~ImageSpaceModifierInstanceTemp | ImageSpaceModifierInstance.obj | debug, call graph, medium
ImageSpaceModifierInstanceTemp::~ImageSpaceModifierInstanceTemp() = default;

// @fnv 0x00529990
float ImageSpaceModifierInstance::GetTime()
{
    return ImageSpaceModifierState::currentTime;
}

// Explicit readable equivalent of the compiler's scalar deleting destructor.
// Destructs the ImageSpaceModifierInstanceDOF and, if flags bit 0 is set, frees its memory via operator delete, returning this.
// @fnv 0x0052a010
// pdb: ImageSpaceModifierInstanceDOF::`scalar deleting destructor' | ImageSpaceModifierInstance.obj | retail, vtable slot, high
void* ImageSpaceModifierInstanceDOF::ScalarDeletingDestructor(unsigned int flags)
{
    this->ImageSpaceModifierInstanceDOF::~ImageSpaceModifierInstanceDOF();
    if (flags & 1)
        NiMemObject::operator delete(this, sizeof(*this));
    return this;
}

// Walks the image space modifier instance list from g_TES and removes every entry matching apInstance.
// @fnv 0x005293f0
// src: XBOX_PDB 0x005293f0
// pdb: ImageSpaceModifierInstance::Stop | ImageSpaceModifierInstance.obj | retail, upstream name already matches, high
// pdb params: apInstance
// pdb locals: pkList, pinstance
void __cdecl ImageSpaceModifierInstance_Stop(ImageSpaceModifierInstance* apInstance)
{
    BSSimpleList<NiPointer<ImageSpaceModifierInstance> >* pkList = g_TES->GetActiveImageSpaceModifierList();
    while (pkList)
    {
        ImageSpaceModifierInstance* pinstance = pkList->GetItem();
        if (pinstance == apInstance)
        {
            pkList->Remove(pinstance);
        }
        else
        {
            pkList = pkList->GetNext();
        }
    }
}


// @fnv 0x00529660
// pdb: ImageSpaceModifierInstanceForm::`scalar deleting destructor' | ImageSpaceModifierInstance.obj | retail, vtable slot, high
void* ImageSpaceModifierInstanceForm::Destroy(unsigned int flags)
{
    this->ImageSpaceModifierInstanceForm::~ImageSpaceModifierInstanceForm();
    if (flags & 1)
        NiMemObject::operator delete(this, sizeof(*this));
    return this;
}


// Destructor that clears the NiPointer member by assigning null to it.
// @fnv 0x00529690
// pdb: ImageSpaceModifierInstanceForm::~ImageSpaceModifierInstanceForm | ImageSpaceModifierInstance.obj | retail, upstream name already matches, high
ImageSpaceModifierInstanceForm::~ImageSpaceModifierInstanceForm()
{
    spLastTarget = 0;
}

// @fnv 0x00529540
// pdb: ImageSpaceModifierInstance::ImageSpaceModifierInstance | ImageSpaceModifierInstance.obj | retail, upstream name already matches, high
// pdb params: afStrength, afStartTime, apTarget
ImageSpaceModifierInstance::ImageSpaceModifierInstance(float afStrength, float afStartTime, NiAVObject* apTarget)
    : fStrength(afStrength), spTarget(apTarget)
{
    fStartTime = afStartTime;
}

// @fnv 0x005295c0
// pdb: ImageSpaceModifierInstance::~ImageSpaceModifierInstance | ImageSpaceModifierInstance.obj | retail, call graph (shared callers), high
ImageSpaceModifierInstance::~ImageSpaceModifierInstance()
{
    spTarget = nullptr;
}

struct InstanceDeleteFlags { unsigned int value; };

extern "C" const char* const g_011f36dc_arg1;

// @fnv 0x00529530
const char* const* __fastcall GetInstanceArg1Ptr(ImageSpaceModifierInstance*)
{
    return &g_011f36dc_arg1;
}

// Calls Destruct on this instance and, when flags has bit 0 set, frees it with the sized deallocator; returns this.
// @fnv 0x00529630
// pdb: ImageSpaceModifierInstance::`scalar deleting destructor' | ImageSpaceModifierInstance.obj | retail, vtable slot, high
ImageSpaceModifierInstance* __fastcall DeleteImageSpaceModifierInstance(ImageSpaceModifierInstance* self, InstanceDeleteFlags flags)
{
    self->ImageSpaceModifierInstance::~ImageSpaceModifierInstance();
    if (flags.value & 1)
        NiMemObject::operator delete(self, sizeof(*self));
    return self;
}

namespace fnv_0052a620 {

// Destroys the object's members and, when flags has bit 0 set, frees the 0x44-byte object; returns this.
// @fnv 0x0052a620
// pdb: ImageSpaceModifierInstanceDRB::`scalar deleting destructor' | ImageSpaceModifierInstance.obj | retail, vtable slot, high
void* __fastcall DeleteImageSpaceModifierInstanceDRB(ImageSpaceModifierInstanceDRB* self, InstanceDeleteFlags flags)
{
    self->ImageSpaceModifierInstanceDRB::~ImageSpaceModifierInstanceDRB();
    if (flags.value & 1)
        NiMemObject::operator delete(self, sizeof(*self));
    return self;
}
}  // namespace fnv_0052a620

namespace fnv_0052a8f0 {

// Calls Destruct on the object, then frees it with the sized deallocator when flags has bit 0 set, and returns the object pointer.
// @fnv 0x0052a8f0
// pdb: ImageSpaceModifierInstanceTemp::`scalar deleting destructor' | ImageSpaceModifierInstance.obj | debug, vtable slot, medium
void* __fastcall DeleteImageSpaceModifierInstanceTemp(ImageSpaceModifierInstanceTemp* self, InstanceDeleteFlags flags)
{
    self->ImageSpaceModifierInstanceTemp::~ImageSpaceModifierInstanceTemp();
    if (flags.value & 1)
        NiMemObject::operator delete(self, sizeof(*self));
    return self;
}
}  // namespace fnv_0052a8f0

// @fnv 0x0052a240
// pdb: ImageSpaceModifierInstanceDOF::PrintInfo | ImageSpaceModifierInstance.obj | retail, string-set bridge, high
// pdb params: apBuffer
void ImageSpaceModifierInstanceDOF::PrintInfo(char* apBuffer)
{
    BSsprintf(apBuffer, 0x800, "  DOF  Distance: %f  Range: %f  Str: %f", fDistance, fImpulseRadiusSquared, fStrength);
}

// @fnv 0x0052a880
// pdb: ImageSpaceModifierInstanceDRB::PrintInfo | ImageSpaceModifierInstance.obj | debug, unique string literal, high
// pdb params: apBuffer
void ImageSpaceModifierInstanceDRB::PrintInfo(char* apBuffer)
{
    BSsprintf(apBuffer, 0x800, "  Depth Radial Blur");
}

// @fnv 0x00529ea0
bool TESImageSpaceModifier::GetAnimatable()
{
    return Data.m_bOverride;
}

// @fnv 0x0052a530
// pdb: ImageSpaceModifierInstanceRB::PrintInfo | ImageSpaceModifierInstance.obj | retail, string-set bridge, high
// pdb params: apBuffer
void ImageSpaceModifierInstanceRB::PrintInfo(char* apBuffer)
{
    BSsprintf(apBuffer, 0x800, "  RB  Rampup: %f  Start: %f  Rampdown: %f  DownStart: %f  Str: %f",
              m_fRampUp, fStart, m_fRampDown, m_fRampDownStart, fStrength);
}

// @fnv 0x00529490
// pdb: ImageSpaceModifierInstanceForm::ImageSpaceModifierInstanceForm | ImageSpaceModifierInstance.obj | retail, call graph, medium
ImageSpaceModifierInstanceForm::ImageSpaceModifierInstanceForm()
    : ImageSpaceModifierInstance(0.0f, 0.0f, 0), pImageSpaceMod(0), pLastImageSpaceMod(0),
      fLastStrength(0.0f), spLastTarget(0), fTransitionTime(0.0f)
{
    bIsWeather = false;
}

// Constructs an ImageSpaceModifierInstance from a modifier, start, strength and target, initializing the modifier pointer and clearing the remaining fields.
// @fnv 0x00529700
// pdb: ImageSpaceModifierInstanceForm::ImageSpaceModifierInstanceForm | ImageSpaceModifierInstance.obj | retail, call graph (shared callers), high
ImageSpaceModifierInstanceForm::ImageSpaceModifierInstanceForm(TESImageSpaceModifier* apMod, float afStartTime, float afStrength, NiAVObject* apTarget)
    : ImageSpaceModifierInstance(afStrength, afStartTime, apTarget), pImageSpaceMod(apMod),
      pLastImageSpaceMod(0), fLastStrength(0.0f), spLastTarget(0), fTransitionTime(0.0f)
{
    bIsWeather = false;
}

// @fnv 0x00529df0
// pdb: ImageSpaceModifierInstanceDOF::Trigger | ImageSpaceModifierInstance.obj | retail, object-file run extension, low
// pdb note: debug build links it to ImageSpaceModifierInstanceForm::StartTransition
// pdb params: afDistance, afRange, aMode, afStrength, afMaskConst, afDuration
// pdb locals: pinstance
bool ImageSpaceModifierInstanceForm::Blend(TESImageSpaceModifier* pModifier, float m_fElapsedTime, float fWaterLevelItem,
                                      NiAVObject* pTarget)
{
    if ((this->pImageSpaceMod != 0 &&
         this->pImageSpaceMod->GetAnimatable()) ||
        (pModifier != 0 && pModifier->GetAnimatable()))
    {
        return false;
    }

    this->pLastImageSpaceMod = this->pImageSpaceMod;
    this->fLastStrength = this->fStrength;
    this->spLastTarget = this->spTarget;
    this->fStartTime = ImageSpaceModifierInstance::GetTime();
    this->fTransitionTime = m_fElapsedTime;
    this->pImageSpaceMod = pModifier;
    this->fStrength = fWaterLevelItem;
    this->spTarget = pTarget;

    return true;
}


ImageSpaceManager* BSShaderManager_GetImageSpaceManager(void);

// @fnv 0x0052a330
// pdb: ImageSpaceModifierInstanceRB::Apply | ImageSpaceModifierInstance.obj | retail, vtable slot, high
// pdb locals: pmanager
void ImageSpaceModifierInstanceRB::Apply()
{
    if (fStrength > 0.0)
    {
        if (fStartTime < -10000.0)
            fStartTime = ImageSpaceModifierInstance::GetTime();

        ImageSpaceManager* pmanager = BSShaderManager_GetImageSpaceManager();

        if (spTarget.operator NiAVObject*())
        {
            reinterpret_cast<NiAVObject*>(spTarget.operator NiAVObject*())->UpdateWorldBound();

            pmanager->ApplyRadialBlurParamModifier(
                fStrength, m_fRampUp, fStart, m_fRampDown, m_fRampDownStart,
                reinterpret_cast<NiAVObject*>(spTarget.operator NiAVObject*())->GetBoundingVolume());
        }
        else
        {
            pmanager->SetRadialBlurParameters(
                fStrength, m_fRampUp, fStart, m_fRampDown, m_fRampDownStart, Center);
        }
    }
}

// Checks whether an instance for apModifier already exists; if not, creates one, appends it to the list, and plays the modifier's intro sound.
// @fnv 0x00529ae0
// src: XBOX_RETAIL_PDB 0x00529ae0
// pdb: ImageSpaceModifierInstanceForm::TriggerIfNotActive | ImageSpaceModifierInstance.obj | retail, object-file gap fill, high
// pdb params: apMod, afStrength, apTarget
// pdb locals: bfound, pmod, pkList, pinstance
ImageSpaceModifierInstanceForm* __cdecl ImageSpaceModifierInstanceForm_TriggerIfNotActive(TESImageSpaceModifier* apMod,
                                                                         float afStrength, NiAVObject* apTarget)
{
    bool bFound = false;
    ImageSpaceModifierInstanceForm* pInstance = 0;
    if (apMod)
    {
        BSSimpleList<NiPointer<ImageSpaceModifierInstance> >* pIter = g_TES->GetActiveImageSpaceModifierList();
        while (pIter)
        {
            ImageSpaceModifierInstance* pCurrent = pIter->GetItem();
            if (pCurrent && pCurrent->GetInstanceForm() &&
                pCurrent->GetInstanceForm()->pImageSpaceMod == apMod)
            {
                bFound = true;
                break;
            }
            pIter = pIter->GetNext();
        }
        if (!bFound)
        {
            pInstance = new ImageSpaceModifierInstanceForm(apMod, DAT_0102d270, afStrength, apTarget);
            g_TES->GetActiveImageSpaceModifierList()->AddTail(pInstance);
            if (apMod->GetIntroSound())
            {
                ((BSAudio::QInstance()->*reinterpret_cast<SoundHandleByFormID>(static_cast<BSSoundHandle (BSAudio::*)(unsigned int, unsigned int, bool)>(&BSAudio::GetSoundHandleByFormID)))(
                    apMod->GetIntroSound()->GetFormID(), 0x200000, false).*reinterpret_cast<SoundHandlePlay>(&BSSoundHandle::Play))();
            }
        }
    }
    return pInstance;
}

// @fnv 0x00529ec0
// pdb: ImageSpaceModifierInstanceForm::PrintInfo | ImageSpaceModifierInstance.obj | retail, string-set bridge, high
// pdb params: apBuffer
void ImageSpaceModifierInstanceForm::PrintInfo(char* apBuffer)
{
    if (pLastImageSpaceMod != 0)
    {
        BSsprintf(apBuffer, 0x800, "B %s %s", (pImageSpaceMod != 0) ? pImageSpaceMod->GetName() : "(NULL)", pLastImageSpaceMod->GetName());
    }
    else
    {
        BSsprintf(apBuffer, 0x800, "%s %s Str: %1.3f ", (bIsWeather != 0) ? "W" : " ",
                   (pImageSpaceMod != 0) ? pImageSpaceMod->GetName() : "(NULL)", (double)fStrength);
    }
}

// Initializes an ImageSpaceModifierInstanceTemp from the given parameters and stores the ramp-up, ramp-down, down-start and center values.
// @fnv 0x0052a290
// pdb: ImageSpaceModifierInstanceRB::ImageSpaceModifierInstanceRB | ImageSpaceModifierInstance.obj | retail, upstream name already matches, high
// pdb params: afStrength, afStartTime, apTarget, afDuration, afRampup, afStart, afRampdown, afDownStart, aCenter
ImageSpaceModifierInstanceRB::ImageSpaceModifierInstanceRB(float afStrength, float afStartTime, NiAVObject* apTarget, float afDuration, float afRampup, float afStart, float afRampdown,
                           float afDownStart, const NiPoint2& aCenter)
    : ImageSpaceModifierInstanceTemp(afStartTime, afStrength, apTarget, afDuration),
      m_fRampUp(afRampup), fStart(afStart), m_fRampDown(afRampdown), m_fRampDownStart(afDownStart), Center(aCenter)
{
}

namespace fnv_0052a440 {

// Allocates an ImageSpaceModifierInstanceRB with the given parameters, appends it to the modifier list, and returns it.
// @fnv 0x0052a440
// src: XBOX_PDB 0x0052a440
// pdb: ImageSpaceModifierInstanceRB::Trigger | ImageSpaceModifierInstance.obj | retail, upstream name already matches, high
// pdb params: afStrength, afRampup, afStart, afRampdown, afDownStart, apTarget, afDuration
// pdb locals: pinstance
ImageSpaceModifierInstance* __cdecl ImageSpaceModifierInstanceRB_Trigger(float afStrength, float afRampup, float afStart, float afRampdown,
                                                 float afDownStart, const NiPoint2& aCenter, float afDuration)
{
    ImageSpaceModifierInstanceRB* p = new ImageSpaceModifierInstanceRB(
        afStrength, DAT_0102d270, 0, afDuration, afRampup, afStart, afRampdown, afDownStart, aCenter);
    g_TES->GetActiveImageSpaceModifierList()->AddTail(p);
    return p;
}
}  // namespace fnv_0052a440

// @fnv 0x0052a300
// pdb: ImageSpaceModifierInstanceRB::`scalar deleting destructor' | ImageSpaceModifierInstance.obj | retail, vtable slot, high
void* __fastcall DeleteImageSpaceModifierInstanceRB(ImageSpaceModifierInstanceRB* self, InstanceDeleteFlags aFlags)
{
    self->ImageSpaceModifierInstanceRB::~ImageSpaceModifierInstanceRB();
    if (aFlags.value & 1)
    {
        NiMemObject::operator delete(self, sizeof(*self));
    }
    return self;
}



// The game's audio message constructs its by-value target reference inline.
class AudioTargetReference
{
  public:
    NiAVObject* m_pObject;
    __forceinline AudioTargetReference(NiAVObject* object)
    {
        m_pObject = object;
        if (m_pObject)
            reinterpret_cast<NiRefObject*>(m_pObject)->IncRefCount();
    }
    ~AudioTargetReference();
};
// The game's audio position argument is copied as three integer words.
struct AudioPosition
{
    float x, y, z;
    static const AudioPosition ZERO;
};
typedef void (BSAudioManager::*AudioMessageSender)(SOUND_MSG, unsigned int, int, void*, AudioTargetReference, AudioPosition);

// Sends SOUND_MSG_ENTER_DIALOGUE to the audio manager with no target object or position.
// @fnv 0x00ad85a0
// src: XBOX_PDB 0x00ad85a0
// pdb: BSAudio::EnterDialogue | BSAudio.obj | retail, upstream name already matches, high
void BSAudio::EnterDialogue()
{
    (BSAudioManager::GetRandomGenerator().*reinterpret_cast<AudioMessageSender>(&BSAudioManager::SendSoundMessage))(
        SOUND_MSG_ENTER_DIALOGUE, 1, 0, NULL, (NiAVObject*)NULL, AudioPosition::ZERO);
}

