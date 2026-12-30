"""Test the generated reference script sequence at its external boundaries."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_reference_script import INIT


def run():
    check('reference_script', r'''
#include <cassert>
#include <cstring>
static unsigned logpos;
static char trace[40];
void step(char c) { trace[logpos++]=c; trace[logpos]=0; }
struct AutoMemHelper {
    AutoMemHelper(unsigned id,bool on,const char* file,unsigned line) {
        assert(id==21 && on && line==0x196e && strstr(file,"TESObjectREFR.cpp"));
        step('M');
    }
    ~AutoMemHelper() { step('m'); }
};
struct ScriptLocals {} locals;
struct Script {
    ScriptLocals* GetOrCreateScriptLocals() { step('L'); return &locals; }
} script;
struct ExtraScript { Script* pScript; } extra;
struct BaseExtraList {
    ExtraScript* entry;
    ExtraScript* GetExtraData(unsigned char id) { assert(id==13); step('E'); return entry; }
};
struct FUN_00419ed0_shell {
    void ExtraDataList_SetScript(Script* p) { step('S'); assert(p==&script); extra.pScript=p; }
};
struct FUN_00419f80_shell {
    void ExtraDataList_SetScriptLocals(ScriptLocals* p) {
        assert(extra.pScript==&script && p==&locals); step('V');
    }
};
struct TESBoundObject {} primary, fallback;
struct TESContainer {} container;
struct TESObjectREFR {
    BaseExtraList list;
    bool deleted, overrideBase;
    bool IsDeleted() { step('D'); return deleted; }
    BaseExtraList* GetExtraData() { return &list; }
    virtual unsigned GetActorUnk0148() {
        step('B'); return overrideBase ? reinterpret_cast<unsigned>(&primary) : 0;
    }
    TESBoundObject* GetObjectReference() { step('F'); return &fallback; }
    void TESObjectREFR_InitScript();
};
static TESObjectREFR ref;
static bool scripted, hasContainer;
Script* TESScriptableForm_GetFormScript(TESBoundObject* p) {
    assert(p==(ref.overrideBase ? &primary : &fallback)); step('Q');
    return scripted ? &script : nullptr;
}
TESContainer* TESObjectREFR_HasContainer(TESObjectREFR* r) {
    assert(r==&ref); step('C'); return hasContainer ? &container : nullptr;
}
struct InventoryChanges {
    static InventoryChanges* CreateForReference(TESObjectREFR* r) {
        static InventoryChanges changes;
        assert(r==&ref); step('I'); return &changes;
    }
    void InventoryChanges_InitScripts() { step('R'); }
};
''' + method(source(INIT), 'void TESObjectREFR::TESObjectREFR_InitScript()') + r'''
int main() {
    for (int flags=0;flags<64;++flags) {
        logpos=0;
        ref.deleted=flags&1; ref.overrideBase=flags&2;
        ref.list.entry=flags&4 ? &extra : nullptr;
        extra.pScript=flags&8 ? &script : nullptr;
        scripted=flags&16; hasContainer=flags&32;
        bool existing=ref.list.entry && extra.pScript;
        ref.TESObjectREFR_InitScript();
        if (ref.deleted) assert(!strcmp(trace,"D"));
        else if (existing) assert(!strcmp(trace,"DMEm"));
        else {
            const char* p=trace;
            assert(!strncmp(p,"DMEB",4)); p+=4;
            if (!ref.overrideBase) assert(*p++=='F');
            assert(*p++=='Q');
            if (scripted) { assert(!strncmp(p,"SLV",3)); p+=3; }
            assert(!strcmp(p,hasContainer ? "CIRm" : "Cm"));
        }
    }
}
''')


if __name__ == '__main__':
    run()
