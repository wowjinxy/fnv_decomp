"""Test the Win32 actor reads and the startup script action-list handoff."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check


def run():
    actor = source('src/fallout/ai/actor.cpp')
    process = source('src/fallout/ai/processlists.cpp')
    init = method(process, 'void FnvAI::InitPackageLocations()')
    assert init.index('Script_InitActionList(actor, &actor->m_Extra);') < init.index('actor->FUN_00440d80()')
    routines = '\n'.join((
        method(actor, 'bool ::TESForm::IsDeleted()'),
        method(actor, 'bool Actor::FUN_00440d80()'),
        method(actor, 'void* Actor::BSFile_GetDevice()'),
        method(actor, 'BaseForm* Actor::BGSSaveFormBuffer_GetForm()'),
        method(source('src/fallout_shared/extradatalist.cpp'), 'ScriptLocals* ExtraDataList::ExtraDataList_GetScriptLocals()'),
        method(source('src/fallout_shared/tesscript.cpp'), 'void __cdecl Script_InitActionList('),
    ))
    check('actor_fields', r'''
#include <cassert>
struct BaseForm {};
struct Script {};
struct ScriptLocals { Script* m_pMasterScript; void* m_pActionList; };
struct BSExtraData {};
struct ExtraScript : BSExtraData { ScriptLocals* m_pLocals; };
struct ExtraDataList {
    ExtraScript* entry;
    int lookups;
    BSExtraData* GetExtraData(unsigned char type) {
        assert(type == 0x0D);
        ++lookups;
        return entry;
    }
    ScriptLocals* ExtraDataList_GetScriptLocals();
};
struct TESForm { unsigned iFormFlags; bool IsDeleted(); };
struct TESObjectREFR : TESForm {
    struct { void* m_pPlacedObject; } data;
    ExtraDataList m_Extra;
};
struct Actor : TESObjectREFR {
    void* BSFile_GetDevice();
    BaseForm* BGSSaveFormBuffer_GetForm();
    bool FUN_00440d80();
};
struct ScriptRunManager {
    int calls;
    Script* script;
    TESObjectREFR* owner;
    ScriptLocals* target;
    static ScriptRunManager* Instance() {
        static ScriptRunManager manager{};
        return &manager;
    }
    bool ScriptRunManager_InitActionList(Script* code, TESObjectREFR* object, ScriptLocals* locals) {
        ++calls;
        script = code;
        owner = object;
        target = locals;
        locals->m_pActionList = this;
        return true;
    }
};
''' + routines + r'''
int main() {
    Actor actor{};
    auto& extra = actor.m_Extra;
    assert(actor.BSFile_GetDevice() == &extra && !actor.BGSSaveFormBuffer_GetForm());
    BaseForm placed[2];
    for (auto& form : placed) {
        actor.data.m_pPlacedObject = &form;
        assert(actor.BGSSaveFormBuffer_GetForm() == &form);
    }
    actor.iFormFlags = ~0x20u;
    assert(!actor.FUN_00440d80());
    actor.iFormFlags = 0x20;
    assert(actor.FUN_00440d80() && actor.iFormFlags == 0x20);
    auto* manager = ScriptRunManager::Instance();
    Script_InitActionList(&actor, nullptr);
    Script_InitActionList(&actor, &extra);
    assert(extra.lookups == 1 && !manager->calls);
    ExtraScript instance{};
    extra.entry = &instance;
    Script_InitActionList(&actor, &extra);
    assert(extra.lookups == 2 && !manager->calls);
    Script script;
    ScriptLocals locals{&script, nullptr};
    instance.m_pLocals = &locals;
    Script_InitActionList(&actor, &extra);
    assert(extra.lookups == 4 && manager->calls == 1 && manager->target == &locals);
    assert(manager->owner == &actor && manager->script == &script);
    Script_InitActionList(&actor, &extra);
    assert(extra.lookups == 6 && manager->calls == 1 && locals.m_pActionList == manager);
}
''')


if __name__ == '__main__':
    run()
