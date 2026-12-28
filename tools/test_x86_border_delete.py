"""Win32 broad-phase border entry, six releases and two distinct heap paths."""
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_filter_delete import BORDER


def run():
    text=source(BORDER)
    check('border_delete', r'''
#include <cassert>
#include "fnv_win32_filter_delete.h"
struct hkReferencedObject { int index; void removeReference(); };
struct Router {
    Router& heap() {return *this;}
    void blockFree(void*,int);
    void bufFree(void*,int);
};
Router& hkMemoryRouter_getInstance() {static Router r; return r;}
''' + text[text.index('namespace fnv_00d0bb20 {'):text.index('// @fnv 0x00d0b520')]
    + text[text.index('// D0BBF0 calls D0BB20'):] + r'''
namespace fnv_00d0bb20 {
int DAT_010cd3c4, DAT_010cd3b4, DAT_010cd3a4, DAT_010cd394;
int DAT_010ccf7c, DAT_010c925c, DAT_010cb1c4, DAT_0102e388;
}
using namespace fnv_00d0bb20;
static FUN_00d0bb20_cls* owner;
static int values[8], frees, arrays, count;
static bool borrowed;
void hkReferencedObject::removeReference() {
    assert(owner->m_entries[index]==this && !frees && !arrays);
    for(int i=0;i<index;++i) assert(!owner->m_entries[i]);
    ++count;
}
void Router::bufFree(void* p,int n) {
    assert(!arrays && !frees && !borrowed && p==values && n==32);
    assert(!owner->m_iArrayLength && count==5);
    ++arrays;
}
void Router::blockFree(void* p,int n) {
    assert(p==owner && n==0x8151 && !frees && arrays==!borrowed);
    assert(!owner->m_pData && owner->m_uCapBits==0x80000000u && count==5);
    assert(owner->m_vptr00==(int)&DAT_0102e388);
    ++frees;
}
template<unsigned off> void exercise() {
    for (int b=0;b<=1;++b) for(unsigned f=0;f<4;++f) {
        FUN_00d0bb20_cls obj{};
        hkReferencedObject refs[6]{};
        for (int i=0;i<6;++i) {
            refs[i].index=i;
            if (i!=2) obj.m_entries[i]=&refs[i];
        }
        owner=&obj;
        borrowed=b;
        count=frees=arrays=0;
        obj.m_pData=values;
        obj.m_iArrayLength=4;
        obj.m_uCapBits=(b?0x80000000u:0x40000000u)|8;
        obj.size=0x8151;
        auto* entry=reinterpret_cast<FnvFilter::Entry<FUN_00d0bb20_cls,off>*>(reinterpret_cast<char*>(owner)+off);
        assert(entry->destroy(f)==owner && frees==(f&1) && arrays==!b);
        assert(count==5 && !obj.m_pData && !obj.m_iArrayLength && obj.m_uCapBits==0x80000000u);
        for (auto* p:obj.m_entries) assert(!p);
    }
}
int main() { exercise<8>(); exercise<12>(); exercise<16>(); }
''')


if __name__ == '__main__':
    run()
