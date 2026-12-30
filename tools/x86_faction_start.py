"""Win32: share the XNAM list between faction load and reciprocal reaction checks."""
from x86_doors import SHARED, block, edit


def faction_start(s, path):
    if path == 'src/bscore/bssimplelist.cpp':
        return edit(s, 'template class BSSimpleList<TESFaction*>;', '''\
class ReactionInfo;
template<> void BSSimpleList<ReactionInfo*>::Remove(ReactionInfo* const& item)
{
    RemoveSourceItem(this, item);
}
template class BSSimpleList<ReactionInfo*>;
template class BSSimpleList<TESFaction*>;''')
    if path == SHARED + 'tesfaction_decls.h':
        s = block(s, 'class ReactionInfo\n', '#include "../../include/TESFaction.h"',
                  '#include "fnv_win32_faction_reactions.h"\n')
        return block(s, 'class TESReactionFormLoader\n', '#endif', '')
    if path == SHARED + 'tesreactionform.cpp':
        s = block(s, '// Reaction entries are 12 bytes:', 'void __cdecl operator delete(void* pointer);', '''\
#include "fnv_win32_faction_reactions.h"
#include <cstdlib>
#include <cstring>

static_assert(offsetof(TESReactionForm, m_kReactionList) == 4 && sizeof(TESReactionForm) == 0x10);

// 00717E50: return the embedded list, not the first item.
void* TESReactionForm::GetReactionList()
{
    return &m_kReactionList;
}

// 005A6B10 swaps three independent 32-bit words via 00401080.
void ReactionInfo::Endian()
{
    unsigned long words[3];
    std::memcpy(words, this, sizeof(words));
    for (auto& word : words)
        word = _byteswap_ulong(word);
    std::memcpy(this, words, sizeof(words));
}

''')
        return s.replace('GROUP_REACTION', 'ReactionInfo')
    if path != SHARED + 'tesfaction.cpp':
        return s
    s = edit(s, '((TESReactionFormLoader*)((char*)this + 0x24))->GetReactionList()->AddTail(reaction);',
             'static_cast<BSSimpleList<ReactionInfo*>*>(GetReactionList())->AddTail(reaction);')
    s = block(s, 'namespace fnv_005fd850 {', '// Iterates all factions', '''\
#include "TESDataHandler.h"
#include "FnvWarning.h"
static_assert(offsetof(TESDataHandler, listFactions) == 0x88);
static_assert(offsetof(TESFaction, m_kReactionList) == 0x28 && sizeof(TESFaction) == 0x4c);

''')
    s = block(s, '    BSSimpleList<TESFaction*>* pIter = (BSSimpleList<TESFaction*>*)TESDataHandler_GetFactions',
              '                        FNV_Warning(', '''\
    auto* pIter = g_dataHandler->GetTESFactionList();
    while (pIter)
    {
        TESFaction* pFaction = pIter->GetItem();
        if (pFaction)
        {
            auto* pRIter = static_cast<BSSimpleList<ReactionInfo*>*>(pFaction->GetReactionList());
            while (pRIter)
            {
                auto* reaction = pRIter->GetItem();
                if (reaction && reaction->pForm && static_cast<const TESForm&>(*reaction->pForm).GetFormType() == 8 &&
                    (reaction->iFightReaction == _FightReaction::FRIEND || reaction->iFightReaction == _FightReaction::ALLY))
                {
                    auto* pOther = static_cast<TESFaction*>(reaction->pForm);
                    int reverse = pOther->GetFactionCombatRelation(pFaction);
                    if (reverse != _FightReaction::ALLY && reverse != _FightReaction::FRIEND)
                    {
                        // 005FD93F passes a name even in the tenth diagnostic slot.
''')
    s = edit(s, '                        FNV_Warning(', '                        ::Warning(')
    s = edit(s, '->GetFormID()', '->TESForm::GetFormID()', 5)
    return edit(s, '}  // namespace fnv_005fd850\n', '')
