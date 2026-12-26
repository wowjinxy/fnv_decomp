"""Only callers verified against PC CB0FA0, unsigned byte ordering."""
from x64_hk_resources import PRIMARY
from x64_hk_string_calls import DATA_UTIL, MONITOR, PATCH, STAGE, VISUAL
from x64_hk_tagged import COLLECTOR

NATIVE = 'src/havok/common/serialize/data/native/hkdataobjectnative.cpp'
ROOT_LEVEL = 'src/havok/common/serialize/util/hkrootlevelcontainer.cpp'
SHAPE = 'src/havok/physics/utilities/visualdebugger/viewer/collide/hkpshapedisplayviewer.cpp'


def port_hk_compare(source, path):
    def change(old, new='', count=1):
        nonlocal source
        if source.count(old) != count:
            raise ValueError(f'{path}: expected {count} {old!r}, got {source.count(old)}')
        source = source.replace(old, new)

    def pair(a, b, count=1):
        change(f'hkString_strCmp({a}, {b})',
               f'hkString_strCmp(reinterpret_cast<const char*>({a}), reinterpret_cast<const char*>({b}))', count)

    if path in (COLLECTOR + '.cpp', COLLECTOR + '_ehsc_noehsc_variant.cpp'):
        change('extern "C" int __cdecl hkString_strCmp(const char* a, const char* b);')
    elif path in (MONITOR + '.cpp', MONITOR + '_ehsc_noehsc_full_variant.cpp', MONITOR + '_ehsc_noehsc_variant.cpp'):
        change('extern "C" int __cdecl hkString_strCmp(int a, unsigned int b);')
        change('int __cdecl hkString_strCmp(int a, int b);')
        pair('e->m_4c', '*pa', 2)
        pair('*piValue' if path == MONITOR + '.cpp' else '*pvalue', '(*slot)->unk4c')
    elif path == NATIVE:
        change('int __cdecl hkString_strCmp(int, int);')
        change('hkString_strCmp((int)k->getName(), (int)getName())', 'hkString_strCmp(k->getName(), getName())')
    elif path == DATA_UTIL:
        change('extern "C" int __cdecl hkString_strCmp(const char* a, const char* b) throw();')
    elif path == PRIMARY:
        change('int __cdecl hkString_strCmp(const void* filter, const void* tagged);')
        change('extern "C" int __cdecl hkString_strCmp(const char*, const char*);')
        change('hkString_strCmp(containerName, reinterpret_cast<const void*>(item->taggedType & ~1u))',
               'hkString_strCmp(static_cast<const char*>(containerName), reinterpret_cast<const char*>(item->taggedType & ~1u))')
    elif path == ROOT_LEVEL:
        change('int __cdecl hkString_strCmp(int a, int b);')
        change('hkString_strCmp((int)pcName, (int)m_data[i].getName())', 'hkString_strCmp(pcName, m_data[i].getName())')
        change('int __cdecl hkString_strCmp(void* a, unsigned int b);')
        pair('apContext', 'v & -2')
    elif path == PATCH:
        change('extern "C" int __cdecl hkString_strCmp(unsigned int a, unsigned int b);')
        pair('e->unk00', 'e->unk04')
    elif path == VISUAL + 'hkvisualdebugger.cpp':
        change('extern "C" int __cdecl hkString_strCmp(unsigned int taggedObject, unsigned int wanted);')
        pair('current & ~1u', 'processName')
    elif path == SHAPE:
        change('int __cdecl hkString_strCmp(const char* name, void* obj);')
        change('hkString_strCmp("ShapeDisplayViewerOptions", desc)',
               'hkString_strCmp("ShapeDisplayViewerOptions", static_cast<const char*>(desc))')
    elif path == STAGE + '00ce0000_o2.cpp':
        change('int __cdecl hkString_strCmp(int a, int b);')
        pair('name', 'self->m_kPointA')
    elif path == STAGE + '00d40000_o2.cpp':
        change('int __cdecl hkString_strCmp(int, int);')
        pair('pkEntry->m_name', 'iName')
    elif path == STAGE + '00d60000_o2.cpp':
        change('int __cdecl hkString_strCmp(int, int);', count=2)
        change('void __fastcall StringBufCompare(hkStringBuf* self, void*, unsigned int uiValue)',
               'int __fastcall StringBufCompare(hkStringBuf* self, void*, unsigned int uiValue)')
        change('    hkString_strCmp((int)self->m_string.m_data, uiValue);',
               '    return hkString_strCmp(self->m_string.m_data, reinterpret_cast<const char*>(uiValue));')
        change('hkString_strCmp((int)self->m_string.m_data, other)',
               'hkString_strCmp(self->m_string.m_data, reinterpret_cast<const char*>(other))')
    elif path == STAGE + '00d80000_o2.cpp':
        change('int __cdecl hkString_strCmp(int a, int b);')
        change('hkString_strCmp((int)e.m_name, (int)id)', 'hkString_strCmp(e.m_name, id)')
    elif path == STAGE + '00dc0000_o2.cpp':
        change('int __cdecl hkString_strCmp(unsigned int entry, unsigned int flag);')
        pair('entry', 'name')
    else:
        return source
    return '#include "fnv_win32_hk_string_calls.h"\n' + source
