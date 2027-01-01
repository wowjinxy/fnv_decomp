"""Win32 NiDX9AdditionalDepthStencilBufferData and the two lost-device walks."""
from x86_doors import block, edit
from x86_geometry_groups import CONSOLE, DX


def additional_depth(text, path):
    if path == 'include/NiDX9Renderer.h':
        text = edit(text, '    virtual void vf85();',
                    '    virtual bool CreateDepthStencilBuffer(Ni2DBuffer*, const NiPixelFormat*, unsigned); // 85')
        text = edit(text, '    unsigned char _undescribed_28C[828];',
                    '    unsigned char _undescribed_28C[0x5C4 - 0x28C];\n    unsigned m_adapterIndex;')
        text = edit(text, '    unsigned char _undescribed_5CC[20];',
                    '    unsigned char _undescribed_5CC[4];\n    unsigned m_depthCheckFormat;\n'
                    '    unsigned char _undescribed_5D4[12];')
        return edit(text, '    bool RestoreLostDevice();',
                    '    friend class NiDX9AdditionalDepthStencilBufferData;\n    bool RestoreLostDevice();')
    if path == 'include/NiDX9AdditionalDepthStencilBufferData.h':
        text = edit(text, 'class DepthDevice;\n', '')
        text = edit(text, 'DepthDevice*, Ni2DBuffer**', 'IDirect3DDevice9*, Ni2DBuffer**')
        return edit(text, '    unsigned int m_eCreateFormat;',
                    '    static long CheckFormat(unsigned);\n    long CreateSurface(IDirect3DDevice9*, Ni2DBuffer*, unsigned);\n'
                    '    bool DescribeSurface();\n    unsigned int m_eCreateFormat;')
    if path == 'src/fallout_shared/renderer.cpp':
        return edit(text, '#include "fnv_native_dx9_renderer.inl"', '''#define FNV_USE_SDK_D3DFORMAT
#include "../gamebryo2.2/corelibs/niconsolerenderer/niconsolepixelformat_pc_types.h"
#undef FNV_USE_SDK_D3DFORMAT
#include "fnv_win32_additional_depth.h"
#include "fnv_native_dx9_renderer.inl"
#include "fnv_win32_additional_depth.inl"''')
    if path == DX + 'niconsolepixelformat.cpp':
        for name, count in [('STENCIL', 2), ('DEPTH', 1)]:
            text = edit(text, f'kDesc.GetPixelBitData(COMP_{name})',
                        f'FnvPixel::ComponentWidth(kDesc, COMP_{name})', count)
        return '#include "fnv_win32_component_width.h"\n' + text
    if path == CONSOLE + '.cpp':
        return block(text, 'struct DepthDevice;\nstruct Ni2DBuffer;\nstruct S_00e69a20',
                     'struct FUN_00e69c00_shell', '')
    if path == CONSOLE + '_rtm_variant.cpp':
        text = edit(text, 'void ResetGlobalLost();\nvoid ResetGlobalRestore(void*);', '')
        text = edit(text, ' ResetGlobalLost();', ' FnvAdditionalDepth::ShutdownAll();')
        text = edit(text, ' ResetGlobalRestore(device);',
                    ' FnvAdditionalDepth::RecreateAll(static_cast<IDirect3DDevice9*>(device));')
        return '#include "fnv_win32_additional_depth.h"\n' + text
    if path == 'src/gamebryo2.2/corelibs/nimain/nipersistentsrctexturerendererdata.cpp':
        text = edit(text, 'extern "C" void __cdecl NiDX9AdditionalDepthStencilBufferData_ShutdownAll() throw();', '')
        text = edit(text, 'NiDX9AdditionalDepthStencilBufferData_ShutdownAll();',
                    'FnvAdditionalDepth::ShutdownAll();')
        return '#include "fnv_win32_additional_depth.h"\n' + text
    if path == DX + 'nid3dpass.cpp':
        text = block(text, 'struct GlobalObjectO2_00a7b610\n', 'namespace fnv_00e7e7a0 {', '')
        text = block(text, 'struct Dummy00e7dc40\n', 'unsigned int BeamStage::GetTexCoordIndex()', '')
        text = block(text, "// NiDX9AdditionalDepthStencilBufferData's constructor:",
                     '// The native renderer registers the common stage device', '')
        return block(text, 'struct DepthRendererView\n', 'namespace rw_b7e1 {', '')
    if path == DX + 'nid3dshader.cpp':
        return block(text, '#include "nid3dshader_depth.h"', 'namespace fnv_00e80150 { void', '')
    if path == 'src/staging/blk_00e60000_o2.cpp':
        text = block(text, 'namespace fnv_00e7dbc0 {', '// @fnv 0x00e7ef80', '\n\n')
        text = block(text, 'class ItemE7CF\n', 'int ApplyOperator(int op, int val)', '')
        return block(text, '// Locks DAT_0126f600, iterates', 'extern int g_dsAE7D6B0;', '')
    return text
