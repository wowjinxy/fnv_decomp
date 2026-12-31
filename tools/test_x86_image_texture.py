"""Exercise Win32 image-space texture reads and handoff at the pool boundary."""
from test_x86_actor_stop import ROOT, source, method
from test_x86_pair_map import check


def run():
    assert '#include "fnv_win32_image_texture.inl"' in source('src/bsshader/imagespacetexture_o2_variant.cpp')
    getter = next(line for line in source('include/BSRenderedTexture.h').splitlines()
                  if 'NiRenderedTexture* GetTexture(unsigned slot)' in line)
    image = source('include/ImageSpaceTexture.h')
    check('image_texture', '\n'.join([
        SETUP.replace('/*slot*/', getter),
        image[image.index('class ImageSpaceTexture\n'):],
        method((ROOT / 'tools/x64/fnv_native_nirefobject.inl').read_text(), 'void NiRefObject::DecRefCount()'),
        method((ROOT / 'tools/x64/fnv_native_render_targets.inl').read_text(),
               'void BSTextureManager::AddRenderedTexture('),
        TEST,
    ]))


SETUP = r'''
#include <cassert>
#include <cstddef>
#include <intrin.h>
struct NiRefObject {
    unsigned m_uiRefCount = 1;
    virtual void DeleteThis();
    void DecRefCount();
};
struct NiObject : NiRefObject {};
struct NiTexture : NiObject {};
struct NiRenderedTexture : NiTexture {};
template<class T> struct NiPointer {
    T* m_pObject;
    NiPointer(T* p=nullptr) : m_pObject(p) {}
};
struct BSRenderedTexture : NiObject {
    NiPointer<NiRenderedTexture> spTexture[4];
    /*slot*/
};
struct NiTexturingProperty {
    enum FilterMode { FILTER_NEAREST, OTHER_FILTER };
    enum ClampMode { CLAMP_S_CLAMP_T, OTHER_CLAMP };
};
struct BSTextureManager {
    enum RenderTargetType { UNUSED };
    void AddRenderedTexture(BSRenderedTexture*);
    void ReturnRenderedTexture(BSRenderedTexture*);
};
BSTextureManager manager, *DAT_011f91a8 = &manager;
struct MemoryManager {
    void* Allocate(size_t);
    void Deallocate(void*);
};
extern MemoryManager g_memoryManager;
'''

TEST = r'''
#include "fnv_win32_image_texture.inl"

static ImageSpaceTexture* current;
static BSRenderedTexture* expected;
static int returns, deletes;
void BSTextureManager::ReturnRenderedTexture(BSRenderedTexture* target) {
    assert(target == expected && !current->bIsTextureBorrowed);
    auto* old = current->pTexture.m_pObject;
    ++returns;
    current->AddRenderedTexture(); // reentrant handoff must not return or clear twice
    assert(current->pTexture.m_pObject == old);
    if (old) assert(old->m_uiRefCount == 1);
}
void NiRefObject::DeleteThis() {
    assert(current->pTexture.m_pObject == this && !m_uiRefCount);
    ++deletes;
}
ImageSpaceTexture::~ImageSpaceTexture() { assert(!pTexture.m_pObject); }

int main() {
    NiTexture raw;
    NiRenderedTexture first, second;
    BSRenderedTexture holder;
    ImageSpaceTexture h;
    current = &h;
    const auto& view = h;
    h.bForceAniso = true;
    h.bIsRenderedTexture = true;
    assert(!view.GetTexture() && !h.ImageSpaceTexture_GetRenderedTexture());
    h.pTexture.m_pObject = &holder;
    holder.spTexture[1].m_pObject = &second;
    assert(h.ImageSpaceTexture_GetRenderedTexture() == &holder && !h.GetTexture());
    holder.spTexture[0].m_pObject = &first;
    assert(view.GetTexture() == &first && h.GetTexture() == &first);
    h.AddRenderedTexture();
    assert(!returns && !deletes && h.GetRenderedTexture() == &holder);
    h.iFilterMode = NiTexturingProperty::OTHER_FILTER;
    h.iClampMode = NiTexturingProperty::OTHER_CLAMP;
    expected = &holder;
    h.bIsTextureBorrowed = true;
    h.ImageSpaceTexture_ReturnRenderedTexture();
    h.AddRenderedTexture();
    assert(returns == 1 && deletes == 1 && !h.bIsRenderedTexture && !h.GetTexture());
    assert(h.bForceAniso && !h.iFilterMode && !h.iClampMode);
    assert(first.m_uiRefCount == 1 && second.m_uiRefCount == 1);
    expected = nullptr;
    raw.m_uiRefCount = 2;
    h.pTexture.m_pObject = &raw;
    h.bIsTextureBorrowed = true;
    assert(h.GetTexture() == &raw && view.GetTexture() == &raw && !h.GetRenderedTexture());
    h.ImageSpaceTexture_ClearTexture();
    h.ImageSpaceTexture_ClearTexture();
    assert(raw.m_uiRefCount == 1 && h.bIsTextureBorrowed && h.bForceAniso);
    assert(returns == 1 && deletes == 1 && !h.pTexture.m_pObject);
    h.pTexture.m_pObject = &raw;
    h.AddRenderedTexture();
    assert(returns == 2 && deletes == 2 && !h.GetTexture());
    h.bIsRenderedTexture = h.bIsTextureBorrowed = true;
    h.AddRenderedTexture();
    assert(returns == 3 && deletes == 2 && !h.bIsTextureBorrowed && !h.bIsRenderedTexture);
}
'''


if __name__ == '__main__':
    run()
