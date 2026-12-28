"""Win32 property state: seven owned slots, six reset defaults, one parent walk."""
from x86_doors import block, edit
from x86_scene_lock import AV, GEOMETRY, NI
from x86_scene_defaults import HEADER

NODE = NI + 'ninode.cpp'
MORPH = 'src/gamebryo2.2/corelibs/nianimation/nigeommorpherupdatetask.cpp'
STRINGS = 'src/staging/blk_00a60000_o2_ehsc_noehsc_variant.cpp'
TEARDOWN = 'src/staging/blk_00a80000_o2.cpp'
COPY = NI + 'nioldscreenspace.cpp'

STATE = r'''static_assert(sizeof(NiPropertyState) == 0x1c);

// 00A89AB0 initializes all seven references, then 00A89960 changes six.
NiPropertyState::NiPropertyState() throw() : m_aspProps{}
{
    fnv_00a89960::ResetSceneProperties(*this);
}'''

DROP = r'''// 00A89890 clears in ascending order after releasing each reference.
// The reverse pass can see an earlier slot repopulated by DeleteThis.
void NiPropertyState::NiPropertyState_dtor()
{
    for (unsigned i = 0; i < 7; ++i)
    {
        NiProperty* old = m_aspProps[i];
        if (old)
        {
            if (!FnvWin32InterlockedDecrement((volatile long*)&old->m_uiRefCount))
                old->DeleteThis();
            m_aspProps[i] = nullptr;
        }
    }
    for (unsigned i = 7; i != 0; --i)
    {
        NiProperty* old = m_aspProps[i - 1];
        if (old && !FnvWin32InterlockedDecrement((volatile long*)&old->m_uiRefCount))
            old->DeleteThis();
    }
}'''

RESET = r'''// @fnv 0x00a89960
void __fastcall ResetSceneProperties(NiPropertyState& state)
{
    fnv_scene::Assign(state.m_aspProps[0], fnv_scene::alpha.value);
    fnv_scene::Assign(state.m_aspProps[1], fnv_scene::culling.value);
    fnv_scene::Assign(state.m_aspProps[2], fnv_scene::material.value);
    fnv_scene::Assign(state.m_aspProps[3], fnv_scene::shade.value);
    fnv_scene::Assign(state.m_aspProps[4], fnv_scene::stencil.value);
    fnv_scene::Assign(state.m_aspProps[5], fnv_scene::texture.value);
}
'''

PROTOS = r'''void __fastcall NiNode_UpdatePropertiesUpward(NiAVObject*, int, NiPropertyState*&);
NiPropertyState* __fastcall CopyScreenPropertyState(NiPropertyState*, void*, const NiPropertyState&);

'''


def scene_state(text, path):
    if path == 'include/NiPropertyState.h':
        return edit(text, 'void SetSlot(Property* property);', 'void SetSlot(NiProperty* property);')
    if path == MORPH:
        text = block(text, 'class FUN_00a5e3a0_Helper\n', 'NiGeomMorpherUpdateTask* __cdecl NiGeomMorpherUpdateTask_ConstructObject', '')
        return '#include "MemoryManager.h"\n' + edit(text,
            '((FUN_00a5e3a0_Helper*)&g_memoryManager)->Game_DoHeapAlloc(uiSize)', 'g_memoryManager.Allocate(uiSize)')
    if path == STRINGS:
        # A63B09, not the unused NodeA616 wrapper in this unit.
        return edit(text, '((FUN_00a5e3a0_Helper*)&DAT_011f6238)->Game_DoHeapAlloc(uiSize)',
                    '::g_memoryManager.Allocate(uiSize)')
    if path == AV:
        # A59F50 tests signed type <= 7, then queries the virtual slot again.
        # Preserve that PC boundary even though the state has seven words.
        text = block(text, 'struct Param\n', '// Returns whether any attached property has a controller.',
                     HEADER + '''// @fnv 0x00a59f50
void NiPropertyState::SetSlot(NiProperty* property)
{
    if (property && static_cast<int>(property->GetType()) <= 7)
        fnv_scene::Assign(m_aspProps[property->GetType()], property);
}

''')
        text = block(text, 'struct FUN_00a5e3a0_Helper\n', '// @fnv 0x00a5a040', PROTOS)
        text = edit(text, 'reinterpret_cast<FUN_00a5e3a0_Helper*>(m_pkParent) != 0', 'm_pkParent != nullptr')
        text = edit(text, 'reinterpret_cast<FUN_00a5e3a0_Helper*>(m_pkParent)->NiNode_UpdatePropertiesUpward(ps);',
                    'NiNode_UpdatePropertiesUpward(m_pkParent, 0, ps);')
        text = edit(text, '((FUN_00a5e3a0_Helper*)&DAT_011f6238)->Game_DoHeapAlloc(28)',
                    'g_memoryManager.Allocate(sizeof(NiPropertyState))')
        text = edit(text, '((FUN_00a5e3a0_Helper*)pAlloc)->FUN_00a89ab0()', '::new (pAlloc) NiPropertyState')
        text = edit(text, '((MemoryManager*)&DAT_011f6238)->Deallocate(p);', 'g_memoryManager.Deallocate(p);')
        text = block(text, 'namespace fnv_00a89960 {', '}  // namespace fnv_00a89960',
                     'namespace fnv_00a89960 {\n' + RESET)
        text = block(text, 'struct A170Heap\n', '}  // namespace fnv_00a5a170', '')
        text = edit(text, 'fnv_00a5a170::DAT_011f6238.Game_DoHeapAlloc(0x1c)',
                    'g_memoryManager.Allocate(sizeof(NiPropertyState))')
        text = edit(text, 'reinterpret_cast<NiPropertyState*>(((fnv_00a5a170::A170Set*)p)->FUN_00a89810(reinterpret_cast<fnv_00a5a170::A170Set*>(pkParentState)))',
                    'CopyScreenPropertyState(static_cast<NiPropertyState*>(p), nullptr, *pkParentState)')
        return '#include <new>\n#include "NiNode.h"\n' + text
    if path == GEOMETRY:
        return block(text, 'NiGeometry* NiGeometry::CopyMemberData()\n', '// @fnv 0x00a7fd90',
                     'namespace fnv_00a89960 { void __fastcall ResetSceneProperties(NiPropertyState&); }\n' +
                     STATE + '\n\n')
    if path == NODE:
        text = block(text, 'bool __fastcall HasNodeWithNonZeroValue(NiAVObject* pThis);', '// @fnv 0x00a5e3a0', '')
        text = edit(text, 'if (HasNodeWithNonZeroValue(pThis))', 'if (pThis->GetHasPropertyController())')
        text = edit(text, 'FUN_00a5e3a0_Helper* pkParent = *(FUN_00a5e3a0_Helper**)((char*)pThis + 0x18);',
                    'NiNode* pkParent = pThis->m_pkParent;')
        text = edit(text, 'pkParent->NiNode_UpdatePropertiesUpward(pkParentState);',
                    'NiNode_UpdatePropertiesUpward(pkParent, 0, pkParentState);')
        return block(text, 'namespace fnv_00a89890 {', 'namespace fnv_00a93ea0 {',
                     '#include "NiProperty.h"\n' + DROP + '\n\n')
    if path == TEARDOWN:
        text = block(text, 'struct FUN_00a80580_sub {', 'struct FUN_00a80580_cls {', '')
        text = edit(text, 'FUN_00a80580_sub m_sub9c;', 'NiPropertyState m_sub9c;')
        text = edit(text, 'void FUN_00a80580_cls::UpdateFields_00a80580()\n{',
                    'void FUN_00a80580_cls::UpdateFields_00a80580()\n{\n'
                    '    static_assert(offsetof(FUN_00a80580_cls, m_sub9c) == 0x9c && offsetof(FUN_00a80580_cls, m_b8) == 0xb8);')
        return '#include "NiPropertyState.h"\n' + text
    return text
