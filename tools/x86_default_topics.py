"""One typed PC default-topic table for loading, dispatch and teardown."""
import re

from x86_doors import block, edit

MENU = 'src/fallout/interface/menus/'
TOPICS = 'src/fallout_shared/testopic.cpp'
ACTOR = 'src/fallout/ai/actor.cpp'
HIGH = 'src/fallout/ai/highprocess.cpp'
HEADER = '#include "fnv_win32_default_topics.h"\n'

# Verified direct calls to 0061A2D0 per translation unit. Unrelated
# no-argument GetAudioBackendData methods use entirely different receivers.
CALLS = {
    ACTOR: 4,
    'src/fallout/ai/combat/projectile.cpp': 1,
    HIGH: 11,
    'src/fallout/ai/processlists.cpp': 1,
    'src/fallout/ai/spectatorpackage_od_variant.cpp': 1,
    'src/fallout/audio/falloutradio.cpp': 2,
    'src/fallout/audio/falloutradio_decl_variant.cpp': 1,
    'src/fallout/dialogue/menutopic.cpp': 3,
    MENU + 'bartermenu.cpp': 1,
    MENU + 'companionwheelmenu.cpp': 1,
    MENU + 'dialogmenu.cpp': 1,
    MENU + 'racesexmenu.cpp': 1,
    MENU + 'repairservicesmenu.cpp': 1,
    'src/fallout_shared/bgsdehydration.cpp': 1,
    'src/fallout_shared/tesnpc.cpp': 1,
    'src/fallout_shared/tesscriptfunctions.cpp': 2,
    TOPICS: 2,
    'src/staging/blk_008a0000_od.cpp': 1,
    'src/staging/blk_00980000_od.cpp': 1,
}


def table(s):
    s = edit(s, 'extern int DAT_0119a41c[];\nextern TopicDefaultEntry* DAT_0119a43c[];',
             '#include "fnv_win32_default_topics.inl"')
    for ns in ('fnv_0061a2d0', 'fnv_0061a270'):
        end = '}  // namespace ' + ns + '\n'
        s = block(s, 'namespace ' + ns + ' {\n', end, '')
        s = edit(s, end, '')
    s = block(s, 'struct TopicDefaultEntryX\n', 'struct ParentSpaceNode\n', '')
    s = edit(s, 'extern int DAT_0119a41c[];\nextern void* DAT_0119a43c[];\n', '')
    s = edit(s, '((TopicDefaultEntryX*)DAT_0119a43c[i])[j].pTopic', 'DAT_0119a43c[i][j].topic')
    s = edit(s, '((TopicDefaultEntryX*)DAT_0119a43c[i])[j].pName', 'DAT_0119a43c[i][j].editorID')
    s = edit(s, 'DAT_0119a41c[i]', 'FnvDefaultTopics::counts[i]', 2)
    return edit(s, 'DAT_0119a43c[i]', 'FnvDefaultTopics::groups[i]', 13)

def high_process(s):
    s = edit(s, 'int topic = GetTopicSubTypeName(1, 2);', 'TESTopic* topic = GetTopicSubTypeName(1, 2);')
    s = edit(s, 'TESPackage* replacement = GetTopicSubTypeName', 'TESTopic* replacement = GetTopicSubTypeName')
    s = edit(s, 'TESPackage* nextPackage = 0;', 'TESTopic* nextTopic = nullptr;')
    s = edit(s, 'nextPackage = GetTopicSubTypeName', 'nextTopic = GetTopicSubTypeName', 2)
    s = edit(s, '(TESTopic*)nextPackage,', 'nextTopic,')
    s = edit(s, 'FollowForm* form3 = FollowGetForm', 'TESTopic* form3 = FollowGetForm')
    s = edit(s, 'TESPackage* fallback = packageCurrent->TESPackage_GetDialogueTopic();',
             'TESTopic* fallback = reinterpret_cast<TESTopic*>(packageCurrent->TESPackage_GetDialogueTopic());')
    s = edit(s, 'int iTopicA;', 'TESTopic* iTopicA;')
    s = edit(s, 'int iRand;', 'TESTopic* greeting;')
    s = edit(s, 'iRand = fnv_008eeec0::GetTopicSubTypeName', 'greeting = fnv_008eeec0::GetTopicSubTypeName')
    # Actor_StartGreetingPlayer's local interface is still a Win32 word.
    s = edit(s, 'Actor_StartGreetingPlayer(iRand)', 'Actor_StartGreetingPlayer(reinterpret_cast<int>(greeting))')
    for name in ('replacement', 'form3', 'fallback', 'iTopicA'):
        s = edit(s, f'(TESTopic*){name},', name + ',')
    return edit(s, 'ProcessDialogueTopic(apActor, (TESTopic*)topic,', 'ProcessDialogueTopic(apActor, topic,')


def topic_types(s, path):
    if path == TOPICS:
        return table(s)
    if path == HIGH:
        return high_process(s)
    if path == ACTOR:
        s = edit(s, 'StartConversation(AlarmActorView* pkHitActor, int iTopic,',
                 'StartConversation(AlarmActorView* pkHitActor, TESTopic* iTopic,')
        s = edit(s, 'int iTopic = GetTopicSubTypeName', 'TESTopic* iTopic = GetTopicSubTypeName')
        return edit(s, 'int iGreet = GetTopicSubTypeName', 'TESTopic* iGreet = GetTopicSubTypeName')
    if path.endswith('/projectile.cpp'):
        s = edit(s, 'int menuData;', 'TESTopic* menuData;')
        return edit(s, 'virtual void SetMenuData(void* owner, int mode,',
                    'virtual void SetMenuData(void* owner, TESTopic* topic,')
    if path.endswith('/spectatorpackage_od_variant.cpp'):
        s = edit(s, 'void* pkPackage = GetTopicSubTypeName', 'TESTopic* pkTopic = GetTopicSubTypeName')
        s = edit(s, 'if (pkPackage)', 'if (pkTopic)')
        return edit(s, 'reinterpret_cast<TESTopic*>(pkPackage)', 'pkTopic')
    if path.endswith('/menutopic.cpp'):
        # 0083DBF8 and 0083DC6E both test 0061F260, even if the lookup
        # between them fails (group 6 contains only three subtypes).
        return edit(s, 'apInfo->IsRefusal()', 'apInfo->IsSpeechChallenge()', 2)
    if path.endswith('/bartermenu.cpp'):
        return edit(s, 'int iTopic = 0;', 'TESTopic* iTopic = nullptr;')
    if path.endswith('/blk_008a0000_od.cpp'):
        s = edit(s, 'virtual void p169(RefObj*, int,', 'virtual void p169(RefObj*, TESTopic*,')
        return edit(s, 'int l;          /* -0x40', 'TESTopic* l;    /* -0x40')
    if path.endswith('/tesscriptfunctions.cpp'):
        # Both results are only used for identity comparison, never dereferenced.
        s = edit(s, 'CellStub* pCellA_2 = LookupCellStub', 'TESTopic* refusal = LookupCellStub')
        s = edit(s, 'CellStub* pCellB4 = LookupCellStub', 'TESTopic* hello = LookupCellStub')
        s = edit(s, 'pCell_ == pCellA_2', 'static_cast<void*>(pCell_) == refusal')
        return edit(s, 'pCell_ == pCellB4', 'static_cast<void*>(pCell_) == hello')
    return s

# Each of these declarations is unit-local. Do not alias unrelated types
# at the linker; use the real pointer up to the old consumer boundaries.
DECL = re.compile(r'^(?:int|void\*|\w+\*) (?:__cdecl )?(?:GetTopicSubTypeName|GetAudioBackendData|'
                  r'FollowGetForm|RS_Lookup|LookupCellStub)\(int(?: \w+)?, int(?: \w+)?\);\n', re.M)
CALL = re.compile(r'\b(?:(?:fnv_[a-f0-9]{8}|TESTopic)::)?(?:GetTopicSubTypeName|GetAudioBackendData|'
                  r'FollowGetForm|RS_Lookup|LookupCellStub)\((?!\))')


def default_topics(s, path):
    if path == 'src/fallout_shared/tesdatahandler.cpp':
        s = edit(s, 'void xFUN_0061a270();\n', '')
        return edit(s, '    xFUN_0061a270();', '    TESTopic::RemoveDefaultTopics();')
    if path in (MENU + 'bartermenu.cpp', MENU + 'racesexmenu.cpp', MENU + 'recipemenu.cpp'):
        s = edit(s, 'void __cdecl DialogMenu_ServiceEnd(int apTopic);',
                 'void __cdecl DialogMenu_ServiceEnd(TESTopic* apTopic);')
        if path.endswith('/recipemenu.cpp'):
            return HEADER + edit(s, 'int value = 0;\n        DialogMenu_ServiceEnd(value);',
                                 'TESTopic* value = nullptr;\n        DialogMenu_ServiceEnd(value);')
    if path == MENU + 'containermenu.cpp':
        return HEADER + edit(s, 'extern void __cdecl DialogMenu_ServiceEnd(int);',
                             'extern void __cdecl DialogMenu_ServiceEnd(TESTopic*);')
    if path not in CALLS:
        return s
    s = topic_types(s, path)
    s = DECL.sub('', s)
    s, found = CALL.subn('::FnvDefaultTopic(', s)
    if found != CALLS[path]:
        raise ValueError(f'{path}: expected {CALLS[path]} default topic calls, found {found}')
    # These consumers still have their own partial views of TESTopic.
    for suffix, view, args in (('/companionwheelmenu.cpp', 'DialogueManager', '0, 0'),
                               ('/bgsdehydration.cpp', 'AASceneList', '0, 0'),
                               ('/blk_00980000_od.cpp', 'P029Topic', 'aiDialogueType, aiDialogueTopic')):
        if path.endswith(suffix):
            call = f'::FnvDefaultTopic({args})'
            s = edit(s, call, f'reinterpret_cast<{view}*>({call})')
    return HEADER + s
