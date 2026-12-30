"""Win32 dialogue setup: separate per-quest sorting from the player's topic list."""
from x86_doors import block, edit, SHARED


def topic_setup(s, path):
    if path == 'include/PlayerCharacter.h':
        return edit(s, '    void AddTopics(BSSimpleList<TESTopic*>* topics);',
                    '    bool AddTopic(TESTopic*, bool, bool);\n    void AddTopics(BSSimpleList<TESTopic*>* topics);')
    if path == 'src/bscore/bssimplelist.cpp':
        return edit(s, 'template class BSSimpleList<TESTopic*>;', '''\
template<> void BSSimpleList<TESTopic*>::Remove(TESTopic* const& item)
{
    RemoveSourceItem(this, item);
}
template class BSSimpleList<TESTopic*>;''')
    if path == SHARED + 'tesdatahandler.cpp':
        s = edit(s, 'namespace fnv_00463070 {', 'extern PlayerCharacter* _g_thePlayer;\nnamespace fnv_00463070 {')
        s = edit(s, 'void __cdecl CheckTopicsForQuest(int);\nvoid __cdecl SortTopicList(int, int);\n', '')
        s = edit(s, '    CheckTopicsForQuest(0);', '    TESTopic::IsQuestValidForTopics(nullptr);')
        s = edit(s, 'SortTopicList(1, (int)((::PlayerCharacter*)g_thePlayer)->GetSelfOffset6A8());',
                 'TESTopic::ReorderTopics(true, ::_g_thePlayer->GetSelfOffset6A8());')
        # Both 004644F6 and 00464CD6 read 011DEA3C.
        return edit(s, '((::PlayerCharacter*)g_thePlayer)->GetCharacterProgressionInfo()',
                    '::_g_thePlayer->GetCharacterProgressionInfo()')
    if path == 'src/staging/blk_00600000_od.cpp':
        # 0061BA90 now belongs to TESTopic, not the local SortOwner layout.
        return block(s, 'struct KeyObj\n', 'class ThisBase_b5727\n', '')
    if path == 'src/staging/blk_00940000_od.cpp':
        return block(s, 'struct FUN_00952830_Class\n{\n    bool PlayerCharacter_AddTopic(BSAudio*',
                     'extern float DAT_011ac3a4;', '#include "TESTopic.h"\n#include "fnv_win32_player_topics.inl"\n\n')
    if path == 'src/fallout/ai/playercharacter.cpp':
        # 009583EC (named Notify), 0095AD6E and 0095D053.
        for declaration in ('void SortTopicList(int, void*);', 'void SortTopicList(int a, void* list);',
                            'void Notify61a5a0(int a, int b);', '    void* GetSelfOffset6A8();',
                            '    int Get464e30();                                      // 0x464e30'):
            s = edit(s, declaration + '\n', '')
        for call in ('Notify61a5a0(1, Get464e30());', 'SortTopicList(1, GetSelfOffset6A8());',
                     'SortTopicList(1, &((PlayerLoadFields*)this)->unk6a8);'):
            s = edit(s, call, 'TESTopic::ReorderTopics(true, reinterpret_cast<::PlayerCharacter*>(this)->GetSelfOffset6A8());')
        return s
    if path == SHARED + 'tesscriptfunctions.cpp':
        # The seven global declarations share 011DEA3C (19 compiled
        # callers). Leave private namespace views and their casts alone.
        for following in ('// @fnv 0x005c6960', '// @fnv 0x005c69c0',
                          '\nstruct FUN_00974a50_shell', '\nstruct SexHelper',
                          '\n// @fnv 0x005c7b50', '\nextern bool ExtractArgs(',
                          'extern bool __cdecl Script_ParseParameters('):
            s = edit(s, 'extern TESObjectREFR* _g_thePlayer;\n' + following,
                     'extern PlayerCharacter* _g_thePlayer;\n' + following)
        s = block(s, 'namespace fnv_005c9610 {', '// @fnv 0x005c9610',
                  'namespace fnv_005c9610 {\n')
        i = s.index('bool __cdecl Cmd_AddTopic_Execute(')
        end = s.index('\n}', i)
        body = edit(s[i:end], 'BSAudio* form = 0;', 'TESTopic* form = nullptr;')
        body = edit(body, '_g_thePlayer->PlayerCharacter_AddTopic(form, 1, 0);',
                    '::_g_thePlayer->AddTopic(form, true, false);')
        return s[:i] + body + s[end:]
    if path != SHARED + 'testopic.cpp':
        return s
    s = block(s, '#include "fnv_native_form_lists.h"', 'int __cdecl _stricmp',
              '#include "fnv_win32_topic_sort.inl"\n\n')
    s = block(s, 'namespace fnv_0061ba10 {', '}  // namespace fnv_0061ba10', '')
    s = edit(s, '}  // namespace fnv_0061ba10', '#include "fnv_win32_quest_topics.inl"')
    s = block(s, 'namespace fnv_0061a5a0 {', 'struct FUN_00619f70_shell : public TESTopic', '')
    # 00619030 is called through the +88 form slot before sorting.
    s = edit(s, 'namespace fnv_00619030 {\nextern PlayerCharacter* g_thePlayer;',
             'extern PlayerCharacter* _g_thePlayer;\nnamespace fnv_00619030 {')
    s = block(s, 'struct PlayerCharacter_Helper : public PlayerCharacter\n',
              '// Initializes the topic', '}  // namespace fnv_00619030\n\n')
    start = s.index('void TESTopic_Shell::InitializeTopic()')
    end = s.index('}  // namespace fnv_00619030', start)
    body = edit(s[start:end], 'void TESTopic_Shell::InitializeTopic()\n{',
                'void TESTopic::InitItem()\n{\n    using namespace fnv_00619030;')
    body = edit(body, 'if (IsRandom())', 'if (m_Data.cFlags & 2)')
    body = edit(body, '((TopicInfoStandin*)curInfo)', '((fnv_00619030::TopicInfoStandin*)curInfo)', 2)
    body = edit(body, '((PlayerCharacter_Helper*)g_thePlayer)->NotifyTopic(this, 0, 0);',
                '::_g_thePlayer->AddTopic(this, false, false);')
    return s[:start] + body + s[end + len('}  // namespace fnv_00619030'):]
