"""Run native Win32 faction startup with the real setters and list operations."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check


def run():
    lists = source('src/bscore/bssimplelist.cpp')
    start = lists.index('template <class T> BSSimpleList<T>::BSSimpleList()')
    end = lists.index('#include', lists.index('template <class T> void BSSimpleList<T>::RemoveHead()'))
    faction = source('src/fallout_shared/tesfaction.cpp')
    reaction = source('src/fallout_shared/tesreactionform.cpp')
    header = source('include/TESFaction.h')
    check('faction_start', '\n'.join([r'''
#include <cassert>
#include <cstring>
#include <cstdlib>
#include "BSSimpleList.h"
#include "fnv_win32_faction_reactions.h"
''', lists[start:end], method(lists, 'template<class T> void RemoveSourceItem('),
        method(lists, 'template<> void BSSimpleList<ReactionInfo*>::Remove('),
        header[header.index('struct _FightReaction'):header.index('// pdb: class TESFaction')], r'''
static int warnings, changes;
struct TESForm {
    int type = 8;
    int GetFormType() const { return type; }
    char* GetName() const { return nullptr; }
    unsigned GetFormID() { return 42; }
};
struct TESReactionForm {
    BSSimpleList<ReactionInfo*> m_kReactionList;
    void* GetReactionList();
    int GetFactionCombatRelation(TESForm*);
    void SetFightReaction(TESForm*, int);
    void FreeReactionList();
};
struct TESFaction : TESForm, TESReactionForm {
    void SetFactionFightReaction(TESFaction*, _FightReaction::Type);
    void MarkAsModified(unsigned flags);
};
struct TESDataHandler {
    BSSimpleList<TESFaction*> listFactions[1];
    BSSimpleList<TESFaction*>* GetTESFactionList() { return listFactions; }
} data;
TESDataHandler* g_dataHandler = &data;
TESFaction a, b, c;
int Warning(const char* format, ...) {
    assert(strstr(format, "Faction Reaction Error"));
    assert(changes == warnings && b.GetFactionCombatRelation(&a) == (warnings ? 0 : 1));
    return ++warnings;
}
void TESFaction::MarkAsModified(unsigned flags) {
    assert(this == &b && flags == 4 && warnings == changes + 1);
    assert(GetFactionCombatRelation(&a) == 3);
    ++changes;
}
''', method(reaction, 'void ReactionInfo::Endian('),
        method(reaction, 'void* TESReactionForm::GetReactionList('),
        method(reaction, 'int TESReactionForm::GetFactionCombatRelation('),
        method(reaction, 'void TESReactionForm::SetFightReaction('),
        method(reaction, 'void TESReactionForm::FreeReactionList('),
        method(faction, 'void TESFaction::SetFactionFightReaction('),
        method(faction, 'void ValidateFactionReactions('), r'''
template<class T> void append(BSSimpleList<T*>& list, T* item) { list.AddTail(item); }
int main() {
    unsigned words[] = {0x01234567, 0xABCDEF89, 0x03000000};
    ReactionInfo wire;
    memcpy(&wire, words, 12);
    wire.Endian();
    assert((unsigned)wire.pForm == 0x67452301 && unsigned(wire.iReaction) == 0x89EFCDAB && wire.iFightReaction == 3);
    wire.Endian();
    assert(!memcmp(&wire, words, 12));
    ValidateFactionReactions();
    auto& all = data.listFactions[0];
    append(all, &c); append(all, &a);
    all.m_item = nullptr;
    TESForm other{7};
    ReactionInfo hole{}, wrong{&other,0,3}, ignored{&c,4,1}, ally{&b,-99,2};
    auto& src = a.m_kReactionList;
    append(src, &hole); append(src, &hole); append(src, &wrong); append(src, &ignored); append(src, &ally);
    src.m_item = nullptr;
    auto& rev = b.m_kReactionList;
    b.SetFightReaction(nullptr, 2);
    b.SetFightReaction(&a, 0);
    assert(!rev.m_item && !rev.m_pkNext);
    auto* first = new ReactionInfo{&a,55,1};
    auto* second = new ReactionInfo{&a,-1,2};
    append(rev, first); append(rev, second);
    ValidateFactionReactions();
    assert(warnings == 1 && changes == 1 && first->iReaction == 55 && first->iFightReaction == 3);
    assert(second->iFightReaction == 2 && !c.m_kReactionList.m_item);
    ValidateFactionReactions();
    first->iFightReaction = 2;
    ally.iFightReaction = 3;
    ValidateFactionReactions();
    assert(changes == 1 && first->iFightReaction == 2);
    b.SetFightReaction(&a, 0);
    assert(rev.m_item == first && !first->iFightReaction);
    rev.m_item = nullptr;
    assert(!b.GetFactionCombatRelation(&a));
    b.SetFightReaction(&a, 1);
    auto* tail = rev.m_pkNext->m_pkNext->m_item;
    assert(tail->iFightReaction == 1 && tail->pForm == &a && !tail->iReaction);
    rev.m_item = first;
    b.FreeReactionList();
    ValidateFactionReactions();
    assert(changes == 2 && rev.m_item->pForm == &a && !rev.m_item->iReaction && !rev.m_pkNext);
    b.FreeReactionList();
    src.m_item = &hole;
    all.m_item = &c;
}
''']), headers=['include/BSSimpleList.h'])


if __name__ == '__main__':
    run()
