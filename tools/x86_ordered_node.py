"""Win32 010BA730: one ordered node, factory and BSNiNode parent."""
from x86_doors import block, edit


def ordered_node(text, path):
    if path == 'include/BSOrderedNode.h':
        text = edit(text, '#include "NiNode.h"', '#include "BSNiNode.h"')
        text = edit(text, 'class BSOrderedNode : public NiNode', 'class BSOrderedNode : public BSNiNode')
        return edit(text, '    using NiNode::NiNode;', '''    BSOrderedNode();
    const NiRTTI* GetRTTI() const override;
    NiObject* MakeClone(CloningProcess&) override;
    bool IsEqual(NiObject*) const override;''')
    if path == 'src/bsshader/bsorderednode.cpp':
        return block(text, 'void* __cdecl Object_DispatchCommandFour(unsigned int size);',
                     '// The PC writer always emits', '#include "fnv_win32_ordered_node.inl"\n\n')
    if path == 'src/bsshader/bsfadenodeculler.cpp':
        return block(text, 'class GlobalObjectO2_00a7b610\n', 'struct FUN_00bc2b20_shell\n', '')
    if path == 'src/staging/blk_00bc0000_o2.cpp':
        # The native class supplies the sized deleting slot and all five
        # 00BC2BD0..00BC2D20 routines; keep the adjacent controllers.
        text = block(text, 'extern int DAT_010ba730;\nvoid __cdecl FUN_00c5faa0();',
                     'struct Unknown\n', '')
        text = block(text, 'extern "C" void __cdecl FUN_00c5f570();', '// @fnv 0x00bc3040', '')
        return block(text, 'struct FUN_00bc2c50_class\n', 'struct CpuOpaque;\n', '')
    if path == 'src/staging/blk_00c40000_od.cpp':
        # C5FC60 returns the BSNiNode descriptor itself. Its old symbol
        # was the ordered-node initializer's second "string" argument.
        # The ctor, dtor and GetRTTI already have native owners.
        return block(text, 'namespace fnv_00c5f570 {',
                     '// Original RTTI identifies this type as BSPSysStripUpdateModifier', '')
    return text
