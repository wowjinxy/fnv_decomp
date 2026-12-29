"""Isolate the Win32 screen camera with an observed parent, items and memory manager."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_camera_stream import SCREEN
from x86_screen_camera import screen_arrays


def run():
    screen = source(SCREEN)
    assert 'ScreenSpaceCameraVtable' not in screen
    assert 'NiScreenSpaceCamera_00a91d80' not in screen
    assert 'm_kFloatValues' not in screen
    bodies = screen[screen.index('template <class T> inline NiPointer<T>::NiPointer()'):
                    screen.index('template <class T, class TAlloc>\n__declspec(noinline) void NiTArray<T, TAlloc>::SetAt(')]
    code = r'''
#include <cassert>
#include <cstdlib>
#include <cstring>
#include <cstddef>
#include "NiPointer.h"
#include "NiTObjectArray.h"
#include "NiUpdateData.h"
#include "MemoryManager.h"
MemoryManager g_memoryManager;
MemoryManager::ThreadScrapHeapMap::~ThreadScrapHeapMap() {}
MemoryManager::~MemoryManager() {}
int live, freed, releases[20], updates, bounds, parentLinks, clones, processed;
void* MemoryManager::Allocate(unsigned size) {
    assert(size >= 4 && size % 4 == 0);
    void* p = malloc(size);
    memset(p, 0xDD, size);
    ++live;
    return p;
}
void MemoryManager::Deallocate(void* p) { assert(p && live > 0); --live; free(p); }
long FnvWin32InterlockedDecrement(volatile long* n) { return --*n; }
struct CloningProcess {};
struct NiStream {};
struct NiRefObject {
    virtual ~NiRefObject() {}
    int m_uiRefCount = 0, id = 0;
    void AcquireReference() { ++m_uiRefCount; }
    void DecRef() { assert(m_uiRefCount > 0); if (--m_uiRefCount == 0) DeleteThis(); }
    void DeleteThis() { releases[freed++] = id; delete this; }
};
struct NiObject : NiRefObject {
    virtual NiObject* MakeClone(CloningProcess&) = 0;
    virtual void ProcessClone(CloningProcess&) { ++processed; }
};
struct NiScreenPolygon : NiObject {
    NiObject* MakeClone(CloningProcess&) override { return new NiScreenPolygon; }
};
struct NiScreenTexture : NiObject {
    NiObject* MakeClone(CloningProcess&) override { return new NiScreenTexture; }
};
struct NiAVObject : NiObject {};
struct NiCamera : NiAVObject {
    char pad[0xf4 - sizeof(NiAVObject)]{};
    struct { bool m_bOrthographic; } m_kViewFrustum{};
    char rest[0x114 - 0xf5]{};
    void UpdateWorldData(NiUpdateData& data) {
        assert(m_kViewFrustum.m_bOrthographic && updates == bounds);
        for (unsigned i = 0; i < 9; ++i)
            assert(!reinterpret_cast<unsigned char*>(&data)[i]);
        ++updates;
    }
    void UpdateWorldBound() { assert(updates == ++bounds); }
    virtual void LinkObject(NiStream&) { ++parentLinks; }
    void CopyCameraMembers(NiCamera* dest, CloningProcess&) { assert(dest != this); ++clones; }
};
struct NiScreenSpaceCamera : NiCamera {
    NiTObjectArray<NiPointer<NiScreenPolygon>> m_polygons;
    NiTObjectArray<NiPointer<NiScreenTexture>> m_textures;
    NiScreenSpaceCamera();
    ~NiScreenSpaceCamera() override;
    NiObject* MakeClone(CloningProcess&) override;
    void ProcessClone(CloningProcess&) override;
    void LinkObject(NiStream&) override;
};
inline NiUpdateData::NiUpdateData()
    : fTime(0.0f), pad1(false), pad2(false), pad3(false), pad4(false), pad5(false)
{}
'''
    code += '\n'.join([
        bodies, screen_arrays(),
        method(screen, 'template <class T, class Allocator>\n__declspec(noinline) void NiTArray<T, Allocator>::RemoveAll()'),
        method(screen, 'template <class T, class Allocator> inline T& NiTArray<T, Allocator>::GetAt('),
        method(screen, 'template <class T, class Allocator> inline unsigned int NiTArray<T, Allocator>::Add('),
        method(screen, 'NiScreenSpaceCamera::NiScreenSpaceCamera()'),
        method(screen, 'NiScreenSpaceCamera::~NiScreenSpaceCamera()'),
        method(screen, 'NiObject* __cdecl NiScreenSpaceCamera_CreateObject()'),
        method(screen, 'void NiScreenSpaceCamera::LinkObject('),
        method(screen, 'void NiScreenSpaceCamera::ProcessClone('),
        'namespace fnv_00a916a0 {',
        method(screen, 'void __fastcall CopyScreenSpaceCameraMembers(NiScreenSpaceCamera* self'),
        '}',
        method(screen, 'NiObject* NiScreenSpaceCamera::MakeClone('),
    ])
    check('screen_camera', code + r'''
int main()
{
    auto* camera = static_cast<NiScreenSpaceCamera*>(NiScreenSpaceCamera_CreateObject());
    auto& polys = camera->m_polygons;
    auto& textures = camera->m_textures;
    assert(live == 2 && updates == 1 && bounds == 1);
    assert(polys.m_usMaxSize == 5 && polys.m_usGrowBy == 5 && !polys.m_usSize && !polys.m_usESize);
    assert(textures.m_usMaxSize == 5 && textures.m_usGrowBy == 5 && !textures.m_usSize && !textures.m_usESize);
    assert(reinterpret_cast<unsigned*>(polys.m_pBase)[-1] == 5);
    for (int i = 0; i < 5; ++i)
        assert(!polys.m_pBase[i].m_pObject && !textures.m_pBase[i].m_pObject);

    auto* a = new NiScreenPolygon;
    auto* b = new NiScreenTexture;
    a->id = 1;
    b->id = 2;
    polys.SetAt(1, a);
    polys.SetAt(1, a);
    textures.SetAt(0, b);
    assert(polys.m_usESize == 1 && polys.m_usSize == 2 && a->m_uiRefCount == 1);
    polys.SetSize(8);
    assert(live == 2 && polys.m_pBase[1].m_pObject == a && a->m_uiRefCount == 1);
    assert(!polys.m_pBase[7].m_pObject);
    CloningProcess ctx;
    camera->ProcessClone(ctx);
    assert(processed == 3);
    auto* copy = static_cast<NiScreenSpaceCamera*>(camera->MakeClone(ctx));
    assert(live == 4 && updates == 2 && bounds == 2 && clones == 1);
    assert(copy->m_polygons.m_usSize == 2 && copy->m_polygons.m_usMaxSize == 2);
    assert(!copy->m_polygons.m_pBase[0].m_pObject && copy->m_polygons.m_usESize == 1);
    assert(copy->m_polygons.m_pBase[1].m_pObject != a && copy->m_polygons.m_pBase[1]->m_uiRefCount == 1);
    assert(copy->m_textures.m_pBase[0].m_pObject != b && copy->m_textures.m_pBase[0]->m_uiRefCount == 1);
    delete copy;
    assert(live == 2 && freed == 2 && a->m_uiRefCount == 1 && b->m_uiRefCount == 1);
    NiStream stream;
    camera->LinkObject(stream);
    assert(parentLinks == 1 && releases[2] == 1 && releases[3] == 2);
    assert(!polys.m_usSize && !polys.m_usESize && !textures.m_usSize && !textures.m_usESize);
    assert(polys.m_usMaxSize == 8 && textures.m_usMaxSize == 5);
    polys.SetAt(3, new NiScreenPolygon);
    polys.SetSize(2);
    assert(freed == 5 && polys.m_usSize == 2 && !polys.m_usESize);
    polys.SetSize(0);
    assert(!polys.m_pBase && live == 1);
    delete camera;
    assert(!live && freed == 5);
}
''', headers=('include/NiTArray.h', 'include/NiPointer.h', 'include/NiTObjectArray.h', 'include/NiUpdateData.h'))


if __name__ == '__main__':
    run()
