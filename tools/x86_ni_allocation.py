"""Win32 raw storage: 00AA1070 takes one unsigned byte count, not an object."""
import re

from x86_doors import edit

CORE = 'src/gamebryo2.2/corelibs/'
STAGE = 'src/staging/blk_'

# (enclosing namespace if other allocation paths coexist, declaration count,
# call count). Leave unverified local allocators and C++ overloads untouched.
RAW = {
    CORE + 'niconsolerenderer/nid3dshaderfactory.cpp': (None, 1, 3),
    CORE + 'nimain/niskinpartition.cpp': ('SkinWeights', 1, 1),
    CORE + 'nimain/nitextureeffect.cpp': ('fnv_00a92b00', 1, 1),
    STAGE + '00480000_od.cpp': (None, 1, 1),
    STAGE + '004a0000_od.cpp': ('fnv_004aa210', 1, 1),
    STAGE + '004c0000_od.cpp': (None, 1, 2),
    STAGE + '00580000_od.cpp': ('fnv_005892c0', 1, 1),
    STAGE + '00600000_od.cpp': ('fnv_0061fa70', 1, 1),
    STAGE + '00840000_od.cpp': (None, 3, 9),
    STAGE + '00c60000_od.cpp': (None, 2, 2),
    STAGE + '00c60000_od_ob1_variant.cpp': (None, 3, 3),
}


def ni_allocation(s, path):
    if path not in RAW:
        return s
    ns, declarations, calls = RAW[path]
    if path == CORE + 'niconsolerenderer/nid3dshaderfactory.cpp':
        # 00E925A0: both the owned keys and the bucket array use AA10F0.
        s = edit(s, 'extern "C" void __cdecl _NiFree_00aa10f0(void*);\n', '')
    start = s.index('namespace ' + ns + ' {') if ns else 0
    end = s.index('}  // namespace ' + ns, start) if ns else len(s)
    body = s[start:end]
    if ns == 'SkinWeights':
        # A833B0 inlines Resize three times. AA10F0 releases the previous
        # index storage and all three buffers on either exit.
        body = edit(body, 'extern "C" __declspec(nothrow) void __cdecl NiFreeAlias(void*);\n', '')
        body = edit(body, 'NiFreeAlias(', '::_NiFree_00aa10f0(', 7)
    if ns == 'fnv_00a92b00':
        # Only NiMalloc in this C linkage block is the allocation call.
        body = edit(body, '    void* __cdecl NiMalloc(unsigned int);\n', '')
    else:
        body, removed = re.subn(
            r'(?m)^extern "C" (?:__declspec\(nothrow\) )?void\* (?:__cdecl )?NiMalloc\(unsigned int(?: size)?\);\n',
            '', body)
        if removed != declarations:
            raise ValueError(f'{path}: unexpected NiMalloc declarations: {removed}')
    body, count = re.subn(r'\bNiMalloc\((?!unsigned)', '::_NiMalloc_00aa1070(', body)
    if count != calls:
        raise ValueError(f'{path}: expected {calls} raw allocation calls, found {count}')
    return '#include "fnv_native_allocator.h"\n' + s[:start] + body + s[end:]
