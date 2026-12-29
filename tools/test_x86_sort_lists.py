"""Exercise Win32 list operations and the production class/race sort with fixed names."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check


def run():
    lists = source('src/bscore/bssimplelist.cpp')
    handler = source('src/fallout_shared/tesdatahandler.cpp')
    start = 'template <class T> BSSimpleList<T>::BSSimpleList()'
    ctor = lists[lists.index(start):lists.index('{}', lists.index(start)) + 2]
    methods = [method(lists, 'template <class T> ' + signature) for signature in (
        'T& BSSimpleList<T>::GetItem(', 'BSSimpleList<T>* BSSimpleList<T>::GetNext(',
        'BSSimpleList<T>::~BSSimpleList(', 'void BSSimpleList<T>::RemoveAll(')]
    for kind in ('TESClass', 'TESRace', 'BGSNote'):
        methods.append(method(lists, f'template <> unsigned int BSSimpleList<{kind}*>::ItemsInList('))
        if kind != 'BGSNote':
            methods.append(method(lists, f'template <> void BSSimpleList<{kind}*>::SetItem('))
    check('sort_lists', r'''
#include <cassert>
#include <mbstring.h>
#include "BSSimpleList.h"
class TESClass { public: const char* name; const char* GetFullName() { return name; } };
class TESRace { public: const char* name; const char* GetFullName() { return name; } };
class BGSNote {};
''' + ctor + '\n' + '\n'.join(methods) + r'''
struct TESDataHandler {
    BSSimpleList<TESClass*> classes;
    BSSimpleList<TESRace*> races;
    auto* GetTESClassList() { return &classes; }
    auto* GetTESRaceList() { return &races; }
    void MarkGameSettingsLoaded();
};
''' + method(handler, 'void TESDataHandler::MarkGameSettingsLoaded()') + r'''
template<class T> void populate(BSSimpleList<T*>& list, T* items) {
    assert(list.ItemsInList() == 0);
    list.SetItem(items);
    auto* gap = list.m_pkNext = new BSSimpleList<T*>;
    auto* last = gap->m_pkNext = new BSSimpleList<T*>;
    last->SetItem(items + 2);
    list.SetItem(nullptr);
    assert(list.GetNext() == gap && list.GetItem() == items && list.ItemsInList() == 2);
    gap->SetItem(items + 1);
    assert(list.ItemsInList() == 3);
}
template<class T> void order(BSSimpleList<T*>& list, T* a, T* b, T* c) {
    assert(list.GetItem() == a && list.GetNext()->GetItem() == b);
    assert(list.GetNext()->GetNext()->GetItem() == c && list.ItemsInList() == 3);
}
int main() {
    TESClass classes[] = {{"Zulu"}, {"alpha"}, {"ALPHA"}};
    TESRace races[] = {{"g"}, {"d"}, {"a"}};
    TESDataHandler handler;
    handler.MarkGameSettingsLoaded();
    populate(handler.classes, classes);
    populate(handler.races, races);
    for (int pass = 0; pass < 2; ++pass) {
        handler.MarkGameSettingsLoaded();
        order(handler.classes, classes+1, classes+2, classes);
        order(handler.races, races+2, races+1, races);
    }
    BGSNote note;
    BSSimpleList<BGSNote*> notes;
    notes.m_pkNext = new BSSimpleList<BGSNote*>;
    notes.m_pkNext->m_item = &note;
    assert(notes.ItemsInList() == 1 && !notes.m_item);
}
''', headers=['include/BSSimpleList.h'])


if __name__ == '__main__':
    run()
