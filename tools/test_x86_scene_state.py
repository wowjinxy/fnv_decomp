"""Win32 00A89AB0/00A89960/00A89810/00A89890 with observable property releases."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_scene_state import AV, NODE, GEOMETRY, COPY, TEARDOWN, MORPH, STRINGS


def run():
    av, node, geometry, copy = map(source, (AV, NODE, GEOMETRY, COPY))
    assert 'NiNode_UpdatePropertiesUpward(m_pkParent, 0, ps);' in av
    assert 'NiNode_UpdatePropertiesUpward(pkParent, 0, pkParentState);' in node
    assert 'if (pThis->GetHasPropertyController())' in node
    assert 'CopyScreenPropertyState(static_cast<NiPropertyState*>(p), nullptr, *pkParentState)' in av
    assert 'NiPropertyState m_sub9c;' in source(TEARDOWN)
    assert 'return g_memoryManager.Allocate(uiSize);' in source(MORPH)
    assert 'return ::g_memoryManager.Allocate(uiSize);' in source(STRINGS)
    reset = av[av.index('struct WorkerProperty\n'):av.index('}  // namespace fnv_00a89960')]
    check('scene_state', '\n'.join((
        FIXTURE,
        'namespace fnv_00a89960 {',
        reset,
        DEFAULTS,
        '}',
        method(geometry, 'NiPropertyState::NiPropertyState() throw()'),
        method(copy, 'NiPropertyState* __fastcall CopyScreenPropertyState('),
        method(node, 'void NiPropertyState::NiPropertyState_dtor()'),
        TEST,
    )))


FIXTURE = r'''
#include "fnv_x64.h"
#include "NiPropertyState.h"
#include <cassert>
#include <cstring>
#include <new>
static_assert(sizeof(NiPropertyState) == 0x1c);

// Observe the real routines through the first two property slots only.
int order[16], calls;
struct NiProperty {
    virtual void unused() { assert(false); }
    virtual void DeleteThis() {
        assert(m_uiRefCount == 0 && calls < 16);
        if (watch) assert(*watch == this);
        order[calls++] = id;
        if (restore) *restore = replacement;
    }
    unsigned m_uiRefCount = 0;
    int id = -1;
    NiProperty **watch = nullptr, **restore = nullptr;
    NiProperty* replacement = nullptr;
};
static_assert(offsetof(NiProperty, m_uiRefCount) == 4);
'''

DEFAULTS = r'''
WorkerProperty *DAT_011f4410, *DAT_011f5d28, *DAT_011f4a64;
WorkerProperty *DAT_011f5ae8, *DAT_011f4a14, *DAT_011f49ac;
'''

TEST = r'''
int main() {
    using namespace fnv_00a89960;
    WorkerProperty** defaults[] = {&DAT_011f4410, &DAT_011f5d28, &DAT_011f4a64,
                                    &DAT_011f5ae8, &DAT_011f4a14, &DAT_011f49ac};
    NiProperty props[8];
    for (int i=0; i<8; ++i) props[i].id = i;
    for (int i=0; i<6; ++i)
        *defaults[i] = reinterpret_cast<WorkerProperty*>(&props[i]);
    struct Guarded {
        unsigned before;
        alignas(NiPropertyState) unsigned char bytes[sizeof(NiPropertyState)];
        unsigned after;
    } g;
    memset(&g, 0xa5, sizeof(g));
    auto& state = *::new (g.bytes) NiPropertyState;
    assert(!state.m_aspProps[6]);
    state.m_aspProps[6] = &props[6];
    props[6].m_uiRefCount = 1;
    ResetSceneProperties(state);
    for (int i=0; i<7; ++i)
        assert(state.m_aspProps[i] == &props[i] && props[i].m_uiRefCount == 1);

    for (auto p : defaults) *p = nullptr;
    NiPropertyState other;
    assert(CopyScreenPropertyState(&other, nullptr, state) == &other);
    for (int i=0; i<7; ++i)
        assert(other.m_aspProps[i] == &props[i] && props[i].m_uiRefCount == 2);
    other.NiPropertyState_dtor();
    for (int i=0; i<7; ++i) {
        assert(!other.m_aspProps[i] && props[i].m_uiRefCount == 1);
        props[i].watch = &state.m_aspProps[i];
    }
    assert(calls == 0);
    // A callback repopulates an earlier slot. Only the reverse pass sees it.
    props[6].restore = props[7].watch = &state.m_aspProps[0];
    props[6].replacement = &props[7];
    props[7].m_uiRefCount = 1;
    state.NiPropertyState_dtor();
    assert(calls == 8);
    for (int i=0; i<8; ++i) assert(order[i] == i && !props[i].m_uiRefCount);
    assert(g.before == 0xa5a5a5a5 && g.after == g.before);
}
'''

if __name__ == '__main__':
    run()
