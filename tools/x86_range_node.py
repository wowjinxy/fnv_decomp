"""Win32 range node methods: use the node layout seen by the debris factory."""
from x86_doors import block, edit

DEBRIS = 'src/staging/blk_00c40000_od_ob1_variant.cpp'


def range_node(text, path):
    if path == 'include/BSDebrisNode.h':
        return edit(text, '    BSDebrisNode() {}', '''    BSDebrisNode() {}
    const NiRTTI* GetRTTI() const override;
    NiObject* MakeClone(CloningProcess&) override;
    void GetViewerStrings(NiViewerStringsArray*) override;''')
    if path == 'src/fallout_shared/facegen/bsfacegenninode.cpp':
        # 663BF7 calls 663C30, not another overload on the allocation
        # view. Keep that view for the unfinished constructor and slot 26.
        text = edit(text, 'struct CloningProcess\n{\n};', 'class CloningProcess;')
        text = edit(text, '    void BSFaceGenNiNode_CopyMembers(FUN_006628c0* apDest, CloningProcess& arCloneData);', '')
        first = text.index('// @fnv 0x00663b80')
        last = text.index('struct Helper62d0\n', first)
        clone = edit(text[first:last], '    BSFaceGenNiNode_CopyMembers(pnode, arCloneData);',
                     '''    reinterpret_cast<FUN_00663c30_shell*>(this)->BSFaceGenNiNode_CopyMembers(
        reinterpret_cast<FUN_00663c30_shell*>(pnode), &arCloneData);''')
        text = text[:first] + text[last:]
        text = block(text, 'struct Helper62d0\n', 'struct FUN_00663c30_shell : NiNode', '')
        text = edit(text, '    Helper62d0 helper;', '    NiRefObject* animation;')
        text = edit(text, '        apDest->helper.operator=(&helper);', '''        // 6E5CC0 releases the old value before acquiring the source.
        if (apDest->animation != animation) {
            if (apDest->animation)
                apDest->animation->DecRefCount();
            apDest->animation = animation;
            if (apDest->animation)
                apDest->animation->IncRefCount();
        }''')
        return edit(text, 'struct FUN_00662b70_cls\n', '''static_assert(sizeof(FUN_006628c0) == 0xf0);
static_assert(offsetof(FUN_00663c30_shell, animation) == 0xac);
static_assert(offsetof(FUN_00663c30_shell, block) == 0xb0);
static_assert(offsetof(FUN_00663c30_shell, value_dc) == 0xdc);
static_assert(offsetof(FUN_00663c30_shell, value_e1) == 0xe1);

''' + clone + 'struct FUN_00662b70_cls\n')
    if path == 'src/staging/blk_00c40000_od.cpp':
        text = block(text, 'extern int g_01202e84;', 'struct FUN_00c4afa0_class {', '')
        return block(text, 'struct FUN_00c4ad60_class : public FUN_00c4ab00_Class {',
                     'unsigned int __cdecl _FUN_00a7d330(void*);', '')
    if path == DEBRIS:
        text = edit(text, 'extern "C" void* __cdecl NiGetViewerString_00a7d5e0(const char*, const char*);',
                    '#include "NiViewerStrings.h"')
        text = edit(text, 'extern "C" char* __cdecl NiGetViewerString_00a7d5e0(const char* pcPrefix, const char* pcValue);', '')
        text = block(text, 'struct FUN_00c455a0_cls\n', 'struct OwnerWord\n', '')
        text = edit(text, 'extern int g_01202e84;', '')
        text = block(text, 'namespace fnv_00c5f5a0 {', 'extern void* DAT_0109b220;  // empty string handle', '')
        return text + '\n#include "fnv_win32_range_node.inl"\n#include "fnv_win32_range_clone.inl"\n'
    return text
