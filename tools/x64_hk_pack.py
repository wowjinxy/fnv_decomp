"""Native Win32 packfile header: DBC860, DBDA20 and its string operations."""
from x64_hk_text import STRINGS
from x64_hk_string_map import port_string_map
from x64_hk_binary_arrays import port_binary_arrays

PACK = 'src/havok/common/serialize/packfile/hkpackfilewriter.cpp'
BINARY = 'src/havok/common/serialize/packfile/binary/hkbinarypackfilewriter.cpp'
POINTER_MAP = 'src/havok/unplaced/hkmap.cpp'


def port_hk_pack(source, path):
    source = port_string_map(source, path)
    if path not in (PACK, BINARY, STRINGS, POINTER_MAP):
        return source

    def cut(start, end, replacement=''):
        nonlocal source
        begin = source.index(start)
        source = source[:begin] + replacement + source[source.index(end, begin):]

    if path == POINTER_MAP:
        cut('struct FUN_00cb1930_t\n', '// @fnv 0x00cb1930', '#include "fnv_win32_hk_sections.h"\n')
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
        cut('struct FUN_00dbdd40_s\n', 'struct DepthLimit\n', '#include "fnv_win32_hk_sections.inl"\n')
        cut('extern "C" void __cdecl hkPackfileWriter_sectionTagToIndex(void);', 'struct DbFirst\n')
        cut('template <int SIZE> __forceinline void memCpyOneAlignedXdbdd40', 'struct hkMapDF6\n')
        change('ResizeAudioStream(sg2->m_heap, exports, 8);',
               'static_assert(sizeof(FixupLinkPair) == 8);\n'
               '            hkArrayUtil::_reserveMore(sg2->heap(), exports, 8);')
        cut('struct S00dbddc0_Base\n', 'namespace fnv_00dbe680 {')
        cut('struct hkStringMapDF6\n', 'struct SectionDF6\n', '''struct hkStringMapDF6 : FnvHkStringMap {
    ~hkStringMapDF6() throw() { release(); }
};
''')
        cut('struct hkStringMapE4D\n', 'struct hkPackfileSectionTableE4D\n', '''struct hkStringMapE4D : FnvHkStringMap {
    explicit hkStringMapE4D(hkContainerHeapAllocator) { init(0); }
};
''')
        change('reinterpret_cast<FUN_00dbdd40_s*>(this)->hkPackfileWriter_sectionTagToIndex(sectionTag)',
               'reinterpret_cast<FnvHkWriterSections*>(this)->sectionTagToIndex(reinterpret_cast<const char*>(sectionTag))')
        change('((FUN_00dbdd40_s*)this)->hkPackfileWriter_sectionTagToIndex((int)sectionTag)',
               'reinterpret_cast<FnvHkWriterSections*>(this)->sectionTagToIndex(static_cast<const char*>(sectionTag))')
        change('    void __thiscall hkPackfileWriter_addPendingWrite(void* pointer, void* klass, void* pointerIn, void* klassIn, void* sectionTag);', '')
        change('hkPackfileWriter_addPendingWrite(pResolvedKey, pResolvedValue, pointerIn, klassIn, sectionTag);',
               '''reinterpret_cast<FnvHkWriterSections*>(this)->addPendingWrite(
                pResolvedKey, static_cast<const hkClass*>(pResolvedValue), pointerIn,
                static_cast<const hkClass*>(klassIn), static_cast<const char*>(sectionTag));''')
        change('extern void* DAT_011b7ae8;', '')
        change('extern int DAT_011b7aec;', '')
        change('addListener, DAT_011b7ae8);', 'addListener, fnvHkDataTag);')
        change('addListener, (void*)DAT_011b7aec);', 'addListener, fnvHkTypesTag);')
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
        source = '#include "hkClass.h"\n#include "fnv_win32_hk_sections.h"\n' + source
        cut('struct FUN_00dbdd40_s\n', 'struct FUN_00dce8d0_class\n')
        change('    void hkPackfileWriter_addSection(int);', '')
        change('extern int DAT_011b7a7c;', '')
        change('    hkPackfileWriter_addSection(DAT_011b7a7c);',
               '    auto* sections = reinterpret_cast<FnvHkWriterSections*>(this);\n'
               '    sections->addSection(fnvHkClassNamesTag);')
        for suffix in ('cae8', 'ca58', 'cab8', 'ca88'):
            change(f'((FUN_00dbdf30_s*)this)->hkPackfileWriter_setSectionForClass(&g_0126{suffix}, DAT_011b7aec);',
                   f'sections->setSectionForClass(&g_0126{suffix}, fnvHkTypesTag);')
        change('((FUN_00dbdd40_s*)this)->hkPackfileWriter_sectionTagToIndex(DAT_011b7aec)',
               'reinterpret_cast<FnvHkWriterSections*>(this)->sectionTagToIndex(fnvHkTypesTag)')
        source = source.replace('extern int DAT_011b7aec;', '')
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
        source = port_binary_arrays(source)
    return '#include "fnv_win32_hk_pack.h"\n' + source
