#include "../../../../include/NiGlobalStringTable.h"
// gamebryo2.2/corelibs/niparticle/nipsysmodifierctlr.cpp: particle modifier controllers (9 functions)

#include "../../../../include/NiTStringPointerMap.h"
#include "NiParticleTypes.h"
#include "NiViewerStrings.h"
#include "nipsysmodifierctlr_decls.h"
#include "../../../../include/NiPSysModifierCtlr.h"
#include "../../../../include/NiSingleInterpController.h"
#include "../../../../include/NiObjectNET.h"
#include "../../../../include/NiParticleSystem.h"
#include "../../../../include/NiRTTI.h"
#include "../../../../include/NiTimeController.h"
#include "../../../../include/NiStream.h"

// @fnv 0x00c31340
// pdb: NiPSysModifierCtlr::ProcessClone | NiPSysModifierCtlr.obj | retail, upstream name already matches, high
// pdb params: kCloning
// pdb locals: pkClone, pkDest, bSuccess
void NiPSysModifierCtlr::ProcessClone(CloningProcess& kCloning)
{
    NiSingleInterpController::ProcessClone(kCloning);
    NiPSysModifierCtlr* clone = 0;
    kCloning.m_pCloneMap->GetAt((const char*)this, (ShaderBufferRecord*&)clone);
    NiPSysModifierCtlr* destination = clone;
    if (m_pkTarget && destination->m_pkTarget)
    {
        kCloning.m_pCloneMap->GetAt((const char*)m_pkModifier, (ShaderBufferRecord*&)clone);
        destination->m_pkModifier = reinterpret_cast<NiPSysModifier*>(clone);
    }
}

// These routines are absent from the shared class declarations. The unused EDX
// parameter preserves their thiscall stack arguments without another class copy.
// @fnv 0x00c31500
// pdb: NiPSysModifierCtlr::SetTarget | NiPSysModifierCtlr.obj | retail, vtable slot, high
// pdb params: pkTarget
void __fastcall SetModifierTarget(NiPSysModifierCtlr* controller, void*, NiObjectNET* pkTarget)
{
    controller->m_pkModifier = 0;
    controller->NiTimeController::SetTarget(pkTarget);
    if (controller->m_pkTarget)
        reinterpret_cast<NiParticleSystem*>(controller)->FindModifier();
}

// @fnv 0x00a57130
void __fastcall SaveModifierController(NiPSysModifierCtlr* controller, void*, NiStream& kStream)
{
    controller->NiSingleInterpController::SaveBinary(kStream);
    kStream.SerializeString(reinterpret_cast<const char*>(&controller->m_kModifierName));
}

// @fnv 0x00c313a0
// pdb: NiPSysModifierCtlr::IsEqual | NiPSysModifierCtlr.obj | debug, call graph (shared callers), medium
// pdb params: pkObject
// pdb locals: pkDest
unsigned char __fastcall IsModifierControllerEquivalent(NiPSysModifierCtlr* controller, void*, NiPSysModifierCtlr* other)
{
    if (!static_cast<const NiSingleInterpController*>(controller)->NiSingleInterpController::IsEqual(other))
        return 0;

    if (controller->m_pkModifier && !other->m_pkModifier)
        return 0;

    if (!controller->m_pkModifier && other->m_pkModifier)
        return 0;

    if (controller->m_pkModifier && other->m_pkModifier)
    {
        if (!controller->m_pkModifier->IsEqual(other->m_pkModifier))
            return 0;
    }

    return controller->m_kModifierName.m_kHandle == other->m_kModifierName.m_kHandle;
}

extern int DAT_010c08ac;
extern int(__stdcall* DAT_00fdf1c4)(void* apMemory);
void __cdecl FUN_00aa1460(void* apMemory, unsigned int auiSize);

void __fastcall DestroyTimeController(NiTimeController* controller);

// Frees the name buffer and modifier reference, calls FUN_00a6d290, and optionally deallocates the object when acFlags bit 0 is set.
// @fnv 0x00c314a0
// pdb: NiPSysModifierCtlr::`scalar deleting destructor' | NiPSysModifierCtlr.obj | retail, object-file run extension, low
// pdb note: debug build links it to NiPSysModifierCtlr::~NiPSysModifierCtlr
NiPSysModifierCtlr* __fastcall DestroyModifierController(NiPSysModifierCtlr* controller, void*, unsigned char acFlags)
{
    int(__stdcall * pfnFree)(void*) = DAT_00fdf1c4;
    *(volatile int*)controller = (int)&DAT_010c08ac;
    char* pName = *(char* volatile*)&controller->m_kModifierName.m_kHandle;
    if (pName != ::NiGlobalStringTable::ms_pcEmptyString)
    {
        pfnFree(pName - 8);
    }
    NiInterpolator* pModifier = controller->m_spInterpolator.m_pObject;
    if (pModifier != 0)
    {
        if (pfnFree(&pModifier->m_uiRefCount) == 0)
        {
            pModifier->DeleteThis();
        }
    }
    DestroyTimeController(controller);
    if (acFlags & 1)
    {
        FUN_00aa1460(controller, 0x40);
    }
    return controller;
}

namespace fnv_00c31530 {

struct NiParticleSystemRuntime
{
    virtual void DeleteThis();
    virtual void LoadBinary();
    virtual const NiRTTI* GetRTTI();
    void* FUN_00c1b0f0(const void* pkName);
};

// @fnv 0x00c31530
// pdb: NiPSysModifierCtlr::InterpTargetIsCorrectType | NiPSysModifierCtlr.obj | retail, call graph (shared callers), high
// pdb params: pkTarget
bool __fastcall IsTargetParticleSystem(NiPSysModifierCtlr* controller, void*, NiParticleSystemRuntime* pkTarget)
{
    if (pkTarget != 0)
    {
        const NiRTTI* pkRTTI = pkTarget->GetRTTI();
        while (pkRTTI != 0)
        {
            if (pkRTTI == &NiParticleTypes::System)
            {
                if (controller->m_kModifierName.m_kHandle != ::NiGlobalStringTable::ms_pcEmptyString && controller->m_pkTarget != 0)
                {
                    if (pkTarget->FUN_00c1b0f0(&controller->m_kModifierName))
                    {
                        return true;
                    }
                }
                return false;
            }
            pkRTTI = pkRTTI->m_pkBaseRTTI;
        }
    }
    return false;
}
}  // namespace fnv_00c31530

// @fnv 0x00c31590
// pdb: NiPSysModifierCtlr::PostLinkObject | NiPSysModifierCtlr.obj | retail, vtable slot, high
// pdb params: kStream
void NiPSysModifierCtlr::LinkObject(NiStream& kStream)
{
    NiObject::LinkObject(kStream);
    if (m_pkTarget)
        reinterpret_cast<NiParticleSystem*>(this)->FindModifier();
}

// @fnv 0x00c315b0
void NiPSysModifierCtlr::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiSingleInterpController::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(NiParticleTypes::ModifierController.m_pcName));
    AppendViewerString(*strings, NiGetViewerString_00a7d5e0("Modifier Name", m_kModifierName.m_kHandle));
}

// @fnv 0x00a57780
bool __fastcall RegisterModifierController(NiPSysModifierCtlr* controller, void*, NiStream& stream)
{
    return controller->NiSingleInterpController::RegisterStreamables(stream);
}
