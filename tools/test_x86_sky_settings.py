"""Win32: the sunbeam pass keeps a snapshot independent of both INI switches."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_sky_settings import EFFECT, MAIN, MANAGER, SKY


def run():
    manager = source(MANAGER)
    main = source(MAIN)
    start = main.index('    const bool useSunbeams =')
    update = main[start:main.index('        auto* obj = new ::NiStencilProperty;', start)]
    assert '#include "fnv_win32_sky_init.inl"' in source(SKY)
    assert 'if (*g_011ccb8c.Bool())' in source('tools/x64/fnv_win32_sky_init.inl')
    latch, = [line for line in manager.splitlines() if line.startswith('bool DAT_012023f0 =')]
    check('sky_settings', '\n'.join([
        FIXTURE, latch,
        method(manager, 'void __stdcall ImageSpaceManager_SetUseSunbeams(bool value)'),
        'unsigned char __cdecl ImageSpaceEffectSunbeams_IsActive();',
        'bool configure() {', update, 'return true; } return false; }', TEST,
    ]), companions=['extern bool DAT_012023f0;\n' + method(
        source(EFFECT), 'unsigned char __cdecl ImageSpaceEffectSunbeams_IsActive()')])


FIXTURE = r'''
#include <cassert>
#include <cstring>
struct Setting {
    const char* key;
    bool value;
    int reads;
    bool* Bool() { ++reads; return &value; }
};
#define FNV_SETTING(address, collection, key, value) Setting g_##address{key, value};
#include "fnv_x86_bool_settings.inl"
#undef FNV_SETTING

struct ImageSpaceManager {
    static ImageSpaceManager* BSShaderManager_GetImageSpaceManager() {
        assert(g_011deadc.reads == 1);
        g_011deadc.value = !g_011deadc.value;
        return nullptr;
    }
};
'''

TEST = r'''
int main() {
    assert(!std::strcmp(g_011deadc.key, "bUseSunbeams:Display") && !g_011deadc.value);
    assert(!std::strcmp(g_011ccb8c.key, "bPrecipitation:Weather") && g_011ccb8c.value);
    assert(!ImageSpaceEffectSunbeams_IsActive());
    for (int i = 0; i < 3; ++i) {
        const bool initial = g_011deadc.value;
        g_011deadc.reads = 0;
        assert(configure() != initial);
        assert(g_011deadc.reads == 2 && g_011ccb8c.reads == 0);
        assert(ImageSpaceEffectSunbeams_IsActive() == static_cast<unsigned char>(initial));
        assert(g_011ccb8c.value);
    }
}
'''

if __name__ == '__main__':
    run()
