"""Win32 reference counts and guarded disposal in the compiled source overlay."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_refcount_calls import STAGE


def run():
    refs = source(STAGE + '009e0000_o2.cpp')
    smart = source(STAGE + '00c60000_od_ob1_variant.cpp')
    entries = source(STAGE + '00c80000_o2.cpp')
    strings = source(STAGE + '00e80000_o2.cpp')
    heap = source(STAGE + '00c40000_od.cpp')
    save = source('src/fallout_shared/tessaveloadgame.cpp')
    array = source(STAGE + '00c40000_od_ob1_variant.cpp')

    def through(unit, start, signature):
        i = unit.index(start)
        return unit[i:unit.index(signature, i)] + method(unit[i:], signature)

    code = '\n'.join([
        '#include <cassert>\n#include <cstdlib>\n#include "fnv_x64.h"',
        method(refs, 'long __stdcall Object_UpdateFields_009fa040('),
        method(refs, 'long __stdcall Object_ForwardCall_009fa180('),
        method(refs, 'long __stdcall Runtime_UpdateState_009fa5d0('),
        method(refs, 'int __stdcall Object_UpdateState_009fa5f0('),
        smart[smart.index('class S00c62f40_RefObject'):smart.index('class S00c62f40_Array')],
        through(entries, 'struct DecCountProvider', 'void FUN_00c8b2b0_cls::InvokeCallbacksOnEntries()'),
        'char* DAT_0109b220 = nullptr;',
        through(strings, 'class FUN_00e8e330_cls {', 'void FUN_00e8e330_cls::NiTSet_'),
        r'''
// Observe disposal order and guard bits without invoking unrelated game state.
void* events[12];
unsigned used;
namespace FnvMemory { void Free(void* ptr) { events[used++] = ptr; } }
#include "fnv_win32_thread_interface.h"
static void ObserveTlsFree(unsigned long slot) { events[used++] = reinterpret_cast<void*>(slot); }
#define TlsFree ObserveTlsFree
namespace FnvTaskQueue {
struct Worker { void Drain() { events[used++] = this; } };
}
struct FUN_00c42b40_cls {
    void StepUntilStateIsZero() { events[used++] = this; }
};
''',
        through(save, 'struct FUN_00c3e3f0_cls', 'FUN_00c3e3f0_cls* FUN_00c3e3f0_cls::'),
        method(heap, 'void FnvThreadInterface::Manager::DestroyTaskEntries()'),
        through(array, 'inline int S00c420d0_One()', 'void S00c420d0_cls::ProcessEntries_00c420d0()'),
        method(array, 'static inline void FreeShapeArray(void* memory)'),
    ])
    check('refcount_calls', code + r'''
void FUN_00c3e3f0_cls::FUN_00c3db60() { events[used++] = this; }
void FUN_00e8e330_cls::NiTSet_NiFixedString_NiTNewInterface_NiFixedString_Realloc(unsigned) { abort(); }
unsigned finalReleases;
void S00c62f40_RefObject::vf00() { abort(); }
void S00c62f40_RefObject::vf04() { assert(m_uiRefCount == 0); ++finalReleases; }
void DecCountProvider::Slot00() { abort(); }
int DecCountProvider::GetCount() { return 4; }

int main() {
    int counters[19]{};
    char* base = reinterpret_cast<char*>(counters);
    assert(Object_ForwardCall_009fa180(base) == 1 && counters[4] == 1);
    assert(Object_UpdateFields_009fa040(base) == 1 && counters[5] == 1);
    counters[17] = 9;
    assert(Runtime_UpdateState_009fa5d0(base) == 10);
    assert(Object_UpdateState_009fa5f0(counters) == 9);
    assert(counters[17] == 9 && !counters[16] && !counters[18]);

    S00c62f40_RefObject ref{};
    { S00c62f40_Pointer one(&ref);
      { S00c62f40_Pointer two(&ref); assert(ref.m_uiRefCount == 2); }
      assert(!finalReleases && ref.m_uiRefCount == 1); }
    assert(finalReleases == 1);
    DecTarget target{77, 5};
    DecItem item{0, 0, &target}, nullItem{};
    DecEntry entries[4]{{&item}, {}, {&nullItem}, {&item}};
    DecOwner owner{};
    owner.m_18 = entries;
    FUN_00c8b2b0_cls list{0, 0, &owner};
    list.InvokeCallbacksOnEntries();
    assert(target.unk00 == 77 && target.unk04 == 7);

    struct String { long refs, length; char value[4]; };
    String a{2,1,"A"}, b{3,1,"B"};
    char* values[]{a.value, b.value, nullptr, b.value};
    FUN_00e8e330_cls set{values, 4, 0};
    char* next = b.value;
    set.NiTSet_NiFixedString_NiTNewInterface_NiFixedString_Add(&next);
    assert(a.refs==1 && b.refs==4 && values[0]==next);
    set.NiTSet_NiFixedString_NiTNewInterface_NiFixedString_Add(&next);
    assert(b.refs==4);
    set.NiTSet_NiFixedString_NiTNewInterface_NiFixedString_Add(&next);
    next = nullptr;
    set.NiTSet_NiFixedString_NiTNewInterface_NiFixedString_Add(&next);
    assert(b.refs==4 && !values[3] && a.length==1 && b.length==1);

    FUN_00c3e3f0_cls obj;
    obj.FUN_00c3e3f0(2);
    assert(used==1 && events[0]==&obj);
    obj.FUN_00c3e3f0(1);
    assert(used==3 && events[1]==&obj && events[2]==&obj);
    FnvTaskQueue::Worker data;
    FnvThreadInterface::Entry items[]{{}, {17,&data}};
    FnvThreadInterface::Manager foo{2,33,items,0};
    foo.DestroyTaskEntries();
    assert(used==7 && events[3]==&data && events[4]==&data && events[5]==items && events[6]==(void*)33);
    S00c420d0_Item value;
    S00c420d0_Pair pairs[]{{29,&value},{}};
    S00c420d0_cls other{2,75,pairs};
    other.ProcessEntries_00c420d0();
    assert(used==11 && events[7]==&value && events[8]==&value && events[9]==pairs && events[10]==(void*)75);
    FreeShapeArray(values);
    assert(used==12 && events[11]==values);
}
''')


if __name__ == '__main__':
    run()
