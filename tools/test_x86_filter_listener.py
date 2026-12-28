"""Win32 attached filter/disabled entity cleanup at all five secondary entries."""
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_curve_owners import definition
from x86_filter_delete import STAGING, DISABLED, CONSTRAINED


def run():
    stage, disable, constrained = map(source, (STAGING, DISABLED, CONSTRAINED))
    check('filter_listeners', r'''
#include <cassert>
#include <new>
#include "fnv_win32_filter_delete.h"
#include "hkSmallArray.h"
#include "hkArrayBase.h"
#include "hkpEntityListener.h"
using namespace FnvFilter;
int DAT_010e7874, DAT_010e7868, DAT_010e7854, DAT_010e7848, DAT_010e783c, DAT_010e781c;
int DAT_010cb1e4, DAT_010c3b8c, DAT_010c3bac, DAT_010c3b98, DAT_010c3b80, DAT_0102e388;
static int releases, removes, frees, buffers;
static void *base, *array;
static bool borrowed;
static Constrained* constrained;
class hkReferencedObject {
public:
    void removeReference() const {
        assert(this==constrained->reference && !releases && !frees);
        assert(constrained->listener==&DAT_010e781c && constrained->primary==&DAT_010e7874);
        ++releases;
    }
};
class hkpEntity {
public:
    hkSmallArray<hkpEntityListener*> listeners;
    auto& getEntityListeners() {return listeners;}
    void removeEntityListener_00c9c670(void* p) {
        assert(p==static_cast<char*>(base)+0x30 && !frees && !buffers);
        int i=listeners.indexOf(static_cast<hkpEntityListener*>(p));
        assert(i>=0);
        listeners[i]=nullptr;
        ++removes;
    }
};
void hkpEntityListener::EntityAddedCallback(hkpEntity*) {assert(false);}
void hkpEntityListener::EntityRemovedCallback(hkpEntity*) {assert(false);}
void hkpEntityListener::EntityShapeSetCallback(hkpEntity*) {assert(false);}
void hkpEntityListener::entitySetMotionTypeCallback(hkpEntity*) {assert(false);}
void hkpEntityListener::EntityDeletionCallback(hkpEntity*) {assert(false);}
namespace FnvFilter {
struct Router {
    Router& heap() {return *this;}
    void blockFree(void* p,int size) {
        assert(p==base && size==0xf321 && !frees);
        if (constrained) {
            assert(releases==int(constrained->reference!=nullptr));
            assert(constrained->listener==&DAT_010cb1e4 && constrained->primary==&DAT_0102e388);
        } else assert(removes==1 && buffers==!borrowed);
        ++frees;
    }
    void bufFree(void* p,int size) {
        assert(!borrowed && !frees && !buffers && removes==1 && p==array && size==28);
        ++buffers;
    }
};
Router* hkMemoryRouter_getInstance() { static Router r; return &r; }
}
''' + stage[stage.index('struct CBase0 {'):stage.index('struct Ref { void FUN_00c90510(); };')]
    + '\n'.join([definition(stage, 'void FnvFilter::Constrained::destruct()'),
                 definition(disable, 'FnvFilter::Disabled* FnvFilter::Disabled::destroy('),
                 definition(constrained, 'FnvFilter::Constrained* FnvFilter::Constrained::destroy(')]) + r'''
template<size_t off, class T> void invoke(unsigned flags) {
    auto* p=reinterpret_cast<Entry<T,off>*>(static_cast<char*>(base)+off);
    assert(p->destroy(flags)==base && frees==(flags&1));
}
template<size_t off> void exercise() {
    for(unsigned f=0; f<4; ++f) {
        for (int b=0;b<=1;++b) {
            releases=frees=removes=buffers=0;
            Constrained c{};
            base=constrained=&c;
            c.size=0xf321;
            hkReferencedObject obj;
            c.reference=b ? &obj : nullptr;
            invoke<off,Constrained>(f);
            assert(releases==b && c.primary==&DAT_0102e388);
            frees=0;
            constrained=nullptr;
            borrowed=b;
            alignas(16) char storage[sizeof(FUN_00e46900)];
            auto* owner=new(storage) FUN_00e46900{};
            base=owner;
            owner->m_ref=0x1234f321;
            hkpEntity a{}, other{};
            hkpEntityListener guard;
            hkpEntityListener* listeners[]={&guard,owner};
            a.listeners.m_data=listeners;
            a.listeners.m_size=2;
            hkpEntity* targets[7]={&a,&other,&a};
            array=targets;
            auto& data=owner->m_kActorEntries;
            data.m_data=targets;
            data.m_iElementCount=3;
            data.m_iCapacityState=(b ? 0x80000000u : 0x40000000u)|7;
            invoke<off,Disabled>(f);
            assert(!listeners[1] && listeners[0]==&guard && removes==1 && buffers==!b);
        }
    }
}
int main() {
    exercise<8>(); exercise<12>(); exercise<16>(); exercise<20>(); exercise<48>();
}
''')


if __name__ == '__main__':
    run()
