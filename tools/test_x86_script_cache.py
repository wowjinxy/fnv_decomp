"""Exercise the generated cache readers and resets with distinct lookup results."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_script_cache import MAIN, SCRIPT


def run():
    cpp = source(SCRIPT)
    main = source(MAIN)
    locals_view = cpp[cpp.index('struct TLS_Data_005a9140'):cpp.index('// Looks up a script local variable')]
    refs_view = cpp[cpp.index('struct TLSData\n'):cpp.index('} // namespace fnv_005ac4f0')]
    check('script_cache', '\n'.join((
        PRELUDE, locals_view, 'namespace fnv_005ac4f0 {', refs_view, '}',
        method(cpp, 'double ScriptLocals::GetVariable('),
        method(cpp, 'ScriptReferencedObject* Script::GetReferencedObject('),
        method(cpp, 'void Script_ClearOptimizations()'),
        method(cpp, 'void ScriptLocals_ClearOptimizations()'),
        method(main, 'float DAT_01267c1c = 0.0f;'), TEST)))


PRELUDE = r"""
#include <cassert>
#include <cstddef>
#include <thread>
#include "fnv_win32_script_cache.h"
#include "fnv_win32_foot_cast.h"

struct Script;
struct ScriptLocalVariable { unsigned uiID; double fValue; };
struct ScriptReferencedObject { unsigned padding[3], id; };
struct TESForm {
    unsigned GetFormID() { return 1; }
    const char* GetName() { return ""; }
    static TESForm* GetFormByID(unsigned) { assert(false); return nullptr; }
};
struct ScriptLocals : TESForm { double GetVariable(unsigned, Script*); };
struct TESObjectREFR { void* GetExtraData() { return this; } };
struct Script : TESObjectREFR {
    unsigned padding[7], count;
    ScriptReferencedObject* GetReferencedObject(unsigned, ScriptLocals*);
};
static_assert(offsetof(Script, count) == 0x1c);
const char DAT_01015890[] = "";
int DAT_011cae50;
void Warning(const char*, ...) { assert(false); }
thread_local ScriptLocalVariable* localResult;
thread_local ScriptReferencedObject* refResult;
bool _ref_008256d0(unsigned) { return false; }
ScriptLocalVariable** _ref_006815c0(unsigned) { return &localResult; }
unsigned _ref_00726070(unsigned) { return 0; }
namespace fnv_005ac4f0 {
bool _ref_008256d0(void*) { return false; }
void* _ref_00726070(void*) { return nullptr; }
ScriptReferencedObject** _ref_006815c0(void*) { return &refResult; }
void Script_GetNumericIDFromDouble(unsigned*, double*) { assert(false); }
}
"""

TEST = r"""
void exercise(bool nested)
{
    Script script{};
    script.count = 1;
    ScriptLocals locals;
    ScriptLocalVariable a{12, 3.0}, b{12, 9.0};
    ScriptReferencedObject p{}, q{};
    auto& refs = fnv_005ac4f0::g_tlsData;
    auto& vars = tls_005a9140;
    vars.pad[0x26f] = 73;
    refs.padding[0x27b] = 97;
    localResult = &a;
    refResult = &p;
    assert(locals.GetVariable(12, &script) == 3.0);
    assert(script.GetReferencedObject(1, &locals) == &p);
    localResult = &b;
    refResult = &q;
    if (!nested) std::thread(exercise, true).join();
    assert(locals.GetVariable(12, &script) == 3.0);
    assert(script.GetReferencedObject(1, &locals) == &p);
    Script_ClearOptimizations();
    assert(!refs.lastScript && !refs.lastLocals && !refs.lastRefObj && refs.lastIndex == ~0u);
    assert(locals.GetVariable(12, &script) == 3.0);
    assert(script.GetReferencedObject(1, &locals) == &q);
    refResult = &p;
    ScriptLocals_ClearOptimizations();
    assert(!vars.pLastLocal && !vars.pLastLocals && vars.uiLastID == ~0u);
    assert(locals.GetVariable(12, &script) == 9.0);
    assert(script.GetReferencedObject(1, &locals) == &q);
    Script_ClearOptimizations();
    ScriptLocals_ClearOptimizations();
    assert(vars.pad[0x26f] == 73 && refs.padding[0x27b] == 97);
}

int main()
{
    assert(DAT_01267c1c == 0);
    DAT_01267c1c = 4.25f;
    exercise(false);
    assert(DAT_01267c1c == 4.25f);
    bhkRagdollController_ResetFootCastTimer();
    assert(DAT_01267c1c == 0);
}
"""


if __name__ == '__main__':
    run()
