"""Win32 D3D9: load and unload one module and share both creation entry points."""
from x86_adapter_formats import RENDERER
from x86_shader_creators import CONSOLE
from x86_doors import block, edit

LOADER = 'src/staging/blk_00e60000_o2.cpp'
STATE = CONSOLE + 'niconsolerenderstate.cpp'
DECLS = CONSOLE + 'niconsolerenderstate_decls.h'
HEADER = '#include "fnv_win32_d3d9_loader.h"\n'


def d3d9_loader(text, path):
    if path == LOADER:
        text = edit(text, 'extern unsigned int DAT_0126efc0;\nextern bool DAT_0126f0d0;',
                    'extern unsigned int DAT_0126efc0;\nusing ::DAT_0126f0d0;')
        return block(text, 'typedef void*(__stdcall* DepthDevice)(unsigned int);',
                     'extern void __cdecl NiFree(void*);', '#include "fnv_win32_d3d9_loader.inl"\n\n')
    if path == DECLS:
        return block(text, 'typedef int(__stdcall* CreateExFunction)', 'class ShaderPassRenderer', HEADER)
    if path == STATE:
        text = edit(text, 'if (DAT_0126f0e0 &&', 'if (FnvD3D9::createEx &&')
        text = edit(text, 'DepthDevice* device;', 'IDirect3D9Ex* device;')
        text = edit(text, 'DAT_0126f0e0(32, &device);', 'FnvD3D9::createEx(32, &device);')
        text = edit(text, 'DAT_0126f0d8 = device;', 'DAT_0126f0d8 = reinterpret_cast<DepthDevice*>(device);')
        return edit(text, 'DAT_0126f0d8 = DAT_0126f0dc(32);',
                    'DAT_0126f0d8 = reinterpret_cast<DepthDevice*>(FnvD3D9::create(32));')
    if path == RENDERER:
        text = edit(text, 'extern "C" void* (__stdcall* g_0126f0dc)(unsigned int);\n', '')
        text = edit(text, 'bool __cdecl InitD3D9CreateFunctions();\n', '')
        text = edit(text, 'g_0126f0dc(0x20)', 'FnvD3D9::create(0x20)')
        text = block(text, 'extern void* g_hE6EC20Module;', '// Releases the E6EC20 device', '')
        # E6EC20 clears only the ordinary factory, not the module or Ex slot.
        text = edit(text, 'if (g_hE6EC20Module)', 'if (FnvD3D9::library)')
        text = edit(text, 'g_pfnE6EC20FreeLibrary(g_hE6EC20Module);',
                    'FnvD3D9::FreeLibrary(FnvD3D9::library);')
        return HEADER + edit(text, 'g_pfnE6EC20Create = 0;', 'FnvD3D9::create = nullptr;')
    return text
