"""Share the native radio lists and conversation lifetime across their owners."""

from x64_startup_tasks import replace_region


def port_radio(source, path):
    if path == 'include/DialogueItem.h':
        return replace_region(source, '    TESTopic* GetAudioBackendData();', '    bool FUN_0083c7b0();',
                              '    TESTopic* GetTopic();\n')
    if path == 'src/fallout_shared/testopic.cpp':
        source = source.replace('dialogue->GetAudioBackendData()', 'dialogue->GetTopic()')
        return replace_region(source, 'struct FUN_00619df0_shell : public TESTopic',
                              'TESTopicInfo* __cdecl GetTopicInfoByIndex(',
                              '#include "fnv_native_topic_flags.inl"\n')
    if path == 'src/fallout_shared/tesnpc.cpp':
        source = source.replace('pDialogueItem->Deallocate()->IsRemappedRumors()',
                                'pDialogueItem->GetInfo()->IsGoodbye()')
        return source.replace('#include "../../include/DialogueItem.h"',
                              '#include "../../include/DialogueItem.h"\n#include "TESTopicInfo.h"')
    if path == 'src/fallout/interface/menus/dialogmenu.cpp':
        return port_dialogue_menu(source)
    if path == 'src/fallout/ai/mobileobject.cpp':
        source = replace_region(source, 'struct FUN_0083b9a0_shell\n', 'struct FUN_009edd80;',
                                '#include "fnv_native_conversation.h"\n')
        source = replace_region(source, '// pdb: class Conversation, size 0xc', 'struct FUN_00670b30\n')
        source = replace_region(source, 'struct Mid83b9a0\n', 'namespace fnv_009344d0 {')
        return source.replace('FUN_0083b9a0_shell*', 'Conversation*')
    if path == 'src/fallout/interface/menus/companionwheelmenu.cpp':
        # Preserve the local voice API, not its struct-vs-class return type.
        source = source.replace('struct DialogueResponse\n{', 'class DialogueResponse\n{\npublic:')
        source = source.replace('item3->GetHavokWorldObjectCountInSceneGraph_0084e3a0()->TESTopic_IsRemappedRumors()',
                                'item3->GetInfo()->IsGoodbye()')
        return source.replace('itemB.GetCurrentItem()', 'itemB.GetActiveResponse()')
    if path == 'src/fallout/ai/highprocess.cpp':
        source = source.replace('m_pSayToDialogueTopic->GetAudioBackendData()', 'm_pSayToDialogueTopic->GetTopic()')
        source = source.replace('m_pSayToDialogueTopic->GetHavokWorldObjectCountInSceneGraph_0084e3a0()',
                                'm_pSayToDialogueTopic->GetInfo()')
        return replace_region(source, 'struct FUN_0083c4d0 : SL', 'struct FUN_008d72e0_Class',
                              '#include "fnv_native_dialogue_item_ctor.inl"\n')
    if path == 'src/fallout/misc/saveload/bgssavegamebuffer.cpp':
        return replace_region(source, 'struct FUN_00857bd0\n', '// Appends at the current position.',
                              '#include "fnv_native_legacy_stream.inl"\n')
    if path in ('src/fallout/dialogue/dialogueitem.cpp', 'src/fallout/dialogue/menutopic.cpp',
                'src/fallout/dialogue/dialogueresponse.cpp', 'src/staging/blk_00820000_od.cpp'):
        return port_responses(source, path)
    if path == 'include/FalloutRadio.h':
        return source.replace('char padding[12];', 'BSSoundHandle secondarySound;').replace(
            'unsigned int unk04;', 'Conversation* nextConversation;').replace(
            'void* FalloutRadio_FORadioStation_ScalarDtor', '~RadioStationState();\n        void* FalloutRadio_FORadioStation_ScalarDtor')
    if path == 'src/generated/global_object_initializers2.cpp':
        # Preserve the original construction/atexit order in this unit.
        for addr, item in (('011dd554', 'FalloutRadio::RadioStationState*'),
                           ('011dd58c', 'FalloutRadio::RadioReceiver*'),
                           ('011dd59c', 'unsigned int')):
            old = f'GlobalObject2_0096a2d0 g_{addr};'
            if source.count(old) != 1:
                raise ValueError(f'Expected one radio initializer for {addr}')
            source = source.replace(old, f'BSSimpleList<{item}> DAT_{addr};')
        return '#include "fnv_native_radio_lists.h"\nunsigned char DAT_011dd436 = 0;\n' + source
    if path == 'src/bscore/bssimplelist_h_unit.cpp':
        source = replace_region(source, 'namespace fnv_0083b8d0 {', 'struct FUN_0083e110_node',
                                '#include "fnv_native_conversation_cleanup.inl"\n')
        source = replace_region(source, '// pdb: class Conversation, size 0xc', 'struct FUN_008363a0_item')
        source = replace_region(source, 'class B3B930Item\n', 'struct CleanupItem\n')
        source = replace_region(source, 'struct Conv_00832010\n', 'struct FUN_0095ec40_Effects',
                                '#include "fnv_native_radio_shutdown.inl"\n')
        # Emit the existing list bodies for callers in other units.
        for item in ('FalloutRadio::RadioStationState*', 'FalloutRadio::RadioReceiver*',
                     'unsigned int', 'DialogueItem*', 'DialogueResponse*'):
            source += f'\ntemplate class BSSimpleList<{item}>;\n'
        return source
    if path in ('src/fallout/dialogue/conversation.cpp', 'src/fallout/audio/falloutradio.cpp',
                'src/fallout/audio/falloutradio_decl_variant.cpp', 'src/fallout/interface/menus/mapmenu.cpp'):
        start = source.index('\nclass Conversation\n{')
        end = source.index('\n};', start) + 3
        if path == 'src/fallout/dialogue/conversation.cpp':
            start = source.index('// No shared Conversation header')
        source = source[:start] + '\n#include "fnv_native_conversation.h"\n' + source[end:]
    if path == 'src/fallout/audio/falloutradio.cpp':
        source = replace_region(source, 'struct FUN_0083b9f0_node\n', 'namespace fnv_0083c470 {')
        source = replace_region(source, 'struct Holder00832160\n', 'struct FUN_00832490_shell\n')
        source = source.replace('void __cdecl FUN_008329a0(bool);', '').replace(
            'FUN_008329a0(0);', 'FalloutRadio::RefreshRadioReceivers(false);')
        source += '\n#include "fnv_native_radio_cleanup.inl"\n'
    if path == 'src/fallout/interface/menus/mapmenu.cpp':
        source = replace_region(source, 'struct FUN_0083b9a0_shell\n', 'struct FUN_007a19a0_shell')
        source = source.replace('((FUN_0083b9a0_shell*)pVoiceNoteConvo)->', 'pVoiceNoteConvo->')
    if path == 'src/fallout/audio/falloutradio_decl_variant.cpp':
        source = source.replace('conversation->FUN_0083c820()', 'conversation->GetCurrentItem()')
    if path == 'src/fallout/dialogue/conversation.cpp':
        source += '\n#include "fnv_native_dialogue_navigation.inl"\n'
    return source


def port_dialogue_menu(source):
    # 00762860 reads the selected topic at +28, not the original topic at +1C.
    source = replace_region(source, '    // The MenuTopic info/original-topic accessors',
                            '        m_eGoodbyeState = eForceGoodbye;',
                            '    if (apTopic->pInfo->IsGoodbye())\n')
    source = source.replace('reinterpret_cast<TESTopic*>(reinterpret_cast<TESResponse*>(apTopic)->GetNext()) ==',
                            'apTopic->pTopic ==')
    source = source.replace('DAT_011d9518->IsGoodbye()', 'DAT_011d9518->IsRunImmediately()')
    source = source.replace('runEndScript && !pInfo->IsGoodbye()', 'runEndScript && !pInfo->IsRunImmediately()')
    return source + """
#ifndef _WIN64
static_assert(offsetof(MenuTopic, pInfo) == 0x18);
static_assert(offsetof(MenuTopic, pTopic) == 0x28);
#endif
"""


def port_responses(source, path):
    header = '#include "fnv_native_dialogue_response.h"\n'
    if path.endswith('/menutopic.cpp'):
        source = source.replace('((TESTopic*)locals.menuTopic->GetTopicInfo())->IsRemappedRumors()',
                                'locals.menuTopic->GetTopicInfo()->IsGoodbye()')
        source = source.replace('((FUN_00619df0_shell*)pTopic)->TESTopic_IsRemappedRumors()',
                                'pTopic->IsRemappedRumors()')
        source += '\nTESTopicInfo* MenuTopic::GetTopicInfo() { return pInfo; }\n'
        return replace_region(source, '// pdb: class DialogueResponse, size 0x2c',
                              'struct ResponseFillOwner', header)
    if path.endswith('/dialogueresponse.cpp'):
        source = replace_region(source, 'struct FUN_0083d420_shell', 'struct FUN_0083d280_Obj',
                                '#include "fnv_native_dialogue_response.inl"\n')
        return source[:source.index('namespace fnv_0083d550 {')]
    if path.endswith('/dialogueitem.cpp'):
        source += '\n#include "fnv_native_dialogue_fields.inl"\n'
        source = replace_region(source, 'namespace fnv_0083c670 {', '// @fnv 0x0083c9e0',
                                header + '#include "fnv_native_dialogue_item_cleanup.inl"\n')
        source = replace_region(source, 'namespace fnv_0083c520 {', '// Constructs a dialogue response list')
        source = replace_region(source, 'class TESIdleForm;\nclass DialogueResponse', '// Reads response count')
        source = replace_region(source, 'struct DialogueResponseSave\n', '// @fnv 0x0083ca90')
        source = source.replace('((DialogueResponseSave*)presponse3)->SaveToGame();', 'presponse3->SaveToGame();')
        source = source.replace('FUN_0083c9e0_resp* pResponse = reinterpret_cast<FUN_0083c9e0_resp*>(pIter->GetItem());',
                                'DialogueResponse* pResponse = pIter->GetItem();')
        source = source.replace('pResponse->ProcessAndReturnValue_0083d420()', 'pResponse->GetSaveSize()')
        source = source.replace('reinterpret_cast<DialogueResponse*>(new fnv_0083c520::DialogueResponse('
                                'apQuest, apTopic, apInfo, apSpeaker, presponse))',
                                'new DialogueResponse(apQuest, apTopic, apInfo, apSpeaker, presponse)')
        source = source.replace('static_cast<BSSimpleList<DialogueResponse*>*>(_ref_00726070(pCurrentResponse))',
                                'pCurrentResponse->GetNext()')
        source = replace_region(source, 'bool __fastcall _ref_008256d0(void*);',
                                'extern TESSaveLoadGame* g_TESSaveLoadGame;')
        source = replace_region(source, '        reinterpret_cast<void (__thiscall*)(DialogueItem*, DialogueResponse*)>',
                                '    else\n        item->pCurrentResponse',
                                '        SelectResponse(item, item->GetResponseByIndex(cCurrentVal));\n')
        return source
    return port_response_buffer(source, header)


def port_response_buffer(source, header):
    # The form-buffer reader (0083D740) is not the old global stream.
    # Declare the game method before transitive Windows includes define LoadString.
    source = '#include "BGSLoadGameBuffer.h"\n' + source
    source = replace_region(source, 'struct FUN_0083c750_class\n', '// pdb: structure WeatherEntry,', header)
    source = replace_region(source, 'struct FUN_0083c750 :', 'namespace fnv_0082f1b0 {')
    source = replace_region(source, 'struct FUN_0083d1e0\n', '// @fnv 0x0083cf40',
                            '#include "fnv_native_dialogue_selection.h"\n')
    source = replace_region(source, 'void DialogueItem_shell::DialogueItem_LoadGame(', 'struct ListX\n',
                            '#include "fnv_native_dialogue_item_load.inl"\n')
    source = replace_region(source, 'struct BGSLoadGameBufferHelper\n', 'namespace fnv_0083da50 {',
                            '#include "fnv_native_dialogue_buffer.inl"\n')
    return source
