"""Restore Win32 TES tag ownership across the recovered per-function scopes."""
from x86_curve_owners import definition
from x86_doors import edit

SHARED = 'src/fallout_shared/'
FACE = SHARED + 'facegen/'
# 0045B020 / 0045B050 call these four constructor / cleanup pairs in order.
# Each owns a separate 4-byte NiFixedString, not a borrowed character buffer.
OWNERS = {
    FACE + 'bsfacegenanimationdata.cpp': ('011d5744', '00649ec0'),
    FACE + 'bsfacegenmodel.cpp': ('011d5b50', '0065c5f0'),
    FACE + 'bsfacegenmorphdata.cpp': ('011d5b8c', '006627e0'),
    SHARED + 'bgsaddonnode.cpp': ('011c8058', '004f9360'),
}
READERS = {
    'src/staging/blk_00640000_od.cpp': ('011d5744', '006499d0', 'int', 'Get_Ni_FAD'),
    SHARED + 'tesnpc.cpp': ('011d5b50', '00607340', 'BSFadeNode*', 'BSFaceGenModelExtraData_GetTag'),
    FACE + 'bsfacegenmanager.cpp': ('011d5b8c', '00653460', 'void*', 'BSFaceGenBaseMorphExtraData_GetTag'),
}


def ungroup(text, addr):
    text = edit(text, 'namespace fnv_' + addr + ' {\n', '')
    return edit(text, '}  // namespace fnv_' + addr + '\n', '')


def tes_tags(text, path):
    if path in READERS:
        slot, address, old, getter = READERS[path]
        if address != '006499d0':
            text = ungroup(text, address)
        linkage = 'extern "C"' if old == 'void*' else 'extern'
        text = edit(text, f'{linkage} {old} DAT_{slot};',
                    f'extern NiFixedString* DAT_{slot};')
        text = edit(text, f'{old} __cdecl {getter}()', f'const NiFixedString& __cdecl {getter}()')
        return edit(text, f'return DAT_{slot};', f'return *DAT_{slot};')
    if path not in OWNERS:
        return text

    slot, address = OWNERS[path]
    prefix = 'NiFixedString_UpdateState_' if address == '0065c5f0' else 'Object_UpdateFields_'
    if address != '0065c5f0':
        text = ungroup(text, address)
    decl = f'extern NiFixedString* DAT_{slot};'
    # FAD, FMD and FOD also redeclare the slot at shutdown.
    if slot != '011c8058':
        before, _, after = text.rpartition(decl + '\n')
        text = before + after
    text = edit(text, decl, f'NiFixedString* DAT_{slot} = nullptr;')
    if slot == '011d5b8c':
        # 00662760 pushes 0105F3C0, not the address of a pointer to text.
        text = edit(text, 'extern char const* const g_011d37c8_arg1;\n', '')
        text = edit(text, 'new NiFixedString((char const*)&g_011d37c8_arg1)', '::new NiFixedString("FOD")')
    signature = 'void ' + prefix + address + '()'
    return edit(text, definition(text, signature), signature + f'''
{{
    if (auto* tag = DAT_{slot})
        tag->NiFixedString_ScalarDtor(1);
    DAT_{slot} = nullptr;
}}''')
