"""Use the real Win32 conversation and response list owners in 00834260."""
from x86_doors import block, edit
from x86_radio_stations import RADIO

PRECACHE = '''
// 0083D130: measure subtitle text, but cache the associated voice path.
// Walk the entire response list without selecting a playback position.
static void PrecacheResponses(DialogueItem* item)
{
    for (auto* node = &item->lResponses; node && !node->IsEmpty(); node = node->GetNext()) {
        if (node->GetItem()->cText.String() && ::strlen(node->GetItem()->cText.String()) > 1) {
            ::BSAudio_QInstance()->Precache_00ad8100(
                reinterpret_cast<unsigned int>(node->GetItem()->cVoice.String()), 0x20100001, 0);
        }
    }
}

// 0083C470: unlike the response loop, skip a null item in a non-terminal node.
void Conversation::Conversation_PrecacheSounds()
{
    for (auto* node = &lDialogueItems; node && !node->IsEmpty(); node = node->GetNext()) {
        if (node->GetItem())
            PrecacheResponses(node->GetItem());
    }
}
'''



def radio_dialogue(s, path):
    if path == 'src/staging/blk_00820000_od.cpp':
        return block(s, 'namespace fnv_0083d130 {', 'struct FUN_0083da30_cls', '')
    if path != RADIO:
        return s
    s = block(s, 'namespace fnv_0083c470 {', 'namespace fnv_00833150 {', '') + PRECACHE
    first = s.index('RadioUpdateObj* aActor =')
    last = s.index('\n}', first)
    body = s[first:last]
    # 0083C820 is shared by two embedded lists. A current *item* is
    # not the response it holds, and neither getter acquires ownership.
    conversation = 'reinterpret_cast<RadioUpdateObj*>(pStation->station.conversation)'
    body = edit(body, conversation + '->FUN_0083c820()', 'pStation->station.conversation->GetCurrentItem()', 15)
    body = edit(body, 'delete ' + conversation + ';', 'delete pStation->station.conversation;')
    for method in ('Conversation_FirstItem', 'Conversation_NextItem', 'Conversation_PrecacheSounds'):
        body = edit(body, conversation + '->' + method, 'pStation->station.conversation->' + method)
    body = edit(body, conversation + ' ?', 'pStation->station.conversation ?')
    body = edit(body, conversation + ' &&', 'pStation->station.conversation &&', 2)
    body = edit(body, '!' + conversation + ' ||', '!pStation->station.conversation ||')
    body = edit(body, 'RadioUpdateObj* aActor =', 'DialogueItem* aActor =')
    body = edit(body, 'aActor->FUN_0083c820()', 'aActor->GetActiveResponse()', 14)
    body = edit(body, '->FUN_0083c7b0()', '->SelectDefaultResponseList()', 3)
    body = edit(body, '->FUN_006815c0()->Modelloader_GetReferencedThis()', '->cText.String()', 2)
    body = edit(body, '->TESDataHandler_GetWorldSpaceList()->Modelloader_GetReferencedThis()', '->cVoice.String()', 2)
    body = edit(body, 'BSstrlen((RadioUpdateObj*)aActor->', '::strlen(aActor->')
    body = edit(body, '->GetActiveResponse()->BGSSaveFormBuffer_GetForm()', '->GetActiveResponse()->pVoiceSound', 3)
    # 00835010 and the vtable call below it read numeric emotion values
    # and two idle form pointers, not four unrelated object methods.
    response = 'aActor->GetActiveResponse()'
    info = '->GetHavokWorldObjectCountInSceneGraph_0084e3a0()'
    for suffix, field in (('->FUN_0044ddc0()', 'eEmotion'), (info, 'uiEmotion'),
                          ('->NiAVObject_GetParent()', 'pSpeakerIdle'), ('->FUN_00441110()', 'pListenIdle')):
        body = edit(body, response + suffix, response + '->' + field)
    # Keep the result script ABI confined to its old, unported view.
    body = edit(body, '->GetCurrentItem()' + info, '->GetCurrentItem()->GetInfo()', 4)
    body = edit(body, '->GetInfo()->TESTopicInfo_IsRunImmediately()', '->GetInfo()->IsRunImmediately()', 2)
    for indent in (24, 28):
        old = 'pStation->station.conversation->GetCurrentItem()\n' + ' ' * indent + info
        body = edit(body, old, 'reinterpret_cast<RadioUpdateObj*>(pStation->station.conversation->GetCurrentItem()->GetInfo())')
    body = edit(body, 'aActor' + info + '->FUN_00639b40()', 'reinterpret_cast<RadioUpdateObj*>(aActor->GetInfo())->FUN_00639b40()')
    body = edit(body, 'aActor' + info, 'aActor->GetInfo()')
    body = edit(body, 'aActor', 'dialogue', 27)
    s = s[:first] + body + s[last:]
    start = s.index('class RadioUpdateObj\n')
    end = s.index('class RadioUpdateRefObj\n', start)
    view = s[start:end]
    for declaration in (
        'void Conversation_PrecacheSounds()', '~RadioUpdateObj()',
        'RadioUpdateObj* FUN_0083c820()', 'RadioUpdateObj* GetHavokWorldObjectCountInSceneGraph_0084e3a0()',
        'bool TESTopicInfo_IsRunImmediately()', 'bool FUN_0083c7b0()', 'bool NextResponse_0083c7e0()',
        'bool Conversation_NextItem()', 'void Conversation_FirstItem()', 'RadioUpdateObj* FUN_006815c0()',
        'RadioUpdateObj* TESDataHandler_GetWorldSpaceList()', 'const char* Modelloader_GetReferencedThis()',
        'void* FUN_00441110()', 'void* NiAVObject_GetParent()', 'void* FUN_0044ddc0()',
    ):
        view = edit(view, '    ' + declaration + ';\n', '')
    s = s[:start] + view + s[end:]
    s = edit(s, 'virtual float v284(char*, BSSoundHandle*, void*, RadioUpdateObj*, int, void*, void*,',
             'virtual float v284(char*, BSSoundHandle*, unsigned, unsigned, int, TESIdleForm*, TESIdleForm*,')
    s = edit(s, 'unsigned int __cdecl BSstrlen(RadioUpdateObj*);\n', '')
    return edit(s, '#include "fnv_native_conversation.h"', '''#include "fnv_native_conversation.h"
#include "DialogueItem.h"
#include "fnv_native_dialogue_response.h"
#include "TESTopicInfo.h"
static_assert(offsetof(DialogueItem, pCurrentResponse) == 8);
static_assert(offsetof(DialogueItem, pInfo) == 0xc);
static_assert(offsetof(DialogueResponse, eEmotion) == 8);
static_assert(offsetof(DialogueResponse, uiEmotion) == 0xc);
extern "C" unsigned int __cdecl strlen(const char*);''')
