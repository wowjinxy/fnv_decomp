"""Use the PC value-node descriptor, not its assorted local aliases."""
from x86_doors import block, edit

STAGING = 'src/staging/'
SHARED = 'src/fallout_shared/'
HEADER = '#include "fnv_win32_value_type.h"\n'


def value_node(text, path):
    if path == SHARED + 'tesdatahandler.cpp':
        return HEADER + text + '''
// 009EE040 -> 004617E0: unsigned array index, not a form ID or text.
static_assert(offsetof(TESDataHandler, arrayAddonNodes) == 0x1ec);
BGSAddonNode* FnvValue::Lookup(const void* object)
{
    return g_dataHandler->GetAddonNodeByIndex(static_cast<unsigned>(Read(object)));
}
'''
    if path == STAGING + 'blk_00c40000_od.cpp':
        text = block(text, 'struct FUN_00c43900_class {', 'struct FUN_00c43d60_cls {', '')
        text = block(text, 'struct FUN_00c43850_Class {', '#include <cstring>', '')
        text = block(text, 'struct FUN_00c439b0_class : BaseForCall {',
                     'template NiPointer<NiRefObject>& NiPointer<NiRefObject>::operator=', '')
        text = block(text, 'struct FUN_00c43660 : FUN_00c5f570_Class {',
                     'struct FUN_00c457e0_class {',
                     'void __cdecl Runtime_UpdateState_00a29550(NiStream&, unsigned char*);\n\n')
        text = block(text, 'struct S_00c437c0_Obj {', '// CopyStringBeforeColon',
                     'extern "C" int __cdecl FUN_00eca6d3(const char* s);\n\n')
        return '#include "fnv_win32_value_node.inl"\n' + text
    if path == STAGING + 'blk_00c40000_od_ob1_variant.cpp':
        text = edit(text, 'FUN_00c43660* __cdecl BSValueNode_CreateObject();', '')
        text = block(text, 'extern void* DAT_01202de8;', 'struct S00c43b90_Bound\n',
                     '#include "fnv_win32_value_viewer.inl"\n')
        return block(text, 'struct S00c43b90_t\n',
                     'extern "C" __declspec(dllimport) unsigned long __stdcall GetPrivateProfileStringA(', '')
    if path == SHARED + 'tesobjectrefr.cpp':
        for decl in ('extern unsigned int DAT_01202de8;', 'extern NiRTTI DAT_01202de8;'):
            text = edit(text, decl, '')
        text = edit(text, 'extern GlobalObject_00a7b610 g_01202de8;', '', 2)
        for name, count in (('&DAT_01202de8', 3), ('(const StkRTTI*)&g_01202de8', 1),
                            ('(const NiRTTI*)&g_01202de8', 1)):
            text = edit(text, f'NiObject_IsKindOf({name}, apNode)', 'FnvValue::IsValue(apNode)', count)
        for receiver, arg, view, var in (
            ('reinterpret_cast<HandlerView*>(g_dataHandler)', 'addon->{}()', 'AddonView*', 'addon'),
            ('g_dataHandler', '{}((char*)self)', 'StkAddonNode*', 'self'),
            ('g_dataHandler', '{}(v3)', 'int', 'v3'),
            ('((TraversalHandler*)DAT_011c3f2c)', 'root->{}()', 'TraversalAddon*', 'root'),
        ):
            read = arg.format('DialoguePackage_GetActorStartedConversation')
            text = edit(text, f'{receiver}->FUN_004617e0({read})',
                        f'reinterpret_cast<{view}>(FnvValue::Lookup({var}))')
    elif path == SHARED + 'modelloader.cpp':
        text = edit(text, 'extern int DAT_01202de8;', '')
        text = edit(text, 'NiObject_IsKindOf(&DAT_01202de8, node)', 'FnvValue::IsValue(node)')
        text = edit(text, 'DAT_011c3f2c->Find(object->GetFormID())',
                    'reinterpret_cast<ModelForm*>(FnvValue::Lookup(object))')
    elif path == STAGING + 'blk_00560000_od.cpp':
        text = edit(text, 'extern NiRTTI g_01202de8;', '')
        text = edit(text, 'NiObject_IsKindOf(&g_01202de8, apRoot)', 'FnvValue::IsValue(apRoot)')
        text = edit(text, 'g_dataHandler->FUN_004617e0(soundObject->DialoguePackage_GetActorStartedConversation())',
                    'reinterpret_cast<SoundRecord57*>(FnvValue::Lookup(soundObject))')
    elif path == SHARED + 'bgssceneinfo.cpp':
        text = edit(text, 'extern char DAT_01202de8, DAT_011c7d34,', 'extern char DAT_011c7d34,')
        text = edit(text, 'NiObject_IsKindOf(&DAT_01202de8, node3)', 'FnvValue::IsValue(node3)')
        text = edit(text, 'NiObject_DynamicCast(&DAT_01202de8, node3)',
                    'FnvValue::Cast(node3)')
        text = edit(text, 'extra->DialoguePackage_GetActorStartedConversation()', 'FnvValue::Read(extra)')
    else:
        return text
    return HEADER + text
