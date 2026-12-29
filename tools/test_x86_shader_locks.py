"""PC alpha, color and depth lock restoration through the native render-state bridge."""
from build_x64 import ROOT
from test_render_state_locks import fixture
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_shader_locks import SHADER, INTERFACE, WATER, STAGE


def run():
    cache = (ROOT / 'tools/x64/render_state_locks_smoke.cpp').read_text()
    cache = cache[cache.index('#include <cassert>'):cache.index('#include "render_state_lock_bodies.inl"')]
    state, interface, water, stage = map(source, (SHADER + 'bsrenderstate.h', INTERFACE, WATER, STAGE))
    check('shader_locks', '\n'.join([
        cache, '#include "BSRENDERSTATE_LOCK.h"', '#include "fnv_win32_shader_locks.h"', fixture(),
        method(state, 'void __cdecl BSRenderState_SetAlphaBlendEnable('),
        method(state, 'void __cdecl BSRenderState_SetColorWriteEnable('),
        method(interface, 'void __cdecl BSRenderState_RestoreZEnable('),
        method(interface, 'void __cdecl BSRenderState_RestoreZWriteEnable('),
        method(interface, 'void __cdecl BSRenderState_RestoreAlphaBlendEnable('),
        method(water, 'void __cdecl BSRenderState_RestoreColorWriteEnable('),
        r'''
NiRenderer* DAT_011f9508;
static unsigned draws;
struct BSShaderAccumulator {
    unsigned prefix[2], camera;
    void RenderBatches(unsigned first, unsigned last, bool alpha, int group) {
        assert(first == 0x2d8 && last == 0x2ef && !alpha && group == -1);
        assert(DAT_011ff9d8[6] == 1 + draws);
        ++draws;
    }
};
''',
        method(stage, 'void __cdecl BSShaderAccumulator_FinishAccumulating_WaterDepth('),
        r'''
int main() {
    NiDX9Renderer renderer{};
    FnvStartup::DX9RenderState device;
    DAT_011f9508 = &renderer;
    renderer.pRenderState = &device;
    InitializeShaderBufferTables();
    BSShaderAccumulator accum{};
    BSShaderAccumulator_FinishAccumulating_WaterDepth(&accum);
    assert(!draws && !device.calls);
    accum.camera = 1;
    BSShaderAccumulator_FinishAccumulating_WaterDepth(&accum);
    device.Check(2,27,0);
    assert(draws == 1 && !DAT_011ff9d8[6]);
    BSRenderState_SetAlphaBlendEnable(true,1);
    BSShaderAccumulator_FinishAccumulating_WaterDepth(&accum);
    assert(draws == 2 && DAT_011ff9d8[6] == 1);
    device.Check(3,27,1);
    BSRenderState_SetZEnable(false,1);
    BSRenderState_SetZWriteEnable(0,1);
    BSRenderState_SetColorWriteEnable(0x80000008u,1);
    device.Check(6,168,0x80000008u);
    BSRenderState_SetColorWriteEnable(15,1);
    BSRenderState_RestoreColorWriteEnable(1);
    assert(DAT_011ff9d8[16] == 1 && DAT_011ff9d8[6] == 1);
    device.Check(6,168,0x80000008u);
    BSRenderState_RestoreAlphaBlendEnable(1);
    device.Check(7,27,0);
    assert(!DAT_011ff9d8[6] && DAT_011ff9d8[16] == 1);
    BSRenderState_RestoreColorWriteEnable(1);
    device.Check(8,168,7);
    assert(DAT_011ff9d8[0] == 1 && DAT_011ff9d8[1] == 1);
    BSRenderState_RestoreZWriteEnable(1);
    device.Check(9,14,1);
    BSRenderState_RestoreZEnable(1);
    device.Check(10,7,1);
    for (int count : DAT_011ff9d8) assert(!count);
}
''']), headers=(SHADER + 'bsbatchrenderer_render_state.h',))


if __name__ == '__main__':
    run()
