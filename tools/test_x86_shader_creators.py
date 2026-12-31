"""Check native DX9 renderer startup and shutdown with recording subsystem boundaries."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_shader_creators import HLSL, INIT, CACHE, STOP, STORAGE


def run():
    init = source(INIT)
    assert STORAGE in init
    assert 'reinterpret_cast<ShaderFactory8e*>(DAT_0126fa3c)' in source(CACHE)
    ns = init[init.index('namespace fnv_00e91dc0 {'):init.index('}  // namespace fnv_00e91dc0') + 1]
    check('shader_creators', '\n'.join([
        SETUP, STORAGE,
        method(init, 'void __cdecl NiD3DShaderProgramCreatorAsm__SDMInit()'),
        method(init, 'void __cdecl NiD3DShaderProgramCreatorObj__SDMInit()'),
        method(source(HLSL), 'void __cdecl CreateHLSLShaderProgramCreator()'),
        ns,
        method(source(STOP), 'void __cdecl NiDX9RendererSDM_Shutdown()\n{'),
        TEST,
    ]))


SETUP = r'''
#include "fnv_win32_shader_creators.h"
#include <cassert>
#include <cstring>
static int keys, registrations, retired, releases, starts, stops;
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
namespace fnv_00e91dc0 {
void AddKeyToList(int k) {
    const int order[] = {21,22,25,24,23};
    assert(DAT_0126fa00 && keys < 5 && order[keys++] == k);
}
void NiD3DShaderDeclaration__SDMInit() {}
void NiD3DShaderProgramFactory__SDMInit() {}
}
void NiD3DRenderStateGroup_InitializePools() {}
void NiD3DTextureStageGroup_InitializePools() {}
void NiD3DShader_InitializePools() {}
struct NiD3DShaderFactory { static void _SDMInit() {} };
struct NiD3DShader { static void _SDMInit() { assert(registrations == 5); ++starts; } };
void ResetGlobalString() { assert(!DAT_0126fa00); }
void NiD3DShaderProgramFactory_UnregisterShaderCreator(void* p) {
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
void ShutdownE6EC20() { ++stops; }
'''

TEST = r'''
int main() {
    NiDX9RendererSDM_Shutdown();
    for (int n = 0; n < 3; ++n) {
        keys = registrations = retired = releases = 0;
        empty = n == 1;
        detach = n == 2;
        fnv_00e91dc0::NiDX9RendererSDM_Init();
        fnv_00e91dc0::NiDX9RendererSDM_Init();
        assert(DAT_0126fa00 && starts == n + 1 && registrations == 5 && keys == 5);
        NiDX9RendererSDM_Shutdown();
        NiDX9RendererSDM_Shutdown();
        assert(!DAT_0126fa00 && stops == n + 1 && retired == (empty ? 0 : 3) && releases == retired);
    }
}
'''


if __name__ == '__main__':
    run()
