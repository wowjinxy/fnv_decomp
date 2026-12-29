"""Win32 shared renderer target parameters and shader initialization switches."""
from x86_doors import edit


STORAGE = '''unsigned int DAT_011ad810 = 1, DAT_011ad814 = 256, DAT_011ad818 = 256;
bool DAT_011f941f, DAT_011f9420;
unsigned char DAT_011f9440, DAT_011f94a8, DAT_011f9488, DAT_011f9489, DAT_011f9425;
char DAT_011f94a9;
bool DAT_011f91a3, DAT_011f94b4;
float DAT_011f9428;
'''


def render_targets(text, path):
    if path == 'src/bsshader/bsshadermanager.cpp':
        text = STORAGE + text
    elif path == 'src/fallout_shared/renderer.cpp':
        for suffix in ('1f', '40', 'a8', 'a9', '88', '89', '25', 'b4'):
            text = edit(text, f'extern unsigned char DAT_011f94{suffix};\n', '')
        for suffix in ('0', '4', '8'):
            text = edit(text, f'extern int DAT_011ad81{suffix};\n', '')
        text = edit(text, 'extern unsigned char DAT_011f91a3;\n', '')
        text = edit(text, 'extern bool DAT_011f9420;\n', '')
        text = edit(text, 'extern float DAT_011f9428;\n', '')
        text = edit(text, 'DAT_011f941f = (int)(hr62 >= 0);', 'DAT_011f941f = hr62 >= 0;')
    elif path == 'src/fallout/misc/main.cpp':
        text = edit(text, 'extern unsigned char DAT_011f9440;\n', '')
        text = edit(text, 'extern bool DAT_011f94b4;\nextern bool DAT_011f94a9;\n', '')
    elif path == 'src/staging/blk_00b60000_o2.cpp':
        text = edit(text, 'extern unsigned int DAT_011ad814, DAT_011ad818, DAT_011ad810;\n', '')
        text = edit(text, 'extern unsigned char DAT_011f9425;\nextern int DAT_011f9428;\n', '')
        text = edit(text, 'extern bool DAT_011f941f;\n', '')
        text = edit(text, 'extern bool DAT_011f941e, DAT_011f941f, DAT_011f9420;', 'extern bool DAT_011f941e;')
        # 00B7C1C8 passes the float representation to sampler state 8.
        text = edit(text, '    ((FUN_00b7c190_VFn)vtable[69])(object, auiStage, 8, DAT_011f9428);',
                    '''    int biasBits;
    static_assert(sizeof(biasBits) == sizeof(DAT_011f9428));
    std::memcpy(&biasBits, &DAT_011f9428, sizeof(biasBits));
    ((FUN_00b7c190_VFn)vtable[69])(object, auiStage, 8, biasBits);''')
        text = '#include <cstring>\n' + text
    else:
        return text
    return '#include "fnv_win32_render_targets.h"\n' + text
