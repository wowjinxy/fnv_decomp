"""Win32 image-space parameters shared by startup, sky, materials and HDR diagnostics."""
from x86_doors import edit


def dimmers(text, path):
    if path == 'src/bsshader/imagespacemanager.cpp':
        # The ramps are initialized data. The other four slots start in BSS;
        # 00B545D6 writes ones before Renderer::Init sets the INI values.
        marker = '#include "imagespacemanager_globals.h"'
        return edit(text, marker, marker + '''
float DAT_011ad87c = 1.0f, DAT_011ad880 = 1.0f;
float DAT_011f9184, DAT_011f9188, DAT_011f918c, DAT_011f9190;''')
    if path == 'src/fallout_shared/renderer.cpp':
        for suffix in ('90', '8c', '88'):
            text = edit(text, f'extern float DAT_011f91{suffix};\n', '')
    elif path == 'src/bsshader/bsshaderlightingproperty.cpp':
        text = edit(text, 'extern float DAT_011f9190;\n', '', 2)
    elif path == 'src/bsshader/lighting30shader.cpp':
        text = edit(text, 'extern float DAT_011f9184;\n', '')
    elif path == 'src/bsshader/speedtreefrondshader.cpp':
        text = edit(text, 'extern float _DAT_011F918C;\n', '')
        text = edit(text, '&_DAT_011F918C, false', '&DAT_011f918c, false')
    elif path == 'src/bsshader/speedtreeleafshader.cpp':
        # Both constant maps bind the address of the float, not a snapshot.
        text = edit(text, '4, 4, DAT_011F918C, false', '4, 4, &DAT_011f918c, false')
    elif path == 'src/fallout_shared/sky/atmosphere.cpp':
        text = edit(text, 'extern float DAT_011f9190;\n', '')
    elif path == 'src/fallout_shared/sky/sky.cpp':
        text = edit(text, 'extern float DAT_011ad87c, DAT_011ad880;\n', '')
    elif path == 'src/fallout_shared/tesscriptfunctions.cpp':
        text = edit(text, 'extern float DAT_011f9190;\nextern float DAT_011ad87c;\n', '')
        for name in ('fSunlightDimmer', 'fLumRamp', 'fTreeDimmer', 'fGrassDimmer'):
            text = edit(text, f'extern float {name};\n', '')
        text = edit(text, ', fSunlightDimmer, fLumRamp);', ', DAT_011f9190, DAT_011ad87c);')
        text = edit(text, ', fTreeDimmer, fGrassDimmer);', ', DAT_011f918c, DAT_011f9188);')
    else:
        return text
    prefix = '../' if '/sky/' in path else ''
    return f'#include "{prefix}../bsshader/imagespacemanager_globals.h"\n' + text
