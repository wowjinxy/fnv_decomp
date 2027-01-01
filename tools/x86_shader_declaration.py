"""Route the Win32 register streams and declaration slots to the DX9 implementation."""
from x86_doors import block, edit
from x86_shader_packing import CONSOLE, PACKERS


def shader_declaration(text, path):
    if path == CONSOLE + 'niconsoleshaderdeclaration.cpp':
        text = edit(text, '        delete[] m_pkStreamEntries;', '''        delete[] m_pkStreamEntries;
        m_pkStreamEntries = nullptr;''')
        text = edit(text, '''    if (m_pkD3DDevice)
        m_pkD3DDevice->Release();''', '''    m_pkRenderer = nullptr;
    if (m_pkD3DDevice)
    {
        m_pkD3DDevice->Release();
        m_pkD3DDevice = nullptr;
    }''')
        text = edit(text, '''    if (m_hVertexDecl)
        m_hVertexDecl->Release();''', '''    if (m_hVertexDecl)
    {
        m_hVertexDecl->Release();
        m_hVertexDecl = nullptr;
    }''')
        return '#include "nigeometrybufferdata.h"\n' + text + '\n#include "fnv_win32_declaration.inl"\n'
    if path == PACKERS:
        # Retire the shadow layouts, not the geometry conversions that follow.
        for begin, end in (
            ('extern "C" void* NiShaderDeclaration_ms_RTTI;', 'struct FUN_00e758f0_shell {'),
            ('struct FUN_00e76320\n', 'extern int DAT_0126f0ec;'),
            ('struct VBase765 {', 'extern int DAT_010ee70c;'),
            ('struct FUN_00e78bd0_shell {', 'struct DepthDeviceTable;'),
            ('// @fnv 0x00e78870', '#include "fnv_asm_helpers.h"'),
            ('struct ShaderDeclStandIn\n', 'void* __cdecl _memmove(void*, const void*, unsigned int);'),
        ):
            text = block(text, begin, end, '')
        return text
    if path == CONSOLE + 'niconsolerenderer_rtm_variant.cpp':
        # E76770 is a nine-argument member, E78C60 is already in the same unit.
        head, marker, tail = text.partition('struct VertexBufferDesc767 {')
        if not marker or tail.count('// @fnv ') != 2 or not all(
                '// @fnv 0x00' + a in tail for a in ('e76770', 'e78c60')):
            raise ValueError('Recheck the RTM vertex packing tail')
        return block(head, 'struct FUN_00e76320\n', 'struct P03MM {', '')
    if path == 'src/staging/blk_00a80000_o2.cpp':
        return edit(text, '} // namespace skinning', '''} // namespace skinning

// A855F0 uses the private skinning view of the same PC object.
class NiSkinInstance;
void FnvDeformVertices(const NiSkinInstance* instance, const NiPoint3* positions,
    const NiPoint3* normals, unsigned count, NiPoint3* outPos, NiPoint3* outNorm,
    NiPoint3* outTan, NiPoint3* outBin, unsigned stride)
{
    reinterpret_cast<const skinning::SkinInstance*>(instance)->NiSkinInstance_Deform(
        positions, normals, count, outPos, outNorm, outTan, outBin, stride);
}''')
    return text
