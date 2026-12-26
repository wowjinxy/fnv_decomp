"""Win32 contact conversion: reconnect the entry and recursive track workers."""
from x64_hk_entry import CONTACT

ENDIAN = CONTACT + 'hkpsavecontactpointsendianutil.cpp'
STAGING = 'src/staging/blk_00e00000_o2.cpp'


def port_contact_endian(s, path):
    if path == ENDIAN:
        assert s.count('// @fnv ') == 1 and '// @fnv 0x00e062a0' in s
        return '#include "fnv_win32_hk_endian.inl"\n'
    if path != STAGING:
        return s

    # Keep both original external signatures. The helper definitions live in
    # this unit, except DCD4D0 which is owned by the save utility.
    start = s.index('void SwapHeaderBytesAndAdvance(Input*);')
    end = s.index('namespace fnv_00e18b70 {', start)
    code = s[s.index('// @fnv 0x00e06070', start):end]
    assert code.count('// @fnv ') == 2 and '// @fnv 0x00e061c0' in code
    decl = '''#include "fnv_win32_hk_endian.h"
struct hkHeaderE05E;
struct ListE061;
void __cdecl SwapHkHeaderE05E(hkHeaderE05E*);
void __cdecl ProcessListBlocks(int, ListE061*);
int __cdecl hkpSaveContactPointsUtil_getSerializedAgentType(void*);
static_assert(offsetof(Context, entries) == 0x16dc && sizeof(Entry) == 80);
static_assert(offsetof(Input, component) == 3 && offsetof(Input, a) == 16);
static_assert(offsetof(Input, b) == 32 && offsetof(Input, c) == 48);
static_assert(offsetof(Payload, flags) == 12);
'''
    code = ('// @fnv 0x00e06070\n// Contact agent conversion, not a shader compiler.\n'
            + code[code.index('void ProcessInput(Context** context'):])
    for name in ('SwapHeaderBytesAndAdvance', 'SwapQuadBytes', 'hkpSaveContactPointsEndianUtil_swapEndianType'):
        code = code.replace(name + '(input);', name + '(reinterpret_cast<unsigned char*>(input));')
    code = code.replace('hkpSaveContactPointsUtil_getSerializedAgentType((*context)->entries[input->selector].key)',
                        'hkpSaveContactPointsUtil_getSerializedAgentType('
                        'reinterpret_cast<void*>((*context)->entries[input->selector].key))')
    code = code.replace('SwapHkHeaderE05E(payload);', 'SwapHkHeaderE05E(reinterpret_cast<hkHeaderE05E*>(payload));')
    code = code.replace('SwapHeaderEndianness(payload);',
                        'SwapHeaderEndianness(reinterpret_cast<E05F60Header*>(payload));')
    code = code.replace('_00e05fe0(payload);', '_00e05fe0(reinterpret_cast<unsigned char*>(payload));')
    code = code.replace('_00e06010(&payload->flags);',
                        '_00e06010(reinterpret_cast<unsigned char*>(payload) + 12);')
    code = code.replace('ProcessListBlocks(context, argument);',
                        'ProcessListBlocks(reinterpret_cast<int>(context), static_cast<ListE061*>(argument));')
    code = code[:code.index('void __cdecl ProcessInput(int a1,')] + '''static_assert(offsetof(ListE061, m_0c) == 12);
static_assert(offsetof(ListEntryE061, m_18) == 24 && offsetof(ListEntryE061, m_1c) == 28);
''' + code[code.index('// @fnv 0x00e061c0'):]
    code = code.replace('            FlagE061 flag;\n            flag.m_00 = 0;\n', '')
    code = code.replace('ProcessInput(a1, pos, cur, flag, &consumed, &bOut);',
                        'ProcessInput(reinterpret_cast<Context**>(a1), reinterpret_cast<Input*>(pos), '
                        'cur, false, &consumed, &bOut);')
    return s[:start] + decl + code + s[end:]
