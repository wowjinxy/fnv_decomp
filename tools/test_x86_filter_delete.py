"""Win32 filter entry pointers, destruction stores and router release."""
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_curve_owners import definition
from x86_filter_delete import GROUP, CLASS, WORLD, NULL


def run():
    group, primary, world, null = map(source, (GROUP, CLASS, WORLD, NULL))
    check('filter_delete', r'''
#include <cassert>
#include "fnv_win32_filter_delete.h"
int DAT_010c3b8c, DAT_010c3bac, DAT_010c3b98, DAT_010c3b80, DAT_0102e388;
using namespace FnvFilter;
static Prefix* expected;
static unsigned calls;
static void verify(Prefix* p) {
    assert(p==expected && p->size==0xf135 && p->references==-5);
    assert(p->ray==&DAT_010c3b8c && p->rayCollection==&DAT_010c3bac);
    assert(p->collection==&DAT_010c3b98 && p->collidable==&DAT_010c3b80);
    assert(p->primary==&DAT_0102e388);
}
namespace FnvFilter {
struct Router {
    Router& heap() {return *this;}
    void blockFree(void* p,int size) {
        assert(p==expected && size==0xf135 && !calls);
        verify(expected);
        ++calls;
    }
};
Router* hkMemoryRouter_getInstance() {static Router r; return &r;}
}
''' + '\n'.join([definition(group, 'void FnvFilter::Group::InitGroupFilterPointers()'),
                definition(primary, 'FnvFilter::Group* FnvFilter::Group::destroy('),
                definition(null, 'void FnvFilter::Null::destruct()'),
                definition(world, 'FnvFilter::Null* FnvFilter::Null::destroy(')]) + r'''
template<class T, size_t offset> void exercise() {
    for (unsigned f=0; f<=3; ++f) {
        struct { int before; T owner; int after; } sample{42,{},91};
        auto* p=&sample.owner;
        p->size=0xf135;
        p->references=-5;
        expected=p;
        calls=0;
        auto* interior=reinterpret_cast<unsigned char*>(p)+offset;
        auto* result=reinterpret_cast<Entry<T,offset>*>(interior)->destroy(f);
        assert(result==p && calls==(f&1));
        verify(p);
        assert(sample.before==42 && sample.after==91);
    }
}
template<class T> void test() {
    exercise<T,8>(); exercise<T,12>(); exercise<T,16>(); exercise<T,20>();
}
int main() { test<Group>(); test<Null>(); }
''')


if __name__ == '__main__':
    run()
