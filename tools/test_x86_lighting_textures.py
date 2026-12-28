"""Win32 lighting texture row selection, borrowed reads and ownership order."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check


def run():
    lighting = source('src/bsshader/bsshaderpplightingproperty.cpp')
    operations = [line for line in lighting.splitlines()
                  if line.startswith(('inline void NiRefObject::DecRef()', 'inline void NiRefObject::AcquireReference()'))]
    assert len(operations) == 2
    archive = source('src/bssystem/archive.cpp')
    check('lighting_textures', '\n'.join([
        '#include <cassert>\n#include <cstdlib>\n#include "fnv_x64.h"\n#include "fnv_native_nirefobject.inl"',
        *operations,
        method(archive, 'void __fastcall ArchivePtr_ArchivePtr('),
        r'''
void NiMemObject::operator delete(void*, size_t) { abort(); }
class NiTexture;
template<class T> struct NiPointer { T* m_pObject; };
class NiTexture final : public NiRefObject {
public:
    NiPointer<NiTexture>* slot = nullptr;
    int freed = 0;
    void DeleteThis() override {
        assert(!GetRefCount() && slot && slot->m_pObject == this);
        ++freed;
    }
};
class BSShaderPPLightingProperty {
public:
    char pad[0xac];
    NiPointer<NiTexture>* spTextures[6];
    void SetTexture(int, unsigned, NiTexture*);
    void SetDiffuseTexture(unsigned, NiTexture*);
    void SetNormalTexture(unsigned, NiTexture*);
    void SetSpecularTexture(unsigned, NiTexture*);
    NiTexture* GetTexture(int, unsigned);
    NiTexture* GetBaseTexture();
};
#include "fnv_win32_lighting_textures.inl"

int main()
{
    int words[] = {2, -1, 3};
    ArchivePtr_ArchivePtr(words + 1);
    assert(words[0] == 2 && !words[1] && words[2] == 3);
    BSShaderPPLightingProperty property{};
    NiPointer<NiTexture> rows[6][3]{};
    for (int i = 0; i < 6; ++i)
        property.spTextures[i] = rows[i];

    NiTexture base;
    base.slot = &rows[0][0];
    property.SetTexture(0, 0, &base);
    property.SetTexture(5, 2, &base);
    assert(property.GetBaseTexture() == &base && base.GetRefCount() == 2);
    property.SetTexture(5, 2, nullptr);
    assert(!base.freed && base.GetRefCount() == 1);

    using Setter = void (BSShaderPPLightingProperty::*)(unsigned, NiTexture*);
    Setter setters[]{&BSShaderPPLightingProperty::SetDiffuseTexture,
                     &BSShaderPPLightingProperty::SetNormalTexture,
                     &BSShaderPPLightingProperty::SetSpecularTexture};
    for (int i = 0; i < 3; ++i) {
        NiTexture a, b;
        a.slot = b.slot = &rows[i][1];
        (property.*setters[i])(1, &a);
        (property.*setters[i])(1, &a);
        assert(!a.freed && a.GetRefCount() == 1);
        for (int r = 0; r < 6; ++r)
            assert(property.GetTexture(r, 1) == (i == r ? &a : nullptr));
        (property.*setters[i])(1, &b);
        assert(a.freed == 1 && b.GetRefCount() == 1 && property.GetTexture(i, 1) == &b);
        (property.*setters[i])(1, nullptr);
        assert(b.freed == 1 && !property.GetTexture(i, 1) && property.GetBaseTexture() == &base);
    }
    property.SetTexture(0, 0, nullptr);
    assert(base.freed == 1 && !property.GetBaseTexture());
}
''']))


if __name__ == '__main__':
    run()
