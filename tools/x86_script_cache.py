"""Connect the frame and worker cache resets to the data used by the real lookups."""
from x86_doors import block, edit

AI = 'src/fallout/ai/ailineartaskthreadmanager.cpp'
MAIN = 'src/fallout/misc/main.cpp'
LOAD = 'src/fallout/misc/saveload/bgssaveloadmanager.cpp'
SCRIPT = 'src/fallout_shared/tesscript.cpp'
IK = 'src/staging/blk_00c60000_od_o2_nood_variant_rtm_variant.cpp'
SCRIPT_HEADER = '#include "fnv_win32_script_cache.h"\n'
TIMER_HEADER = '#include "fnv_win32_foot_cast.h"\n'

# Offsets describe the PC layout inside each existing lookup view. The two
# compiler TLS objects need not be adjacent or have a fixed TLS base address.
REFS = """using RefCache = fnv_005ac4f0::TLSData;
static_assert(offsetof(RefCache, lastRefObj) == 0x27C);
static_assert(offsetof(RefCache, lastIndex) == 0x280);
static_assert(offsetof(RefCache, lastLocals) == 0x284);
static_assert(offsetof(RefCache, lastScript) == 0x288);

// @fnv 0x005ae270
void Script_ClearOptimizations()
{
    auto& cache = fnv_005ac4f0::g_tlsData;
    cache.lastScript = nullptr;
    cache.lastLocals = nullptr;
    cache.lastIndex = ~0u;
    cache.lastRefObj = nullptr;
}

"""

LOCALS = """static_assert(offsetof(TLS_Data_005a9140, pLastLocal) == 0x270);
static_assert(offsetof(TLS_Data_005a9140, uiLastID) == 0x274);
static_assert(offsetof(TLS_Data_005a9140, pLastLocals) == 0x278);

// @fnv 0x005a9d60
void ScriptLocals_ClearOptimizations()
{
    tls_005a9140.pLastLocals = nullptr;
    tls_005a9140.uiLastID = ~0u;
    tls_005a9140.pLastLocal = nullptr;
}

"""


def script_cache(text, path):
    if path == SCRIPT:
        text = block(text, '__declspec(thread) int DAT_tls;', 'struct FUN_00857bd0\n', REFS)
        text = block(text, '__declspec(thread) int tlsVar1;', 'namespace fnv_005aa6d0 {', LOCALS)
        return SCRIPT_HEADER + '#include <stddef.h>\n' + text
    if path == IK:
        return TIMER_HEADER + edit(text, 'DAT_01267db4, DAT_01267c1c;', 'DAT_01267db4;')
    if path not in (MAIN, AI, LOAD):
        return text
    for name in ('Script_ClearOptimizations', 'ScriptLocals_ClearOptimizations'):
        text = edit(text, 'void __cdecl ' + name + '();\n', '', 2 if path == AI else 1)
        if path == AI:
            text = edit(text, 'void __cdecl ' + name + '(void);\n', '')
        text = edit(text, '    ' + name + '();', '    ::' + name + '();', 3 if path == AI else 1)
    if path == MAIN:
        text = edit(text, 'extern "C" float DAT_01267c1c;', 'float DAT_01267c1c = 0.0f;')
        text = edit(text, 'void __cdecl bhkRagdollController_ResetFootCastTimer();\n', '')
        text = TIMER_HEADER + edit(text, '    bhkRagdollController_ResetFootCastTimer();',
                                   '    ::bhkRagdollController_ResetFootCastTimer();')
    return SCRIPT_HEADER + text
