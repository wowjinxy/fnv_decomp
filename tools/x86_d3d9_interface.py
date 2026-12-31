"""0126F0D8 is the D3D interface, not an IDirect3DDevice9 or a depth surface."""
from x86_d3d9_loader import DECLS, HEADER, RENDERER, STATE
from x86_doors import edit
from x86_shader_creators import CONSOLE, HLSL, INIT

PRESENT = CONSOLE + 'niconsolerenderer_rtm_variant.cpp'
PASS = CONSOLE + 'nid3dpass.cpp'
DEPTH = CONSOLE + 'nid3dshader.cpp'
DEPTH_HEADER = CONSOLE + 'nid3dshader_depth.h'
GETTER = 'src/staging/blk_004c0000_od.cpp'


def d3d9_interface(text, path):
    if path in (DECLS, DEPTH_HEADER):
        return edit(text, 'extern DepthDevice* DAT_0126f0d8;\n', '')
    if path == STATE:
        text = edit(text, 'if (!DAT_0126f0d8)', 'if (!FnvD3D9::api)', 3)
        # E694B8 stores the returned Ex interface unchanged.
        text = edit(text, 'DAT_0126f0d8 = reinterpret_cast<DepthDevice*>(device);',
                    'FnvD3D9::api = reinterpret_cast<IDirect3D9*>(device);')
        return edit(text, 'DAT_0126f0d8 = reinterpret_cast<DepthDevice*>(FnvD3D9::create(32));',
                    'FnvD3D9::api = FnvD3D9::create(32);')
    if path in (RENDERER, PRESENT):
        for declaration in ('DepthDevice* DAT_0126f0d8', 'E6EC20Device* g_pkE6EC20Device',
                            'E6F260Direct3D* g_pkE6F260Direct3D'):
            text = edit(text, f'extern {declaration};\n', '')
        if path == PRESENT:
            return HEADER + edit(text, '(PresentationDevice*)DAT_0126f0d8', '(PresentationDevice*)FnvD3D9::api')
        text = edit(text, 'DepthDevice* device = DAT_0126f0d8;',
                    'auto* device = reinterpret_cast<DepthDevice*>(FnvD3D9::api);')
        text = edit(text, 'if (g_pkE6EC20Device) {', 'if (FnvD3D9::api) {')
        text = edit(text, 'g_pkE6EC20Device->Release();',
                    'reinterpret_cast<E6EC20Device*>(FnvD3D9::api)->Release();')
        text = edit(text, 'g_pkE6EC20Device = 0;', 'FnvD3D9::api = nullptr;')
        text = edit(text, 'g_pkE6F260Direct3D->CheckDepthStencilMatch(',
                    'reinterpret_cast<E6F260Direct3D*>(FnvD3D9::api)->CheckDepthStencilMatch(')
        return edit(text, 'DAT_0126f0d8', 'FnvD3D9::api', 9)
    if path == PASS:
        text = edit(text, 'extern IDirect3D9* g_0126f0d8;\n', '')
        return HEADER + edit(text, 'return g_0126f0d8;', 'return FnvD3D9::api;')
    if path == GETTER:
        text = edit(text, 'extern DepthDevice* DAT_0126f0d8;\n', '')
        return HEADER + edit(text, 'reinterpret_cast<unsigned int>(DAT_0126f0d8)',
                             'reinterpret_cast<unsigned int>(FnvD3D9::api)')
    if path in (HLSL, DEPTH, INIT):
        if path == HLSL:
            text = edit(text, 'extern "C" FnvD3dDevice* DAT_0126f0d8;\n', '')
        if path == INIT:
            text = edit(text, 'extern DepthDevice* DAT_0126f0d8;\n', '')
        view = 'FnvD3dDevice' if path == HLSL else 'DepthDevice'
        return HEADER + edit(text, '= DAT_0126f0d8;', f'= reinterpret_cast<{view}*>(FnvD3D9::api);')
    return text
