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
        method((ROOT / 'tools/x64/fnv_native_nirefobject.inl').read_text(), 'void NiRefObject::IncRefCount()'),
        method((ROOT / 'tools/x64/fnv_native_nirefobject.inl').read_text(), 'void NiRefObject::DecRefCount()'),
        method((ROOT / 'tools/x64/fnv_native_render_targets.inl').read_text(),
               'void BSTextureManager::AddRenderedTexture('),
        TEST,
    ]), headers=("include/NiPointer.h",))


SETUP = r'''
#include <cassert>
#include <cstddef>
#include <intrin.h>
struct NiRefObject {
    unsigned m_uiRefCount = 1;
    virtual void DeleteThis();
    void IncRefCount();
    void DecRefCount();
};
struct NiObject : NiRefObject {};
struct NiTexture : NiObject {};
struct NiRenderedTexture : NiTexture {};
#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiPointer.h"
struct NiRenderer { static NiRenderer* ms_pRenderer; };
NiRenderer device, *NiRenderer::ms_pRenderer = &device;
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
    BSRenderedTexture* CreateRenderTargetTexture(NiRenderer*, int, unsigned, BSRenderedTexture*, unsigned);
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
static ImageSpaceTexture* rewriteSource;
static NiObject* replacement;
static BSRenderedTexture* lend;
BSRenderedTexture* BSTextureManager::CreateRenderTargetTexture(NiRenderer* renderer, int type,
                                                              unsigned flags, BSRenderedTexture* alias, unsigned offset) {
    assert(renderer == &device && type == 13 && !flags && !alias && !offset);
    return lend;
}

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
    if (rewriteSource) {
        rewriteSource->pTexture.m_pObject = replacement;
        rewriteSource = nullptr;
    }
    ++deletes;
}


int main() {
    auto& hdr = ImageSpaceEffectHDR_spAdaptedLight;
    assert(!hdr.GetTexture() && !hdr.bForceAniso && !hdr.bIsTextureBorrowed && !hdr.bIsRenderedTexture);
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
    holder.spTexture[0].m_pObject = holder.spTexture[1].m_pObject = nullptr;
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

    BSRenderedTexture pooled;
    lend = expected = &pooled;
    {
        ImageSpaceTexture target, source;
        source.ImageSpaceTexture_BorrowRenderedTexture(13);
        assert(source.GetRenderedTexture() == lend && source.bIsTextureBorrowed && pooled.m_uiRefCount == 2);
        source.iFilterMode = NiTexturingProperty::OTHER_FILTER;
        target.iClampMode = NiTexturingProperty::OTHER_CLAMP;
        target.bForceAniso = true;
        target.InitializeFields_00ba3940(&source);
        assert(!source.bIsTextureBorrowed && target.bIsTextureBorrowed && target.iFilterMode);
        assert(target.bForceAniso && target.iClampMode && pooled.m_uiRefCount == 3);
        source.ImageSpaceTexture_ClearTexture();
        pooled.DecRefCount();
        current = &target;
    }
    assert(returns == 4 && deletes == 3);
    NiTexture old, next, changed;
    {
        ImageSpaceTexture source, dest;
        current = &dest;
        dest.pTexture.m_pObject = &old;
        source.pTexture.m_pObject = &next;
        rewriteSource = &source;
        replacement = &changed;
        dest.InitializeFields_00ba3940(&source);
        assert(dest.GetTexture() == &changed && changed.m_uiRefCount == 2 && deletes == 4);
        dest.bIsTextureBorrowed = true;
        dest.InitializeFields_00ba3940(&dest);
        assert(!dest.bIsTextureBorrowed && changed.m_uiRefCount == 2);
        source.ImageSpaceTexture_ClearTexture();
    }
    assert(returns == 4 && deletes == 5);
}
'''


if __name__ == '__main__':
    run()
