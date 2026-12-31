"""Win32 NiBillboardNode: unify the 51CF00 and A7E770 constructors."""
from x86_bound_owners import MAIN
from x86_doors import block, edit
from x86_scene_defaults import SDM


def billboard_node(text, path):
    if path == SDM:
        text = edit(text, 'void __cdecl NiBillboardNode_CreateObject();',
                    'NiObject* __cdecl NiBillboardNode_CreateObject();')
        return edit(text, 'FUN_00a64900("NiBillboardNode", NiBillboardNode_CreateObject);',
                    'NiStream::RegisterObjectLoader("NiBillboardNode", NiBillboardNode_CreateObject);')
    if path == 'include/NiBillboardNode.h':
        text = block(text, 'struct BoardObject;', '// pdb: class NiBillboardNode', 'class NiCamera;\n\n')
        text = block(text, '    void ForwardCall_0051cfe0();', '    static const NiRTTI', '''
    void SetMode_0051d000(int mode);
    void RotateToCamera(const NiCamera*);
''')
        return edit(text, '    unsigned int unkAC;\n    unsigned int unkB0;',
                    '    unsigned short m_usFlags;\n    float m_fSavedTime;')
    if path == MAIN + 'nibillboardnode_o2_nood_variant.cpp':
        if text.count('// @fnv ') != 1 or '// @fnv 0x00a7e770' not in text:
            raise ValueError('Review billboard factory')
        return '#include "fnv_win32_billboard_factory.inl"\n'
    if path == MAIN + 'nibillboardnode_o2_variant.cpp':
        # A5ECB0 here was a private copy of the NiNode constructor.
        if text.count('// @fnv ') != 14 or not text.rstrip().endswith('return (BillboardClone*)clone;\n}'):
            raise ValueError('Review billboard overrides')
        return '#include "fnv_win32_billboard.inl"\n'
    if path == MAIN + 'nitrishape_od_oy_noo2_variant.cpp':
        return edit(text, 'reinterpret_cast<NiTriBasedGeom*>(this)->SetBitfield(static_cast<unsigned short>(a), 7, 0);',
                    'm_usFlags = (m_usFlags & ~7u) | static_cast<unsigned short>(a);')
    if path == 'src/staging/blk_00500000_od.cpp':
        # Neither private layout has callers. 51CFE0 just calls A5E930.
        text = block(text, 'struct Unk_00a5e930', 'struct FUN_0051f4d0_class', '')
        return block(text, '// FUN_0051cf00 (132 bytes)', 'struct Item;', '')
    if path == 'src/tesobjecttree.cpp':
        return block(text, '// @fnv 0x0051cfa0', 'namespace fnv_0051ba90', '')
    return text
