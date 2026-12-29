"""Win32 BSMain SDM: one interned name owner per type, shared by init, lookup and kill."""
from x86_doors import block, edit

HEADER = '#include "fnv_win32_main_sdm.h"\n'
TEXTURE = '#include "fnv_win32_texture_data.h"\n'
MAIN = 'src/staging/blk_00c40000_od'
ARRAY = 'src/staging/blk_00c60000_od'
FURNITURE = 'src/gamebryo2.2/corelibs/nimain/niintegersextradata_ob1_variant.cpp'

OWNERS = '''// 00C5D4E0 / 00C5D520 guard the same seven slots, in the same order.
static unsigned char DAT_01204364;
NiFixedString* DAT_012043ec = nullptr;
NiFixedString* DAT_012031e4 = nullptr;
NiFixedString* DAT_012031c0 = nullptr;
NiFixedString* DAT_012043ac = nullptr;
NiFixedString* DAT_01204374 = nullptr;
NiFixedString* DAT_01202ddc = nullptr;
static_assert(sizeof(NiFixedString) == 4);
'''


def export_sdm(text, address):
    # Discard the packet's local declarations, retain its actual body.
    name = 'namespace fnv_' + address
    text = block(text, name + ' {', '// @fnv 0x' + address, '')
    return edit(text, '}  // ' + name + '\n', '')


def main_sdm(text, path):
    if path in (MAIN + '.cpp', MAIN + '_ehs_ob1_noehsc_variant.cpp', MAIN + '_ob1_variant.cpp'):
        # Both flag variants also carry a copy of the old C linkage.
        text = block(text, 'extern "C" void __cdecl BSAttachPoints_InitSDM();',
                     'extern "C" unsigned char DAT_01204364;', '')
        text = edit(text, 'extern "C" unsigned char DAT_01204364;\n', '')
        text = edit(text, 'extern unsigned char DAT_01204364;\n', '')
        text = HEADER + text
    if path == MAIN + '.cpp':
        text = block(text, 'struct BSTextureData : NiExtraData {', '// Destructs a BSTextureData object,', TEXTURE)
        text = edit(text, '// @fnv 0x00c5d4e0', OWNERS + '\n// @fnv 0x00c5d4e0')
        return block(text, 'void __cdecl Runtime_ReleaseStorage_00c655d0();', '// @fnv 0x00c5d520', '')
    if path == MAIN + '_ehs_ob1_noehsc_variant.cpp':
        text = block(text, 'struct BBXHeap\n', '// @fnv 0x00c55200', '')
        return edit(text, 'new BBXRef("BBX")', 'new NiFixedString("BBX")')
    if path == MAIN + '_ob1_variant.cpp':
        text = edit(text, 'extern NiFixedString* g_pkString_c55;\n', '')
        text = edit(text, 'g_pkString_c55', 'DAT_012031e4', 2)
        text = edit(text, 'extern int DAT_012031e4;\n', '')
        text = edit(text, '(NiFixedString*)DAT_012031e4', 'DAT_012031e4')
        for addr in ('00c5f240', '00c5f2e0', '00c435a0'):
            text = export_sdm(text, addr)
        text = edit(text, 'str_010c3194', '"TXD"')
        # 00C5ED18 passes the wrapper itself to NiExtraData(00A7B440).
        text = block(text, 'struct NiSmallValue\n', '// @fnv 0x00c5ecf0',
                     TEXTURE + '#include "fnv_win32_texture_array.inl"\n')
        return edit(text, 'FUN_00c5ecf0::FUN_00c5ecf0() : NiBaseStandIn(c5ecf0_base_arg()), m_0c()',
                    'BSTextureData::BSTextureData() : NiExtraData(*DAT_01204374), pObjects()')
    if path == FURNITURE:
        return HEADER + export_sdm(text, '00c546c0')
    if path == ARRAY + '_ob1_variant.cpp':
        text = export_sdm(text, '00c65530')
        text = edit(text, 'extern NiFixedString* DAT_012043ec;\n', '')
        text = edit(text, 'namespace fnv_00c655d0 {\n', '', 2)
        text = block(text, 'extern const char* DAT_0109b220;\nextern MemoryManager DAT_011f6238;\n}',
                     '// @fnv 0x00c655d0', '')
        text = edit(text, '}  // namespace fnv_00c655d0\n', '')
        text = export_sdm(text, '00c618f0')
        text = edit(text, 'str_010c36b0', '"PAP"')
        text = edit(text, 'extern const char* DAT_012043ec;\n', '')
        text = block(text, 'struct ModBase64d\n', 'struct ArrBase64d\n', '')
        text = block(text, 'inline const char* GetDefaultName64d()', 'struct FUN_00c64de0 : ModBase64d', '')
        text = edit(text, 'struct FUN_00c64de0 : ModBase64d', 'struct FUN_00c64de0 : NiExtraData')
        text = edit(text, 'ModBase64d(GetDefaultName64d())', 'NiExtraData(*DAT_012043ec)')
        text = edit(text, '// @fnv 0x00c64de0', 'static_assert(offsetof(FUN_00c64de0, m_kArray) == 0x0c);\n// @fnv 0x00c64de0')
        text = edit(text, 'extern NiFixedString g_kExtraName62;\n', '')
        return HEADER + edit(text, '*reinterpret_cast<const NiFixedString*>(static_cast<const char*>(g_kExtraName62))',
                             '*DAT_012043ac')
    if path == ARRAY + '.cpp':
        text = export_sdm(text, '00c61990')
        return HEADER + block(text, '    S61990Obj* ptr =', '\n}',
                              '    delete DAT_012043ac;\n    DAT_012043ac = nullptr;')
    if path == 'src/bsshader/shadowscenelight.cpp':
        text = edit(text, 'extern const void* DAT_012031e4;\n', '')
        return HEADER + edit(text, '*reinterpret_cast<const NiFixedString*>(DAT_012031e4)', '*DAT_012031e4', 2)
    # Preserve the existing Win32 integer ABI at the outer boundary.
    if path == 'src/fallout_shared/tesobject.cpp':
        text = edit(text, 'extern int DAT_012031e4;\n', '')
        return HEADER + edit(text, 'return DAT_012031e4;', 'return reinterpret_cast<int>(DAT_012031e4);')
    if path == 'src/staging/blk_00b80000_o2.cpp':
        text = edit(text, 'extern int DAT_012031e4;\n', '')
        return HEADER + edit(text, 'FUN_00a5bdd0(DAT_012031e4)', 'FUN_00a5bdd0(reinterpret_cast<int>(DAT_012031e4))')
    return text
