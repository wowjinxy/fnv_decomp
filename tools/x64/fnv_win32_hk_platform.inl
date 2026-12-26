#include "fnv_win32_hk_platform.h"
#include "fnv_win32_hk_pack.h"
#include "fnv_win32_hk_relocation.h"
#include "hkMemoryRouter.h"
#include "hkClass.h"
#include <new>
#include <cstring>

int __cdecl hkString_strCmp(const char*, const char*);

// @fnv 0x00e02de0
FnvHkClassCache::FnvHkClassCache() : copies{0, 0, -1}, processed{0, 0, -1} {
    copies.rehash(hkMemoryRouter::getInstance().heap(), 8);
    processed.rehash(hkMemoryRouter::getInstance().heap(), 8);
}

// @fnv 0x00e02cb0
hkClass* FnvHkClassCache::resolve(const void* klass, const StructureLayoutRules& rules) {
    int value;
    if (!LookupBucketValue(&copies, 0, reinterpret_cast<int>(klass), &value))
        return reinterpret_cast<hkClass*>(value);

    auto* root = static_cast<hkClass*>(Object_ProcessEntries_00e4afe0(klass, g_0126cae8,
                                                                     &copies, nullptr, nullptr, 0));
    auto& heap = hkMemoryRouter::getInstance().heap();
    if (roots.getSize() == roots.getCapacity())
        hkArrayUtil::_reserveMore(heap, &roots, sizeof(root));
    roots.m_data[roots.m_iElementCount++] = root;
    fnvHkComputeOffsets(rules, root, processed, 1);
    return root;
}

// @fnv 0x00e02d40
FnvHkClassCache::~FnvHkClassCache() {
    // 'copies' can also contain interior addresses. Free only the roots.
    for (int i = 0; i < roots.getSize(); ++i)
        hkMemoryRouter::easyFree(hkMemoryRouter::getInstance().heap(), roots[i]);
    auto& heap = hkMemoryRouter::getInstance().heap();
    roots.m_iElementCount = 0;
    if (!(roots.m_iCapacityState & 0x80000000))
        heap.bufFree(roots.m_data, roots.getCapacity() * sizeof(hkClass*));
    roots._useExternalBuffer(nullptr, 0);
    processed.release(hkMemoryRouter::getInstance().heap());
    copies.release(hkMemoryRouter::getInstance().heap());
}

// @fnv 0x00e02bb0
hkPlatformObjectWriter::hkPlatformObjectWriter(const StructureLayoutRules& target)
    : copier(new FUN_00e04920_cls(fnvHkHostLayout, target, 2)), cache(nullptr) {
    if (std::memcmp(&layout(), &fnvHkHostLayout, sizeof(target))) {
        void* block = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(FnvHkClassCache));
        if (block)
            cache = ::new (block) FnvHkClassCache;
    }
}

// @fnv 0x00e02a70
const StructureLayoutRules& hkPlatformObjectWriter::layout() const { return copier->output; }

// @fnv 0x00e02c70
hkPlatformObjectWriter::~hkPlatformObjectWriter() {
    copier->removeReference();
    if (cache) {
        cache->~FnvHkClassCache();
        hkMemoryRouter::getInstance().heap().blockFree(cache, sizeof(*cache));
    }
}

// @fnv 0x00e02e40
void hkPlatformObjectWriter::operator delete(void* object) noexcept {
    FUN_00e04920_cls::operator delete(object);
}

// @fnv 0x00e02a40
int hkPlatformObjectWriter::writeRaw(hkStreamWriter* writer, const void* data, int size) {
    return writer->write(data, size) != size;
}

// @fnv 0x00e02a80
int hkPlatformObjectWriter::writeObject(hkStreamWriter* writer, const void* data, const hkClass* type, void* reloc) {
    const hkClass* destination = cache ? cache->resolve(type, layout()) : type;
    hkOffsetOnlyStreamWriter counter;
    if (cache && !hkString_strCmp(destination->getName(), "hkClass")) {
        // First write the converted type, then obtain the real fixups from
        // the original object without touching the output a second time.
        hkClass* converted = cache->resolve(data, layout());
        counter.seek(writer->tell(), hkStreamWriter::STREAM_SET);
        FnvHkRelocationFrame scratch;
        fnvHkInitRelocations(&scratch);
        copier->hkObjectCopier_copyObject(unsigned(converted), unsigned(type), unsigned(writer),
                                          unsigned(destination), unsigned(&scratch));
        writer = &counter;
        fnvHkReleaseRelocations(&scratch);
    }
    copier->hkObjectCopier_copyObject(unsigned(data), unsigned(type), unsigned(writer),
                                      unsigned(destination), unsigned(reloc));
    return !writer->isOk();
}
