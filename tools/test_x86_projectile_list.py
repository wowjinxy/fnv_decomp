"""Exercise the Win32 projectile phases and removal of borrowed list entries."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_projectile_list import AI, STAGE, LISTS


def run():
    lists, stage = source(LISTS), source(STAGE)
    routines = '\n'.join((
        lists[lists.index('template <class T> BSSimpleList<T>::BSSimpleList()'):
              lists.index('// Initializes m_item from item')],
        lists[lists.index('template <class T> BSSimpleList<T>::BSSimpleList(T& item)'):
              lists.index('// @fnv 0x00905820')],
        *(method(lists, 'template <class T> ' + sig) for sig in (
            'void BSSimpleList<T>::AddHead(', 'void BSSimpleList<T>::AddTail(T&',
            'void BSSimpleList<T>::RemoveHead(', 'void BSSimpleList<T>::RemoveAll(',
            'BSSimpleList<T>::~BSSimpleList(', 'T& BSSimpleList<T>::GetItem(',
            'BSSimpleList<T>* BSSimpleList<T>::GetNext(', 'bool BSSimpleList<T>::IsEmpty(')),
        method(lists, 'template<class T> void RemoveSourceItem('),
        method(lists, 'template<> void BSSimpleList<MobileObject*>::Remove('),
        method(stage, 'bool Projectile::HasProjectileFlag('),
        method(stage, 'void Projectile::ProcessMovement('),
        method(stage, 'bool Projectile::PostProcess('),
        method(source(AI), 'void __fastcall ProcessLists_PostProcessProjectiles('),
    ))
    check('projectile_list', r'''
#include <cassert>
#include "BSSimpleList.h"

static int destroyed;
struct MobileObject {
    virtual ~MobileObject() { ++destroyed; }
    virtual void Update(float) { assert(false); }
};
struct Projectile : MobileObject {
    unsigned iFlags = 0;
    bool HasProjectileFlag(unsigned) const;
    void ProcessMovement(float);
    bool PostProcess(float);
};
struct Probe : Projectile {
    int calls = 0;
    float last = -1;
    void Update(float dt) override { ++calls; last = dt; }
};
struct ProcessLists {
    unsigned char pad[0x70];
    BSSimpleList<MobileObject*> m_kMobileObjectList;
};
''' + routines + r'''
int main() {
    ProcessLists state{};
    auto* self = reinterpret_cast<char*>(&state);
    auto& list = state.m_kMobileObjectList;
    ProcessLists_PostProcessProjectiles(self);
    Probe first, second;
    MobileObject other;
    MobileObject *a = &first, *b = &second, *c = &other;
    first.iFlags = ~0x80u;
    second.iFlags = 0x80;
    first.ProcessMovement(0.25f);
    second.ProcessMovement(0.25f);
    assert(first.calls == 1 && first.last == 0.25f && !second.calls);
    assert(!second.PostProcess(0.5f) && second.calls == 1 && second.last == 0.5f);
    list.AddTail(c);
    list.AddHead(a);
    list.AddTail(b);
    ProcessLists_PostProcessProjectiles(self);
    assert(first.calls == 1 && second.calls == 2 && second.last == 0.0f);
    assert(list.GetItem() == a && list.GetNext()->GetItem() == c);
    assert(list.GetNext()->GetNext()->GetItem() == b);
    list.Remove(c);
    assert(list.GetNext()->GetItem() == b && !list.GetNext()->GetNext());
    list.Remove(a);
    assert(list.GetItem() == b && !list.GetNext());
    list.Remove(a);
    assert(list.GetItem() == b);
    list.Remove(b);
    assert(list.IsEmpty());
    list.AddHead(a);
    list.AddTail(b);
    list.GetItem() = nullptr;
    ProcessLists_PostProcessProjectiles(self);
    assert(second.calls == 3 && !list.IsEmpty());
    list.RemoveAll();
    assert(list.IsEmpty() && destroyed == 0);
}
''')


if __name__ == '__main__':
    run()
