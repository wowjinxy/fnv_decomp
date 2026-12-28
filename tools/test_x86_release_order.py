"""Probe Win32 portal unwind, reassignment and renderer releases."""
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_refcount_calls import STAGE


def run():
    portal = source('src/fallout_shared/bgsprimitive_ob1_variant.cpp')
    renderer = source(STAGE + '00e80000_o2.cpp')
    movie = source(STAGE + '00ec0000_od_ob1_variant.cpp')
    code = '\n'.join([
        '#include <cassert>\n#include <cstdlib>\n#include "fnv_x64.h"\n#include "fnv_native_nirefobject.inl"',
        portal[portal.index('struct NodePointer\n'):portal.index('class FUN_00c4f8e0 :')],
        renderer[renderer.index('namespace fnv_00e88b00 {'):renderer.index('}  // namespace fnv_00e88b00')],
        r'''
int DAT_010ef60c, DAT_0101dce4;
unsigned step;
FUN_00e88b00_Class* owner;
S_00e88b00_Object* replacement;
void S_00e88b00_Object::FUN_00e88b00_v0() { abort(); }
void S_00e88b00_Object::FUN_00e88b00_v1() { abort(); }
struct Counter : S_00e88b00_Object {
    long count = 1;
    unsigned order;
    void FUN_00e88b00_v1() override { assert(count == 0 && ++step == order); }
};
void __stdcall releaseFast(void* fast) {
    assert(fast == owner->unk10f8 && !owner->unk74 && !owner->unk10fc && ++step == 2);
}
void S_00e88b00_F8::ReleaseGlobalSlot() {
    assert(this == &owner->unkf8 && !owner->unk10f8 && ++step == 4);
    owner->unk74 = replacement;
}
}
// Observe final dispatch without deleting stack objects.
void NiMemObject::operator delete(void*, size_t) { abort(); }
struct Target final : NiRefObject {
    unsigned releases = 0;
    NodePointer* observed = nullptr;
    void DeleteThis() override {
        assert(!m_uiRefCount && (!observed || observed->object == this));
        ++releases;
    }
};
void ReleaseSemaphore(void*, long, long*);
''',
        movie[movie.index('struct MovieSemaphore\n'):movie.index('extern __declspec(thread) int g_tlsAllocTag;', movie.index('struct MovieSemaphore\n'))],
        'struct Movie { int vptr;',
        movie[movie.index('    int unk04;', movie.index('struct MoviePlayerA\n')):movie.index('// @fnv 0x00ec2760')],
    ])
    check('release_order', code + r'''
Movie movie{};
void ReleaseSemaphore(void* handle, long increment, long* old) {
    assert(handle == &movie && increment == 1 && !old && !movie.unk3c && movie.semaphore30.signals == 9);
}

int main() {
    assert(!NiRefObject::ms_lObjectCount);
    {
        Target x, y;
        NodePointer ptr(&x);
        x.observed = y.observed = &ptr;
        ptr = &x;
        assert(x.GetRefCount() == 1 && !x.releases);
        ptr = &y;
        assert(x.releases == 1 && !x.GetRefCount() && y.GetRefCount() == 1);
        ptr = nullptr;
        assert(y.releases == 1 && !ptr.object);
        x.observed = nullptr;
        try {
            NodePointer outer(&x);
            { NodePointer inner(&x); assert(x.GetRefCount() == 2); }
            assert(x.GetRefCount() == 1);
            throw 1;
        } catch (int) {}
        assert(x.releases == 2 && !x.GetRefCount());
    }
    assert(!NiRefObject::ms_lObjectCount);

    using namespace fnv_00e88b00;
    FUN_00e88b00_Class state{};
    owner = &state;
    Counter a, b, c;
    a.order = 1;
    b.order = 3;
    c.order = 5;
    state.unk74 = &a;
    state.unk100.unk10f0 = &b;
    replacement = &c;
    S_00e88b00_FastVtable methods{nullptr, nullptr, releaseFast};
    S_00e88b00_FastObject fast{&methods};
    state.unk10f8 = &fast;
    state.unk10fc = 7;
    NiRefObject::ms_lObjectCount = 13;
    state.UpdateFields_00e88b00();
    assert(NiRefObject::ms_lObjectCount == 12 && step == 5 && state.m_vptr == &DAT_0101dce4);

    static_assert(offsetof(Movie, semaphore30) == 0x30 && offsetof(Movie, unk3c) == 0x3c);
    movie.semaphore30 = {9, &movie};
    movie.MoviePlayer_SignalBinkOpen();
    assert(movie.semaphore30.signals == 10 && movie.unk3c);
}
''')


if __name__ == '__main__':
    run()
