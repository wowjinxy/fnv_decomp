"""Native Win32 packfile header: DBC860, DBDA20 and its string operations."""
from x64_hk_text import STRINGS
from x64_hk_string_map import port_string_map

PACK = 'src/havok/common/serialize/packfile/hkpackfilewriter.cpp'
BINARY = 'src/havok/common/serialize/packfile/binary/hkbinarypackfilewriter.cpp'


def port_hk_pack(source, path):
    source = port_string_map(source, path)
    if path not in (PACK, BINARY, STRINGS):
        return source

    def change(old, new):
        nonlocal source
        if source.count(old) != 1:
            raise ValueError(f'Review packfile in {path}: {old}')
        source = source.replace(old, new)

    if path == STRINGS:
        # CB10B0 skips the CRT call entirely for a zero count. ECC7B0
        # zero pads a short source and doesn't append to a full field.
        change('extern "C" void __cdecl FUN_00ecc7b0(char* dest, const char* src, int count);',
               '#include <string.h>')
        change('FUN_00ecc7b0(dest, src, count);', 'strncpy(dest, src, count);')
        # EC44D0 takes a backwards path for an overlapping destination.
        change('void* __cdecl _memmove(void* dst, const void* src, unsigned int count);', '')
        change('return _memmove(dst, src, count);', 'return memmove(dst, src, count);')
        change('extern void __cdecl FUN_00ec61c0(void* dest, int value, unsigned int count);', '')
        change('FUN_00ec61c0(dest, value, count);', 'memset(dest, value, count);')
    elif path == PACK:
        change('extern "C" char* __cdecl hkString_strDup_00cb1410(const char* str);',
               '#include "fnv_win32_hk_dup.h"')
        change('void __cdecl hkDeallocateDF6(hkMemoryAllocator& kAlloc, void* pvData) throw();', '')
        change('hkDeallocateDF6(reinterpret_cast<hkMemoryAllocator&>((&hkMemoryRouter::getInstance())->heap()), pvObject);',
               'hkMemoryRouter::easyFree(hkMemoryRouter::getInstance().heap(), pvObject);')
        change('// Frees each object pointer stored in m_pendingObjects via the global memory router allocator.',
               '// DBDF60 frees the owned section tag strings at +64; the map borrows its keys.')
        change('    for (int i = 0; i < m_pendingObjects.m_iElementCount; i++)',
               '''    static_assert(offsetof(FUN_00dbdf60, m_pendingObjects) == 0x64);
    for (int i = 0; i < m_pendingObjects.m_iElementCount; i++)''')
        start = source.index('struct FUN_00dbdf30_s\n')
        source = source[:start] + source[source.index('// @fnv 0x00dbdf30', start):]
        change('hkPackfileWriter_setSectionForClass(int k, int sectionTag)',
               'hkPackfileWriter_setSectionForClass(const hkClass* k, int sectionTag)')
        change('((const hkClass*)(void*)k)->getName()', 'k->getName()')
        change('extern char DAT_0126cae8;', '')
        source = source.replace('&DAT_0126cae8', '&g_0126cae8')
        # DBE62F/46/5D register the enum, member and class, not enum item.
        for key, dest in zip('ABC', ('cab8', 'ca58', 'cae8')):
            change(f'extern hkClass g_kClass{key}E4D;', '')
            change(f'&g_kClass{key}E4D', '&g_0126' + dest)
        change('extern "C" void __cdecl hkString_snprintf(void*, void*, const char*, int, int, int, const char*);',
               '#include "fnv_win32_hk_format.h"')
        change('void __cdecl hkPackfileWriter_getCurrentVersion(void* a, void* b)',
               'void __cdecl hkPackfileWriter_getCurrentVersion(char* dst, int capacity)')
        change('hkString_snprintf(a, b, "Havok-', 'hkString_snprintf(dst, capacity, "Havok-')
    else:
        # DBC860 and DBC960 pass the two distinct class records to slot 3.
        start = source.index('struct GlobalObjectO2_00d472a0\n')
        source = source[:start] + source[source.index('extern int DAT_011b7a7c;', start):]
        start = source.index('struct FUN_00dbdf30_s\n')
        source = source[:start] + source[source.index('struct FUN_00dbc670\n', start):]
        source = '#include "hkClass.h"\n' + source
        change('FUN_00d46d40_s* g = (FUN_00d46d40_s*)tbl[i];', 'auto* g = static_cast<hkClass*>(tbl[i]);')
        change('const char* name = g->FUN_00d46d40();', 'const char* name = g->getName();')
        change('extern int hkPackfileHeaderClass;', 'extern hkClass hkPackfileHeaderClass;')
        change('extern int hkPackfileSectionHeaderClass;', 'extern hkClass hkPackfileSectionHeaderClass;')
        change('virtual void Call(int value, void* a, void* b, void* c);',
               'virtual void Call(int value, void* a, hkClass* type, void* c);')
        change('virtual void serialize(OutputStream*, SectionRecord*, int*, SectionContext*);',
               'virtual void serialize(OutputStream*, SectionRecord*, hkClass*, SectionContext*);')
        change('struct SectionFixups\n', '''static_assert(sizeof(SectionRecord) == 0x30);
static_assert(offsetof(SectionRecord, base) == 0x14);
struct SectionFixups
''')
        start = source.index('struct Dbc860Guid\n')
        end = source.index('struct Dbc860Header\n', start)
        source = source[:start] + source[end:]
        change('    Dbc860Guid guid;', '    char version[16];')
        change('struct Dbc860Sink\n', '''static_assert(sizeof(Dbc860Header) == 0x40);
static_assert(offsetof(Dbc860Header, version) == 0x28);
static_assert(offsetof(Dbc860Header, tail0) == 0x38);
static_assert(offsetof(Dbc860Src, m_0c) == 0x0c);
static_assert(sizeof(Dbc860Frame) == 0x34);
struct Dbc860Sink
''')
        change('extern "C" void __cdecl hkString_memSet(void* dst, int a, int b);', '')
        change('extern "C" void __cdecl hkString_memCpy(void* dst, void* src, int n);', '')
        change('extern "C" void __cdecl CopyIfNonEmpty(void* dst, void* src, int n);', '')
        change('extern "C" void __cdecl CopyIfNonEmpty(char* dst, const char* src, int count);', '')
        change('extern "C" void __cdecl hkPackfileWriter_getCurrentVersion(void* dst, int n);', '')
        change('header.guid.b0 = 0;', 'header.version[0] = 0;')
        change('hkPackfileWriter_getCurrentVersion(&header.guid, 0x10);',
               'hkPackfileWriter_getCurrentVersion(header.version, sizeof(header.version));')
        change('CopyIfNonEmpty(&header.guid, writer->m_0c, 0x10);',
               'CopyIfNonEmpty(header.version, static_cast<const char*>(writer->m_0c), sizeof(header.version));')
    return '#include "fnv_win32_hk_pack.h"\n' + source
