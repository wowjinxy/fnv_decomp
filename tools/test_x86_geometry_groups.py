"""PC E7351F group dispatch, COM ownership and E75EC7 teardown on Win32."""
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
UNITS = [MAIN + 'console/nigeometrygroupmanager.cpp'] + [
    DX + 'ni' + name + '.cpp' for name in (
        'd3dgeometrygroupmanager', 'dynamicgeometrygroup', 'geometrybufferdata',
        'geometrygroup', 'staticgeometrygroup', 'unsharedgeometrygroup', 'vbset')]


def run():
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='geometry-') as folder:
        work = Path(folder)
        tree = work / 'sources'
        prepare_selected_tree(ROOT, tree, UNITS, 'x86')
        allocator = compile_allocator(cl, env, work, tree)
        body = '\n'.join([
            SETUP,
            method(source(MAIN + 'nigeometrydata.cpp'), 'void NiGeometryData::SetDirtyFlags('),
            method(source('src/staging/blk_00e80000_o2.cpp'), 'void NiD3DGeometryGroupManager::SetFlag('),
            TEST,
        ])
        (work / 'groups.cpp').write_text(body, encoding='ascii')
        images = []
        try:
            for mode in ('Od', 'O2'):
                exe = work / (mode + '.exe')
                images.append(exe)
                subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/Gy', '/bigobj', '/std:c++17',
                                '/permissive', '/Zc:sizedDealloc-', '/' + mode,
                                '/I' + str(tree / 'include'), '/FI' + str(tree / 'include/fnv_x64.h'),
                                'groups.cpp', *(tree / unit for unit in UNITS), allocator, '/Fe:' + str(exe)],
                               cwd=work, env=env, check=True)
                subprocess.run([exe], cwd=work, env=env, timeout=15, check=True)
                print('Win32', mode, 'geometry groups passed', flush=True)
        finally:
            for image in images:
                release_image(image, timeout=60)


SETUP = r'''
#include <cassert>
#include <cstdlib>
#include <d3d9.h>
#include "fnv_native_pointer_pool.inl"
#include "fnv_win32_geometry_groups.h"
#include "NiAdditionalGeometryData.h"
#include "NiSkinInstance.h"
#include "NiScreenTexture.h"
#include "NiTriShapeData.h"
#include "NiTriStripsData.h"
#include "fnv_native_nirtti.inl"
#include "BSShaderStage.h"

unsigned BSStageState::maxBlendStages = 1;
bool DAT_0126f0d0;
const NiRTTI NiTriStripsData::ms_kRTTI("NiTriStripsData", nullptr);
const NiRTTI NiTriShapeData::ms_kRTTI("NiTriShapeData", nullptr);
'''

TEST = r'''
// Only the device and incoming records are fixtures; all group, allocator,
// pointer pool and buffer methods come from the production sources.
static unsigned refs, buffers, bytes, usage, fvf, pool;
static bool fail;
static void* deviceSlots[27];
static void* vbSlots[3];
struct Device { void** table = deviceSlots; } device;
struct Buffer { void** table = vbSlots; };
static NiGeometryBufferData* shrinking;
static ULONG __stdcall add(Device* d) { assert(d == &device); return ++refs; }
static ULONG __stdcall release(Device* d) { assert(d == &device && refs); return --refs; }
static ULONG __stdcall releaseVB(Buffer* b) {
    assert(refs && buffers);
    if (shrinking) {
        assert(shrinking->m_uiRegisterStreamCount == 2);
        assert(shrinking->m_ppkVertexBuffers[1]->m_pkVB == reinterpret_cast<IDirect3DVertexBuffer9*>(b));
        shrinking = nullptr;
    }
    --buffers;
    delete b;
    return 0;
}
static HRESULT __stdcall create(Device* d, unsigned n, unsigned u, unsigned format,
                                D3DPOOL p, IDirect3DVertexBuffer9** out, HANDLE* share) {
    assert(d == &device && refs && !share);
    bytes = n; usage = u; fvf = format; pool = p;
    if (fail) return E_FAIL;
    *out = reinterpret_cast<IDirect3DVertexBuffer9*>(new Buffer);
    ++buffers;
    return S_OK;
}
template<class T> struct Packet {
    alignas(T) unsigned char raw[sizeof(T)]{};
    T* get() { return reinterpret_cast<T*>(raw); }
};
static const NiRTTI* __fastcall getType(void*) { return &NiTriStripsData::ms_kRTTI; }

int main() {
    deviceSlots[1] = reinterpret_cast<void*>(&add);
    deviceSlots[2] = reinterpret_cast<void*>(&release);
    deviceSlots[26] = reinterpret_cast<void*>(&create);
    vbSlots[2] = reinterpret_cast<void*>(&releaseVB);
    auto* d = reinterpret_cast<IDirect3DDevice9*>(&device);
    using Manager = NiGeometryGroupManager;
    for (int cycle = 0; cycle < 2; ++cycle) {
        auto* concrete = NiD3DGeometryGroupManager::Create(d, nullptr);
        Manager* manager = Manager::current;
        assert(concrete == manager && refs == 1);
        auto* u = manager->CreateGroup(Manager::UNSHARED);
        auto* g = manager->CreateGroup(Manager::DYNAMIC);
        assert(manager->CreateGroup(Manager::UNSHARED) == u);
        assert(manager->CreateGroup(Manager::DYNAMIC) == g && refs == 3);
        auto* s = manager->CreateGroup(Manager::STATIC);
        assert(refs == 4 && !s->NeedsRepack() && !u->NeedsRepack() && g->NeedsRepack());
        assert(concrete->m_uiCount == 3 && concrete->m_uiCapacity == 4);

        Packet<NiScreenTexture> screenPacket;
        auto* screen = screenPacket.get();
        assert(manager->AddScreen(u, screen) && !manager->AddScreen(g, screen));
        assert(!manager->RemoveGroup(u) && !screen->m_usDirtyFlags);
        auto* b = static_cast<NiGeometryBufferData*>(screen->m_pkBuffData);
        assert(b->m_pkOwnerGroup == u && b->m_uiValue1 == 0x1400000 && b->m_eRequestType == 4);
        b->SetStreamCount(2);
        assert(!b->m_ppkVertexBuffers[0] && !b->m_puiVertexStrides[1]);
        b->m_uiGroupIndex = 7;
        b->m_uiVertexDataSize = 16;
        b->m_puiVertexStrides[0] = 16;
        b->m_puiVertexStrides[1] = 12;
        b->m_ppkVertexBuffers[0] = u->CreateChip(b, 0);
        assert(usage == 8 && pool == D3DPOOL_MANAGED && bytes == 256 && fvf == 7);
        DAT_0126f0d0 = true;
        b->m_bIsInitialized = true;
        b->m_ppkVertexBuffers[1] = u->CreateChip(b, 1);
        assert(usage == 24 && !pool && bytes == 192 && buffers == 2);
        shrinking = b;
        b->SetStreamCount(1);
        assert(!shrinking && buffers == 1 && b->m_puiVertexStrides[0] == 16);
        DAT_0126f0d0 = false;
        assert(manager->RemoveScreen(screen) && !screen->m_pkBuffData && !buffers);
        assert(!manager->RemoveScreen(screen) && !u->m_uiRefCount);

        assert(manager->AddScreen(g, screen) && screen->m_usDirtyFlags == 0xffff);
        b = static_cast<NiGeometryBufferData*>(screen->m_pkBuffData);
        b->SetStreamCount(1);
        b->m_puiVertexStrides[0] = 16;
        b->m_uiVertexDataSize = 64;
        auto* c = b->m_ppkVertexBuffers[0] = g->CreateChip(b, 0);
        assert(bytes == 2048 && usage == 0x208 && !pool && !fvf && buffers == 1);
        assert(c->m_uiLockFlags == D3DLOCK_DISCARD && !c->m_uiOffset);
        assert(g->CreateChip(b, 0) == c && c->m_uiOffset == 1024 && b->m_uiBufferSize == 64);
        assert(c->m_uiLockFlags == D3DLOCK_NOOVERWRITE);
        assert(g->CreateChip(b, 0) == c && !c->m_uiOffset && !b->m_uiBufferSize);
        b->m_uiVertexDataSize = 129;
        b->m_bIsInitialized = true;
        assert(g->CreateChip(b, 0) == c && usage == 0x218 && bytes == 2064);
        b->m_uiVertexDataSize = 130;
        fail = true;
        assert(g->CreateChip(b, 0) == c && !c->m_pkVB && !buffers);
        fail = false;
        assert(g->CreateChip(b, 0) == c && !c->m_uiOffset && c->m_pkVB && buffers == 1);
        g->ReleaseChip(b, 0);
        assert(!b->m_ppkVertexBuffers[0] && !c->m_pkVB && buffers == 1);
        b->SetStreamCount(2);
        b->m_puiVertexStrides[1] = 17;
        b->m_uiGroupIndex = 19;
        auto* a0 = b->m_ppkVertexBuffers[0] = g->CreateChip(b, 0);
        auto* a1 = b->m_ppkVertexBuffers[1] = g->CreateChip(b, 1);
        assert(a0 != a1 && bytes == 2240 && !fvf && !b->m_uiBufferSize && buffers == 3);
        assert(g->CreateChip(b, 1) == a0 && !a0->m_uiOffset);
        assert(manager->RemoveScreen(screen) && !buffers && refs == 4);
        assert(!a0->m_pkVB && !a1->m_pkVB);
        assert(static_cast<NiDynamicGeometryGroup*>(g)->m_uiNextIndex == 1);

        Packet<NiGeometryData> geometry;
        auto* data = geometry.get();
        void* slots[3] = {nullptr, nullptr, reinterpret_cast<void*>(&getType)};
        *reinterpret_cast<void***>(data) = slots;
        data->m_pkColor = reinterpret_cast<NiColorA*>(data);
        data->m_pkNormal = reinterpret_cast<NiPoint3*>(data);
        data->m_usDataFlags = 0x1001;
        assert(manager->AddData(s, data, nullptr) && !manager->AddData(u, data, nullptr));
        b = static_cast<NiGeometryBufferData*>(data->m_pkBuffData);
        assert(b->m_uiValue1 == 0x1e00000 && b->m_eRequestType == 5);
        b->SetStreamCount(1);
        b->m_uiVertexDataSize = 4;
        b->m_puiVertexStrides[0] = 16;
        b->m_ppkVertexBuffers[0] = s->CreateChip(b, 0);
        assert(buffers == 1 && !data->m_usDirtyFlags);
        assert(manager->RemoveData(data, nullptr) && !data->m_pkBuffData && !buffers);

        Packet<NiSkinInstance> skin;
        Packet<NiSkinPartition> mesh;
        Packet<FnvPartition> parts[2];
        auto* part = parts[0].get();
        skin.get()->m_pkSkinMeshPartition.m_pObject = mesh.get();
        mesh.get()->m_uiPartitionCount = 2;
        mesh.get()->m_pPartitions = part;
        part[1].m_usStrips = 1;
        BSStageState::maxBlendStages = 0;
        concrete->SetFlag(true);
        assert(manager->AddData(g, data, skin.get()) && !data->m_pkBuffData);
        assert(!manager->AddData(s, data, skin.get()) && g->m_uiRefCount == 2);
        assert(static_cast<NiGeometryBufferData*>(part[0].m_pkBuffData)->m_eRequestType == 4);
        b = static_cast<NiGeometryBufferData*>(part[1].m_pkBuffData);
        assert(b->m_eRequestType == 5 && b->m_uiValue1 == 0xe00000 && data->m_usDirtyFlags == 0xfff);
        concrete->SetFlag(false);
        BSStageState::maxBlendStages = 1;
        assert(manager->RemoveData(data, skin.get()) && !part[0].m_pkBuffData && !part[1].m_pkBuffData);
        assert(!g->m_uiRefCount && manager->RemoveGroup(u));
        assert(concrete->m_kGroups[0] == s && refs == 3);
        assert(manager->RemoveGroup(g) && refs == 2);
        delete manager;
        assert(!refs && !buffers && !Manager::current);
    }
}
'''


if __name__ == '__main__':
    run()
