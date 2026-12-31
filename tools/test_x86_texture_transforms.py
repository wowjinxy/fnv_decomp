"""Win32 E81100 -> E8D3D0 table, fragment-stage binding and all five effects."""
from test_stage_state import fixture
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_texture_transforms import DX, SHADER, FRAGMENT, NAMES


def run():
    shader, frag, stage = map(source, (SHADER, FRAGMENT, DX + 'nid3dpass.cpp'))
    slots = fixture()
    check('texture_transforms', '\n'.join([
        SETUP,
        slots[:slots.index('int BeamTextureState::ApplyStages(')],
        method(stage, 'bool BeamTextureState::GetSlotValue('),
        method(stage, 'unsigned int BeamStage::GetTexCoordIndex('),
        method(stage, 'void BeamStage::ApplyPairToState('),
        method(stage, 'void BeamStage::NiD3DTextureStage_SetFilterMode('),
        shader[shader.index('struct ViewMatrix\n'):shader.index('extern unsigned int DAT_0126f0e4;')],
        'TextureTransform* g_textureTransforms[5];',
        method(shader, 'void NiD3DShader::_SDMInit()'),
        *(method(shader, 'void __cdecl ' + name + '(') for name in NAMES),
        method(frag, 'static bool SavedTexCoordIndex('),
        frag[frag.index('struct ShaderGeometry\n'):frag.index('// Iterates the global list,')],
        frag[frag.index('extern "C" void _ReadWriteBarrier();'):frag.index('void ShaderView::BindShaderInput(')],
        method(frag, 'void ShaderView::BindShaderInput('),
        'BinaryDataRecord* Geometry::GetElementAt(unsigned) { assert(false); return nullptr; }',
        TEST,
    ]))


SETUP = r'''
#include <cassert>
#include <cstring>
#include "fnv_win32_texture_transforms.h"
struct NiD3DShader { static void _SDMInit(); };
const char* ShaderCacheName;
unsigned DAT_0126f0e4;
namespace BSStageState {
    Filter filters[8]{};
    Address addresses[4]{};
}
BeamStage::~BeamStage() {}
'''

TEST = r'''
int main() {
    using namespace BSStageState;
    InitializeTables();
    // Key 11 is unmapped in the PC's default table. Exercise both the
    // default and the saved-slot path with a test mapping below.
    assert(stageIndex[11] == 0xffff);
    for (auto fn : g_textureTransforms) assert(!fn);
    NiD3DShader::_SDMInit();
    assert(!strcmp(ShaderCacheName, "__NDL_SCMData"));
    TextureTransform* expected[] = {SetShadowWorldView, NiD3DShader_PackWorldPerspectiveEffect,
        UpdateWorldViewMatrix, SetWorldViewFromShadow, SetWorldViewMatrix};
    ModelRendererView view{};
    float v[16] = {1,2,3,4, 5,6,7,8, 9,10,11,12, 13,14,15,16};
    memcpy(&view.m_kSecondShadowMatrix, v, sizeof(v));
    ShaderView shader{};
    shader.renderer = &view;
    TextureProperty effect{};
    effect.data = &effect;
    effect.active = 1;
    effect.rotation = {{{2,3,4}, {1,0,2}, {0,1,-1}}};
    effect.translation = {11,12,13};
    effect.dimension = 2;
    effect.format = 4;
    addresses[2] = {40,41};
    filters[4] = {43,42,44};
    PropertyState properties{};
    properties.primary = &effect;
    unsigned flags[] = {0,0x100,2,0x103};
    for (unsigned i = 0; i != 5; ++i) {
        assert(g_textureTransforms[i] == expected[i]);
        effect.transformIndex = i;
        for (unsigned f : flags) for (unsigned mode = 0; mode < 3; ++mode) {
            DAT_0126f0e4 = f;
            BeamTextureState state{};
            BeamStage stage{};
            stage.m_pTextureState = &state;
            stage.m_flags = 0x500;
            stage.m_uiTextureFormat = 0x10000000;
            stage.m_byte5e = 0xcc;
            stage.m_bPooled = 0x7b;
            for (auto& field : stage.m_transform) field = 99;
            stageIndex[11] = mode ? 6 : 0xffff;
            if (mode) state.SetStageValue(11, 77, mode == 2);
            shader.BindShaderInput(&stage, nullptr, &properties);
            assert(stage.m_pkTexture == &effect && stage.unk00 == 4);
            assert(stage.m_flags == 0x500 && stage.m_bPooled == 0x7b);
            assert(stage.m_byte5e == (i != 1 || (f != 0 && f != 0x100)));
            for (unsigned s = 0; s < 5; ++s)
                assert(state.currentSamplers.enabled[s] && state.currentSamplers.values[s] == 40+s);
            int value;
            bool saved;
            assert(state.GetSlotValue(24, &value, &saved) && saved == (mode == 2));
            assert(value == (i == 1 ? f : i < 3 ? 2u : 3u));
            assert(state.GetSlotValue(11, &value, &saved) == (mode != 0));
            if (mode) {
                assert(saved == (mode == 2));
                assert(value == (i < 2 ? 0x20000 : i < 4 ? 0x30000 : 0x10000));
            }
            for (unsigned row = 0; row < 4; ++row) {
                for (unsigned col = 0; col < 3; ++col) {
                    float sum = row == 3 ? 11 + col : 0;
                    if (row < 3 || i < 2)
                        for (unsigned k = 0; k < 3; ++k)
                            sum += v[4*row+k] * effect.rotation.m_afEntries[col][k];
                    assert(stage.m_transform[row*4+col] == sum);
                }
                assert(stage.m_transform[row*4+3] == 0);
            }
        }
    }
}
'''


if __name__ == '__main__':
    run()
