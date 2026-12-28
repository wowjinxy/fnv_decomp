"""Check the callback and piece secondary entries with an instrumented heap."""
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_callback_entries import WORLD, CALLBACK, STEP, PIECE


def cut(s, begin, end):
    start = s.index(begin)
    return s[start:s.index(end, start)]


def run():
    w, c, s, p = map(source, (WORLD, CALLBACK, STEP, PIECE))
    arrays = cut(w, 'template <class T>\n__forceinline void hkArrayBase<T>::_clearAndDeallocate',
                 'template <class T>\n__forceinline void hkArrayBase<T>::removeAt')
    listener = cut(w, 'namespace fnv_00d0b0d0 {', 'struct Item1 {')
    collision = cut(c, 'struct FUN_00d0b1e0\n', 'struct CallbackTarget\n')
    collision += cut(c, 'struct CollisionListener8', 'struct hkMemory\n')
    step = cut(s, 'namespace fnv_00d9ee20 {', 'extern "C" void _ReadWriteBarrier')
    step += cut(s, 'static_assert(sizeof(fnv_00d9ee20::', 'struct NotifyProperties\n')
    piece = cut(p, 'struct FUN_00e60c30_cls {', '// @fnv 0x00e60670')
    piece += p[p.index('static_assert(offsetof(FUN_00e60c30_cls, m_p14)'):]
    check('callback_entries', r'''
#include <cassert>
#include <new>
#include "fnv_win32_step_listener.h"
static int events, buffers[3];
static void* expected;
static unsigned short bytes;
int DAT_010cb1c4, DAT_010cb1e4, DAT_0102e388, DAT_010c6fb0;
struct hkMemoryAllocator {
    void bufFree(void* data, int n) {
        assert(events < 3 && data == &buffers[2-events]);
        assert(n == (events == 0 ? 36 : events == 1 ? 32 : 12));
        ++events;
    }
    void blockFree(void* data, int n) {
        assert(n == bytes && data == expected && events == 3);
        ++events;
    }
};
struct hkMemoryRouter {
    static hkMemoryRouter& getInstance() { static hkMemoryRouter h; return h; }
    hkMemoryAllocator& heap() { static hkMemoryAllocator a; return a; }
};
class hkpWorld;
struct hkReferencedObject { virtual ~hkReferencedObject() {} unsigned short size, refs; };
struct hkpWorldPostSimulationListener { virtual ~hkpWorldPostSimulationListener() {} };
struct hkContainerHeapAllocator {
    hkMemoryAllocator& get(void*) { return hkMemoryRouter::getInstance().heap(); }
};
template<class T> struct hkArrayBase {
    T* m_data;
    int m_iElementCount, m_iCapacityState;
    void _clearAndDeallocate(hkMemoryAllocator&);
};
template<class T, class Allocator = hkContainerHeapAllocator> struct hkArray : hkArrayBase<T> {
    ~hkArray() throw();
    void clearAndDeallocate() { this->_clearAndDeallocate(Allocator().get(this)); }
};
''' + arrays + listener + collision + step + piece + r'''
void fnv_00d0b0d0::hkD0B0::ListenerD0B0::postSimulationCallback(hkpWorld*) { assert(false); }
template<class A> void fill(A& a, int i) {
    a.m_data = reinterpret_cast<decltype(a.m_data)>(&buffers[i]);
    a.m_iElementCount = 1;
    a.m_iCapacityState = 0x40000000 | (i+1);
}
int main() {
    for (unsigned flags = 0; flags < 4; ++flags) {
        {
            fnv_00d0b0d0::FUN_00d0b0d0 borrowed;
            fill(borrowed.m_kFirst,0);
            fill(borrowed.m_kSecond,1);
            fill(borrowed.m_kThird,2);
            borrowed.m_kThird.m_iCapacityState |= 0x80000000u;
            events = 1; // expect the second and first buffers only
        }
        assert(events == 3);
        for (int kind = 0; kind < 3; ++kind) {
            alignas(16) unsigned char buf[96] = {};
            expected = buf;
            events = 0;
            bytes = 0xf123;
            auto* listener = new (buf + (kind == 0 ? 0 : 20)) fnv_00d0b0d0::FUN_00d0b0d0;
            listener->m_kListener.size = bytes;
            fill(listener->m_kFirst,0);
            fill(listener->m_kSecond,1);
            fill(listener->m_kThird,2);
            if (kind == 0) {
                assert(reinterpret_cast<StepListenerEntry*>(buf+8)->Destroy(flags) == expected);
            } else {
                auto* owner = new (buf) FUN_00d0b1e0;
                owner->unk04 = bytes;
                if (kind == 1)
                    assert(reinterpret_cast<CollisionListener8*>(buf+8)->Destroy(flags) == expected);
                else
                    assert(reinterpret_cast<CollisionListener12*>(buf+12)->Destroy(flags) == expected);
                assert(owner->unk0c == &DAT_010cb1c4 && owner->unk08 == &DAT_010cb1e4);
                assert(owner->unk00 == &DAT_0102e388);
            }
            assert(events == 3 + (flags & 1));
        }
        FUN_00e60c30_cls shape{};
        expected = &shape;
        shape.m_uSize = bytes;
        events = 3;
        auto* secondary = reinterpret_cast<unsigned char*>(&shape) + 0x14;
        assert(reinterpret_cast<ConvexPieceEntry*>(secondary)->Destroy(flags) == expected);
        assert(events == 3 + (flags & 1) && shape.m_p14 == &DAT_010c6fb0);
    }
}
''')


if __name__ == '__main__':
    run()
