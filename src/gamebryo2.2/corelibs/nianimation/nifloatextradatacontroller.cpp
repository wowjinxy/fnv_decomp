#include "../../../../include/NiGlobalStringTable.h"
// gamebryo2.2/corelibs/nianimation/nifloatextradatacontroller.cpp: NiFloatExtraDataController (9 functions)

#define FNV64_NIPOINTER_INLINE_BODIES
#include "../../../../include/BSFadeNode.h"
#include "../../../../include/NiColorInterpolator.h"
#include "../../../../include/NiColorData.h"
#include "../../../../include/NiColorExtraDataController.h"
#include "../../../../include/NiFloatExtraDataController.h"
#include "../../../../include/NiFloatExtraData.h"
#include "../../../../include/NiFloatInterpolator.h"
#include "../../../../include/NiBlendFloatInterpolator.h"
#include "../../../../include/NiUpdateData.h"
#include "../../../../include/NiStream.h"

extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(volatile long* value);
extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(volatile long* value);

inline bool NiTimeController::GetManagerControlled() const
{
    return ((m_uiObjectFlags >> 5) & 1) != 0;
}

inline void NiInterpolator::IncRefCount()
{
    InterlockedIncrement(reinterpret_cast<volatile long*>(&m_uiRefCount));
}

inline void NiInterpolator::DecRefCount()
{
    if (InterlockedDecrement(reinterpret_cast<volatile long*>(&m_uiRefCount)) == 0)
        DeleteThis();
}


// @fnv 0x00a41300
// pdb: NiFloatExtraDataController::Update | NiFloatExtraDataController.obj | retail, upstream name already matches, high
// pdb params: UpdateData
// pdb locals: fValue
void NiFloatExtraDataController::Update(NiUpdateData& UpdateData)
{
    if (GetManagerControlled())
        m_fScaledTime = NiInterpController::INVALID_TIME;
    else if (DontDoUpdate(UpdateData.GetTime()))
    {
        if (!m_spInterpolator.m_pObject || !m_spInterpolator.m_pObject->AlwaysUpdate())
            return;
    }

    float value;
    if (m_spInterpolator.m_pObject &&
        m_spInterpolator.m_pObject->UpdateFloat(m_fScaledTime, m_pkTarget, value))
    {
        if (m_spExtraData.m_pObject)
            static_cast<NiFloatExtraData*>(m_spExtraData.m_pObject)->m_fValue = value;
    }
}

// @fnv 0x00a4fbd0
void NiColorExtraDataController::LoadBinary(NiStream& stream)
{
    NiExtraDataController::LoadBinary(stream);
    if (stream.m_uiNifFileVersion < 0x0a010068)
        stream.ReadLinkID();
}

extern int DAT_0109aa14;

struct NiTimeController_Call
{
    void SetControllerActive();
};

// @fnv 0x00a572a0
// pdb: NiExtraDataController::NiExtraDataController | NiExtraDataController.obj | retail, call graph, medium
// pdb note: debug build links it to NiFloatExtraDataController::NiFloatExtraDataController
// pdb params: kExtraDataName
int* __fastcall InitTimeController(int* pThis)
{
    reinterpret_cast<NiTimeController_Call*>(pThis)->SetControllerActive();
    pThis[0] = reinterpret_cast<int>(&DAT_0109aa14);
    reinterpret_cast<NiExtraDataController*>(pThis)->m_kExtraDataName.m_kHandle = ::NiGlobalStringTable::ms_pcEmptyString;
    pThis[15] = 0;
    return pThis;
}

struct GlobalObjectO2_00a7b610
{
    int pad;
};
extern GlobalObjectO2_00a7b610 g_011f3e6c;

// @fnv 0x00a41230
// src: COMMUNITY 0x00a41230
const GlobalObjectO2_00a7b610* __cdecl NiFloatExtraDataController_GetRTTI()
{
    return &g_011f3e6c;
}

// PC slot 55 shares 0x00a411c0 with other float controllers.
NiBlendInterpolator* NiFloatExtraDataController::GetBlendInterpolator(
    unsigned short, bool managerControlled, bool, float threshold, unsigned char size)
{
    return new NiBlendFloatInterpolator(managerControlled, threshold, size);
}

// PC slot 57 shares 0x00a3a710 with other float controllers.
bool NiFloatExtraDataController::ControlsTransform(NiInterpolator* interpolator, unsigned short) const
{
    return interpolator->IsFloatValueSupported();
}

// @fnv 0x00a41240
NiInterpolator* NiFloatExtraDataController::GetInterpolatorAtIndex(unsigned short index)
{
    return new NiFloatInterpolator(static_cast<NiFloatExtraData*>(m_spExtraData.m_pObject)->m_fValue);
}

namespace fnv_00a41280 {
extern void* DAT_010975fc;
int* __fastcall InitTimeController(int*);
struct CopyHelper
{
    void CopyMemberData(CopyHelper* dest, void* process);
};

static void* Init(void* p)
{
    InitTimeController((int*)p);
    *(void**)p = &DAT_010975fc;
    return p;
}

// @fnv 0x00a41280
// src: XBOX_PDB 0x00a41280
// pdb: NiFloatExtraDataController::CreateClone | NiFloatExtraDataController.obj | retail, upstream name already matches, high
// pdb params: kCloning
// pdb locals: pkObject
void* __fastcall NiFloatExtraDataController_CreateClone(CopyHelper* self, int edx, void* kCloning)
{
    void* pMemory = BSFadeNode::operator new(0x40);
    void* pkObject = pMemory ? Init(pMemory) : 0;
    self->CopyMemberData((CopyHelper*)pkObject, kCloning);
    return pkObject;
}
}  // namespace fnv_00a41280

class ActorCombatGroup;
namespace fnv_00a41380 {
struct GlobalObjectO2_00a7b610;
extern GlobalObjectO2_00a7b610* g_011f3e6c;
struct ArrHelper
{
    void* vt;
    unsigned int refs;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short pad;
    unsigned short m_usGrowBy;
    void SetSize(unsigned int n);
    void SetAt(unsigned int i, ActorCombatGroup*& v);
};
void __stdcall FUN_00a57420(ArrHelper* a);
ActorCombatGroup* __cdecl NiViewerStrings_NiGetViewerString_Title(GlobalObjectO2_00a7b610* g);

// @fnv 0x00a41380
// pdb: NiFloatExtraDataController::GetViewerStrings | NiFloatExtraDataController.obj | retail, object-file run extension, low
// pdb params: pkStrings
void __stdcall AppendGlobalObject(ArrHelper* pkStrings)
{
    FUN_00a57420(pkStrings);
    ActorCombatGroup* v = NiViewerStrings_NiGetViewerString_Title(g_011f3e6c);
    unsigned int uiIndex = pkStrings->m_usSize;
    if (uiIndex >= pkStrings->m_usMaxSize)
        pkStrings->SetSize(uiIndex + pkStrings->m_usGrowBy);
    pkStrings->SetAt(uiIndex, v);
}
}  // namespace fnv_00a41380

// @fnv 0x00a4fc00
void NiColorExtraDataController::LinkObject(NiStream& stream)
{
    // A57630 jumps to the single-interpolator link; name resolution happens later.
    NiSingleInterpController::LinkObject(stream);
    if (stream.m_uiNifFileVersion < 0x0a010068) {
        auto* data = static_cast<NiColorData*>(stream.GetLoadedObject());
        m_spInterpolator = new NiColorInterpolator(data);
        m_spInterpolator->Collapse();
    }
}

// @fnv 0x00a412d0
void NiFloatExtraDataController::SetInterpolatorForTarget(NiInterpolator* interpolator, unsigned short index)
{
    auto* pose = interpolator ? static_cast<NiFloatInterpolator*>(interpolator->DynamicCast(&NiFloatInterpolator::ms_RTTI)) : nullptr;
    pose->SetFloatValue(static_cast<NiFloatExtraData*>(m_spExtraData.m_pObject)->m_fValue);
}
