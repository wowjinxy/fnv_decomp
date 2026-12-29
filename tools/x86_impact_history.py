"""Win32 ImpactMixer history: PC 011DD948, CRT 00F9EC00/00FD8C10."""
from x86_doors import block, edit
from x86_media_access import GLOBALS, GLOBAL_HEADER

MIXER = 'src/fallout/audio/impactmixer.cpp'
MAIN = 'src/fallout/misc/main.cpp'
STAGE = 'src/staging/blk_00820000_od.cpp'
HEADER = '#include "fnv_win32_impact_history.h"\n'


def impact_history(text, path):
    if path == GLOBAL_HEADER:
        text = block(text, 'class GlobalObject_0083b5e0\n', 'class GlobalObject_008677d0\n', '')
        return HEADER + edit(text, 'extern GlobalObject_0083b5e0 g_011dd948;\n', '')
    if path == GLOBALS:
        return edit(text, 'GlobalObject_0083b5e0 g_011dd948(37);', 'ImpactTimeMap g_011dd948(37);')
    if path == MAIN:
        return block(text, 'struct GlobalObject_0083b5e0\n', '// @fnv 0x0086bdd0', HEADER)
    if path == STAGE:
        # Native construction and the compiler-provided deleting destructors
        # replace the split vtable shells. Leave the adjacent sound maps alone.
        text = block(text, 'extern "C" void* DAT_0107d9c4;', 'struct S7010\n', '')
        text = block(text, 'namespace fnv_0083b710 {', 'struct FUN_00438690\n', '')
        text = block(text, 'namespace fnv_0083b640 {', 'void __cdecl Deallocate(void*);', '')
        text = block(text, 'struct FUN_0083b740_Class\n', 'struct FUN_0083b770\n', '')
        text = block(text, 'struct GlobalObject_0083b5e0\n', '#include "fnv_native_dialogue_buffer.inl"', '')
        return block(text, 'class B3B6B0MapBase\n', 'namespace fnv_0083d130 {', '')
    if path != MIXER:
        return text
    text = block(text, 'struct ImpactHistory\n', 'struct ImpactIntSetting\n', '')
    text = edit(text, 'extern ImpactHistory DAT_011dd948;\n', '')
    for old, new, count in (
        ('FUN_00853130', 'GetAt', 1), ('FUN_00844700', 'SetAt', 1),
        ('FUN_004b9ba0', 'GetFirstPos', 2), ('FUN_006b7f20', 'GetNext', 1),
        ('RemoveKey', 'RemoveAt', 1), ('FUN_00438af0', 'RemoveAll', 1),
    ):
        text = edit(text, 'DAT_011dd948.' + old, 'g_011dd948.' + new, count)
    text = edit(text, 'unsigned int uiEntryKeyVal;\n        int iEntryTime;',
                'int entryKey;\n        unsigned entryTime;')
    text = edit(text, 'uiEntryKeyVal', 'entryKey', 2)
    text = edit(text, 'iEntryTime);', 'entryTime);')
    # 00837C4B subtracts modulo 2^32, then branches on signed age.
    text = edit(text, 'if (iNowCur - iEntryTime > iMaxAge)',
                'if (static_cast<int>(static_cast<unsigned>(iNowCur) - entryTime) > iMaxAge)')
    return '#include "fnv_win32_impact_history.inl"\n' + text
