"""Check native DX9 renderer startup and shutdown with recording subsystem boundaries."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_shader_creators import HEADER, HLSL, INIT, CACHE, SHADER, STOP, STORAGE


def run():
    init = source(INIT)
    assert STORAGE in init
    assert 'reinterpret_cast<ShaderFactory8e*>(DAT_0126fa3c)' in source(CACHE)
    ns = init[init.index('namespace fnv_00e91dc0 {'):init.index('}  // namespace fnv_00e91dc0') + 1]
    stop, shader = source(STOP), source(SHADER)
    assert HEADER in stop and HEADER in shader and 'extern "C" void __cdecl ResetGlobalString' not in stop
    check('shader_creators', '\n'.join([
        SETUP, STORAGE,
        method(init, 'void __cdecl NiD3DShaderProgramCreatorAsm__SDMInit()'),
        method(init, 'void __cdecl NiD3DShaderProgramCreatorObj__SDMInit()'),
        method(source(HLSL), 'void __cdecl CreateHLSLShaderProgramCreator()'),
        ns,
        method(stop, 'void __cdecl NiDX9RendererSDM_Shutdown()\n{'),
        TEST,
    ]), headers=('include/NiFixedString.h', 'include/NiGlobalStringTable.h'), companions=['\n'.join([
        HEADER, STRINGS,
        method(source('src/unmapped/nitlargearray.cpp'), 'inline NiFixedString& NiFixedString::operator='),
        method(shader, 'void ResetGlobalString()\n{'),
    ])])


STRINGS = r'''
#include <cassert>
#include <cstdlib>
#include <intrin.h>
#include "NiFixedString.h"
#include "fnv_native_string_table.inl"
static int live;
void* _NiMalloc_00aa1070(unsigned n) { ++live; return malloc(n); }
void _NiFree_00aa10f0(void* p) { --live; free(p); }
static NiFixedString ShaderCacheName;
static NiFixedString held;
void PinCacheName() {
    assert(!live);
    ShaderCacheName = NiFixedString("__NDL_SCMData");
    held = ShaderCacheName;
    assert(live == 1 && StringRecord(held.m_kHandle)->refs == 2);
}
void CheckReleased() {
    assert(!DAT_0126fa00 && !ShaderCacheName.m_kHandle);
    assert(held.m_kHandle && !strcmp(held.m_kHandle, "__NDL_SCMData"));
    assert(StringRecord(held.m_kHandle)->refs == 1);
}
void UnpinCacheName() {
    CheckReleased();
    held = NiFixedString();
    NiGlobalStringTable_FreeUnusedStrings();
    assert(!live);
}
'''


SETUP = r'''
#include "fnv_win32_shader_creators.h"
#include "fnv_native_pointer_pool.inl"
#include "fnv_win32_adapter_formats.inl"
#include <cassert>
#include <cstring>
void NiD3DShaderProgramFactory__SDMInit() {}
static int registrations, retired, releases, starts, stops;
static bool empty, detach;
static int DAT_010f0ac0, DAT_010f0af4;
struct BSFadeNode {
    static void* operator new(size_t size) noexcept {
        assert(size == 16);
        return empty ? nullptr : ::operator new(size);
    }
};
// Record raw creator setup; never use a retail vtable in this fixture.
class NiD3DShaderProgramCreator {
public:
    int table;
    ~NiD3DShaderProgramCreator() { ++releases; }
    static void operator delete(void* p) { ::operator delete(p); }
};
struct FUN_00e91b90_Class : NiD3DShaderProgramCreator { int m_auiShapeKeys[3]; };
struct CreatorHLSL : NiD3DShaderProgramCreator {
    int field = 0;
    static void* operator new(size_t size) noexcept {
        assert(size == 8);
        return empty ? nullptr : ::operator new(size);
    }
};
static NiD3DShaderProgramCreator** slots[] = {&DAT_0126fa50, &DAT_0126fa54, &DAT_0126fa3c};
struct NiD3DShaderProgramFactory {
    static bool RegisterCreator(const char* key, NiD3DShaderProgramCreator* p) {
        const char* names[] = {"vsh", "psh", "vso", "pso", "hlsl"};
        assert(registrations < 5 && !strcmp(key, names[registrations]));
        assert(p == *slots[registrations/2] && (!p) == empty && DAT_0126fa00);
        if (p && registrations < 4) {
            auto fields = reinterpret_cast<int*>(p);
            assert(fields[0] == (int)(registrations < 2 ? &DAT_010f0ac0 : &DAT_010f0af4));
            assert(!fields[1] && !fields[2] && !fields[3]);
        }
        ++registrations;
        return true;
    }
};
static void CheckFormats() {
    const unsigned order[] = {21,22,25,24,23};
    auto* node = g_adapterFormats.m_pkHead;
    FnvAdapterFormats::Node* previous = nullptr;
    assert(g_adapterFormats.m_kItemCount.m_uiCount == 5);
    for (unsigned format : order) {
        assert(node && node->m_element == format && node->m_pkPrev == previous);
        previous = node;
        node = node->m_pkNext;
    }
    assert(!node && previous == g_adapterFormats.m_pkTail);
}
void NiD3DShaderDeclaration__SDMInit() { assert(DAT_0126fa00); }
void NiD3DRenderStateGroup_InitializePools() { assert(DAT_0126fa00); CheckFormats(); }
void NiD3DTextureStageGroup_InitializePools() {}
void NiD3DShader_InitializePools() {}
struct NiD3DShaderFactory { static void _SDMInit() {} };
struct NiD3DShader { static void _SDMInit() { assert(registrations == 5); ++starts; } };
void PinCacheName();
void CheckReleased();
void UnpinCacheName();
void NiD3DShaderProgramFactory_UnregisterShaderCreator(void* p) {
    CheckReleased();
    assert(!DAT_0126fa00 && retired < 3 && releases == retired);
    auto& slot = *slots[2-retired++];
    assert(slot == p);
    if (detach) {
        delete slot;
        slot = nullptr;
    }
}
void NiD3DShaderProgramCreator_SetD3DRenderer(void* p) {
    assert(!p && !DAT_0126fa50 && !DAT_0126fa54 && !DAT_0126fa3c);
}
void NiD3DShaderProgramFactory__SDMShutdown() {}
void NiD3DShaderFactory__SDMShutdown() {}
void DestroyBucketTable() {}
void NiD3DShader_ShutdownPools() {}
void NiD3DRenderStateGroup_ShutdownPools() {}
void NiD3DTextureStageGroup_ShutdownPools() {}
void ShutdownE6EC20() {
    ++stops;
    CheckFormats();
    g_adapterFormats.RemoveAll();
}
'''

TEST = r'''
int main() {
    NiDX9RendererSDM_Shutdown();
    for (int n = 0; n < 3; ++n) {
        registrations = retired = releases = 0;
        empty = n == 1;
        detach = n == 2;
        fnv_00e91dc0::NiDX9RendererSDM_Init();
        fnv_00e91dc0::NiDX9RendererSDM_Init();
        assert(DAT_0126fa00 && starts == n + 1 && registrations == 5);
        PinCacheName();
        auto* slot = FormPointerPool().free;
        AddKeyToList(21);
        AddKeyToList(25);
        AddKeyToList(23);
        CheckFormats();
        assert(slot == FormPointerPool().free);
        auto* tail = g_adapterFormats.m_pkTail;
        NiDX9RendererSDM_Shutdown();
        NiDX9RendererSDM_Shutdown();
        UnpinCacheName();
        assert(!g_adapterFormats.m_pkHead && !g_adapterFormats.m_pkTail && !g_adapterFormats.m_kItemCount.m_uiCount);
        assert(static_cast<void*>(tail) == FormPointerPool().free);
        auto* freeNode = FormPointerPool().free;
        for (unsigned k = 0; k < 5; ++k) {
            unsigned payload;
            memcpy(&payload, reinterpret_cast<char*>(freeNode) + 8, sizeof(payload));
            assert(!payload);
            freeNode = freeNode->next;
        }
        assert(freeNode == slot);
        g_adapterFormats.RemoveAll();
        assert(static_cast<void*>(tail) == FormPointerPool().free);
        assert(!DAT_0126fa00 && stops == n + 1 && retired == (empty ? 0 : 3) && releases == retired);
    }
    // Direct destruction of a non-empty list, as in the CRT exit path.
    auto* old = FormPointerPool().free;
    {
        FnvAdapterFormats local{};
        local.m_pkHead = local.m_pkTail = ::new (local.m_kItemCount.Allocate()) FnvAdapterFormats::Node{nullptr, nullptr, 25};
        local.m_kItemCount.m_uiCount = 1;
    }
    assert(FormPointerPool().free == old);
}
'''


if __name__ == '__main__':
    run()
