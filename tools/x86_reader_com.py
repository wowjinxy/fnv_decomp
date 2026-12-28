"""Win32 reader IUnknown methods: the second interface adjusts a stack argument."""
from x86_doors import block

FILTER = 'src/staging/blk_00820000_od.cpp'
SETUP = 'src/staging/blk_00820000_o2.cpp'

CONTROL = '''
#include "fnv_win32_reader_com.h"
namespace FnvReader {
// 726070 reads the second word here, not a BSSimpleList link.
static IAudUnk* controller(Filter* filter)
{
    auto* base = reinterpret_cast<char*>(filter) - offsetof(Prefix, filter);
    return reinterpret_cast<Prefix*>(base)->controlling;
}
// @fnv 0x00831eb0
long __stdcall query(Filter* self, const AudGuid& id, void** out)
{
    return controller(self)->QueryInterface(id, out);
}
// @fnv 0x00831ee0
unsigned long __stdcall addRef(Filter* self)
{
    return controller(self)->AddRef();
}
// @fnv 0x00831f10
unsigned long __stdcall release(Filter* self)
{
    return controller(self)->Release();
}
// @fnv 0x00831fe0
long __stdcall querySetup(Setup* self, const AudGuid& id, void** out)
{
    return query(filterOf(self), id, out);
}
}
'''

ADJUST = '''
#include "fnv_win32_reader_com.h"
namespace FnvReader {
// @fnv 0x00831ff0
unsigned long __stdcall releaseSetup(Setup* self)
{
    return release(filterOf(self));
}
// @fnv 0x00832000
unsigned long __stdcall addRefSetup(Setup* self)
{
    return addRef(filterOf(self));
}
}
'''


def reader_com(text, path):
    if path == SETUP:
        start = text.index('struct PrimaryBase\n')
        if not text.rstrip().endswith('Derived_00832000::Derived_00832000()\n{}') or text.count('// @fnv') != 2:
            raise ValueError('Review reader setup entry ownership')
        return text[:start] + ADJUST
    if path != FILTER:
        return text
    text = block(text, 'typedef void(__stdcall* FUN_00831eb0_callback)', '// Deletion helper: 0x008373f0', '')
    text = block(text, 'struct FUN_00831f10_Target', 'struct SoundEntry\n', '')
    return block(text, '// FUN_00831fe0: __cdecl adjustor thunk', 'namespace fnv_0082f1b0 {', CONTROL)
