"""Win32 AI package type reads. Keep private views separate from TESPackage."""
from x86_doors import edit


# Each selected caller uses TESPackage for all of its FUN_0041ca90 calls.
# Other functions in the same units use unrelated local declarations.
CALLERS = {
    'src/fallout/ai/highprocess.cpp': {
        '008e7c70': 4, '008ecf20': 1, '008ed420': 1, '008ebc60': 4,
        '008e0f80': 3, '008e8600': 6, '008f2610': 1, '00902290': 1,
        '008eeec0': 22, '008e9640': 8, '008e5e90': 7, '008f7070': 3,
        '008f3940': 1, '008dddf0': 1, '008f4020': 3, '008da420': 1,
    },
    'src/fallout/ai/middlehighprocess_gs_nogs_rtm_variant.cpp': {'00917df0': 1},
    'src/fallout/interface/menus/companionwheelmenu.cpp': {'00756980': 3},
}


def port_package(s, path):
    if path == 'src/fallout_shared/package.cpp':
        return s + '\n#include "fnv_x86_package.inl"\n'
    if path == 'src/fallout/ai/middlelowprocess.cpp':
        s = edit(s, 'extern int DAT_0119bcb0[];\n', '')
        s = edit(s, 'const char* ConvertFromUni(int a, int b);\n', '')
        s = edit(s, 'ConvertFromUni(DAT_0119bcb0[GetAssignedPackage()->GetProcType()], 0)',
                 '::PrepareScriptMessage(::g_packageTypeNames[GetAssignedPackage()->GetProcType()], false)', 3)
        s = edit(s, '    int GetProcType();\n', '')
        for ptr, count in [('GetAssignedPackage()', 4), ('pPkg', 2)]:
            s = edit(s, ptr + '->GetProcType()', f'reinterpret_cast<::TESPackage*>({ptr})->GetPackType()', count)
        return ('#include "fnv_x86_identity.h"\n#include "TESPackage.h"\n'
                'extern const char* g_packageTypeNames[];\n' + s)
    for addr, count in CALLERS.get(path, {}).items():
        start = s.index('// @fnv 0x' + addr)
        end = s.index('\n}', start)
        body = edit(s[start:end], '->FUN_0041ca90()', '->GetPackType()', count)
        s = s[:start] + body + s[end:]
    return s
