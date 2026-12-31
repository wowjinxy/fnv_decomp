"""Win32 range node methods: use the node layout seen by the debris factory."""
from x86_doors import block, edit

DEBRIS = 'src/staging/blk_00c40000_od_ob1_variant.cpp'


def range_node(text, path):
    types = '#include "fnv_win32_range_types.h"\n'
    if path == 'include/BSRangeNode.h':
        return edit(text, '    virtual void ParseNameForRanges();',
                    '    void UpdateRigidDownwardPass(NiUpdateData&, unsigned) override;\n'
                    '    virtual void ParseNameForRanges();')
    if path == 'src/fallout/ai/combat/projectile.cpp':
        text = block(text, 'extern NiRTTI const _g_01202e7c;', 'int __fastcall NiAVObject_GetWorldTranslate(int);', '')
        return types + edit(text, 'NiObject_IsKindOf(&_g_01202e7c, apRoot)',
                            'apRoot->IsKindOfType(&FnvRangeTypes::Blast)')
    if path == 'src/staging/blk_00460000_od.cpp':
        text = block(text, 'struct FUN_00476ec0_Class\n', 'void __cdecl BGSDestructibleObjectForm_UpdateDamageStageNodes(', '')
        text = block(text, '    if (NiObject_IsKindOf(&g_01202e8c, apRoot))', '    NiNode* node = ((NiObject*)apRoot)', '''    if (apRoot->IsKindOfType(&FnvRangeTypes::Damage))
        static_cast<BSRangeNode*>(apRoot)->SetCurrent(static_cast<unsigned char>(aiStageIndex));
''')
        for key, receiver, kind in [('7c', 'item', 'Blast'), ('84', 'node', 'Debris')]:
            text = edit(text, 'extern unsigned char DAT_01202e' + key + ';', '')
            text = edit(text, f'NiObject_IsKindOf(&DAT_01202e{key}, {receiver})',
                        f'reinterpret_cast<NiObject*>({receiver})->IsKindOfType(&FnvRangeTypes::{kind})')
        for declaration in ('    bool BSRangeNode_SetCurrent(unsigned char);',
                            '    unsigned char BSRangeNode_SetCurrent(unsigned char mode);',
                            'bool __cdecl NiObject_IsKindOf(const void*, CollectionItem*);',
                            'extern unsigned char __cdecl NiObject_IsKindOf(const void* descriptor, Node* node);'):
            text = edit(text, declaration, '')
        text = edit(text, 'localItem->BSRangeNode_SetCurrent(', 'reinterpret_cast<BSRangeNode*>(localItem)->SetCurrent(')
        return types + edit(text, 'typed->BSRangeNode_SetCurrent(', 'reinterpret_cast<BSRangeNode*>(typed)->SetCurrent(')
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
        text = block(text, 'extern char const* const g_01202e7c_arg1;', 'extern unsigned short DAT_01202e2c;', '')
        text = block(text, 'struct FUN_00c4ac90_Class {', 'struct FUN_00c4ad40_class {', '')
        text = edit(text, 'extern "C" void* g_01202e7c;', '', 2)
        text = block(text, 'extern GlobalObject_00a7b610 g_01202e8c;', 'struct FUN_00c51550 {', '')
        text = block(text, 'struct FUN_00c4ab00_Class {', 'struct FUN_00c4f2d0_class {', '')
        text = block(text, 'struct FUN_00c4afc0_class {', 'struct FUN_00c4b090_class {', '')
        text = block(text, 'extern int g_01202e84;', 'struct FUN_00c4afa0_class {', '')
        return block(text, 'struct FUN_00c4ad60_class : public FUN_00c4ab00_Class {',
                     'unsigned int __cdecl _FUN_00a7d330(void*);', '')
    if path == DEBRIS:
        text = block(text, 'struct DerQ : FUN_00c450d0', 'struct S_00c4aca0_Base', '')
        text = block(text, 'struct C4B0C0_Obj : FUN_00c450d0', '// Same-TU body is visible, so /Ob1', '')
        text = edit(text, 'extern "C" void* __cdecl NiGetViewerString_00a7d5e0(const char*, const char*);',
                    '#include "NiViewerStrings.h"')
        text = edit(text, 'extern "C" char* __cdecl NiGetViewerString_00a7d5e0(const char* pcPrefix, const char* pcValue);', '')
        text = block(text, 'struct FUN_00c455a0_cls\n', 'struct OwnerWord\n', '')
        text = edit(text, 'extern int g_01202e84;', '')
        text = block(text, 'namespace fnv_00c5f5a0 {', 'extern void* DAT_0109b220;  // empty string handle', '')
        return text + ('\n#include "fnv_win32_range_node.inl"\n#include "fnv_win32_range_clone.inl"\n'
                       '#include "fnv_win32_range_stages.inl"\n')
    return text
