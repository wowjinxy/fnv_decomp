"""Bind both DX9 shader owners and their PC shader creation clients."""
from x86_doors import edit, block
from x86_shader_factory import DX, CREATOR, PROGRAM
from x86_shader_creators import STOP

HEADER = '#include "fnv_win32_shader_devices.h"\n'
GPU = DX + 'console/nid3dshaderprogramcreator_console.cpp'
PASS = DX + 'nid3dpass.cpp'
INTERFACE = DX + 'nid3dshaderinterface.cpp'


def shader_devices(text, path):
    if path == PASS:
        # The pass already includes both the full DX9 layout and D3D9 SDK.
        start = 'namespace {\nNiDX9Renderer* passRenderer;'
        return edit(text, start, '#include "fnv_win32_shader_devices.inl"\n\n' + start)
    if path == INTERFACE:
        return block(text, 'struct Rf\n{', '// Ni2DBuffer constructor:', HEADER + '\n')
    if path == PROGRAM + 'factory.cpp':
        return block(text, 'extern int DAT_0126fa18;', 'extern "C" int __cdecl strcmp(', HEADER + '\n')
    if path == STOP:
        return edit(text, 'extern "C" void __cdecl NiD3DShaderProgramCreator_SetD3DRenderer(void*);\n', HEADER)
    if path == GPU:
        text = block(text, 'struct FakeDevice\n{', '// @fnv 0x00e98890', HEADER + '#include <d3d9.h>\n\n')
        text = block(text, 'struct PixelShaderDevice : FakeDevice', '// @fnv 0x00e988d0', '')
        text = block(text, '    long hr = DAT_0126fa28->', '    if (hr < 0)', '''    IDirect3DVertexShader9* shader;
    long hr = FnvShaderDevices::creatorDevice->CreateVertexShader(
        static_cast<const DWORD*>(pvCode), &shader);
''')
        text = edit(text, '    return pvCode;', '    return shader;')
        text = block(text, '    GeometryRelatedType* hShader;', '    if (m_kResult < 0)', '''    IDirect3DPixelShader9* shader;
    long m_kResult = FnvShaderDevices::creatorDevice->CreatePixelShader(
        static_cast<const DWORD*>(pvCode), &shader);
''')
        return edit(text, '    return hShader;', '    return reinterpret_cast<GeometryRelatedType*>(shader);')
    if path == CREATOR + 'asm.cpp':
        text = edit(text, 'extern void* DAT_0126fa2c;\n', '', 3)
        return HEADER + edit(text, 'DAT_0126fa2c', 'static_cast<void*>(FnvShaderDevices::creatorRenderer)', 4)
    if path != CREATOR + 'hlsl.cpp':
        return text
    # EE6E2E and EE6E28 are import jumps, not local no-argument functions.
    text = block(text, 'extern void(__cdecl* DAT_fdf3f0)();', '// @fnv 0x00eea540',
                 '''extern "C" const char* __stdcall D3DXGetVertexShaderProfile(void*);
extern "C" const char* __stdcall D3DXGetPixelShaderProfile(void*);

''')
    for decl in ('extern NiD3DRenderer* g_pkD3DRenderer;', 'extern void* g_pkD3DDevice;',
                 'extern "C" const char* __stdcall D3DXGetPixelShaderProfile(void* pDevice);',
                 'extern "C" void* g_0126fa28;', 'extern "C" void* g_0126fa2c;',
                 'extern void* DAT_0126fa2c;', 'extern void* DAT_0126fa28;',
                 'const char* __stdcall D3DXGetPixelShaderProfile_00ee6e28(void* pkDevice);',
                 'const char* __stdcall D3DXGetVertexShaderProfile(void* pDevice);'):
        text = edit(text, decl + '\n', '')
    text = edit(text, 'D3DXGetPixelShaderProfile(g_pkD3DDevice)',
                'D3DXGetVertexShaderProfile(FnvShaderDevices::creatorDevice)')
    text = edit(text, 'reinterpret_cast<const char*(__stdcall*)(void*)>(&D3DXGetVertexShaderProfile)(g_0126fa28)',
                'D3DXGetVertexShaderProfile(FnvShaderDevices::creatorDevice)')
    text = edit(text, 'D3DXGetPixelShaderProfile_00ee6e28(DAT_0126fa28)',
                'D3DXGetPixelShaderProfile(FnvShaderDevices::creatorDevice)', 3)
    text = edit(text, 'D3DXGetVertexShaderProfile(DAT_0126fa28)',
                'D3DXGetVertexShaderProfile(FnvShaderDevices::creatorDevice)')
    renderer = 'reinterpret_cast<NiD3DRenderer*>(FnvShaderDevices::creatorRenderer)'
    text = edit(text, '(NiD3DRenderer*)g_0126fa2c', renderer)
    text = edit(text, 'g_pkD3DRenderer', renderer)
    return HEADER + edit(text, 'DAT_0126fa2c', 'FnvShaderDevices::creatorRenderer', 4)
