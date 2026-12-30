#pragma once
#include <stddef.h>
#include "BSSimpleList.h"
#include "NiPointer.h"

class Actor;
class BGSCameraShot;
class ExtraDataList;
class ImageSpaceModifierInstanceForm;
class ImageSpaceModifierInstanceRB;
class NiPointLight;
class NiRefObject;
class Projectile;
class TESBoundObject;
class TESIdleForm;
class TESObjectREFR;
class VATSCommand;

// 011F2250 is one statically constructed object. 0044DDC0 reads mode,
// not the first word of the embedded command list.
class VATS
{
public:
    BSSimpleList<VATSCommand*> commandList;
    int eMode;
    BSSimpleList<BGSCameraShot*>* pCameraList;
    BGSCameraShot* pCamera;
    float fCameraTimer;
    float fCameraMinTimer;
    Projectile* pFirstProjectile;
    Projectile* pLastProjectile;
    TESIdleForm* pMeleeAttack;
    ImageSpaceModifierInstanceForm* pImagespaceMod;
    ImageSpaceModifierInstanceRB* pTransitionImagespaceMod;
    bool bAiming;
    NiPointer<NiRefObject> spVATSLight;
    bool bFirstVatsAttack;
    int iKillCount;
    TESBoundObject* pUnEquipWeapon;
    ExtraDataList* pUnEquipExtra;

    VATS();
    ~VATS();
    void ResetCameraShot();
    void SetPointers(void*, void*);
    void Update(int mode, bool force);
    float GetModeTimeMultiplier();
    float GetUpdateTimeScale();
    void QuitVATSPlayback(bool abForceQuit, bool abFinishCommandPlayback);
    void QueueAction(VATSCommand*);
    void FUN_009c6c30(int, bool);
    class LightTarget* VATS_GetVATSLight();
    void SetVATSLight(NiPointLight*, bool);
    void SetCurrentTarget(TESObjectREFR*);
    void ForceTargetKillShot(TESObjectREFR*, int);
    void UpdateVATSLight(Actor*);
    void ProcessVATSCommands();
    void RemoveCommandsForTarget(TESObjectREFR*);
    bool IsMeleeCommand(VATSCommand*);
    bool VATS_GetLineOfSight(VATSCommand*);
    void UpdateMeleeAttack(VATSCommand*);
    void FreeHeadAction();
    bool UseNextCamera();
    VATSCommand* VATS_GetCurrentAction();
    void HandleCommand(VATSCommand*);
    void SetValue(int);
    void EvaluateCommand(VATSCommand*);
};

static_assert(sizeof(VATS) == 0x48 && offsetof(VATS, eMode) == 8 &&
              offsetof(VATS, pCameraList) == 0xc && offsetof(VATS, pCamera) == 0x10 &&
              offsetof(VATS, pMeleeAttack) == 0x24 && offsetof(VATS, pImagespaceMod) == 0x28 &&
              offsetof(VATS, pTransitionImagespaceMod) == 0x2c && offsetof(VATS, bAiming) == 0x30 &&
              offsetof(VATS, spVATSLight) == 0x34 && offsetof(VATS, bFirstVatsAttack) == 0x38 &&
              offsetof(VATS, iKillCount) == 0x3c && offsetof(VATS, pUnEquipWeapon) == 0x40 &&
              offsetof(VATS, pUnEquipExtra) == 0x44, "Win32 VATS singleton");
extern VATS DAT_011f2250;
extern int xiShotIndex;
void FnvReleaseVATSCamera(BGSCameraShot*);
