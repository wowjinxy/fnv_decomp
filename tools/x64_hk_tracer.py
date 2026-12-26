"""Native x86 Havok stack tracer, leak allocator and error dispatch."""
from x64_hk_reset import STAGE

BASE = 'src/havok/common/base/'
ARRAY = BASE + 'container/array/hkarrayutil.cpp'
SNAPSHOT = BASE + 'memory/system/util/hkdebugmemorysnapshot.cpp'
LEAK = BASE + 'memory/allocator/checking/hkleakdetectallocator.cpp'
CAPTURE = BASE + 'system/stacktracer/hkstacktracer.cpp'
DEFAULT = BASE + 'system/error/hkdefaulterror.cpp'
MODULE = STAGE + '00da0000_o2.cpp'
DUMP = STAGE + '00da0000_o2_gs_nogs_variant.cpp'


def port_hk_tracer(source, path):
    def change(old, new=''):
        nonlocal source
        if source.count(old) != 1:
            raise ValueError(f'Check {path}: expected one {old!r}, got {source.count(old)}')
        source = source.replace(old, new)

    def cut(start, stop, new=''):
        pos = source.index(start)
        change(source[pos:source.index(stop, pos)], new)

    if path == DEFAULT:
        if source.count('// @fnv ') != 2 or not all(
                '// @fnv 0x00' + a in source for a in ('d2b3e0', 'd2b4f0')):
            raise ValueError('Review hkDefaultError message ownership')
        return source[:source.index('struct S_00d2b3e0_Mgr\n')]
    if path == ARRAY:
        cut('typedef unsigned int hkUlong;', 'struct Holder\n', '#include "fnv_win32_hk_calltree.inl"\n')
    elif path == CAPTURE:
        # The PC release really is xor eax,eax; ret 8. Keep the two
        # stack arguments and the implicit receiver, not a stdcall.
        change('int __stdcall hkStackTracer_getStackTrace(int trace, int maxtrace)',
               'int FnvHkTrace::Tracer::capture(unsigned* trace, int maxtrace)')
        return '#include "fnv_win32_hk_tracer.h"\n' + source
    elif path == MODULE:
        cut('struct CallbackHolder\n', '// @fnv 0x00da2da0', '#include "fnv_win32_hk_symbols.inl"\n')
        cut('struct ArgObj\n', 'namespace sda3740 {')
        cut('namespace fnv_00da2840 {', 'struct S00da6eb0_Entry\n')
        cut('extern int DAT_010d4de4;\n\nextern int DAT_0102e388;',
            'template <class T, class A> __forceinline hkArray<T, A>::~hkArray()')
    elif path == DUMP:
        cut('int __cdecl FUN_00eca38d(', '// @fnv 0x00da2990',
            '#include <stdio.h>\n#include "fnv_win32_hk_symbols.h"\nstatic char DAT_01269a88;\n')
        cut('void StackTracer::hkStackTracer_dumpStackTrace(', '    void* process = GetCurrentProcess();',
            'void FnvHkTrace::Tracer::dump(const unsigned* trace, int maxtrace, FnvHavok::ErrorReport pfunc, void* context)\n{\n')
        change('SymbolInfoBuffer symbol;', 'Symbol symbol;')
        change('SourceLine line;', 'Line line;')
        change('functions->symbolFromAddress(', 'functions->symbol(')
        change('functions->lineFromAddress(', 'functions->line(')
        change('FUN_00eca38d(buffer, 2048,', '_snprintf(buffer, 2048,')
    elif path == LEAK:
        # Slot order follows the embedded allocator at 010CAD3C. Keep
        # DA2B50/DA2BC0 with the trace slot, not the map release at D5F640.
        expected = ('d5edc0 d5ee60 d5ee70 d5ee80 d5ef20 d5f0a0 d5f150 d5f260 d5f270 '
                    'd5f290 d5f2b0 d5f2d0 d5f320 d5f480 d5f520 d5f570 d5f640 d5f670 da2b50 da2bc0').split()
        if source.count('// @fnv ') != len(expected) or not all(
                '// @fnv 0x00' + a in source for a in expected):
            raise ValueError('Review leak detector unit ownership')
        return '#include "fnv_win32_hk_trace_slot.inl"\n#include "fnv_win32_hk_leak.inl"\n'
    elif path == SNAPSHOT:
        cut('// The router returned by', '// @fnv 0x00dd7090', '#include "fnv_win32_hk_snapshot.h"\n')
        cut('namespace hkRouterDD6E {', 'template <typename T> inline void hkDeallocateChunkDD6E')
        change('hkRouterDD6E::hkMemoryRouter_getInstance()', 'hkMemoryRouter::getInstance()')
        change('DebugAllocatorRouter* __cdecl hkMemoryRouter_getInstance();')
        change('hkMemoryRouter_getInstance()->debug().blockAlloc', 'hkMemoryRouter::getInstance().debug().blockAlloc')
        change('hkMemoryRouter_getInstance()->debug().blockFree', 'hkMemoryRouter::getInstance().debug().blockFree')
    return source
