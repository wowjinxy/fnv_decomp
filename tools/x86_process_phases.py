"""Win32: bind the combined and split AI workers to the PC process owner."""
from x86_doors import block, edit

WORKERS = 'src/fallout/ai/ailineartaskthreadmanager.cpp'
PROCESSES = 'src/fallout/ai/processlists.cpp'
FRAME = 'src/fallout/misc/main.cpp'
MAGIC = 'src/fallout/ai/actor_magic.cpp'
ACTOR = 'src/fallout/ai/actor.cpp'
FORM = 'src/fallout_shared/tesform.cpp'
CALENDAR = 'src/fallout/misc/calendar.cpp'
OWNER = '#include "../../../include/ProcessLists.h"\nextern ProcessLists g_processLists; // 011E0E80\n'


def workers(text):
    text = edit(text, '#include "../../../include/SkyObject.h"\n', OWNER + '''#include <cstddef>
static_assert(sizeof(ProcessLists) == 0x103e0);
static_assert(offsetof(ProcessLists, m_kMobileObjectProcessList) == 4);
static_assert(offsetof(ProcessLists, kUpdateLock) == 0x10320); // 011F11A0
''')
    text = edit(text, 'extern RecursiveSpinLock DAT_011f11a0;\n', '')
    text = edit(text, 'DAT_011f11a0.', '::g_processLists.kUpdateLock.', 6)
    text = edit(text, 'extern int DAT_011e0e80;\n', '', 3)
    text = edit(text, '''struct FUN_009784c0_shell
{
    void ProcessLists_RunActorMagicUpdates();
};
''', '', 2)
    text = block(text, '// ProcessListsView: unit-local view (declares only what 0x008c7bd0',
                 'struct GlobalObject_0096d020', '')
    text = edit(text, '    void RunActorUpdates();\n', '')
    text = edit(text, '    void ProcessLists_RunActorAnimationUpdates();\n', '', 2)
    for view, phase, count in (
            ('GlobalObject_0096d020', 'ProcessLists_RunActorAnimationUpdates', 1),
            ('ProcessListsView', 'ProcessLists_RunActorAnimationUpdates', 1),
            ('FUN_009784c0_shell', 'ProcessLists_RunActorMagicUpdates', 2),
            ('ProcessListsView', 'RunActorUpdates', 2)):
        text = edit(text, f'reinterpret_cast<{view}*>(&DAT_011e0e80)->{phase}();',
                    f'::g_processLists.{phase}();', count)
    text = edit(text, 'reinterpret_cast<SkyObject*>(&DAT_011e0e80)->Update(0.0f, 0);',
                '::g_processLists.AfterMovement_008D0600(0.0f, 0);', 2)
    # Keep the remaining private method declarations until their targets are
    # verified. They use the same ECX, not a separate int in each namespace.
    return edit(text, '&DAT_011e0e80', '&::g_processLists', 10)


def phases(text):
    # 0086E9F5 uses the same process owner as the worker phases. At
    # 00978550 the loop re-reads the tail after every script and ignores
    # 00565870's Boolean result, including when it is false.
    text = block(text, 'namespace fnv_00978550 {', '// @fnv 0x00978550', '')
    text = edit(text, '}  // namespace fnv_00978550\n', '')
    text = edit(text, 'void FUN_00978550_shell::ProcessLists_RunActorScripts()\n{',
                'void ProcessLists::RunActorScripts()\n{\n    auto& arr = m_kMobileObjectProcessList;')
    text = edit(text, 'reinterpret_cast<MobileObjectExt*>(actor)->TESObjectREFR_RunScript();',
                'actor->TESObjectREFR_RunScript();')
    # The PC clock is separate from the singleton. 0096D4B0 writes it;
    # 009754FB passes that same float's address to save-game loading.
    text = block(text, 'struct FUN_0096d490_shell : public ProcessLists',
                 '// @fnv 0x0096d490', 'float DAT_011e0e2c = 0.0f;\n\n')
    text = edit(text, 'float FUN_0096d490_shell::ProcessLists_GetSystemTimeClock()',
                'float ProcessLists::ProcessLists_GetSystemTimeClock()')
    text = edit(text, '''struct FUN_009784c0_shell : public ProcessLists
{
    void ProcessLists_RunActorMagicUpdates();
};
''', '')
    text = edit(text, 'void FUN_009784c0_shell::ProcessLists_RunActorMagicUpdates()',
                'void ProcessLists::ProcessLists_RunActorMagicUpdates()')
    text = block(text, 'class ProcessLoopObject;', '// @fnv 0x0096cca0', '''#include <cstddef>
static_assert(offsetof(TESObjectCELL, cCellState) == 0x26);
static_assert(offsetof(Actor, bProcessMe) == 0xbc);

// @fnv 0x008d0600
// PC thiscall: saves ECX to the stack and returns (ret 8). No object
// access, virtual dispatch or writes. This is not SkyObject::Update.
void ProcessLists::AfterMovement_008D0600(float, int)
{
}

''')
    return block(text, 'void FUN_0096cca0_shell::ProcessLists_RunActorAnimationUpdates()',
                 'struct ProcActorStub', '''void ProcessLists::ProcessLists_RunActorAnimationUpdates()
{
    for (unsigned int i = m_kMobileObjectProcessList.GetHead(PROCESS_TYPE_PROCESS_TYPE_HIGH);
         i < m_kMobileObjectProcessList.GetTail(PROCESS_TYPE_PROCESS_TYPE_HIGH); ++i)
    {
        MobileObject* object = m_kMobileObjectProcessList.GetItem(i);
        if (!object || !object->IsActor())
            continue;
        Actor* actor = static_cast<Actor*>(object);
        TESObjectCELL* cell = static_cast<TESObjectREFR*>(object)->GetParentCell();
        const TESForm* form = object;
        // 00440D80 tests 0x20 (IsDeleted), not GetDeleted's 0x02.
        // 00450FF0 checks state 6, not the broader loaded-or-attached test.
        if (object->GetNiNode() && !form->IsDeleted() && !form->GetDisabled() &&
            cell && cell->cCellState == 6 && actor->bProcessMe)
            object->Unk_9A(0.0f);
    }
}

''')


def magic(text):
    text = block(text, '// ActorDeletionQueue_actor_magic: local type',
                 '#include "../../../include/AutoMemContext.h"', '')
    text = edit(text, 'extern ActorDeletionQueue_actor_magic DAT_011e0e80;\n', '')
    text = edit(text, '#include "../../../include/Actor.h"\n',
                '#include "../../../include/Actor.h"\n#include "fnv_actor_cache.h"\n'
                '#include "../../../include/BSAnimGroupSequence.h"\n' + OWNER + '''
static_assert(offsetof(BSAnimGroupSequence, m_spAnimGroup) == 0x74);
static_assert(offsetof(TESAnimGroup, sType) == 0x10);
static_assert(offsetof(TESForm, iFormFlags) == 8);
''')
    text = edit(text, 'DAT_011e0e80.ProcessLists_GetSystemTimeClock()',
                '::g_processLists.ProcessLists_GetSystemTimeClock()')
    text = edit(text, '((XGlob17*)&DAT_011e0e80)', '((XGlob17*)&::g_processLists)')
    text = edit(text, 'if (TESForm_IsStillLoading())', 'if (TESForm::IsStillLoading())')
    text = edit(text, '    bool GetCachedFlag(unsigned int);\n', '')
    text = edit(text, '((ActorMagicProcess*)pCurrentProcess)->GetCachedFlag(',
                'reinterpret_cast<const FnvProcessCache*>(pCurrentProcess)->HasCachedFlag(', 2)
    text = edit(text, '        NiControllerSequence* sequence = ((ActorMagicProcess*)GetProcess())->GetCurrentSequence();',
                '''        const auto* sequence = static_cast<const BSAnimGroupSequence*>(
            ((ActorMagicProcess*)GetProcess())->GetCurrentSequence());''')
    text = edit(text, 'switch (sequence->GetAnimGroup()->GetType())',
                'const TESAnimGroup* group = sequence->GetAnimGroup();\n            switch (group->GetType())')
    # PC operands are doubles except the fixed short timestep. 010290D0
    # contains 3FD3333340000000 (a widened float, not the double 0.3).
    for addr, kind, literal, uses in (
            ('01012640', 'double', '3600.0', 1), ('01012060', 'double', '0.0', 3),
            ('010290d0', 'double', 'static_cast<double>(0.3f)', 1),
            ('01017d00', 'float', '0.001f', 1)):
        text = edit(text, f'extern {kind} DAT_{addr};\n', '')
        text = edit(text, 'DAT_' + addr, literal, uses)
    return text


def actor(text):
    text = '#include "../../../include/ActorValue.h"\n' + text
    text = block(text, 'struct FUN_00893500_shell : public Actor', '// @fnv 0x00893500', '')
    text = block(text, 'float FUN_00893500_shell::Actor_GetFatigue()', '\n}', '''float Actor::GetFatigue()
{
    return static_cast<ActorValueOwner*>(this)->GetCurrentActorValue(ActorValue::ActorValue__Index_FATIGUE);''')
    text = block(text, 'class ActorMagicProcess\n', 'bool __fastcall ExtraDataList_GetGhost', '')
    return block(text, '    return *(ActorMagicProcess**)((char*)this + 0x68)', '\n}', '''    const auto* process = reinterpret_cast<const FnvProcessCache*>(pCurrentProcess);
    return process ? process->HasCachedFlag(0x10000000)
                   : ExtraDataList_GetGhost(reinterpret_cast<::ExtraDataList*>(GetExtraData()));''')


def process_phases(text, path):
    if path == MAGIC:
        return magic(text)
    if path == ACTOR:
        return actor(text)
    if path == FORM:
        text = block(text, 'struct FUN_00576d30_shell : public TESForm', '// @fnv 0x00576d30', '')
        return edit(text, 'bool FUN_00576d30_shell::TESForm_IsStillLoading()',
                    'bool TESForm::IsStillLoading() const')
    if path == CALENDAR:
        text = block(text, 'struct FUN_008aced0_cv\n', '// @fnv 0x008aced0', '#include "fnv_actor_cache.h"\n')
        return block(text, 'bool FUN_008aced0_cls::HasCachedFlag(', '\n}', '''bool FnvProcessCache::HasCachedFlag(unsigned mask) const
{
    return values && (values->valid & mask) != 0;''')
    if path == 'include/ProcessLists.h':
        return edit(text, '    void RunActorUpdates();', '''    void RunActorUpdates();
    void RunActorScripts();
    void ProcessLists_RunActorMagicUpdates();
    void AfterMovement_008D0600(float, int);''')
    if path == WORKERS:
        return workers(text)
    if path == PROCESSES:
        return phases(text)
    if path == FRAME:
        text = edit(text, '#include "../../../include/ProcessLists.h"\n', OWNER)
        text = edit(text, '    void FUN_008d0600(float, int);\n', '')
        text = edit(text, 'DAT_011e0e80.FUN_008d0600(0.0f, 0);',
                    '::g_processLists.AfterMovement_008D0600(0.0f, 0);')
        # 86E9EB..86EABB uses the same lock and process owner as the workers.
        # Leave the later ShadowLock (011F1180) and private calls distinct.
        text = edit(text, 'extern Service DAT_011f11a0;\nextern Service DAT_011e0e80;',
                    'static_assert(offsetof(ProcessLists, kUpdateLock) == 0x10320);')
        text = edit(text, '    void BSSpinLock_Lock(int);\n    void ProcessLists_RunActorScripts();\n', '')
        text = edit(text, 'DAT_011e0e80.ProcessLists_RunActorScripts();', '::g_processLists.RunActorScripts();')
        text = edit(text, '    void FUN_0096e9b0();\n    void BSSpinLock_Unlock();',
                    '    void FUN_0096e9b0();')
        text = edit(text, 'DAT_011f11a0.BSSpinLock_Lock(0);', '::g_processLists.kUpdateLock.Lock(0);')
        text = edit(text, 'DAT_011f11a0.BSSpinLock_Unlock();', '::g_processLists.kUpdateLock.Unlock();')
        for name, count in (('FUN_009777a0', 2),
                            ('ProcessLists_ChangeProcessLevelTempList', 2), ('FUN_0096e9b0', 2)):
            text = edit(text, f'DAT_011e0e80.{name}();',
                        f'reinterpret_cast<Service*>(&::g_processLists)->{name}();', count)
        return text
    return text
