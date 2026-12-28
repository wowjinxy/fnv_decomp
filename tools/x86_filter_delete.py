"""Win32 filter destruction: separate adjustment entries, one owner per filter."""
from hashlib import sha256
from x86_doors import block, edit

FILTER = 'src/havok/physics/collide/filter/'
GROUP = FILTER + 'group/hkpgroupfilter.cpp'
CLASS = FILTER + 'group/hkpgroupfilterclass.cpp'
NULL = FILTER + 'null/hkpnullcollisionfilter.cpp'
WORLD = 'src/havok/physics/dynamics/world/hkpworld.cpp'
HEADER = '#include "fnv_win32_filter_delete.h"\n'
ROUTER = '''#include "hkMemoryRouter.h"
namespace FnvFilter {
extern "C" hkMemoryRouter* __cdecl hkMemoryRouter_getInstance() noexcept;
static_assert(offsetof(hkMemoryRouter, m_heap) == 0x10);
}
'''
RESET = '''{
    ray = &DAT_010c3b8c;
    rayCollection = &DAT_010c3bac;
    collection = &DAT_010c3b98;
    collidable = &DAT_010c3b80;
    primary = &DAT_0102e388;
}

'''


def replace_models(text, start, digest, replacement, end=None):
    index = text.index(start)
    last = text.index(end, index) if end else len(text)
    if sha256(text[index:last].encode()).hexdigest() != digest:
        raise ValueError('Review changed Havok filter entries ' + start)
    return text[:index] + replacement + text[last:]


def entries(owner, addresses):
    return ''.join(f'// {addr}\ntemplate struct FnvFilter::Entry<FnvFilter::{owner}, 0x{offset:x}>;\n'
                   for addr, offset in addresses)


def primary(owner, cleanup, address):
    return f'''// {address}: release via C85750 only after the complete owner is reset.
FnvFilter::{owner}* FnvFilter::{owner}::destroy(unsigned flags)
{{
    {cleanup}();
    if (flags & 1)
        hkMemoryRouter_getInstance()->heap().blockFree(this, size);
    return this;
}}

'''


def filter_delete(text, path):
    if path == GROUP:
        text = block(text, 'struct FUN_00e48a80_struct\n', '// Local extension: the shared group header',
                     HEADER + '// E48A80\nvoid FnvFilter::Group::InitGroupFilterPointers()\n' + RESET)
        return replace_models(text, '// sub ecx,0x10; jmp target  ==  MSVC adjustor thunk for a virtual',
                              'a53720d7548a2b68766ce2e43fcf087297ca60bcdaaaa537dfda483d61254528',
                              entries('Group', [('E00C00', 16), ('E00C10', 20), ('E00C20', 8), ('E00C30', 12)]))
    if path == CLASS:
        return replace_models(text, 'struct CpuAllocator\n',
                              'e4e033f0ddc77152a4be468d4bb13dc24cbcdaf32b49e9c2512b11db99a9a90c',
                              HEADER + ROUTER + primary('Group', 'InitGroupFilterPointers', 'E00C40'))
    if path == NULL:
        return block(text, 'struct FUN_00cfa860\n', 'extern "C" unsigned __int64 __rdtsc(void);',
                     HEADER + '// CFA860\nvoid FnvFilter::Null::destruct()\n' + RESET)
    if path == WORLD:
        text = block(text, 'namespace fnv_00c982e0 {', 'namespace fnv_00c98370 {',
                     HEADER + ROUTER + primary('Null', 'destruct', 'C982E0'))
        return replace_models(text, '// FUN_00c98310 : MSVC',
                              '487ca359b98fcb4fa6d9ab567eea320f558347d4d92e7df53598628b5766ceb8',
                              entries('Null', [('C98310', 20), ('C98320', 8), ('C98330', 12), ('C98340', 16)]),
                              '#include <math.h>')
    return text
