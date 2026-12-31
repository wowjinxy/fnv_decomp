"""Win32 NiBSPNode: A89DF1 registers A9AEA0, not a particle loader."""
from x86_doors import block, edit
from x86_scene_defaults import SDM


def bsp_node(text, path):
    if path == SDM:
        text = edit(text, 'void __cdecl CreateNiParticleObject();',
                    'NiObject* __cdecl NiBSPNode_CreateObject();')
        return edit(text, 'FUN_00a64900("NiBSPNode", CreateNiParticleObject);',
                    'NiStream::RegisterObjectLoader("NiBSPNode", NiBSPNode_CreateObject);')
    if path == 'src/staging/blk_00a80000_o2.cpp':
        start = text.index('struct NiParticleBase {')
        end = text.index('extern int DAT_010a13ac;', start)
        if text[start:end].count('// @fnv ') != 1 or '// @fnv 0x00a9aea0' not in text[start:end]:
            raise ValueError('Recheck staged BSP factory ownership')
        return text[:start] + text[end:]
    if path == 'include/NiBSPNode.h':
        return block(text, '#include "NiSphere.h"', '    NiPlane m_kWorldPlane;', '''
class NiBSPNode : public NiNode
{
public:
    NiBSPNode();
    static const NiRTTI ms_kRTTI;
    const NiRTTI* GetRTTI() const override;
    NiObject* MakeClone(CloningProcess&) override;
    void LoadBinary(NiStream&) override;
    void SaveBinary(NiStream&) override;
    bool IsEqual(NiObject*) const override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    void ApplyTransform(const NiMatrix3&, const NiPoint3&, bool) override;
    void UpdateWorldData(NiUpdateData&) override;
    void UpdateWorldPlane();
    void OnVisible(NiCullingProcess&) override;

    NiPlane m_kModelPlane;
''')
    if path == 'src/gamebryo2.2/corelibs/nimain/nibspnode.cpp':
        # A9A730 and A93C40 are thunks to NiNode::LinkObject and
        # NiNode::RegisterStreamables. Deletion uses the inherited allocator.
        if text.count('// @fnv 0x') != 13 or not text.rstrip().endswith('}\n    }\n}'):
            raise ValueError('Review BSP node entry points')
        return '#include "fnv_win32_bsp_node.inl"\n'
    return text
