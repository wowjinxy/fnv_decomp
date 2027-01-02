"""Win32 00A89AB0/00A89960/00A89810/00A89890 with observable property releases."""
from test_x86_actor_stop import method, source
from build_x64 import ROOT
from test_x86_pair_map import check
from x86_scene_state import AV, NODE, GEOMETRY, COPY, TEARDOWN, MORPH, STRINGS
from x86_scene_defaults import (ALPHA, CULLING, SHADE, STENCIL, MATERIAL, TEXTURE,
                                CACHE, SHUTDOWN, SHADER, CONSOLE, GLOBALS, RTTI, owner)


def run():
    av, node, geometry, copy = map(source, (AV, NODE, GEOMETRY, COPY))
    assert 'NiNode_UpdatePropertiesUpward(m_pkParent, 0, ps);' in av
    assert 'NiNode_UpdatePropertiesUpward(pkParent, 0, pkParentState);' in node
    assert 'if (pThis->GetHasPropertyController())' in node
    assert 'CopyScreenPropertyState(static_cast<NiPropertyState*>(p), nullptr, *pkParentState)' in av
    assert 'FUN_00a80580_cls' not in source(TEARDOWN)
    assert 'NiPropertyState_dtor();' in method(geometry, 'NiGeometry::PropertySlots::~PropertySlots()')
    assert 'return g_memoryManager.Allocate(uiSize);' in source(MORPH)
    assert 'return ::g_memoryManager.Allocate(uiSize);' in source(STRINGS)
    reset = method(av, 'void __fastcall ResetSceneProperties(')
    defaults = []
    for path, name in ((ALPHA, 'alpha'), (CULLING, 'culling'), (SHADE, 'shade'), (STENCIL, 'stencil'),
                       (MATERIAL, 'material'), (TEXTURE, 'texture')):
        text = source(path)
        if path == TEXTURE:
            text += source(SHUTDOWN)
        assert owner(name) in text and text.count(f'fnv_scene::{name}.Set(') == 2
        assert 'g_011f5d20.cullingProperty' not in text
        defaults.append(owner(name))
    assert 'UpdateShaderMaterialCache(fnv_scene::material.value)' in source(SHADER)
    assert 'properties->SetSlot(fnv_scene::texture.value)' in source(CONSOLE)
    assert source(CONSOLE).count('properties->SetSlot(') == 5
    cache = source(CACHE)
    culling = source(CULLING)
    globals_cpp = source(GLOBALS)
    assert 'g_011f5d20(' not in globals_cpp and 'g_pcA8F690Name' not in culling
    viewer = (ROOT / 'tools/x64/fnv_win32_culling_property.inl').read_text(encoding='latin1')
    assert '#include "fnv_win32_culling_property.inl"' in culling
    assert 'NiViewerStrings_NiGetViewerString_Title(g_cullingPropertyRTTI.m_pcName)' in viewer
    desc = next(s for s in globals_cpp.splitlines() if s.startswith('const NiRTTI g_cullingPropertyRTTI('))
    check('scene_state', '\n'.join((
        FIXTURE,
        '#include "fnv_native_nirtti.inl"',
        'const NiRTTI NiProperty::ms_RTTI("NiProperty", nullptr);',
        RTTI, desc,
        method(culling, 'const NiRTTI* __cdecl NiCullingProperty_GetRTTI()'),
        *defaults,
        method(source(SHADE), 'void NiShadeProperty__SDMShutdown()'),
        method(av, 'void NiPropertyState::SetSlot('),
        'namespace fnv_00a89960 {',
        reset,
        '}',
        method(cache, 'struct FUN_00e940a0_Class {') + ';',
        method(cache, 'void __thiscall FUN_00e940a0_Class::ReleaseGlobalSlot()'),
        method(geometry, 'NiPropertyState::NiPropertyState() throw()'),
        method(copy, 'NiPropertyState* __fastcall CopyScreenPropertyState('),
        method(node, 'void NiPropertyState::NiPropertyState_dtor()'),
        TEST,
    )), headers=('include/NiPropertyState.h',))


FIXTURE = r'''
#include "fnv_x64.h"
#include "NiPropertyState.h"
#include "NiRTTI.h"
#include <cassert>
#include <cstring>
#include <new>
static_assert(sizeof(NiPropertyState) == 0x1c);

// Observe the real routines through the first two property slots only.
int order[16], calls;
struct NiProperty {
    static const NiRTTI ms_RTTI;
    virtual void unused() { assert(false); }
    virtual void DeleteThis() {
        assert(m_uiRefCount == 0 && calls < 16);
        if (watch) assert(*watch == this);
        order[calls++] = id;
        if (restore) *restore = replacement;
    }
    unsigned m_uiRefCount = 0;
    int type = 0, reads = 0;
    virtual int GetType() { ++reads; return type; }
    int id = -1;
    NiProperty **watch = nullptr, **restore = nullptr;
    NiProperty* replacement = nullptr;
};
static_assert(offsetof(NiProperty, m_uiRefCount) == 4);

struct NiMaterialProperty : NiProperty {
    void* m_pvRendererData = nullptr;
};
static NiMaterialProperty* observed;
static unsigned char buffer[0x48];
static int releases;
struct NiMemObject {
    static void operator delete(void* p, size_t n) {
        assert(n == 0x48 && p == buffer && !observed->m_pvRendererData);
        ++releases;
    }
};
'''

TEST = r'''
int main() {
    auto* type = NiCullingProperty_GetRTTI();
    assert(type == &g_cullingPropertyRTTI && type->m_pkBaseRTTI == &NiProperty::ms_RTTI);
    assert(!strcmp(type->m_pcName, "NiCullingProperty"));
    using namespace fnv_00a89960;
    using namespace fnv_scene;
    DefaultProperty* defaults[] = {&alpha, &culling, &material, &shade, &stencil, &texture};
    NiProperty props[8];
    for (int i=0; i<8; ++i) props[i].id = i;
    for (int i=0; i<6; ++i) {
        assert(!defaults[i]->value);
        defaults[i]->Set(&props[i]);
        defaults[i]->Set(&props[i]);
        assert(props[i].m_uiRefCount == 1);
    }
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
    for (auto slot : defaults) {
        assert(slot->value->m_uiRefCount == 2);
        if (slot == &shade) {
            NiShadeProperty__SDMShutdown();
            NiShadeProperty__SDMShutdown();
            assert(!shade.value);
            continue;
        }
        slot->Set(nullptr);
        slot->Set(nullptr);
    }
    for (int i=0; i<7; ++i)
        assert(state.m_aspProps[i] == &props[i] && props[i].m_uiRefCount == 1);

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
    NiProperty old, fresh;
    old.id = 8;
    fresh.id = 9;
    {
        DefaultProperty remaining;
        old.watch = fresh.watch = &remaining.value;
        remaining.Set(&old);
        remaining.Set(&fresh);
        assert(calls == 9 && order[8] == 8 && fresh.m_uiRefCount == 1);
    }
    assert(calls == 10 && order[9] == 9 && fresh.m_uiRefCount == 0);
    NiProperty last;
    last.watch = &shade.value;
    shade.Set(&last);
    NiShadeProperty__SDMShutdown();
    NiShadeProperty__SDMShutdown();
    assert(!shade.value && calls == 11 && !last.m_uiRefCount);
    NiMaterialProperty mat;
    observed = &mat;
    FUN_00e940a0_Class cache{buffer};
    cache.ReleaseGlobalSlot();
    assert(cache.m_00 == buffer && !releases);
    material.Set(&mat);
    mat.m_pvRendererData = buffer;
    cache.ReleaseGlobalSlot();
    cache.ReleaseGlobalSlot();
    assert(!cache.m_00 && releases == 1);
    cache.m_00 = &mat;
    mat.m_pvRendererData = buffer;
    cache.ReleaseGlobalSlot();
    assert(cache.m_00 == &mat && releases == 2);
    material.Set(nullptr);
    NiPropertyState slots;
    NiProperty first, second, ignored;
    first.type = second.type = 6;
    ignored.type = 8;
    first.id = 11;
    second.id = 12;
    first.watch = second.watch = &slots.m_aspProps[6];
    slots.SetSlot(nullptr);
    slots.SetSlot(&ignored);
    assert(ignored.reads == 1 && ignored.m_uiRefCount == 0);
    slots.SetSlot(&first);
    slots.SetSlot(&first);
    assert(first.reads == 4 && first.m_uiRefCount == 1);
    slots.SetSlot(&second);
    assert(second.reads == 2 && second.m_uiRefCount == 1);
    assert(first.m_uiRefCount == 0 && order[calls-1] == 11);
    for (unsigned i=0; i<6; ++i) assert(!slots.m_aspProps[i]);
    slots.NiPropertyState_dtor();
    assert(second.m_uiRefCount == 0 && order[calls-1] == 12);
}
'''

if __name__ == '__main__':
    run()
