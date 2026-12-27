"""Win32: replace local comparison shells with the actual scene hierarchy."""
from x86_doors import block, edit


def port_scene_equal(text, path):
    # 00B4DF20 tail calls 00A5E600. The other node subclasses call it
    # before their own checks; qualify it to avoid re-entering the override.
    parent = 'reinterpret_cast<NiNode*>(this)->NiNode::IsEqual'
    if path == 'src/bsshader/bsfadenode.cpp':
        return edit(text, 'return NiNode_IsEqual(apObject);',
                    f'return {parent}(reinterpret_cast<NiObject*>(apObject));')
    if path == 'src/staging/blk_00bc0000_o2.cpp':
        return edit(text, 'unsigned char ok = NiNode_IsEqual(pkObject);',
                    f'unsigned char ok = {parent}(reinterpret_cast<NiObject*>(pkObject));')
    if path == 'src/staging/blk_00c40000_od.cpp':
        for var in ('result2', 'result'):
            text = edit(text, f'bool {var} = NiNode_IsEqual(apObject);', f'bool {var} = {parent}(apObject);')
        text = edit(text, 'bool r7 = NiNode_IsEqual(apObject);',
                    f'bool r7 = {parent}(reinterpret_cast<NiObject*>(apObject));')
        return edit(text, 'BaseForCall::NiNode_IsEqual(pkObject)', f'{parent}(pkObject)')
    if path == 'src/staging/blk_00a60000_o2.cpp':
        # 00A62140 tail-jumps to NiObjectNET::IsEqual. The nine callers
        # below use that parent directly, including the texture caller.
        return block(text, 'class EqBase\n', 'class ColorAStandIn\n', '')
    if path == 'src/staging/blk_00a40000_o2.cpp':
        return edit(text, 'if (!NiSequenceStreamHelper_IsEqual(pkObject))',
                    'if (!reinterpret_cast<NiObjectNET*>(this)->NiObjectNET::IsEqual('
                    'reinterpret_cast<NiObject*>(pkObject)))')
    if not path.startswith('src/gamebryo2.2/corelibs/nimain/'):
        return text
    unit = path.rsplit('/', 1)[1]
    if unit == 'niswitchnode.cpp':
        return edit(text, '!NiNode_IsEqual(other)', '!NiNode::IsEqual(other)')
    if unit == 'nibspnode.cpp':
        text = edit(text, 'void __cdecl EqualNode();\n', '')
        return edit(text, '((bool (__thiscall*)(NiNode*, NiObject*))EqualNode)(apNode, pkObject)',
                    'apNode->NiNode::IsEqual(pkObject)')
    if unit == 'nisortadjustnode.cpp':
        return edit(text, '((NiNodeEqualityCalls*)self)->IsEqual(other)', 'self->NiNode::IsEqual(other)')
    if unit == 'niobjectnet.cpp':
        return block(text, 'namespace fnv_00a5c820 {', 'extern char g_ExtraTypeA5;', '')
    if unit == 'niavobject.cpp':
        text = edit(text, 'void __cdecl CompareNiObjectNET();\n', '')
        return block(text, 'struct A5a260CompareBase\n', '#include <string.h>', '')
    if unit == 'ninode.cpp':
        return block(text, 'struct NiEqAVObject\n', 'class FUN_00a59dc0_shell\n', '')
    if unit == 'nidynamiceffect.cpp':
        text = edit(text, '    bool IsEqual(NiObject*) const;\n', '')
        return edit(text, 'reinterpret_cast<const NiAVObjectEffectMethods*>(this)->IsEqual(pkObject)',
                    'NiAVObject::IsEqual(pkObject)')
    if unit == 'nigeometry.cpp':
        return edit(text, '!const_cast<NiGeometry*>(this)->FUN_00a5a260(apData)', '!NiAVObject::IsEqual(apData)')
    if unit == 'nicamera.cpp':
        text = block(text, 'struct ComparableCamera : NiCamera\n', '// @fnv 0x00a6ff20',
                     'static_assert(offsetof(NiCamera, m_kViewFrustum) == 0xdc);\n'
                     'static_assert(offsetof(NiCamera, m_kPort) == 0x100);\n'
                     'static_assert(offsetof(NiCamera, m_fLODAdjust) == 0x110);\n')
        text = edit(text, 'bool ComparableCamera::IsEqualTo(NiObject* other)', 'bool NiCamera::IsEqual(NiObject* other) const')
        return edit(text, 'if (FUN_00a5a260(other)', 'if (NiAVObject::IsEqual(other)')
    if unit == 'nialphaproperty.cpp':
        return edit(text, 'reinterpret_cast<EqBase*>(self)->NiSequenceStreamHelper_IsEqual(pkObject)',
                    'self->NiObjectNET::IsEqual(pkObject)')
    if unit == 'nimaterialproperty.cpp':
        text = edit(text, 'extern "C" void NiProperty_IsEqual();\n', '')
        return edit(text, 'reinterpret_cast<bool(__thiscall*)(const NiProperty*, NiObject*)>(NiProperty_IsEqual)(pThis, apObject)',
                    'pThis->NiObjectNET::IsEqual(apObject)')
    if unit in ('nivertexcolorproperty.cpp', 'nishadeproperty.cpp'):
        return edit(text, 'reinterpret_cast<PropertyRoutines*>(this)->IsEqual(pkObject)',
                    'reinterpret_cast<NiObjectNET*>(this)->NiObjectNET::IsEqual(pkObject)')
    if unit == 'nistencilproperty_o2_variant.cpp':
        return edit(text, '((EqBase*)this)->NiSequenceStreamHelper_IsEqual(pkObject)',
                    'NiObjectNET::IsEqual(pkObject)')
    if unit == 'nifogproperty.cpp':
        text = edit(text, '    EqBase* base = reinterpret_cast<EqBase*>(this);\n', '')
        return edit(text, 'base->NiSequenceStreamHelper_IsEqual(', 'self->NiObjectNET::IsEqual(')
    if unit == 'nitexturingproperty.cpp':
        return edit(text, 'reinterpret_cast<TexturingEqualityBase*>(self)->NiSequenceStreamHelper_IsEqual(other)',
                    'self->NiObjectNET::IsEqual(other)')
    if unit == 'nizbufferproperty.cpp':
        return edit(text, 'reinterpret_cast<FUN_00a62140_shell*>(this)->NiSequenceStreamHelper_IsEqual(other)',
                    'reinterpret_cast<NiObjectNET*>(this)->NiObjectNET::IsEqual(static_cast<NiObject*>(other))')
    return text
