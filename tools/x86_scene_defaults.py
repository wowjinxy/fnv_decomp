"""Win32 owned scene defaults; keep SDM and process-exit references distinct."""
from x86_doors import block, edit
from x86_scene_lock import NI

ALPHA = NI + 'nialphaproperty.cpp'
CULLING = NI + 'nicullingproperty.cpp'
SHADE = NI + 'nishadeproperty.cpp'
STENCIL = NI + 'nistencilproperty_o2_variant.cpp'
HEADER = '#include "fnv_win32_scene_defaults.h"\n'


def owner(name):
    return HEADER + 'namespace fnv_scene { DefaultProperty ' + name + '; }\n\n'


def scene_defaults(text, path):
    if path == ALPHA:
        text = block(text, 'struct RefObj\n', '// @fnv 0x00a5cf60', owner('alpha'))
        text = block(text, '    if (DAT_011f4410)\n    {', '\n}', '    fnv_scene::alpha.Set(nullptr);')
        text = block(text, '    if (DAT_011f4410 != (RefObj*)pAlphaProperty)', '\n}',
                     '    fnv_scene::alpha.Set(reinterpret_cast<NiAlphaProperty*>(pAlphaProperty));')
    elif path == CULLING:
        text = block(text, '__forceinline void DecCullingPropertyRef(', '// @fnv 0x00a8f5b0', owner('culling'))
        text = edit(text, 'g_011f5d20.cullingProperty = fresh;', 'fnv_scene::culling.Set(fresh);')
        text = edit(text, 'extern NiCullingProperty* DAT_011f5d28;\n', '')
        text = block(text, '    if (DAT_011f5d28 != 0)', '\n}', '    fnv_scene::culling.Set(nullptr);')
    elif path == SHADE:
        text = block(text, 'inline void ReleaseProperty(NiShadeProperty* property)', '// @fnv 0x00a81520', owner('shade'))
        text = edit(text, 'DAT_011f5ae8.set(replacement);', 'fnv_scene::shade.Set(replacement);')
        text = edit(text, 'extern NiShadeProperty* DAT_011f5ae8;\n', '')
        text = block(text, '    if (DAT_011f5ae8)', '\n}', '    fnv_scene::shade.Set(nullptr);')
    elif path == STENCIL:
        text = edit(text, 'extern NiObject* DAT_011f4a14;\n', owner('stencil'))
        text = block(text, '    if (DAT_011f4a14)', '\n}', '    fnv_scene::stencil.Set(nullptr);')
        text = block(text, '    if ((NiStencilProperty*)DAT_011f4a14 != obj)', '\n}', '    fnv_scene::stencil.Set(obj);')
    return text
