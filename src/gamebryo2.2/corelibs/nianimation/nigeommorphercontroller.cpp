
// gamebryo2.2/corelibs/nianimation/nigeommorphercontroller.cpp
// NiGeomMorpherController: morph-target interpolator management.
#include "../../../../include/MemoryManagerGlobals.h"
#include "../../../../include/BSFadeNode.h"
#include "../../../../include/NiBound.h"
#include "../../../../include/NiColorA.h"
#include "../../../../include/NiTimeController.h"
#include "../../../../include/NiControllerTypes.h"
#include "../../../../include/NiInterpolator.h"
#include "../../../../include/NiMorphData.h"

#include "../../../../include/NiGeometry.h"
#include "../../../../include/NiGeometryData.h"
#include "../../../../include/NiGeomMorpherController.h"
#include "../../../../include/NiInterpController.h"

#include "../../../../include/NiColorInterpolator.h"
#include "../../../../include/NiColorData.h"
#include "../../../../include/NiTrackStream.h"
#include "../../../../include/NiGeomMorpherUpdateTask.h"
#include "../../../../include/NiParallelUpdateQueue.h"
#include "../../../../include/NiUpdateData.h"
#include "../../../../include/NiStringCompare.h"
#include <float.h>
#include <string.h>
#include "../../../../include/NiFloatInterpolator.h"
#include "../../../../include/NiBlendFloatInterpolator.h"
#include "../../../../include/NiStream.h"

extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(volatile long*);
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(volatile long*);

void __cdecl AddScaledPoints(NiPoint3*, float, const NiPoint3*, unsigned int);

inline void NiInterpolator::IncRefCount()
{
    InterlockedIncrement(reinterpret_cast<volatile long*>(&m_uiRefCount));
}

inline void NiInterpolator::DecRefCount()
{
    if (InterlockedDecrement(reinterpret_cast<volatile long*>(&m_uiRefCount)) == 0)
        DeleteThis();
}

inline void NiRefObject::IncRefCount()
{
    InterlockedIncrement(reinterpret_cast<volatile long*>(&m_uiRefCount));
}

inline void NiRefObject::DecRefCount()
{
    if (InterlockedDecrement(reinterpret_cast<volatile long*>(&m_uiRefCount)) == 0)
        DeleteThis();
}

template <class T> inline NiPointer<T>::NiPointer(T* pkNew)
{
    m_pObject = pkNew;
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

template <class T> inline NiPointer<T>::operator T*() const
{
    return m_pObject;
}

template <class T> inline T* NiPointer<T>::operator->() const
{
    return m_pObject;
}

// Searches the morph targets for one whose name handle matches kID and returns its index, or INVALID_INDEX if none match.
// @fnv 0x00a3aeb0
// pdb: NiGeomMorpherController::GetInterpolatorIndexFx | NiGeomMorpherController.obj | retail, object-file run extension, low
// pdb note: debug build links it to NiGeomMorpherController::NiGeomMorpherController
// pdb params: arName
// pdb locals: us, pkTarget
unsigned short NiGeomMorpherController::GetTargetIndex(const NiFixedString& kID) const
{
    for (unsigned short us = 0; us < GetNumTargets(); us++)
    {
        NiMorphData::MorphTarget* pkTarget = m_spMorphData.m_pObject->GetTarget(us);
        if (pkTarget->GetName().m_kHandle == kID.m_kHandle)
            return us;
    }

    return INVALID_INDEX;
}

// @fnv 0x00a3add0
// pdb: NiGeomMorpherController::GetInterpolatorIndex | NiGeomMorpherController.obj | retail, object-file run extension, low
// pdb params: pcID
// pdb locals: us, pkTarget
unsigned short NiGeomMorpherController::GetTargetIndex(const char* pcName) const
{
    if (!pcName)
        return INVALID_INDEX;

    for (unsigned short us = 0; us < GetNumTargets(); us++)
    {
        NiMorphData::MorphTarget* pkTarget = m_spMorphData.m_pObject->GetTarget(us);
        if (NiStricmp(pkTarget->GetName().m_kHandle, pcName) == 0)
            return us;
    }

    return INVALID_INDEX;
}

// @fnv 0x00a3bbf0
NiAnimationKey::KeyContent NiColorInterpolator::GetKeyContent(unsigned short) const
{
    return NiAnimationKey::COLORKEY;
}

// @fnv 0x00a3bc00
unsigned int NiColorInterpolator::GetColorKeyCount(unsigned short) const
{
    if (!m_spColorData.m_pObject)
        return 0;

    return m_spColorData.m_pObject->m_uiNumKeys;
}

// @fnv 0x00a3bc10
NiAnimationKey::KeyType NiColorInterpolator::GetKeyType(unsigned short) const
{
    if (!m_spColorData.m_pObject)
        return NiAnimationKey::NOINTERP;

    return m_spColorData.m_pObject->m_eType;
}

// @fnv 0x00a3bc20
unsigned char NiColorInterpolator::GetColorKeySize(unsigned short) const
{
    if (!m_spColorData.m_pObject)
        return 0;

    return m_spColorData.m_pObject->m_ucKeySize;
}

// @fnv 0x00a3bc40
bool NiColorInterpolator::GetChannelPosed(unsigned short) const
{
    if (m_spColorData.m_pObject)
        return false;

    return !(m_kColorValue == NiInterpolator::INVALID_COLOR);
}

#include "../../../../include/NiCloningProcess.h"

// Distinct zero-initialized PC flags: 011F3724 and 011F3725.
bool DAT_011f3724 = false;
unsigned char DAT_011f3725 = 0;

// Copies interpolator pointers and weights from this controller into pkDest, cloning each interpolator and updating reference counts.
// @fnv 0x00a3ba70
void NiGeomMorpherController::CopyMemberData(NiGeomMorpherController* pkDest, CloningProcess& kCloning)
{
    NiInterpController::CopyMemberData(pkDest, kCloning);
    pkDest->m_uFlags = m_uFlags;
    if (m_spMorphData.m_pObject)
    {
        pkDest->SetMorphData(m_spMorphData.m_pObject, pkDest->m_pkTarget != 0);
    }

    if (DAT_011f3724)
    {
        m_bAlwaysUpdate = true;
        pkDest->m_bAlwaysUpdate = true;
    }

    for (unsigned short us = 0; us < GetNumTargets(); us++)
    {
        InterpItem& kInterpItem = m_pkInterpItems[us];
        if (kInterpItem.m_spInterpolator.m_pObject)
        {
            NiInterpolator* pkNew = static_cast<NiInterpolator*>(kInterpItem.m_spInterpolator.m_pObject->CreateSharedClone(kCloning));
            NiPointer<NiInterpolator>& spDest = pkDest->m_pkInterpItems[us].m_spInterpolator;
            if (spDest.m_pObject != pkNew)
            {
                if (spDest.m_pObject)
                    spDest.m_pObject->DecRefCount();
                spDest.m_pObject = pkNew;
                if (pkNew)
                    pkNew->IncRefCount();
            }
        }
        pkDest->m_pkInterpItems[us].m_fWeight = kInterpItem.m_fWeight;
    }
}

// Returns the name handle of the morph target at index us from the controller's NiMorphData.
// @fnv 0x00a3a870
const char* NiGeomMorpherController::GetTargetName(unsigned short index) const
{
    return m_spMorphData.m_pObject->GetTarget(index)->GetName().m_kHandle;
}

// @fnv 0x00a3a8a0
// src: GAMEBRYO_LIB 0x00a3a8a0
// pdb: NiGeomMorpherController::GetInterpolator | NiGeomMorpherController.obj | debug, upstream name already matches, high
// pdb params: usIndex
NiInterpolator* NiGeomMorpherController::GetInterpolator(unsigned short index) const
{
    return m_pkInterpItems[index].m_spInterpolator.m_pObject;
}

// Stores pkInterpolator into the morph controller's interpolator slot at usIndex, releasing the old interpolator and incrementing the new one's ref count.
// @fnv 0x00a3a8b0
// src: GAMEBRYO_LIB 0x00a3a8b0
// pdb: NiGeomMorpherController::SetInterpolator | NiGeomMorpherController.obj | debug, upstream name already matches, high
// pdb params: pkInterpolator, usIndex
void NiGeomMorpherController::SetInterpolator(NiInterpolator* interpolator, unsigned short index)
{
    m_pkInterpItems[index].m_spInterpolator = interpolator;
}

// PC slot 55 shares 0x00a411c0 with other float controllers.
NiBlendInterpolator* NiGeomMorpherController::GetBlendInterpolator(
    unsigned short, bool managerControlled, bool, float threshold, unsigned char size)
{
    return new NiBlendFloatInterpolator(managerControlled, threshold, size);
}

// PC slot 57 shares 0x00a3a710 with other float controllers.
bool NiGeomMorpherController::ControlsTransform(NiInterpolator* interpolator, unsigned short) const
{
    return interpolator->IsFloatValueSupported();
}

// @fnv 0x00a3a900
NiInterpolator* NiGeomMorpherController::GetInterpolatorAtIndex(unsigned short index)
{
    return new NiFloatInterpolator(m_pkInterpItems ? m_pkInterpItems[index].m_fWeight : 0.f);
}

// @fnv 0x00a3a940
NiGeomMorpherController::InterpItem::InterpItem() : m_spInterpolator(0), m_fWeight(0.0f)
{
}

// @fnv 0x00a3aba0
// src: XBOX_PDB 0x00a3aba0
// pdb: NiGeomMorpherController::OnPreDisplay | NiGeomMorpherController.obj | retail, upstream name already matches, high
// pdb locals: pkAGD, pkData, bLocked, pkMorphedVerts, pdest, istride, usVerts, VertexIterator, vsrc
void NiGeomMorpherController::OnPreDisplay()
{
    if (!m_pkTarget || !m_bNeedPreDisplay)
        return;
    auto* data = static_cast<NiGeometry*>(m_pkTarget)->m_spModelData.m_pObject;
    data->SetDirtyFlags(1);
    if ((m_uFlags & 1) && data->m_pkNormal)
        data->CalculateNormals();
    m_bNeedPreDisplay = false;
}

// @fnv 0x00a3adc0
unsigned short NiGeomMorpherController::GetTargetCount() const
{
    if (m_spMorphData.m_pObject)
        return static_cast<unsigned short>(m_spMorphData.m_pObject->m_uiNumTargets);
    return 0;
}

// @fnv 0x00a3ae50
void NiGeomMorpherController::SetInterpolatorForTarget(NiInterpolator* interpolator, unsigned short index)
{
    const float value = m_pkInterpItems ? m_pkInterpItems[index].m_fWeight : 0.f;
    auto* pose = interpolator ? static_cast<NiFloatInterpolator*>(interpolator->DynamicCast(&NiFloatInterpolator::ms_RTTI)) : nullptr;
    pose->SetFloatValue(value);
}

// @fnv 0x00a3afd0
const NiRTTI* NiGeomMorpherController::GetRTTI() const
{
    return &NiControllerTypes::GeomMorpher;
}

#include "../../../../include/NiGeometryRTTI.h"

// @fnv 0x00a3afe0
bool NiGeomMorpherController::TargetIsRequiredType() const
{
    return m_pkTarget && m_pkTarget->IsKindOfType(&NiGeometryTypes::NiGeometry);
}


// @fnv 0x00a3b010
NiPoint3* NiGeomMorpherController::GetVertexData()
{
    if (!m_pkTarget)
        return nullptr;
    auto* data = static_cast<NiGeometry*>(m_pkTarget)->m_spModelData.m_pObject;
    // The PC call to 00A66BB0 passes all existing counts, attributes and
    // flag fields back unchanged. It does not free arrays or recompute bounds.
    if (!data->m_pkVertex)
        data->m_pkVertex = static_cast<NiPoint3*>(g_memoryManager.Allocate(data->m_usVertices * sizeof(NiPoint3)));
    return data->m_pkVertex;
}

#include "../../../../include/NiPathInterpolator.h"
#include "../../../../include/NiPathFrame.h"

// @fnv 0x00a3e680
float NiPathInterpolator::PathLength(unsigned first, unsigned second, float time)
{
    return NiPathFrame::Length(*this, first, second, time);
}

// @fnv 0x00a3aa10
void NiGeomMorpherController::UpdateMorphWeights(float)
{
    NiPoint3* vertices = GetVertexData();
    const unsigned int count = m_spMorphData->m_uiNumTargets;
    const unsigned int vertexCount = static_cast<NiGeometry*>(m_pkTarget)->m_spModelData.m_pObject->m_usVertices;
    for (unsigned int i = 0; i < count; ++i)
    {
        NiInterpolator* track = GetInterpolator(static_cast<unsigned short>(i));
        float weight = m_pkInterpItems ? m_pkInterpItems[i].m_fWeight : 0.f;
        if (i == 0 && m_spMorphData->m_bRelativeTargets)
            weight = m_bIgnoreBaseTarget ? 0.f : 1.f;
        else if (!track || !track->UpdateFloat(m_fScaledTime, m_pkTarget, weight))
            continue; // A skipped or failed track keeps its previous weight.
        if (m_pkInterpItems)
            m_pkInterpItems[i].m_fWeight = weight;
    }

    if (!m_bIgnoreBaseTarget)
        memset(vertices, 0, sizeof(NiPoint3) * vertexCount);
    bool changed = false;
    for (unsigned int i = 0; i < count; ++i)
    {
        if (!m_pkInterpItems)
            continue;
        const float weight = m_pkInterpItems[i].m_fWeight;
        if (weight >= 0.001f || weight <= -0.001f)
        {
            AddScaledPoints(vertices, weight, m_spMorphData->m_aMorphTargets[i].m_aTargetVerts, vertexCount);
            changed = true;
        }
    }
    if (changed && m_pkTarget->IsGeometry())
        static_cast<NiGeometry*>(m_pkTarget)->m_spModelData.m_pObject->SetDirtyFlags(1);
}

// @fnv 0x00a3b5a0
void NiGeomMorpherController::LinkObject(NiStream& stream)
{
    NiInterpController::LinkObject(stream);
    m_spMorphData = static_cast<NiMorphData*>(stream.GetLoadedObject());
    const unsigned int version = stream.m_uiNifFileVersion;
    if (version < 0x14010003)
    {
        AllocateInterpArray();
        for (unsigned int i = 0; i < GetNumTargets(); ++i)
            m_pkInterpItems[i].m_fWeight = m_spMorphData->GetTarget(i)->m_fLegacyWeight;

        if (version < 0x0a010068 && m_spMorphData)
        {
            const unsigned int count = m_spMorphData->m_uiNumTargets;
            for (unsigned int i = 0; i < count; ++i)
                SetInterpolator(m_spMorphData->GetTarget(i)->m_spLegacyInterpolator.m_pObject,
                                static_cast<unsigned short>(i));
        }
        else
        {
            const unsigned int count = stream.GetLinkID();
            for (unsigned int i = 0; i < count; ++i)
                SetInterpolator(static_cast<NiInterpolator*>(stream.GetLoadedObject()), static_cast<unsigned short>(i));
        }
    }
    if (m_spMorphData && version <= 0x0401000c)
        SetActiveTimeRange(m_fLoKeyTime, m_fHiKeyTime);
}

// @fnv 0x00a3a750
void NiGeomMorpherController::SetTarget(NiObjectNET* target)
{
    if (target->IsGeometry())
    {
        NiTimeController::SetTarget(target);
        if (m_spMorphData)
        {
            CalculateMorphBound();
            m_bBoundCalculated = true;
        }
    }
    else
        NiTimeController::SetTarget(nullptr);
}

// @fnv 0x00a3a7a0
void NiGeomMorpherController::SetActiveTimeRange(float start, float end)
{
    for (unsigned int i = 0; i < m_spMorphData->m_uiNumTargets; ++i)
        if (auto* track = GetInterpolator(static_cast<unsigned short>(i)))
            track->SetActiveTimeRange(start, end);
}

// @fnv 0x00a3a7f0
bool NiGeomMorpherController::RegisterStreamables(NiStream& stream)
{
    if (!NiInterpController::RegisterStreamables(stream))
        return false;
    if (m_spMorphData)
        m_spMorphData->RegisterStreamables(stream);
    for (unsigned short i = 0; i < GetTargetCount(); ++i)
        if (auto* track = GetInterpolator(i))
            track->RegisterStreamables(stream);
    return true;
}

// @fnv 0x00a3a950
void NiGeomMorpherController::AdvanceControllerTime()
{
    if (m_uiObjectFlags & MANAGERCONTROLLED_MASK)
        return;
    const unsigned int count = m_spMorphData.m_pObject ? m_spMorphData->m_uiNumTargets : 0;
    m_fLoKeyTime = FLT_MAX;
    m_fHiKeyTime = -FLT_MAX;
    for (unsigned int i = 0; i < count; ++i)
    {
        if (auto* track = GetInterpolator(static_cast<unsigned short>(i)))
        {
            float lower = FLT_MAX, upper = -FLT_MAX;
            track->GetInterpolatorTimeRange(lower, upper);
            if (lower < m_fLoKeyTime)
                m_fLoKeyTime = lower;
            if (upper > m_fHiKeyTime)
                m_fHiKeyTime = upper;
        }
    }
}

// @fnv 0x00a3abe0
// pdb: NiGeomMorpherController::CalculateMorphBound | NiGeomMorpherController.obj | retail, object-file run extension, low
// pdb locals: kBound, uiNumTargets, pkTarget, i, kTargetBound
void NiGeomMorpherController::CalculateMorphBound()
{
    NiBound bound;
    const unsigned int count = m_spMorphData->m_uiNumTargets;
    if (count)
    {
        bound.ComputeBoundingSphere(m_spMorphData->m_uiNumVertsPerTarget, m_spMorphData->GetTarget(0)->m_aTargetVerts);
        for (unsigned int i = 1; i < count; ++i)
        {
            NiBound next;
            next.ComputeBoundingSphere(m_spMorphData->m_uiNumVertsPerTarget, m_spMorphData->GetTarget(i)->m_aTargetVerts);
            bound.Merge(&next);
        }
    }
    else
    {
        bound.m_kCenter = NiPoint3::ZERO;
        bound.m_fRadius = 0.f;
    }
    auto& dest = static_cast<NiGeometry*>(m_pkTarget)->m_spModelData.m_pObject->m_kBound;
    dest.m_kCenter = bound.m_kCenter;
    dest.m_fRadius = bound.m_fRadius;
}

// @fnv 0x00a3acb0
void NiGeomMorpherController::ProcessClone(CloningProcess& process)
{
    NiInterpController::ProcessClone(process);
    for (unsigned short i = 0; i < GetNumTargets(); ++i)
        if (auto* track = m_pkInterpItems[i].m_spInterpolator.m_pObject)
            track->ProcessClone(process);
}

void* NiGeomMorpherController::InterpItem::operator new[](size_t size) throw()
{
    return g_memoryManager.Allocate(size);
}

void NiGeomMorpherController::InterpItem::operator delete[](void* p) throw()
{
    g_memoryManager.Deallocate(p);
}

inline NiGeomMorpherController::InterpItem::~InterpItem()
{
}

// @fnv 0x00a3af10
NiGeomMorpherController::~NiGeomMorpherController() throw()
{
    m_spMorphData = nullptr;
    delete[] m_pkInterpItems;
}

// @fnv 0x00a3b530
// pdb: NiGeomMorpherController::`scalar deleting destructor' | NiGeomMorpherController.obj | retail, object-file gap fill, high
NiGeomMorpherController* __fastcall DeleteMorphController(NiGeomMorpherController* self, int, unsigned char acFlags)
{
    self->NiGeomMorpherController::~NiGeomMorpherController();
    if (acFlags & 1)
    {
        NiMemObject::operator delete(self, sizeof(NiGeomMorpherController));
    }
    return self;
}

// Stores pkMorphData, calls FUN_00a3b460, and if bCanUpdate is set invokes the virtual method at vtable slot v59.
// @fnv 0x00a3ba10
// pdb: NiGeomMorpherController::SetMorphData | NiGeomMorpherController.obj | debug, upstream name already matches, high
// pdb params: pkData, bCalculateMorphBound
void NiGeomMorpherController::SetMorphData(NiMorphData* pkData, bool bCalculateMorphBound)
{
    m_spMorphData = pkData;
    AllocateInterpArray();
    if (bCalculateMorphBound)
    {
        CalculateMorphBound();
    }
}

// @fnv 0x00a3b080
void NiGeomMorpherController::Update(NiUpdateData& update)
{
    if (!m_spMorphData)
        return;
    if (update.pad2) // PC +5: defer; mark the pending update at +7.
    {
        update.pad4 = 1;
        return;
    }

    if (m_uiObjectFlags & MANAGERCONTROLLED_MASK)
    {
        m_bNeedPreDisplay = true;
        m_fScaledTime = INVALID_TIME;
    }
    else if (!DontDoUpdate(update.fTime) || m_bAlwaysUpdate)
        m_bNeedPreDisplay = true;

    if (!m_pkTarget || !m_bNeedPreDisplay)
        return;
    UpdateMorphWeights(m_fScaledTime);
    if (!DAT_011f3725 || !NiParallelUpdateTaskManager_IsActive() ||
        static_cast<NiGeometry*>(m_pkTarget)->m_spModelData.m_pObject->m_uiRefCount != 1)
        return;

    if (auto* task = PopMorpherUpdateTask())
    {
        SetMorpherRefObjects(task, nullptr, this, m_pkTarget);
        if (!NiParallelUpdateTaskManager_AddTask(NiParallelUpdateTaskManager_Get(), nullptr, task, 2))
            task->vf37();
    }
}

// Allocates a morph controller with no morph data.
// @fnv 0x00a3b550
// src: EXE 0x00a3b550
// pdb: NiGeomMorpherController::CreateObject | NiGeomMorpherController.obj | retail, upstream name already matches, high
// pdb locals: pkObject
NiObject* __cdecl NiGeomMorpherController::CreateObject()
{
    void* storage = NiMemObject::operator new(sizeof(NiGeomMorpherController));
    return storage ? new (storage) NiGeomMorpherController(nullptr) : nullptr;
}

// @fnv 0x00a3ad00
bool NiGeomMorpherController::IsEqual(NiObject* object) const
{
    if (!NiInterpController::IsEqual(object))
        return false;
    auto* other = static_cast<NiGeomMorpherController*>(object);
    if (!m_spMorphData->IsEqual(other->m_spMorphData.m_pObject))
        return false;
    for (unsigned int i = 0; i < GetNumTargets(); ++i)
    {
        auto* lhs = m_pkInterpItems[i].m_spInterpolator.m_pObject;
        auto* rhs = other->m_pkInterpItems[i].m_spInterpolator.m_pObject;
        if ((lhs == nullptr) != (rhs == nullptr) || (rhs && !rhs->IsEqual(lhs)) ||
            other->m_pkInterpItems[i].m_fWeight != m_pkInterpItems[i].m_fWeight)
            return false;
    }
    return true;
}

// @fnv 0x00a41590
const NiFixedString& NiMorphData::MorphTarget::GetName()
{
    return m_kName;
}

// Allocates a controller, clones this controller's members and returns the clone.
// @fnv 0x00a3bb80
NiObject* NiGeomMorpherController::MakeClone(CloningProcess& kCloning)
{
    NiGeomMorpherController* pkClone = new NiGeomMorpherController;
    CopyMemberData(pkClone, kCloning);
    return pkClone;
}

// @fnv 0x00a3b350
void NiGeomMorpherController::SaveBinary(NiStream& stream)
{
    NiInterpController::SaveBinary(stream);
    NiTrackStream::Write(stream, m_uFlags);
    stream.SaveLinkID(m_spMorphData.m_pObject);
    NiTrackStream::Write(stream, static_cast<unsigned char>(m_bAlwaysUpdate));
    const unsigned int count = GetNumTargets();
    NiTrackStream::Write(stream, count);
    for (unsigned int i = 0; i < count; ++i)
    {
        stream.SaveLinkID(m_pkInterpItems[i].m_spInterpolator.m_pObject);
        NiTrackStream::Write(stream, m_pkInterpItems[i].m_fWeight);
    }
}
