"""Win32 typed uses of the PC's folded identity function at 00464F30."""
import re

from x86_doors import edit


HEADER = '#include "fnv_x86_identity.h"\n'
TEXT = {
    'src/fallout/ai/actor.cpp': 1,
    'src/fallout/ai/lowprocess.cpp': 3,
    'src/fallout/ai/playercharacter.cpp': 3,
    'src/fallout/interface/interfacemanager.cpp': 2,
    'src/fallout/interface/menus/recipemenu.cpp': 1,
    'src/fallout/interface/menus/startmenu.cpp': 2,
    'src/fallout_shared/bipedanim.cpp': 2,
    'src/fallout_shared/facegen/bsfacegenmorphdata.cpp': 4,
    'src/fallout_shared/package.cpp': 1,
    'src/fallout_shared/packagelist.cpp': 2,
    'src/fallout_shared/tesdatahandler.cpp': 5,
    'src/fallout_shared/tesobjectcell_ctx2_variant.cpp': 2,
    'src/fallout_shared/tesobjectrefr.cpp': 1,
    'src/fallout_shared/tessaveloadgame.cpp': 3,
    'src/fallout_shared/tesscriptfunctions.cpp': 3,
    'src/fallout_shared/tesscriptrunmanager.cpp': 6,
    'src/fallout_shared/testopic.cpp': 1,
    'src/staging/blk_004a0000_od.cpp': 1,
    'src/staging/blk_004c0000_od.cpp': 15,
    'src/staging/blk_004c0000_od_ctx_variant.cpp': 13,
    'src/staging/blk_00980000_od.cpp': 8,
    'src/unmapped/r500assembler.cpp': 2,
}


def text_calls(s, path):
    # Remove only declarations with the audited text/Boolean signature.
    names = r'(?:PrepareScriptMessage|ActPrepareScriptMessage|ConvertFromUni|xFUN_00464f30)'
    decl = (r'(?m)^(?:extern )?(?:const char|char const)\* (?:__cdecl )?' + names
            + r'\((?:const char|char const)\*(?: \w+)?, bool(?: \w+)?\);\n')
    s = re.sub(decl, '', s)
    # Don't convert unrelated integer and mutable-pointer signatures.
    calls = r'\b(?:PrepareScriptMessage|ActPrepareScriptMessage|xFUN_00464f30)\('
    s, count = re.subn(calls, '::PrepareScriptMessage(', s)
    if path.endswith(('interfacemanager.cpp', 'recipemenu.cpp', 'bipedanim.cpp')):
        count += s.count('ConvertFromUni(')
        s = s.replace('ConvertFromUni(', '::PrepareScriptMessage(')
    if path == 'src/fallout/ai/playercharacter.cpp':
        s = edit(s, 'ConvertFromUni(::g_011cdd78.String(), false)', '::PrepareScriptMessage(::g_011cdd78.String(), false)')
        count += 1
    if path == 'src/staging/blk_004c0000_od.cpp':
        for arg in ('text', '&DAT_01020ebc', 'buffer', '*arr->FUN_00877a30(index4)'):
            s = edit(s, f'ConvertFromUni({arg}, false)', f'::PrepareScriptMessage({arg}, false)')
            count += 1
    if count != TEXT[path]:
        raise ValueError(f'{path}: expected {TEXT[path]} text calls, found {count}')
    return HEADER + s


def nav_calls(s):
    # Both the interior and packed grid key go through a one-word cdecl
    # function. 006B77E0 calls 006B78B0 or 006B7850 with the typed argument.
    for decl in ('unsigned int PrepareScriptMessage(int);', 'const char* __cdecl PrepareScriptMessage(const char*);'):
        s = edit(s, decl + '\n', '')
    s = edit(s, 'fnv_006b7850::PrepareScriptMessage(aiCellKey)', 'NavCellKey(aiCellKey)')
    s = edit(s, 'unsigned int NavMeshInfoMap::LookupScriptMessageValue(const char* pcScriptMessage)',
             'unsigned int NavMeshInfoMap::FindNavMeshInfoForInteriorCell(TESObjectCELL* cell)')
    s = edit(s, '(unsigned int)fnv_006b78b0::PrepareScriptMessage(pcScriptMessage)',
             'NavCellKey(reinterpret_cast<unsigned int>(cell))')
    s = edit(s, 'keyed by PrepareScriptMessage(s)', 'keyed by the interior cell pointer')
    s = edit(s, 'return LookupScriptMessageValue(apCell);', 'return FindNavMeshInfoForInteriorCell(apCell);')
    s = edit(s, 'return FindNavMeshInfoForCellKey(((fnv_006b77e0::DoorH*)apCell)->GetParentWorldSpace(),',
             'return reinterpret_cast<int>(FindNavMeshInfoForCellKey(static_cast<TESWorldSpace*>('
             '((fnv_006b77e0::DoorH*)apCell)->GetParentWorldSpace()),')
    s = edit(s, '((fnv_006b77e0::CellH*)apCell)->GetCellGridY()));',
             '((fnv_006b77e0::CellH*)apCell)->GetCellGridY())));')
    return HEADER + s


def port_identities(s, path):
    if path in TEXT:
        return text_calls(s, path)
    if path == 'src/staging/blk_00460000_od.cpp':
        anchor = 'int __cdecl ConvertFromUni(int a)\n{\n    return a;\n}'
        return HEADER + edit(s, anchor, anchor + '''

const char* __cdecl PrepareScriptMessage(const char* text, bool)
{
    return text;
}

unsigned int __cdecl NavCellKey(unsigned int key)
{
    return key;
}''')
    if path == 'include/NavMeshInfoMap.h':
        return edit(s, '''    int FindNavMeshInfoForCellKey(void* worldSpace, int cellKey);
    unsigned int LookupScriptMessageValue(const char* message);
    int LookupScriptMessageValue(TESObjectCELL* cell);''',
                    '    unsigned int FindNavMeshInfoForInteriorCell(TESObjectCELL* cell);')
    if path == 'src/fallout_shared/pathfinding/navmeshinfomap.cpp':
        return nav_calls(s)
    if path == 'src/gamebryo2.2/corelibs/nimain/nitmapbase_decls.h':
        return edit(s, 'const char* PrepareScriptMessage(const char*, bool);\n', HEADER)
    if path == 'src/gamebryo2.2/corelibs/nimain/nitmapbase.inl':
        cast = 'reinterpret_cast<unsigned int (__cdecl*)(TESObjectCELL*)>(PrepareScriptMessage)'
        s = edit(s, cast + '(cell)', 'NavCellKey(reinterpret_cast<unsigned int>(cell))')
        return edit(s, cast + '(reinterpret_cast<TESObjectCELL*>(apNavMeshInfo->iCellKey))',
                    'NavCellKey(apNavMeshInfo->iCellKey)')
    return s
