"""Win32 TESMain image-space settings and active shader values."""
from x86_doors import block, edit

READS = (
    ('0086c0c0', '011c72a0', 'SunBrightness', '0.0f'),
    ('0086c0d0', '011c774c', 'SkyBrightness', 'g_011c774c_arg1'),
    ('0086c0e0', '011c7314', 'SpecularMult', '1.0f'),
    ('0086c0f0', '011c768c', 'EmmisiveMult', '1.0f'),
    ('0086c100', '011c7758', 'SunBrightnessHDR', '0.0f'),
    ('0086c110', '011c75bc', 'SkyBrightnessHDR', 'g_011c75bc_arg1'),
    ('0086c120', '011c7458', 'SpecularMultHDR', '1.0f'),
    ('0086c130', '011c74a0', 'EmmisiveMultHDR', '1.0f'),
)


def blur_settings(text, path):
    if path == 'src/generated/global_object_initializers.cpp':
        for _, key, _, default in READS:
            text = edit(text, f'GlobalObject_0044f440 g_{key}(g_{key}_arg0, {default});\n', '')
        return text
    if path == 'src/bsshader/shadowlightshader.cpp':
        text = edit(text, 'extern float shaderToneA, shaderToneB;',
                    'float shaderToneA = 1.0f, shaderToneB = 1.0f;')
    elif path == 'src/bsshader/speedtreefrondshader.cpp':
        text = edit(text, 'extern float DAT_011adbcc;\n', '')
        text = edit(text, '(double)DAT_011adbcc', '(double)shaderToneA')
    elif path == 'src/bsshader/skyshader.cpp':
        for key in ('011ff8ac', '011ff8b0'):
            text = edit(text, f'extern float DAT_{key};', f'float DAT_{key} = 0.0f;')
    elif path == 'src/staging/blk_00860000_od.cpp':
        getters = []
        for pc, key, suffix, _ in READS:
            name = 'TESRenderer_GetBlur' + suffix
            # 00450410 returns *Setting::Float() in ST(0), not void.
            getters.append(f'// {pc}\nfloat __cdecl {name}() {{ return *::g_{key}.Float(); }}\n')
            text = edit(text, f'float Sample_{pc}();\n', '')
            text = edit(text, f'Sample_{pc}()', name + '()')
        text = block(text, 'struct GlobalObject_0044f440\n{\n    void FUN_00450410();\n};\nextern GlobalObject_0044f440 g_011c72a0;',
                     'extern float DAT_011ff8ac;', '\n'.join(getters) + '\n')
        for name in ('DAT_011ff8ac', 'DAT_011ff8b0', 'g_011adbcc', 'shaderToneB'):
            text = edit(text, f'extern float {name};\n', '')
        text = edit(text, 'g_011adbcc = ', 'shaderToneA = ', 2)
    else:
        return text
    return '#include "fnv_win32_blur.h"\n' + text
