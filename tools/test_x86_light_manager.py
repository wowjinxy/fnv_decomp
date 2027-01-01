"""Check Win32 lighting and transform states with a recording D3D9 device, not a draw test."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import compile_allocator
from test_vector_checks import release_image
from test_x86_actor_stop import method, source
from x64_sources import prepare_selected_tree
from x86_geometry_groups import DX

MAIN = 'src/gamebryo2.2/corelibs/nimain/'


def run():
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='lights-') as folder:
        work = Path(folder)
        tree = work / 'sources'
        prepare_selected_tree(ROOT, tree, [], 'x86')
        allocator = compile_allocator(cl, env, work, tree)
        body = '\n'.join([
            SETUP,
            method(source('src/staging/blk_00a40000_o2.cpp'), 'inline bool NiObject::IsKindOfType('),
            method(source(MAIN + 'niobject.h'), 'NiObject* NiObject::DynamicCast('),
            method(source(DX + 'niconsolefragmentshader.cpp'),
                   'template <>\nvoid NiTPointerListBase<NiTPointerAllocator<unsigned int>, void*>::AddHead('),
            method(source('src/staging/blk_00e80000_o2.cpp'), 'int NiDX9LightManager::AllocateBitIndex('),
            method(source(DX + 'niconsolerenderstate.cpp'), 'void NiDX9LightManager::ApplyRenderModes('),
            method((ROOT / 'tools/x64/fnv_native_dx9_renderer.inl').read_text(),
                   'void NiDX9LightManager::SetState('),
            TEST,
        ])
        (work / 'lights.cpp').write_text(body, encoding='ascii')
        images = []
        try:
            for mode in ('Od', 'O2'):
                exe = work / (mode + '.exe')
                images.append(exe)
                subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/Gy', '/bigobj', '/std:c++17',
                                '/permissive', '/Zc:sizedDealloc-', '/' + mode,
                                '/I' + str(tree / 'include'), '/FI' + str(tree / 'include/fnv_x64.h'),
                                'lights.cpp', allocator, '/Fe:' + str(exe)],
                               cwd=work, env=env, check=True)
                subprocess.run([exe], cwd=work, env=env, timeout=15, check=True)
                print('Win32', mode, 'light manager passed', flush=True)
        finally:
            for image in images:
                release_image(image, timeout=60)


SETUP = r'''
#include <cassert>
#include <cmath>
#include <cstring>
#include <limits>
#include "fnv_dx9_render_state.h"
#include "fnv_native_pointer_pool.inl"
#include "fnv_native_nirtti.inl"
#include "fnv_win32_light_types.inl"
const NiRTTI FnvStartup::NiAVObjectRTTI("NiAVObject", nullptr);
namespace FnvStartup {
struct RendererBinding { DX9RenderState* pRenderState; };
static RendererBinding* shaderServiceRenderer;
}
#include "fnv_win32_light_manager.inl"
'''

TEST = r'''
using M = NiDX9LightManager;
static unsigned refs, uploads, changes, calls, values[256], logIds[32];
static bool fail;
static D3DLIGHT9 lights[10];
static void* slots[58];
static void** device = slots;
static ULONG __stdcall add(void* self) { assert(self == &device); return ++refs; }
static ULONG __stdcall release(void* self) { assert(self == &device && refs); return --refs; }
static HRESULT __stdcall upload(void* self, unsigned index, const D3DLIGHT9* data)
{
    assert(self == &device && index < 10);
    ++uploads;
    lights[index] = *data;
    return S_OK;
}
static HRESULT __stdcall enable(void* self, unsigned index, BOOL on)
{
    assert(self == &device && changes < 32);
    logIds[changes++] = (index << 1) | !!on;
    return S_OK;
}
static HRESULT __stdcall set(void* self, unsigned key, DWORD value)
{
    assert(self == &device && key < 256);
    ++calls;
    values[key] = value;
    return fail ? E_FAIL : S_OK;
}
static void __fastcall legacy(void*, void*, unsigned key, unsigned value, unsigned save, unsigned lock)
{
    assert(!save && !lock);
    set(&device, key, value);
}
static const NiRTTI* reported;
static const NiRTTI* __fastcall type(void*, void*) { return reported; }
template<class T> struct Packet {
    alignas(T) unsigned char data[sizeof(T)]{};
    T* get(unsigned char id) {
        auto* p = reinterpret_cast<T*>(data);
        p->switchState = true;
        p->effectType = id;
        p->revID = 1;
        p->m_fDimmer = 0.5f;
        return p;
    }
};

static void checkTransformStates(IDirect3DDevice9& dev)
{
    using State = FnvStartup::DX9RenderState;
    static_assert(sizeof(State) == 0x1c68); // unchanged native Win32 cache
    State state(dev);
    const auto before = calls;
    const auto blend = D3DRS_VERTEXBLEND;
    const auto normal = D3DRS_NORMALIZENORMALS;
    state.SetVertexBlendCount(0);
    assert(calls == before + 1 && values[blend] == D3DVBF_DISABLE);
    state.SetVertexBlendCount(1);
    assert(calls == before + 2 && values[blend] == D3DVBF_1WEIGHTS);
    state.SetVertexBlendCount(2);
    assert(calls == before + 2 && values[blend] == D3DVBF_1WEIGHTS);
    state.SetVertexBlendCount(0x10003);
    assert(calls == before + 3 && values[blend] == D3DVBF_2WEIGHTS);
    fail = true;
    state.SetVertexBlendCount(4);
    fail = false;
    assert(calls == before + 4 && values[blend] == D3DVBF_3WEIGHTS);
    state.SetVertexBlendCount(4);
    state.SetVertexBlendCount(5);
    assert(calls == before + 4 && values[blend] == D3DVBF_3WEIGHTS);
    DWORD cached;
    assert(state.ReadState(blend, cached) && cached == D3DVBF_3WEIGHTS);
    assert(state.SetState(blend, D3DVBF_DISABLE, true, true) == S_OK);
    state.SetVertexBlendCount(1);
    assert(calls == before + 5 && values[blend] == D3DVBF_DISABLE);
    assert(state.RestoreState(blend) == S_OK && values[blend] == D3DVBF_3WEIGHTS);

    auto submissions = calls;
    const auto normalize = [&](float scale, DWORD expected, bool changed) {
        state.SetNormalizeNormals(scale);
        submissions += changed;
        assert(calls == submissions && values[normal] == expected);
        assert(state.ReadState(normal, cached) && cached == expected);
    };
    state.SetMirrored(true);
    normalize(0.99f, false, true);
    normalize(1.01f, false, false);
    normalize(std::nextafter(0.99f, 0.f), true, true);
    normalize(std::nextafter(1.01f, 2.f), true, false);
    normalize(1.f, false, true);
    fail = true;
    normalize(std::numeric_limits<float>::quiet_NaN(), true, true);
    fail = false;
    normalize(-1.f, true, false);
    normalize(1.f, false, true);
    state.SetForceNormalizeNormals(true);
    assert(calls == submissions && !values[normal]);
    normalize(1.f, true, true);
    state.SetNonUnitScale(true);
    state.SetForceNormalizeNormals(false);
    normalize(1.f, true, false);
    state.SetNonUnitScale(false);
    normalize(1.f, false, true);
}

int main()
{
    slots[1] = (void*)add;
    slots[2] = (void*)release;
    slots[51] = (void*)upload;
    slots[53] = (void*)enable;
    slots[57] = (void*)set;
    auto* dev = reinterpret_cast<IDirect3DDevice9*>(&device);
    void* vtable[27]{};
    vtable[26] = (void*)legacy;
    void** raw = vtable;
    auto* legacyManager = M::CreateLegacy(&raw, dev);
    assert(refs == 1 && calls == 5);
    for (int i = 0; i < 4096; ++i)
        assert(legacyManager->AllocateBitIndex() == i);
    assert(!legacyManager->m_nextIndex && legacyManager->AllocateBitIndex() == -1);
    legacyManager->m_bits[127] &= ~(1u << 31);
    assert(legacyManager->AllocateBitIndex() == 4095);
    delete legacyManager;
    assert(!refs);
    FnvStartup::DX9RenderState state(*dev);
    FnvStartup::RendererBinding native{&state};
    FnvStartup::shaderServiceRenderer = &native;
    auto* m = M::Create(&state, dev);
    assert(refs == 1 && calls == 10 && !m->enabled && m->cached == m->invalid);
    m->InitRenderModes();
    assert(calls == 10);
    fail = true;
    state.SetLightState(D3DRS_AMBIENT, 7);
    state.SetLightState(D3DRS_AMBIENT, 7);
    assert(calls == 11);
    fail = false;

    Packet<NiLight> a;
    Packet<NiPointLight> p;
    Packet<NiDirectionalLight> d;
    Packet<NiSpotLight> s;
    auto* amb = a.get(0);
    auto* point = p.get(2);
    auto* dir = d.get(3);
    auto* spot = s.get(4);
    amb->m_kAmb.r = 1;
    amb->m_kAmb.g = 3;
    point->m_kWorld.m_Translate.x = 5;
    point->m_afAttenuation[2] = 9;
    point->m_kDiff.r = 0.5f;
    dir->m_kDirection.z = -1;
    spot->m_kWorldDir.y = 1;
    spot->m_f0108 = 45;
    spot->m_f0110 = 2;
    M::LightNode n[] = {{n + 1, amb}, {n + 2, point}, {n + 3, dir}, {nullptr, spot}};
    M::Effects fx{{}, n};
    M::Extra extra{};
    M::Extra* x = &extra;
    M::Descriptor desc{};
    desc.extra = &x;
    extra.active = 1;
    m->ApplyRenderModes(&fx, &desc, nullptr);
    assert(!uploads && !values[D3DRS_LIGHTING]);
    desc.flags = 2;
    M::Modes modes{};
    modes.flags = 0x28;
    m->ApplyRenderModes(&fx, &desc, &modes);
    assert(m->kind == 1 && m->mode == 2 && m->enabled);
    assert(values[D3DRS_LIGHTING] && values[D3DRS_DIFFUSEMATERIALSOURCE] == 1);
    assert(values[D3DRS_AMBIENT] == 0xff7fff00 && !amb->m_pMaterialData);
    assert(changes == 3 && uploads == 3 && logIds[0] == 5 && logIds[2] == 1);
    unsigned range;
    memcpy(&range, &lights[0].Range, 4);
    assert(range == 0x5f7fffff && lights[0].Type == D3DLIGHT_POINT);
    assert(lights[0].Position.x == 5 && lights[0].Attenuation2 == 9);
    assert(lights[0].Diffuse.r == 0.25f && lights[0].Specular.a == 1);
    assert(lights[1].Type == D3DLIGHT_DIRECTIONAL && lights[1].Direction.z == -1);
    assert(lights[2].Type == D3DLIGHT_SPOT && lights[2].Direction.y == 1);
    assert(lights[2].Phi == 1.57079637f && lights[2].Falloff == 2 && lights[2].Theta == 0);

    ++point->revID;
    m->ApplyRenderModes(&fx, &desc, &modes);
    assert(uploads == 3);
    m->UpdateLights(&fx);
    assert(uploads == 4 && changes == 3);
    dir->switchState = false;
    spot->m_fDimmer = 0.009f;
    m->UpdateLights(&fx);
    assert(changes == 5 && logIds[3] == 4 && logIds[4] == 2);
    assert(m->active.m_pkHead == m->active.m_pkTail && m->active.m_pkHead->m_element == point);
    spot->m_fDimmer = 0.01f;
    m->UpdateLights(&fx);
    assert(changes == 6 && logIds[5] == 5 && uploads == 4);
    m->ClearActive();
    assert(changes == 8 && !m->active.m_pkHead && !m->active.m_pkTail && m->cached == m->invalid);
    assert(m->entries.m_kItemCount.m_uiCount == 3 && m->m_bits[0] == 7);
    dir->switchState = true;
    m->ApplyRenderModes(&fx, &desc, nullptr);
    assert(changes == 11 && uploads == 4);
    void* objectSlots[3] = {nullptr, nullptr, (void*)type};
    *reinterpret_cast<void***>(dir) = objectSlots;
    reported = &FnvLightTypes::DynamicEffect;
    m->PurgeEffect(dir);
    assert(changes == 11);
    reported = &FnvLightTypes::Directional;
    m->PurgeEffect(dir);
    assert(changes == 12 && !dir->m_pMaterialData && m->m_bits[0] == 5);
    assert(m->active.m_pkHead->m_pkNext == m->active.m_pkTail);
    auto* orphan = static_cast<M::LightEntry*>(point->m_pMaterialData);
    point->m_pMaterialData = nullptr;
    m->RemoveLight(point);
    assert(changes == 12 && m->m_bits[0] == 4);
    delete orphan;
    m->ReleaseLights();
    assert(changes == 13 && !spot->m_pMaterialData && !m->entries.m_kItemCount.m_uiCount);
    assert(!m->active.m_kItemCount.m_uiCount && m->m_bits[0] == 4 && m->m_nextIndex == 3);
    m->ReleaseLights();
    delete m;
    assert(!refs && changes == 13);
    m = M::Create(&state, dev);
    Packet<NiPointLight> many[9];
    M::LightNode chain[9]{};
    for (int i = 0; i < 9; ++i) {
        chain[i].light = many[i].get(2);
        if (i < 8) chain[i].next = &chain[i + 1];
    }
    fx.head = chain;
    m->ApplyRenderModes(&fx, &desc, nullptr);
    assert(uploads == 12 && changes == 21 && !chain[8].light->m_pMaterialData);
    FnvStartup::shaderServiceRenderer = nullptr;
    delete m;
    assert(changes == 21 && !refs);
    for (auto& link : chain) assert(!link.light->m_pMaterialData);
    checkTransformStates(*dev);
}
'''


if __name__ == '__main__':
    run()
