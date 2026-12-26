"""Win32 Havok host layout and contents version (not the target platform record)."""
import re

COMMON = 'src/havok/common/'
UTIL = COMMON + 'serialize/util/'
VERSION = COMMON + 'serialize/version/hkversionutil.cpp'
NATIVE = UTIL + 'hknativepackfileutils.cpp'
PLATFORM = COMMON + 'serialize/serialize/platform/hkplatformobjectwriter.cpp'
COPY = COMMON + 'serialize/version/hkversionutil_ehsc_noehsc_variant.cpp'
LOAD = UTIL + 'hkserializeutil.cpp'
UNITS = {
    VERSION, NATIVE, PLATFORM, COPY, LOAD,
    COMMON + 'base/reflection/registry/hkvtableclassregistry.cpp',
    COMMON + 'serialize/packfile/binary/hkbinarypackfilewriter.cpp',
    COMMON + 'visualize/serialize/hkobjectserialize.cpp',
    COMMON + 'visualize/process/hkinspectprocess.cpp',
    UTIL + 'hkbuiltintyperegistry.cpp', UTIL + 'hkserializeutil_ehsc_noehsc_variant.cpp',
    'src/havok/physics/utilities/visualdebugger/viewer/dynamics/hkpworldsnapshotviewer_ehsc_noehsc_variant.cpp',
    'src/staging/blk_00d40000_o2.cpp', 'src/staging/blk_00da0000_o2.cpp', 'src/staging/blk_00dc0000_o2.cpp',
}


def port_hk_layout(source, path):
    if path not in UNITS:
        return source

    def change(old, new):
        nonlocal source
        if source.count(old) != 1:
            raise ValueError(f'Review layout in {path}: {old}')
        source = source.replace(old, new)

    if path == VERSION:
        change('extern "C" char str_010cf830[];', '''// 011B7B88 is 04 00 00 01 on disk. FBFFC0 sets byte 1 from
// *(int*)010D6AE4 == 1 before the layout is used on Win32.
const StructureLayoutRules fnvHkHostLayout = {4, 1, 0, 1};
const char fnvHkVersion[] = "Havok-7.1.0-r1";''')
        change('void* __cdecl hkVersionUtil_getCurrentVersion()', 'const char* __cdecl hkVersionUtil_getCurrentVersion()')
        change('return &str_010cf830;', 'return fnvHkVersion;')

    source = re.sub(r'(?m)^extern [^\n;]*(?:DAT_011b7b8[89]|str_010cf830)(?:\[\d*\])?;\n', '', source)
    source = re.sub(r'(?m)^(?:extern "C" )?(?:int|void\*|const char\*) (?:__cdecl )?hkVersionUtil_getCurrentVersion\(\)(?: throw\(\))?;\n', '', source)
    source = source.replace('str_010cf830', 'fnvHkVersion')
    source = source.replace('DAT_011b7b89', 'fnvHkHostLayout.m_bLittleEndian')
    fields = ('m_ucBytesInPointer', 'm_bLittleEndian', 'm_bReusePaddingOptimization',
              'm_bEmptyBaseClassOptimization')
    for name in ('StructureLayoutRules', 'LayoutRulesDDB3'):
        if 'struct ' + name + '\n' in source:
            byte = 'char' if path == VERSION else 'unsigned char'
            body = ''.join(f'    {byte} {field};\n' for field in fields)
            change('struct ' + name + '\n{\n' + body + '};\n', '')

    if path == PLATFORM:
        # DC1680 copies all four bytes; the local value is not a pointer.
        change('    void* m_p;\n    void Set(const void* p);', '    StructureLayoutRules layout;')
        change('key.Set(&DAT_011b7b88);', 'key.layout = fnvHkHostLayout;')
        source = source.replace('DAT_011b7b88[', 'fnvHkHostBytes()[')
    elif path == COPY:
        change('    int value;\n    void FUN_00dc1680(const int*);', '    StructureLayoutRules layout;')
        for name in ('first', 'second'):
            change(f'{name}.FUN_00dc1680(&DAT_011b7b88);', f'{name}.layout = fnvHkHostLayout;')
    elif path.endswith('blk_00dc0000_o2.cpp'):
        change('this->m_00 = DAT_011b7b88;', 'std::memcpy(&m_00, &fnvHkHostLayout, sizeof(m_00));')
        source = '#include <cstring>\n' + source
    elif path.endswith('blk_00d40000_o2.cpp'):
        change('MatchesTag(DAT_011b7b88)', 'MatchesTag(fnvHkHostBytes())')

    if path == NATIVE:
        change('void __cdecl hkString_memSet(void* p, int a, int b);', '#include "fnv_win32_hk_pack.h"')
        change('int __cdecl hkString_strCmp(const void* a, const void* b);',
               'int __cdecl hkString_strCmp(const char*, const char*);')
        change('hkString_strCmp(&packfileData->m_contentsVersion,',
               'hkString_strCmp(reinterpret_cast<const char*>(&packfileData->m_contentsVersion),')
    if path == LOAD:
        change('void* __cdecl hkString_memSet(void* destination, int value, int size);',
               '')
        source = '#include "fnv_win32_hk_pack.h"\n' + source
    if path.endswith('hkvtableclassregistry.cpp'):
        change('parseState.buffer.Equals(hkVersionUtil_getCurrentVersion())',
               'parseState.buffer.Equals(reinterpret_cast<int>(hkVersionUtil_getCurrentVersion()))')
    if 'hkString_memCmp(' in source and '&DAT_011b7b88, 4)' in source:
        source = re.sub(r'(?m)^(?:extern "C" )?int (?:__cdecl )?hkString_memCmp\([^\n;]+;\n', '', source)
        source = re.sub(r'hkString_memCmp\(([^,\n]+), &DAT_011b7b88, 4\)',
                        r'::hkString_memCmp(reinterpret_cast<const unsigned char*>(\1), fnvHkHostBytes(), 4)', source)
    if '&DAT_011b7b88' in source:
        raise ValueError(f'Review host rules address in {path}')
    return '#include "fnv_win32_hk_layout.h"\n' + source.replace('DAT_011b7b88', 'fnvHkHostLayout')
