"""Verify the water and shadow target branches and noise sampler bits without a D3D device."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_render_targets import STORAGE


def run():
    shader = source('src/staging/blk_00b60000_o2.cpp')
    desc = method(shader, 'void GetRenderTargetDesc(NiRenderer* renderer,')
    begin = desc.index('        case 9:')
    end = desc.index('        case 10:', begin)
    shadow = desc.index('        case 43:')
    check('render_targets', '\n'.join((
        '#include <cassert>\n#include <cstring>\n#include "fnv_win32_render_targets.h"',
        STORAGE,
        'unsigned DAT_011ad870 = 0x72;',
        'void target(int type, unsigned* width, unsigned* height, unsigned* samples,',
        '           unsigned* flags, unsigned* format) { switch(type) { {',
        desc[begin:end], desc[shadow:desc.index('        case 44:', shadow)],
        'default: assert(false); } } }',
        shader[shader.index('struct SlotElem\n'):shader.index('extern int DAT_011f9514;', shader.index('struct SlotElem\n'))],
        r'''
SlotGlobal slots{};
SlotGlobal* DAT_0126f74c = &slots;
struct Renderer { char pad[0x288]; void* device; } renderer;
Renderer* DAT_011f4748 = &renderer;
int DAT_011f953c = 17, DAT_011f9540 = 29;
int filters, writes;
void __stdcall NiD3DTextureStage_SetFilterMode(int mode) { assert(mode == 7); ++filters; }
void __stdcall set(void* device, int stage, int state, int bits) {
    assert(device == renderer.device && stage == 1 && state == 8);
    assert(static_cast<unsigned>(bits) == 0xbec00000u);
    ++writes;
}
''',
        next(line for line in shader.splitlines() if line.startswith('typedef void(__stdcall* FUN_00b7c190_VFn)')),
        method(shader, 'void __stdcall ShadowLightShader_SetNoiseMap('),
        r'''
int main() {
    assert(DAT_011ad80c == 1);
    DAT_011ad80c = 0;
    DAT_011ad810 = 4;
    DAT_011ad814 = 768;
    DAT_011ad818 = 384;
    for (int type = 9; type <= 22; type += 13) {
        unsigned w = 0, h = 0, samples = 0, flags = 0, fmt = 1;
        target(type, &w, &h, &samples, &flags, &fmt);
        assert(w == 768 && h == 384 && samples == 4 && flags == 0x60 && fmt == 0);
    }
    unsigned w = 0, h = 0, samples = 0, flags = 0, fmt = 0;
    DAT_011ad830 = 0x9001;
    target(43, &w, &h, &samples, &flags, &fmt);
    assert(w == 0x9001 && h == w && flags == 6 && fmt == 0x72);
    SlotElem item{};
    SlotElem* stages[] = {nullptr, &item};
    slots.m_24 = stages;
    void* table[70]{};
    table[69] = reinterpret_cast<void*>(&set);
    void** vptr = table;
    renderer.device = &vptr;
    DAT_011f9428 = -0.375f;
    ShadowLightShader_SetNoiseMap(1);
    assert(!filters && writes == 1 && item.m_08 == 29);
    DAT_011ad80c = DAT_011f9425 = 1;
    ShadowLightShader_SetNoiseMap(1);
    assert(filters == 1 && writes == 2 && item.m_08 == 17);
}
''',
    )))


if __name__ == '__main__':
    run()
