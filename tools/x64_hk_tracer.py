"""Native x86 Havok stack tracer, leak allocator and error dispatch."""
from x64_hk_reset import STAGE

BASE = 'src/havok/common/base/'
ARRAY = BASE + 'container/array/hkarrayutil.cpp'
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
        cut('struct Existing\n', '// @fnv 0x00d5ee80')
        cut('    if (!DAT_01269a84)', '    void* pBlock = ((Allocator*)', '''    auto* tracer = FnvHkTrace::acquire();
    unk04 = tracer;
    tracer->addReferenceLockUnchecked();
''')
        cut('void* __stdcall hkStackTracer_getStackTrace(', 'struct ParamStruct\n')
        cut('    volatile int unk04;\n    Helper8 unk08;', '    char cs[24];',
            '    FnvHkTrace::Tracer* unk04;\n    FnvHkTrace::Tree unk08;\n')
        change('    int buffer[32];\n    if (unk04)', '    unsigned buffer[32];\n    if (unk04)')
        change('unk08.FindOrAddCallTrace(buffer, hkStackTracer_getStackTrace(buffer, 0x20))',
               'unk08.insert(buffer, unk04->capture(buffer, 0x20))')
        cut('namespace fnv_00da2bc0 {', 'struct FUN_00d5edc0_cls\n')
        cut('    void* m_04;\n    int m_08;\n    int m_0c;\n    int m_10;\n    int m_14;\n    int m_18;\n    int m_1c;',
            '    int m_20;', '    FnvHkTrace::Tracer* m_04;\n    FnvHkTrace::Tree m_08;\n    int m_18;\n    int m_1c;\n')
        change('reinterpret_cast<FUN_00da2b50_cls*>(&m_08)->hkStackTracer_CallTree_getCallStack(info[0], (int)buf2, 0x20)',
               'm_08.read(info[0], buf2, 0x20)')
        change('reinterpret_cast<FUN_00da2990_cls*>(m_04)->hkStackTracer_dumpStackTrace((int)buf2, r, m_38, m_3c);',
               'm_04->dump(buf2, r, reinterpret_cast<FnvHavok::ErrorReport>(m_38), reinterpret_cast<void*>(m_3c));')
        cut('struct Node2b50\n', 'extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection')
        cut('struct SourceD5\n', 'struct FUN_00d5ef20_Class\n')
        cut('    SourceD5 m_pObservedSource;', '    CriticalSectionD5 m_kCriticalSection;',
            '    FnvHkTrace::Tree m_pObservedSource;\n')
        change('m_pObservedSource.hkStackTracer_CallTree_getCallStack(', 'm_pObservedSource.read(')
        return '#include "fnv_win32_hk_trace_slot.inl"\n' + source + '''
static_assert(offsetof(FUN_00d5f0a0_class, cs) == 0x18 && offsetof(FUN_00d5f0a0_class, sub40) == 0x40);
static_assert(offsetof(FUN_00d5edc0_cls, m_38) == 0x38 && offsetof(FUN_00d5ef20_Class, m_map) == 0x40);
'''
    return source
