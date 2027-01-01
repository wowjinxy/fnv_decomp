// Owner of both NiTPrimitiveArray instantiations (010EE898/010EE8A0).
#define FNV64_NITARRAY_INLINE_BODIES
#include "fnv_win32_shader_packing.h"
#undef FNV64_NITARRAY_INLINE_BODIES
#include "fnv_win32_resize_slots.h"
#include "fnv_native_allocator.h"
#include "MemoryManagerGlobals.h"
#include <new>

using PackEntry = FnvPacking::Entry;
using PackFunction = FnvPacking::Converter;
template<> PackEntry** NiTMallocInterface<PackEntry*>::Allocate(unsigned n)
{
    return static_cast<PackEntry**>(_NiMalloc_00aa1070(n * sizeof(PackEntry*)));
}
template<> PackFunction* NiTMallocInterface<PackFunction>::Allocate(unsigned n)
{
    return static_cast<PackFunction*>(_NiMalloc_00aa1070(n * sizeof(PackFunction)));
}
template<> void NiTMallocInterface<PackEntry*>::Deallocate(PackEntry** p) { _NiFree_00aa10f0(p); }
template<> void NiTMallocInterface<PackFunction>::Deallocate(PackFunction* p) { _NiFree_00aa10f0(p); }

namespace FnvPacking {
Registry* table = nullptr;

template<class T> static void Clear(NiTPrimitiveArray<T>& a)
{
    for (unsigned i = 0; i < a.m_usSize; ++i)
        a.m_pBase[i] = nullptr;
    a.m_usSize = a.m_usESize = 0;
}

// E7A640 / E7A6A0
Entry::Entry() : key(17), callbacks(0, 1) {}
Entry::~Entry() { Clear(callbacks); }

void Store(unsigned type, unsigned input, Converter converter)
{
    table->m_pBase[type]->callbacks.SetAt(input, converter);
}
}

extern unsigned DAT_0126f508[17];

// E7A760. All buckets exist before the first default is installed.
bool __cdecl Object_ProcessEntries_00e7a760()
{
    auto& table = *FnvPacking::table;
    if (table.m_usSize == 18)
        return true;
    const unsigned sizes[] = {4,8,12,16,4,4,4,8,4,4,8,4,8,4,4,4,8};
    static_assert(sizeof(sizes) == sizeof(DAT_0126f508));
    for (unsigned i = 0; i < 17; ++i)
        DAT_0126f508[i] = sizes[i];
    for (unsigned i = 0; i < 18; ++i) {
        auto* entry = new PackEntry;
        entry->key = i;
        ResizeSlots(entry->callbacks, 38);
        if (i >= table.m_usMaxSize)
            ResizeSlots(table, i + table.m_usGrowBy);
        table.SetAt(i, entry);
    }
    for (unsigned type = 0; type < 18; ++type)
        for (unsigned input = 0; input < 33; ++input)
            NiD3DShaderDeclaration_SetDefaultPackingFunction(type, input);
    return true;
}

// E7A860. The outer array uses the game heap, entries use NiMemObject.
void __cdecl NiD3DShaderDeclaration__SDMInit()
{
    using namespace FnvPacking;
    void* storage = g_memoryManager.Allocate(sizeof(Registry));
    table = storage ? ::new (storage) Registry(0, 1) : nullptr;
    Object_ProcessEntries_00e7a760();
}

// E7A6A0. E91C80 guards shutdown; the original leaves the slot unchanged.
void __cdecl DestroyBucketTable()
{
    using namespace FnvPacking;
    for (unsigned i = 0; i < table->m_usSize; ++i)
        delete table->m_pBase[i];
    Clear(*table);
    table->~Registry();
    g_memoryManager.Deallocate(table);
}
