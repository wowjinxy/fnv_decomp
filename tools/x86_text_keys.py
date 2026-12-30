"""Win32 animation text keys: table 0109827C, descriptor 011F3F28."""
import re

from x86_doors import block, edit
from x86_sequence_helper import ANIMATION, CONVERSION

ANIM = 'src/gamebryo2.2/corelibs/nianimation/'
SHARED = 'src/fallout_shared/'
HEADER = '#include "NiTextKeyExtraData.h"\n'
UNITS = {
    ANIM + 'nitextkey.cpp': ('text_key_io', (0xa578d0, 0xa57930)),
    ANIM + 'nitextkeyextradata.cpp': ('text_keys', (
        0xa46b60, 0xa46b70, 0xa46ed0, 0xa46b10, 0xa46bb0, 0xa46d50, 0xa46b50,
        0xa46ef0, 0xa46da0, 0xa46cf0)),
    ANIM + 'nitextkeyextradata_noehsc_variant.cpp': ('text_key_copy', (0xa46c20, 0xa46e00)),
}


def text_keys(text, path):
    if path in UNITS:
        name, expected = UNITS[path]
        if tuple(int(x, 16) for x in re.findall(r'@fnv (0x[0-9a-f]+)', text)) != expected:
            raise ValueError('Check native text-key ownership in ' + path)
        return f'#include "fnv_win32_{name}.inl"\n'
    if path == 'include/NiTextKeyExtraData.h':
        return '#pragma once\n#include "fnv_win32_text_keys.h"\n'
    if path == ANIMATION:
        text = edit(text, 'void NiTextKeyExtraData_CreateObject();', '')
        text = edit(text, 'FUN_00a64900(s_sz54, NiTextKeyExtraData_CreateObject);',
                    'NiStream::RegisterObjectLoader(s_sz54, NiTextKeyExtraData_CreateObject);')
        return HEADER + edit(text, 'NiStream_UnregisterLoader(s_sz54);',
                             'NiStream::UnregisterObjectLoader(s_sz54);')
    if path in (CONVERSION, 'src/staging/blk_00a40000_o2_noehsc_variant.cpp'):
        text = edit(text, 'g_011f3f28, g_011f4a38,', 'g_011f4a38,')
        if path == CONVERSION:
            return HEADER + edit(text, 'Obj* found = extra ? extra->Cast(&g_011f3f28) : 0;',
                                 'Obj* found = extra ? reinterpret_cast<Obj*>(reinterpret_cast<NiObject*>(extra)->'
                                 'DynamicCast(&NiTextKeyExtraData::ms_RTTI)) : nullptr;')
    if path == ANIM + 'nicontrollersequence.cpp':
        text = block(text, 'struct TimedTextEntry\n', 'extern const char* ms_kMorphTextKey;', '')
        text = edit(text, 'inline TimedTextEntry* NiTextKeyExtraData::GetKeys(unsigned int& uiNumKeys) const\n'
                    '{\n    uiNumKeys = m_uiNumKeys;\n    return m_pKeys;\n}', '')
        for key in ('pOther[i]', 'pKeys[j]', 'pKeys[i]', 'pOther[j]'):
            text = edit(text, key + '.m_kText', key + '.GetText()')
    # 00495F30 writes the count and borrows the array. 00717E50 returns
    # the address of the string field, not the char* used by the controller.
    if path == SHARED + 'animation.cpp':
        text = edit(text, 'TimedTextEntry* NiTextKeyExtraData::GetKeys_00495f30(unsigned int* uiNumKeys)\n'
                    '{\n    *uiNumKeys = m_uiNumKeys;\n    return m_pKeys;\n}', '')
        return edit(text, '->GetKeys_00495f30(&', '->GetKeys(', 2)
    if path == SHARED + 'bsanimgroupsequence.cpp':
        text = block(text, '// NiTextKeyExtraData.h only forward-declares', 'extern const float DAT_01023850;', '')
        text = edit(text, '->GetKeys(&count8)', '->GetKeys(count8)')
        text = edit(text, 'keys2[index].Text()', 'keys2[index].m_kText')
        return edit(text, 'keys2[index].Time()', 'keys2[index].GetTime()')
    if path == SHARED + 'globalfunc.cpp':
        text = block(text, 'class TimedTextEntry\n', 'template <class T> unsigned int BSStringLength(', '')
        text = edit(text, '->GetKeys_00495f30(&aCount)', '->GetKeys(aCount)')
        text = edit(text, '*entries3[i4].GetName()', 'entries3[i4].m_kText')
        return edit(text, 'entries3[i4].GetValue()', 'entries3[i4].GetTime()')
    if path == SHARED + 'tesanimgroup.cpp':
        text = block(text, 'struct TimedTextEntry\n', 'namespace fnv_005f3a20 {', '')
        return edit(text, '*(NiFixedString*)key[n].GetText()', 'key[n].m_kText')
    return text
