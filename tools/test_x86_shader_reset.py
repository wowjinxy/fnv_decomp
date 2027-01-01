"""Exercise Win32 B578A0 and B4F9A0 together, without a live device."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check


def run():
    manager = source('src/bsshader/bsshadermanager.cpp')
    assert 'struct S_B' not in source('src/bsshader/distantlodshaderproperty.cpp')
    for unit in ('tes', 'tesobjectrefr'):
        assert source('src/fallout_shared/' + unit + '.cpp').count(
            '::B4F9A0ShaderManager::ClearAllCachedStates();') == 1
    assert 'static NiPointer<NiShader> s_shaderCache[35];' in manager
    view = method(manager, 'class B4F9A0Shader\n')
    prefix, separator, _ = view.partition('virtual void ClearCachedState();')
    assert separator and prefix.count('virtual void') == 0x124 // 4
    check('shader_reset', '\n'.join((
        SETUP, method(manager, 'void B4F9A0ShaderManager::ClearAllCachedStates()'),
        method(manager, 'void BSShaderManager_Reinitialize()'), CASES)))


SETUP = r'''
#include <cassert>
#include <string>
std::string trace;
struct NiRenderer {
    static NiRenderer* ms_pRenderer;
} other, actual, *NiRenderer::ms_pRenderer = &other, *DAT_011f9508;
bool DAT_011f91c6;
struct B4F9A0Shader {
    char id;
    void ClearCachedState() { trace += id; }
};
struct Slot { B4F9A0Shader* m_pObject; } s_shaderCache[35];
struct B4F9A0ShaderManager { static void ClearAllCachedStates(); };
struct ImageSpaceManager;
struct BSTextureManager;
BSTextureManager* DAT_011f91a8;
ImageSpaceManager* DAT_011f91ac;
int pass, *DAT_011f91e0;
void BSShaderManager_Initialize() { trace += 'I'; }
void ParticleShader_Free() { trace += 'p'; }
void BoltShader_Free() { trace += 'b'; }
void ClearRefObject() { trace += 'c'; }
struct ImageSpaceManager {
    char data[0x31c];
    ImageSpaceManager() {
        assert(!DAT_011f91ac && DAT_011f91a8 && DAT_011f9508 && !DAT_011f91e0);
        trace += 'A';
    }
    ~ImageSpaceManager() {
        assert(DAT_011f91ac == this && DAT_011f91a8 && DAT_011f91e0 == &pass);
        trace += 'a';
    }
};
struct BSTextureManager {
    BSTextureManager() { assert(!DAT_011f91a8 && !DAT_011f91e0); trace += 'T'; }
    ~BSTextureManager() {
        assert(!DAT_011f91ac && DAT_011f91a8 == this && DAT_011f91e0 == &pass);
        trace += 't';
    }
    void PrecreateTextures(NiRenderer* renderer) {
        assert(this == DAT_011f91a8 && renderer == DAT_011f9508);
        assert(!DAT_011f91e0 && bool(DAT_011f91ac) == bool(renderer));
        trace += renderer ? 'P' : 'N';
    }
};
'''

CASES = r'''
int main() {
    B4F9A0Shader first{'1'}, last{'2'};
    s_shaderCache[0] = {&first};
    s_shaderCache[15] = {&first};
    s_shaderCache[34] = {&last};
    DAT_011f9508 = &actual;
    DAT_011f91e0 = &pass;
    BSShaderManager_Reinitialize();
    assert(trace == "I" && DAT_011f91e0 == &pass);
    DAT_011f91c6 = true;
    trace.clear();
    BSShaderManager_Reinitialize();
    assert(trace == "112pbcTAP");
    trace.clear();
    DAT_011f91e0 = &pass;
    BSShaderManager_Reinitialize();
    assert(trace == "112pbcatTAP");
    trace.clear();
    DAT_011f91e0 = &pass;
    DAT_011f9508 = nullptr;
    BSShaderManager_Reinitialize();
    assert(trace == "112pbcatTN" && NiRenderer::ms_pRenderer == &other);
    DAT_011f91e0 = &pass;
    delete DAT_011f91a8;
}
'''


if __name__ == '__main__':
    run()
