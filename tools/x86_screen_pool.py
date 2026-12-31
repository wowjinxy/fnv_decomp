"""Win32 NiScreenGeometryData pool, its available list and its element lifetime."""
from x86_doors import block, edit

MAIN = 'src/gamebryo2.2/corelibs/nimain/'
STAGE = 'src/staging/blk_00a80000_o2'
SCREEN = MAIN + 'nioldscreenspace.cpp'
TEXTURE = MAIN + 'nitexture.cpp'
GROW = STAGE + '.cpp'
ALLOCATE = STAGE + '_ehsc_noehsc_variant.cpp'
RETURN = STAGE + '_noehsc_variant.cpp'
HEADER = '#include "fnv_win32_screen_pool.h"\n#include "fnv_native_allocator.h"\n'


def screen_pool(text, path):
    if path == TEXTURE:
        return block(text, 'struct Pool00a91290', 'struct TexInfo', HEADER + '''
#include <new>
// @fnv 0x00a91290
void __cdecl NiScreenGeometryData__SDMInit()
{
    void* memory = FnvMemory::Allocate(sizeof(ScreenElementPool));
    g_screenElementPool = memory ? ::new (memory) ScreenElementPool{{}, nullptr, 8, 8} : nullptr;
}

''')
    if path == GROW:
        text = block(text, 'extern int DAT_0109f814;', 'void __cdecl NiFreeAlias(void*);', HEADER + '''
// @fnv 0x00a8ff50
Element91950::Element91950() noexcept
    : vertices(0), sets(0), points(nullptr), colors(nullptr), textures(nullptr) {}

''')
        return block(text, 'namespace fnv_00a91120 {', 'namespace fnv_00a98240 {', '''
#include <new>
// @fnv 0x00a91120
void ScreenElementPool::AppendItems(unsigned count)
{
    auto* block = static_cast<ScreenElementBlock*>(FnvMemory::Allocate(sizeof(ScreenElementBlock)));
    if (block) {
        ::new (block) ScreenElementBlock{nullptr, count, nullptr};
        if (count)
            block->elements = AllocateScreenElements(count);
    }
    for (unsigned i = 0; i < count; ++i) {
        auto* entry = i < block->count ? block->elements + i : nullptr;
        if (available.size == available.capacity)
            available.NiTSet_NiScreenGeometryData_ScreenElement_NiTMallocInterface_NiScreenGeometryData_ScreenElement_Add(
                available.capacity ? available.capacity * 2 : 1);
        available.items[available.size++] = entry;
    }
    block->next = blocks;
    blocks = block;
}

''')
    if path == ALLOCATE:
        text = block(text, 'struct SpawnedRecord {', '// @fnv 0x00a90290', HEADER + '''
void* Element91950::operator new[](size_t bytes) noexcept
{
    return FnvMemory::Allocate(bytes);
}

''')
        text = edit(text, 'SpawnedRecord* Runtime_GetIndexedValue_00a90290', 'Element91950* AllocateScreenElements')
        return edit(text, 'new SpawnedRecord[n]', 'new Element91950[n]')
    if path == SCREEN:
        text = block(text, 'void _NiFreeAlias(void*);', 'struct Caller74690', '''extern MemoryManager g_memoryManager;
#include "fnv_win32_screen_pool.inl"

''')
        text = block(text, 'extern int DAT_0109f814;', 'struct ScrElement', '')
        text = block(text, 'struct Pool00a91290', '// @fnv 0x00a90000', '')
        text = block(text, 'struct Element91950\n{', 'void* __cdecl _NiMalloc_00aa1070(unsigned int);', '')
        text = edit(text, '((Pool91950*)DAT_011f5e50)->Get()', 'g_screenElementPool->Get()')
        text = edit(text, 'g_011f6238.Deallocate(element->', 'g_memoryManager.Deallocate(element->', 3)
        for offset, field, count in [('04', 'vertices', 1), ('06', 'sets', 1), ('08', 'points', 2),
                                     ('0c', 'colors', 2), ('10', 'textures', 2)]:
            text = edit(text, 'element->m' + offset, 'element->' + field, count)
        return text
    if path == RETURN:
        text = block(text, 'struct S911d0_Entry\n{', 'template <class T, class A> inline NiTArray<T,A>::~NiTArray()', HEADER)
        text = edit(text, 'S911d0_Entry*', 'Element91950*', 4)
        # The loader already owns this explicit specialization. Do not
        # instantiate the generic SetAt for the same array in the destructor.
        text = edit(text, 'class S911d0_Base\n', '''template <> void NiTArray<Element91950*, NiTMallocInterface<Element91950*> >::SetAt(unsigned int, Element91950* const&);
class S911d0_Base
''')
        # A911D0 frees all three allocations but does not clear the pointers.
        text = block(text, '            DAT_011f6238.MemoryManager_Deallocate(pkEntry->m_pkName0);',
                     '        }\n    }\n    m_kEntries.FUN_00a90180(0);', '''            FnvMemory::Free(pkEntry->points);
            FnvMemory::Free(pkEntry->colors);
            FnvMemory::Free(pkEntry->textures);
            g_screenElementPool->available.FindOrAdd(pkEntry);
''')
        return edit(text, '    m_kEntries.FUN_00a90180(0);', '''    // A90180(0) after all entries were cleared above.
    if (m_kEntries.m_usMaxSize) {
        m_kEntries.m_usMaxSize = m_kEntries.m_usSize = 0;
        auto* old = m_kEntries.m_pBase;
        m_kEntries.m_pBase = nullptr;
        _NiFree_00aa10f0(old);
    }''')
    if path == 'src/staging/blk_00c40000_od_ob1_variant.cpp':
        # C51E89 frees the inner storage via AA10F0, then C51EA4 releases
        # its wrapper via the same 011F6238 manager as A91930.
        text = edit(text, 'extern MemoryManager g_011f6238;\nstruct OwnedB', '#include "fnv_native_allocator.h"\nstruct OwnedB')
        text = edit(text, '        NiFree(data);\n    }\n    static void operator delete(void* p)\n    {\n        g_011f6238.Deallocate(p);',
                    '        _NiFree_00aa10f0(data);\n    }\n    static void operator delete(void* p)\n    {\n        FnvMemory::Free(p);')
    return text
