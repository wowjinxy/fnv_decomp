"""Win32 package door operations and linked door lock records."""
from x86_doors import block, edit


def payload(s, tag):
    start = s.index(tag + ' LockExtraData\n{')
    end = s.index('\n};', start) + 3
    return edit(s, s[start:end], '#include "fnv_win32_lock_data.h"')


def package_doors(s, path):
    if path == 'include/Actor.h':
        s = edit(s, '    void UpdateActorMovementState(bool);\n', '')
        return edit(s, 'void Actor_InitPackageLocations(int);',
                    'void Actor_InitPackageLocations(bool useInitial);')
    if path == 'src/fallout/misc/saveload/bgssaveloadgame.cpp':
        return edit(s, 'state.actor->UpdateActorMovementState(true);',
                    'state.actor->Actor_InitPackageLocations(true);')
    if path == 'src/staging/blk_00840000_od.cpp':
        return edit(s, 'a->Actor_InitPackageLocations(0);', 'a->Actor_InitPackageLocations(false);')
    if path == 'include/ExtraDataList.h':
        s = edit(s, 'class LockExtraData;', 'class LockExtraData;\nclass ExtraLock;')
        return edit(s, 'void SetLockData(LockExtraData* apLock);', 'ExtraLock* SetLockData(LockExtraData* apLock);')
    if path == 'src/fallout_shared/extradatalist.cpp':
        s = block(s, 'namespace fnv_00411b00 {', '// Sets the first four ints of pThis to zero',
                  '#include "fnv_win32_lock_data.h"\n#include "fnv_win32_lock_records.inl"\n\n')
        s = block(s, 'struct Extra2A_419050 : public LegacyExtraData', 'struct FUN_0041b0d0_cls', '')
        return block(s, 'struct LockExtraData;\nstruct FUN_004182b0_shell : public ExtraDataList', 'struct RadioReferenceData;', '''
static_assert(offsetof(ExtraLock, pLock) == 0x0c, "Win32 extra lock payload");

// @fnv 0x004182b0
LockExtraData* ExtraDataList::GetLock()
{
    auto* entry = static_cast<ExtraLock*>(GetExtraData(0x2a));
    return entry ? entry->pLock : nullptr;
}

''')
    # Use the class tag from ExtraLock.h; MSVC encodes it in pointer returns.
    # Leave the unrelated namespace-local LockExtraData views alone.
    if path == 'src/fallout/magic/lockeffect.cpp':
        s = payload(s, 'struct')
        s = edit(s, 'pLock->m_cOwner = (char)', 'pLock->m_uiLockState = (unsigned char)')
        s = edit(s, 'pLock->m_iArrayLength = 0;', 'pLock->pKey = nullptr;')
        return edit(s, 'pLock->m_cActionFlags', 'pLock->cFlags', 3)
    if path in ('src/staging/blk_00500000_od.cpp', 'src/fallout_shared/extradatalist_ctx_variant.cpp'):
        return payload(s, 'struct')
    if path in ('src/fallout_shared/doorlock.cpp', 'src/fallout_shared/extradataobjects.cpp'):
        return payload(s, 'class')
    if path == 'src/fallout_shared/tesobjectrefr.cpp':
        s = payload(s, 'struct')
        s = block(s, 'namespace fnv_005690a0 {', 'namespace fnv_0056aa10 {', '')
        s = block(s, 'struct FUN_00569160_shell : public TESObjectREFR', '// @fnv 0x00569b80',
                  '#include "fnv_win32_package_locks.inl"\n\n')
        return block(s, 'namespace fnv_005789b0 {', '// @fnv 0x00579200', '')
    if path == 'src/fallout_shared/package.cpp':
        return edit(s, '#include "fnv_win32_package_location.inl"', '''#include "fnv_win32_package_location.inl"
static_assert(offsetof(TESPackage, PackData) == 0x1c, "Win32 package flags");

// @fnv 0x005394a0
bool TESPackage::TESPackage_GetLockDoorsAtStart()
{
    return (PackData & 8) != 0;
}''')
    if path == 'src/fallout/ai/actor.cpp':
        s = block(s, 'namespace fnv_008a6a40 {', 'namespace fnv_008a7a90 {',
                  '#include "../../../include/LowProcess.h"\n#include "../../../include/TESDataHandler.h"\n'
                  '#include "fnv_win32_package_doors.inl"\n\n')
        s = block(s, 'namespace fnv_00893340 {', 'int __fastcall _FNV_GetFormType(void* pThis);',
                  '''#include "fnv_startup_state.h"
static_assert(offsetof(Actor, pCurrentProcess) == 0x68, "Win32 current process");
static_assert(offsetof(Actor, pInitialPackage) == 0x198, "Win32 initial package");
#include "fnv_win32_actor_package_init.inl"

''')
        return edit(s, '\n    Actor_UnlockLockDoorsProcedure();',
                    '\n    reinterpret_cast<::Actor*>(this)->RefreshPackageState();')
    return s
