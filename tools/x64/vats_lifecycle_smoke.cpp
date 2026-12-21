// Isolated Win32 ownership test. No scene, player state or device is loaded.
#if !defined(_M_IX86) || defined(NDEBUG)
#error Requires Win32 and enabled assertions
#endif

#include <cassert>
#include <cstring>
#include <new>
#define FNV64_NIPOINTER_INLINE_BODIES
#include "fnv_x64.h"
#include "fnv_native_allocator.h"
#include "fnv_native_nirefobject.inl"
#include "VATS.h"
#include "VATSCommand.h"

static_assert(sizeof(VATSCommand) == 0x28 && offsetof(VATSCommand, m_pActionObject) == 0x14);
static_assert(offsetof(VATS, bAiming) == 0x30);
extern "C" void __cdecl Deallocate(void*);

// External endpoints only. The light keeps real NiRefObject/NiPointer ownership.
class ShadowSceneLight : public NiRefObject {};
class ImageSpaceModifierInstance {};
class BGSCameraShot {};
class TESIdleForm {};
struct FUN_00498910_shell;
class Actor { public: FUN_00498910_shell* GetAnimation() const; };
class PlayerCharacter : public Actor {};
void __cdecl ImageSpaceModifierInstance_Stop(ImageSpaceModifierInstance*);

static VATS* active;
static PlayerCharacter player;
static TESIdleForm idle;
static BSSimpleList<BGSCameraShot*> cameras;
static ImageSpaceModifierInstance first, second;
static unsigned step;
static const void* allocations[7];

static void CheckBlocks(bool live)
{
    for (auto* block : allocations)
        assert(block && (FnvMemory::Size(block) != 0) == live);
}

// Declared before the actual generated singleton so this runs after ~VATS.
static struct ExitObserver
{
    ~ExitObserver()
    {
        assert(step == 5 && NiRefObject::ms_lObjectCount == 0);
        CheckBlocks(false);
    }
} observer;

#include "vats_lifecycle.inl"

static CameraShotExtra camera;
static FUN_00498910_shell animation;

FUN_00498910_shell* Actor::GetAnimation() const
{
    assert(this == &player);
    return &animation;
}

void FUN_00498910_shell::Animation_SpecialIdleFree(bool queued, bool force)
{
    assert(step == 0 && this == &animation && queued && !force);
    assert(active->pMeleeAttack == &idle && !active->commandList.IsEmpty());
    CheckBlocks(true);
    ++step;
}

void CameraShotExtra::BGSCameraShot_FreeCamera()
{
    assert(step == 1 && this == &camera && active->pCamera == this);
    assert(active->pCameraList == &cameras);
    assert(!active->pMeleeAttack && active->commandList.IsEmpty());
    assert(active->fCameraTimer == 3.0f && active->fCameraMinTimer == 2.0f);
    CheckBlocks(false);
    ++step;
}

void __cdecl ImageSpaceModifierInstance_Stop(ImageSpaceModifierInstance* effect)
{
    assert(!active->pCamera && !active->pCameraList);
    assert(active->fCameraTimer == 0.0f && active->fCameraMinTimer == 0.0f);
    assert(active->pTransitionImagespaceMod == &second);
    if (step == 2)
        assert(effect == &first && active->pImagespaceMod == &first);
    else
        assert(step == 3 && effect == &second && !active->pImagespaceMod);
    ++step;
}

class LightRecorder final : public ShadowSceneLight
{
    ~LightRecorder() override
    {
        assert(step == 4 && GetRefCount() == 0);
        ++step;
    }
};

static void CheckInitial(const VATS& owner)
{
    assert(!owner.commandList.m_item && !owner.commandList.m_pkNext);
    assert(!owner.eMode && !xiShotIndex && !owner.pCamera && !owner.pCameraList);
    assert(owner.fCameraTimer == 0.0f && owner.fCameraMinTimer == 0.0f);
    assert(!owner.pFirstProjectile && !owner.pLastProjectile && !owner.pMeleeAttack);
    assert(!owner.pImagespaceMod && !owner.pTransitionImagespaceMod);
    assert(!owner.spVATSLight.m_pObject && owner.bFirstVatsAttack && !owner.iKillCount);
    assert(!owner.pUnEquipWeapon && !owner.pUnEquipExtra);
}

static void QueueCommands(VATS& owner)
{
    // Three commands (one without hit data), two action payloads, two overflow nodes.
    unsigned n = 0;
    for (int i = 0; i < 3; ++i)
    {
        auto* cmd = new VATSCommand{};
        allocations[n++] = cmd;
        if (i != 1)
        {
            cmd->m_pActionObject = static_cast<HitData*>(::operator new(0x64));
            allocations[n++] = cmd->m_pActionObject;
        }
        owner.commandList.AddTail(cmd);
    }
    allocations[n++] = owner.commandList.GetNext();
    allocations[n++] = owner.commandList.GetNext()->GetNext();
    CheckBlocks(true);
}

static void Populate(VATS& owner)
{
    active = &owner;
    step = 0;
    DAT_011f21f0 = &player;
    owner.eMode = 4;
    owner.iKillCount = 7;
    owner.pCamera = &camera;
    owner.pCameraList = &cameras;
    owner.fCameraTimer = 3.0f;
    owner.fCameraMinTimer = 2.0f;
    owner.pImagespaceMod = &first;
    owner.pTransitionImagespaceMod = &second;
    owner.pMeleeAttack = &idle;
    owner.spVATSLight = new LightRecorder;
    assert(owner.spVATSLight->GetRefCount() == 1);
    QueueCommands(owner);
}

static void CheckPlacement()
{
    constexpr unsigned guard = 16;
    alignas(VATS) unsigned char bytes[guard + sizeof(VATS) + guard];
    std::memset(bytes, 0xa5, sizeof(bytes));
    xiShotIndex = 9;
    auto* owner = ::new (bytes + guard) VATS;
    CheckInitial(*owner);
    // PC 009C6A30 skips +30. Inspect the byte, never read an uninitialized bool.
    assert(bytes[guard + 0x30] == 0xa5);
    owner->ResetCameraShot();
    QueueCommands(*owner);
    owner->ProcessVATSCommands();
    assert(owner->commandList.IsEmpty());
    CheckBlocks(false);

    Populate(*owner);
    owner->ResetCameraShot();
    assert(step == 4 && !owner->pImagespaceMod && !owner->pTransitionImagespaceMod);
    assert(owner->eMode == 4 && owner->iKillCount == 7);
    assert(owner->spVATSLight->GetRefCount() == 1);
    owner->ResetCameraShot();
    assert(step == 4);
    owner->~VATS();
    assert(step == 5 && NiRefObject::ms_lObjectCount == 0);
    for (unsigned i = 0; i < guard; ++i)
        assert(bytes[i] == 0xa5 && bytes[guard + sizeof(VATS) + i] == 0xa5);
}

int main()
{
    assert(FnvMemory::Initialize());
    CheckInitial(g_011f2250);
    assert(!g_011f2250.bAiming);
    CheckPlacement();
    Populate(g_011f2250); // Leave the queue, camera, modifiers and last light reference for CRT shutdown.
}
