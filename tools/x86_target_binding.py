"""Win32 E6EEA0 and E6F310: bind and clear the renderer's actual target group."""
from x86_doors import block, edit
from x86_geometry_groups import CONSOLE


def target_binding(text, path):
    if path == 'src/fallout_shared/renderer.cpp':
        # Buffer data is also compiled independently of the renderer.
        return edit(text, '#include "fnv_native_dx9_targets.inl"',
                    '#include "fnv_native_dx9_targets.inl"\n#include "fnv_win32_target_binding.inl"')
    if path == 'include/NiDX9Renderer.h':
        text = edit(text, '    virtual void vf98();',
                    '    virtual void ClearBuffer(const NiRect<float>* area, unsigned flags); // 98')
        text = edit(text, '    virtual void vf101();',
                    '    virtual bool BeginUsingRenderTargetGroup(NiRenderTargetGroup*, unsigned); // 101')
        text = edit(text, '    unsigned m_targetBinding = 0;',
                    '    NiRenderTargetGroup* m_targetBinding = nullptr; // 88C: borrowed on-screen group')
        return edit(text, '    unsigned char _undescribed_664[0x6FC - 0x664];', '''    unsigned char _undescribed_664[0x6CC - 0x664];
    struct {
        unsigned x = 0, y = 0, width = 0, height = 0;
        float minZ = 0.0f, maxZ = 1.0f;
    } m_clearViewport;
    unsigned char _undescribed_6E4[0x6FC - 0x6E4];''')
    if path == CONSOLE + '.cpp':
        text = block(text, 'extern int DAT_0126f580[];', 'extern "C" void __cdecl ReleaseShaderNodes', '')
        text = block(text, 'struct E6F310Rect {', 'class NiRTTI;\nbool __cdecl NiObject_IsKindOf(', '')
        return block(text, 'namespace fnv_00e6eea0 {', '// Win32 tagRECT layout', '')
    if path == CONSOLE + '_rtm_variant.cpp':
        text = edit(text, 'extern int DAT_0126f580[];\n', '')
        text = edit(text, 'void __cdecl NiDX92DBufferData_ClearRenderTarget(int* pObject, int iIndex);',
                    'struct IDirect3DDevice9;\nnamespace FnvTargetBinding { void ClearColor(IDirect3DDevice9*, unsigned); }')
        return edit(text, 'NiDX92DBufferData_ClearRenderTarget((int*)device,',
                    'FnvTargetBinding::ClearColor(reinterpret_cast<IDirect3DDevice9*>(device),', 3)
    if path == 'src/staging/blk_00e60000_o2.cpp':
        # The renderer owns both implicit buffers' RTTI, binding, recreation
        # and release methods. Keep the adjacent additional-depth registry.
        text = block(text, 'struct FUN_00a77980_shell\n', 'void __cdecl ReleaseStorage_00e7d1b0();', '')
        text = block(text, 'extern int g_nLastId;\n\n// If g_nLastId', 'extern const void* vftable_NiRefObject[];', '')
        text = block(text, '// Candidate reconstruction of FUN_00e7cdb0', 'typedef int(__stdcall* FNV_PFN_2)', '')
        text = block(text, 'typedef int(__stdcall* FNV_PFN_2)', 'struct CpuOpaque;',
                     'extern MemoryManager DAT_011f6238;\n\n')
        text = block(text, 'struct FUN_00e7d560_Class\n', 'struct FUN_00e673f0_shell', '')
        text = block(text, 'extern int DAT_0126f5e0;\n', 'namespace fnv_00e7d620 {', '')
        text = block(text, 'struct FUN_00e7ce10_cls\n', 'extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection', '')
        return block(text, 'struct SurfDesc\n', '// Returns val, val/2, val/3, or val-2', '')
    return text
