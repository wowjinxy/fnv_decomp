"""Exercise the actual Win32 shader path selection, callback and byte setters."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_media_state import COPY


def run():
    main = source('src/fallout/misc/main.cpp')
    shader = source('src/bsshader/bsshader.cpp')
    owner = source('src/bsshader/bsshadermanager.cpp')
    ctor = method(source('src/staging/blk_00b40000_o2.cpp'), 'FUN_00b54280::FUN_00b54280()')
    fields = ('DAT_011f9308', 'DAT_011f9200', 'DAT_011f91dd', 'DAT_011f91de',
              'BSShaderManager_pObjectTypeCallback')
    reset = [line for line in ctor.splitlines() if line.strip().startswith(fields)]
    assert len(reset) == len(fields)
    check('shader_state', '\n'.join([
        '#include <cassert>\n#include <cstring>\n#include "fnv_win32_shader_state.h"',
        owner[owner.index('char DAT_011f9200[260];'):owner.index('ShaderObjectTypeCallback BSShaderManager_pObjectTypeCallback;')
              + len('ShaderObjectTypeCallback BSShaderManager_pObjectTypeCallback;')],
        next(l for l in main.splitlines() if l.startswith('constexpr char str_01082c8c')),
        next(l for l in shader.splitlines() if l.startswith('const char DAT_010bc860')),
        COPY, method(source('src/fallout/misc/taskqueueinterface.cpp'), 'void TaskQueueInterface::CopyStringToBuffer('),
        'bool DAT_011f941e;',
        method(shader, 'void __cdecl BuildCachePath('),
        method(main, 'void __cdecl BSShaderManager_SetDefaultShaderPath('),
        method(main, 'void BSShaderManager_SetObjectTypeCallback('),
        method(main, 'void BSShaderManager_SetSeparateAmbientLight('),
        method(main, 'void BSShaderManager_SetSeparateSpecularColor('),
        'void resetFields() {', *reset, '}',
        TEST,
    ]))


TEST = r'''
class NiAVObject {};
NiAVObject object;
unsigned __cdecl objectType(NiAVObject* obj) { assert(obj == &object); return 42; }
int main()
{
    char buffer[260]{};
    BSShaderManager_SetDefaultShaderPath(str_01082c8c);
    assert(!strcmp(DAT_011f9308, "data\\shaders\\"));
    BuildCachePath(buffer, "f", "a");
    assert(!strcmp(buffer, "data\\shaders\\a"));
    strcpy_s(DAT_011f9200, DAT_010bc860);
    DAT_011f941e = true;
    BuildCachePath(buffer, "f", "a");
    assert(!strcmp(buffer, "cache:\\HDR.a"));
    DAT_011f9200[0] = 0;
    BuildCachePath(buffer, "f", "b");
    assert(!strcmp(buffer, "data\\shaders\\HDR.b"));
    BSShaderManager_SetObjectTypeCallback(objectType);
    assert(BSShaderManager_pObjectTypeCallback(&object) == 42);
    BSShaderManager_SetSeparateAmbientLight(false);
    BSShaderManager_SetSeparateSpecularColor(0x81);
    assert(!DAT_011f91de && DAT_011f91dd == 0x81);
    resetFields();
    assert(!BSShaderManager_pObjectTypeCallback && DAT_011f91de && !DAT_011f91dd);
    assert(!DAT_011f9308[0] && !DAT_011f9200[0]);
    assert(DAT_011f9308[1] == 'a' && DAT_011f9200[1] == 'a');
}
'''


if __name__ == '__main__':
    run()
