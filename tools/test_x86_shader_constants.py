"""Exercise Win32 global shader constants and typed map with recording heaps."""
from build_x64 import ROOT
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_av_palette import MAP
from x86_shader_constants import BASE


def constant_methods(factory, slot=''):
    assign = (ROOT / 'tools/x64/fnv_native_nistream_strings.cpp').read_text()
    fixed = source(MAP).replace('#include "nitfixedstringmap_decls.h"', '')
    entry = factory[factory.index('class NiGlobalConstantEntry :'):factory.index('// @fnv 0x00aa0400')]
    return [
        fixed, 'namespace FnvNif {', method(assign, 'void AssignFixedString('), '}',
        entry, slot, method(source('src/fallout_shared/tesmodeltextureswap.cpp'),
                            'NiFixedString::NiFixedString(const NiFixedString& other)'),
        method(factory, 'bool __cdecl NiShaderFactory_RegisterGlobalShaderConstant('),
        method(factory, 'bool __cdecl NiShaderFactory_ReleaseGlobalShaderConstant('),
    ]


def run():
    check('shader_constants', '\n'.join([
        SETUP, *constant_methods(source(BASE), SLOT), TEST,
    ]), headers=('include/NiFixedString.h',))


SETUP = r'''
#include <cassert>
#include <cstdlib>
#include <cstring>
#include <intrin.h>
#include "fnv_native_string_table.inl"
#include "fnv_native_nirefobject.inl"
#include "fnv_win32_shader_constants.h"
#include "NiTFixedStringMap.h"
#define FNV_X86_EXTERNAL_FIXED_COPY
#include "NiFixedString.h"
#include "MemoryManager.h"

class NiAVObject;
using NiAVObjectFixedStringMap = NiTFixedStringMapBase<DFALL<NiTMapItem<NiFixedString, NiAVObject*>>, NiAVObject*>;
using NiCharFixedStringMap = NiTFixedStringMapBase<DFALL<NiTMapItem<NiFixedString, const char*>>, const char*>;
static int raw, nodes, objects, wrappers;
static NiFixedString* pins[8];
static void* lastPayload;
static unsigned rawBytes;
static bool released;

void* _NiMalloc_00aa1070(unsigned bytes) {
    ++raw;
    rawBytes = bytes;
    void* p = std::malloc(bytes ? bytes : 1);
    return std::memset(p, 0xa5, bytes ? bytes : 1);
}
void _NiFree_00aa10f0(void* p) {
    if (!p) return;
    if (p == lastPayload) { assert(nodes == 0); released = true; }
    --raw;
    std::free(p);
}
void NiFixedString::operator delete(void* p) { std::free(p); }
MemoryManager::ThreadScrapHeapMap::~ThreadScrapHeapMap() = default;
MemoryManager::~MemoryManager() = default;
MemoryManager& MemoryManager::Instance() { static MemoryManager heap; return heap; }
void* MemoryManager::Allocate(unsigned bytes) {
    assert(bytes == 4 || bytes == 12);
    void* p = std::malloc(bytes);
    if (bytes == 4)
        pins[wrappers++] = static_cast<NiFixedString*>(p);
    else
        ++nodes;
    return p;
}
void MemoryManager::Deallocate(void* p) {
    --nodes;
    std::free(p);
}
void* NiMemObject::operator new(size_t size) {
    assert(size == 24);
    ++objects;
    return std::malloc(size);
}
void NiMemObject::operator delete(void* p, size_t bytes) {
    assert(bytes == 24 && released);
    --objects;
    std::free(p);
}
'''

SLOT = r'''
struct Owner { NiTFixedStringMap<NiGlobalConstantEntry*> m_kGlobalConstantMap; };
struct ShaderFactorySlot {
    static Owner*& Get() { static Owner* slot; return slot; }
};
'''

TEST = r'''
int main() {
    NiGlobalStringTable__SDMInit();
    {
        NiFixedString key("material");
        auto refs = [&]() { return StringRecord(key.m_kHandle)->refs; };
        const long initial = refs();
        assert(!NiShaderFactory_RegisterGlobalShaderConstant(key, 4, 0, nullptr));
        assert(!NiShaderFactory_ReleaseGlobalShaderConstant(key));
        Owner owner;
        ShaderFactorySlot::Get() = &owner;
        auto& map = owner.m_kGlobalConstantMap;
        assert(map.m_uiHashSize == 37 && !map.GetFirstPos() && rawBytes == 148);
        assert(!NiShaderFactory_ReleaseGlobalShaderConstant(key));
        unsigned char bytes[8]{1,2,3,4,5,6,7,8};
        assert(NiShaderFactory_RegisterGlobalShaderConstant(key, 4, 8, bytes));
        assert(refs() == initial + 3 && nodes == 1 && objects == 1 && wrappers == 1);
        NiGlobalConstantEntry* value = nullptr;
        assert(map.GetAt(key, value) && value->m_uiRefCount == 1);
        auto* payload = static_cast<unsigned char*>(value->m_pvDataSource);
        assert(value->m_uiDataSize == 8 && payload != bytes && !memcmp(payload, bytes, 8));
        assert(!NiShaderFactory_RegisterGlobalShaderConstant(key, 8, 16, nullptr));
        assert(NiShaderFactory_RegisterGlobalShaderConstant(key, 4, 0, nullptr));
        assert(value->m_uiRefCount == 2 && value->m_uiDataSize == 8 && !memcmp(payload, bytes, 8));
        assert(nodes == 1 && objects == 1 && wrappers == 1 && refs() == initial + 3);
        value->ResizeAndCopy(4, payload + 2);
        assert(value->m_pvDataSource == payload && value->m_uiDataSize == 8);
        assert(!memcmp(payload, bytes + 2, 4) && !memcmp(payload + 4, bytes + 4, 4));
        value->ResizeAndCopy(32, nullptr);
        assert(value->m_uiDataSize == 32 && rawBytes == 32);
        lastPayload = value->m_pvDataSource;
        assert(static_cast<unsigned char*>(lastPayload)[0] == 0xa5);
        FnvReleaseShaderConstantHandle(key.m_kHandle);
        assert(value->m_uiRefCount == 1 && nodes == 1 && !released && refs() == initial + 3);
        assert(NiShaderFactory_ReleaseGlobalShaderConstant(key));
        assert(!nodes && !objects && !NiRefObject::ms_lObjectCount && released && !map.GetFirstPos());
        lastPayload = nullptr;
        assert(!NiShaderFactory_ReleaseGlobalShaderConstant(key));
        assert(refs() == initial + 1);
        {
            NiGlobalConstantEntry empty(nullptr, 5, 0, nullptr);
            assert(!empty.m_uiDataSize && !rawBytes && empty.m_pvDataSource);
        }
        ShaderFactorySlot::Get() = nullptr;
    }
    // Remove the separately retained PC key only in the fixture, after checking its lifetime.
    for (int i = 0; i < wrappers; ++i) {
        pins[i]->~NiFixedString();
        std::free(pins[i]);
    }
    NiGlobalStringTable__SDMShutdown();
    assert(!raw && !NiRefObject::ms_lObjectCount);
}
'''


if __name__ == '__main__':
    run()
