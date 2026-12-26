"""Win32 Havok string callers with verified CB10D0/CB1410 dependencies."""
import re

from x64_hk_members import DATA_DICT, DATA_UTIL, TAG_FILES
from x64_hk_text import STREAM

ACTOR = 'src/fallout/ai/actor_o2_nood_variant'
STAGE = 'src/staging/blk_'
COPIER = 'src/havok/common/serialize/copier/hkobjectcopier'
MONITOR = 'src/havok/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer'
STATS = 'src/havok/common/base/debugutil/statisticscollector/'
VISUAL = 'src/havok/common/visualize/'
PATCH = 'src/havok/common/serialize/version/hkversionpatchmanager.cpp'
FOOT = 'src/havok/animation/animation/motionanalysis/hkafootstepanalysisinfo.cpp'
RAGDOLL = 'src/unmapped/debugtextparticlesystem.cpp'
DICT_ALT = DATA_DICT.replace('.cpp', '_ehsc_noehsc_variant.cpp')
DICT_DECLS = {DATA_DICT: 10, DICT_ALT: 2, DATA_UTIL: 2, PATCH: 3}
LEN_DECLS = {
    STATS + 'hkstatisticscollector.cpp', STATS + 'util/hkstatisticscollectorutil.cpp',
    MONITOR + '.cpp', MONITOR + '_ehsc_noehsc_full_variant.cpp', MONITOR + '_ehsc_noehsc_variant.cpp',
    TAG_FILES + 'writer.cpp', VISUAL + 'hkserverdebugdisplayhandler.cpp', STAGE + '00d80000_o2.cpp',
}


def port_hk_string_calls(source, path):
    def change(old, new='', count=1):
        nonlocal source
        if source.count(old) != count:
            raise ValueError(f'{path}: expected {count} {old!r}, got {source.count(old)}')
        source = source.replace(old, new)

    def cut(first, last, replacement=''):
        start = source.index(first)
        change(source[start:source.index(last, start)], replacement)

    if path in DICT_DECLS:
        source, n = re.subn(r'^(?:extern "C" )?(?:char|void)\* (?:__cdecl )?hkString_strDup_00cb1410\([^;\n]+;',
                            '', source, flags=re.M)
        if n != DICT_DECLS[path]:
            raise ValueError(f'{path}: unexpected CB1410 declarations: {n}')
        if path == DATA_DICT:
            change('            value = hkString_strDup_00cb1410(key);\n            t->',
                   '            value = hkString_strDup_00cb1410(static_cast<const char*>(key));\n            t->')
        if path == PATCH:
            change('p = hkString_strDup_00cb1410(name);',
                   'p = hkString_strDup_00cb1410(reinterpret_cast<const char*>(name));')
    elif path in (ACTOR + '.cpp', ACTOR + '_rtm_variant.cpp'):
        change('const char* __cdecl hkString_strDup_00cb1410(int name);')
        change('hkString_strDup_00cb1410(records.m_pBase[i]->name)',
               'hkString_strDup_00cb1410(reinterpret_cast<const char*>(records.m_pBase[i]->name))')
    elif path == RAGDOLL:
        change('const char* __cdecl hkString_strDup_00cb1410(const char*);')
    elif path == FOOT:
        change('int hkString_strLen(const char* s) throw();')
        change('char* hkString_strCpy(char* dst, const char* src) throw();')
    elif path in LEN_DECLS:
        source, n = re.subn(r'extern "C" int __cdecl hkString_strLen\(const char\* (?:s|str)\);', '', source)
        if n != 1:
            raise ValueError(f'{path}: expected one CB10D0 declaration')
        if path == VISUAL + 'hkserverdebugdisplayhandler.cpp':
            change('int hkString_strLen(unsigned int value);', count=2)
            change('hkString_strLen(v)', 'hkString_strLen(reinterpret_cast<const char*>(v))', 2)
    elif path in (COPIER + '.cpp', COPIER + '_gs_ehsc_nogs_noehsc_variant.cpp'):
        change('int __cdecl hkString_strLen(int);')
        change('hkString_strLen(dataOut)', 'hkString_strLen(reinterpret_cast<const char*>(dataOut))')
    elif path == VISUAL + 'hkserverprocesshandler.cpp':
        change('int __cdecl hkString_strLen(int);')
        change('hkString_strLen(name)', 'hkString_strLen(reinterpret_cast<const char*>(name))')
    elif path == STAGE + '00d60000_o2.cpp':
        cut('namespace fnvc_adapt {\nchar* __cdecl hkString_strLen(int value);', 'void __cdecl hkArrayUtil__reserve(')
        change('namespace fnv_00d61c10 { extern "C" int __cdecl hkString_strLen(const char* pcString) throw(); }')
        for decl in ('int __cdecl hkString_strLen(int s);', 'int __cdecl hkString_strLen(int);',
                     'extern int __cdecl hkString_strLen(int value);', 'int __cdecl hkString_strLen(int value);',
                     'int __cdecl hkString_strLen(const char* pcString) throw();',
                     'void __cdecl hkString_memCpy(int* data, int value, char* source);'):
            change(decl)
        change('fnv_00d61c10::hkString_strLen(s)', 'hkString_strLen(s)')
        change('hkString_strLen((int)aString)', 'hkString_strLen(aString)')
        change('hkString_strLen((int)other)', 'hkString_strLen(other)')
        for arg in ('aData', 'second'):
            change(f'hkString_strLen({arg})', f'hkString_strLen(reinterpret_cast<const char*>({arg}))')
        change('char* source = fnvc_adapt::hkString_strLen(value);\n        int count = (int)source + 1;',
               '''const char* text = reinterpret_cast<const char*>(value);
        const int length = hkString_strLen(text);
        int count = length + 1;''')
        change('*(char*)(source + (int)self->m_string.m_data) = 0;', 'self->m_string.m_data[length] = 0;')
        change('hkString_memCpy(reinterpret_cast<int*>(self->m_string.m_data), value, source);',
               'hkString_memCpy(self->m_string.m_data, text, length);')
        change('void __cdecl hkString_memCpy(void* pvDst, const void* pvSrc, int iNumBytes) throw();',
               'void* __cdecl hkString_memCpy(void*, const void*, unsigned int);', 3)
    elif path == STAGE + '00ca0000_o2.cpp':
        change('extern "C" int __cdecl hkString_strLen(int);', count=2)
        change('return hkString_strLen(v);', 'return hkString_strLen(reinterpret_cast<const char*>(v));')
        cut('struct CB0AD0Allocator;', '// @fnv 0x00cb0ad0')
        cut('    int iLen = hkString_strLen((int)pcSrc);', 'char* CB0AD0Dup(',
            '    return hkString_strNdup(pcSrc, maxlen, hkMemoryRouter::getInstance().heap());\n}\n\n')
        cut('extern "C" void* __cdecl AllocateWithHeader(void* allocator, unsigned int count);', '// @fnv 0x00cb0aa0')
        cut('    unsigned int count = (unsigned int)(hkString_strLen((int)s) + 1);', 'void zz_probe_call(',
            '    return hkString_strDup(s, hkMemoryRouter::getInstance().heap());\n}\n\n')
        cut('extern "C" void __cdecl CopyIfNonEmpty(char*, const char*, int);', 'struct StringSlot\n',
            'using fnv_00cb0ad0::strNdup;\nusing ::strDup;\n')
        cut('extern "C" char* __cdecl strNdup(const char* text, int count);', 'void zz_probe_call(',
            'using fnv_00cb0ad0::strNdup;\nusing ::strDup;\n')
        change('extern "C" void __cdecl CopyIfNonEmpty(void*, int, int);')
        cut('static __declspec(noinline) void* strNdup(char* s, int maxlen)', 'struct StringSlot\n',
            'using fnv_00cb0ad0::strNdup;\n')
        source = '#include "fnv_win32_hk_dup.h"\n' + source
    elif path == STREAM:
        cut('namespace fnv_00cb11b0 {', '}  // namespace fnv_00cb11b0', '''// @fnv 0x00cb11b0
char* __cdecl hkString_strNdup(const char* src, int limit, hkMemoryAllocator& heap)
{
    int n = hkString_strLen(src);
    if (n > limit)
        n = limit;
    auto* result = static_cast<char*>(hkMemoryRouter::easyAlloc(heap, n + 1));
    CopyIfNonEmpty(result, src, n);
    result[n] = 0;
    return result;
}
''')
        change('}  // namespace fnv_00cb11b0')
    else:
        return source
    return '#include "fnv_win32_hk_string_calls.h"\n' + source
