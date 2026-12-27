"""Expose the existing PC TESForm reads to Win32 callers (integration E404)."""
from x86_doors import edit

# Only audited TESForm/TESObject member expressions. Private record views
# (SavedForm, FNVHelper, etc.) and free __fastcall functions are separate.
CALLS = {
    'src/fallout/misc/saveload/bgssaveloadstructs.cpp': (3, 0),
    'src/fallout_shared/bgsworldlocation.cpp': (3, 0),
    'src/fallout_shared/pathfinding/pathfind.cpp': (0, 1),
    'src/fallout_shared/tes.cpp': (1, 0),
    'src/fallout_shared/tesconditionfunctions.cpp': (1, 7),
    'src/fallout_shared/tesfile.cpp': (2, 0),
    'src/fallout_shared/testopic.cpp': (0, 1),
    'src/staging/blk_00480000_od.cpp': (2, 0),
    'src/staging/blk_004a0000_od.cpp': (1, 0),
    'src/staging/blk_00500000_od.cpp': (1, 0),
    'src/staging/blk_00880000_od.cpp': (1, 0),
    'src/unmapped/as_object.cpp': (1, 0),
}


def port_form_reads(s, path):
    # 00401170 zero-extends +4; 00440DA0 tests the 0x800 flag at +8.
    # Both are nonvirtual. Remove declarations that hide their definitions.
    if path == 'include/TESForm.h':
        return edit(s, '    bool GetDisabled();\n', '')
    if path == 'include/TESBoundObject.h':
        return edit(s, '    int GetFormType() const;\n', '')
    if path == 'include/TESObject.h':
        return edit(s, '    int GetFormType() const;\n    unsigned int GetFormType();\n', '')
    if path == 'src/staging/blk_00460000_od.cpp':
        return edit(s, 'return form && form->FNV_GetFormType()', 'return form && form->GetFormType()')
    if path == 'src/staging/blk_00940000_od.cpp':
        return edit(s, 'apObject->FNV_GetFormType()', 'apObject->GetFormType()', 2)
    if path in CALLS:
        for prefix, count in zip(('FNV_', '_FNV_'), CALLS[path]):
            if count:
                s = edit(s, '->' + prefix + 'GetFormType()', '->GetFormType()', count)
    return s
