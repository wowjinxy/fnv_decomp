"""PC texture form methods against a secondary-base layout, not a full TESForm."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_curve_owners import definition
from x86_texture_sets import BGS


def run():
    core = source('src/bscore/bsstring.cpp')
    form = source(BGS)
    check('texture_form', '\n'.join((
        r'''
#include <cassert>
#include <climits>
#include <initializer_list>
#include <cstddef>
#include <cstring>
#include "BSStringT.h"
struct BSShaderProperty { enum TextureTypeEnum : unsigned { BASE, MASK = 5 }; };
struct TESTexture {
    unsigned guard = 0x1234abcd;
    BSStringT<char> FullNameComponent;
    char* GetTextureResourceName();
};
struct BGSTextureSet {
    unsigned vtable, count;
    TESTexture pTextures[6];
    unsigned guard = 0xdeadbeef;
    const char* GetTexture(BSShaderProperty::TextureTypeEnum);
    void SetTexture(BSShaderProperty::TextureTypeEnum, const char*);
};
static_assert(offsetof(BGSTextureSet, pTextures) == 8 && sizeof(TESTexture) == 12);
''',
        core[core.index('unsigned int __cdecl BSMAX'):core.index('template BSStringT<char>::BSStringT();')],
        definition(core, 'unsigned int __cdecl BSMAX(unsigned int auiFirst'),
        method(source('src/fallout_shared/testexture.cpp'), 'char* TESTexture::GetTextureResourceName()'),
        method(form, 'const char* BGSTextureSet::GetTexture('),
        method(form, 'void BGSTextureSet::SetTexture('),
        r'''
int main() {
    using Type = BSShaderProperty::TextureTypeEnum;
    BGSTextureSet form{};
    form.count = 17;
    const char* paths[] = {"d", "n", "g", "h", "e", "m"};
    // 592E70 and 593030 operate relative to the secondary base at +30.
    const unsigned offsets[] = {8, 20, 44, 56, 68, 32};
    for (unsigned i = 0; i < 6; ++i) {
        auto slot = static_cast<Type>(i);
        assert(!form.GetTexture(slot));
        form.SetTexture(slot, paths[i]);
        auto& field = form.pTextures[(offsets[i]-8)/12].FullNameComponent;
        assert(field.pString && !strcmp(field.pString, paths[i]));
        assert(field.pString == form.GetTexture(slot) && field.pString != paths[i]);
    }
    for (unsigned i : {6u, 7u, 0x80000000u, ~0u}) {
        form.SetTexture(static_cast<Type>(i), "bad");
        assert(!form.GetTexture(static_cast<Type>(i)));
    }
    for (unsigned i = 0; i < 6; ++i) {
        auto slot = static_cast<Type>(i);
        assert(!strcmp(form.GetTexture(slot), paths[i]));
        form.SetTexture(slot, i % 2 ? "" : nullptr);
        assert(!form.GetTexture(slot));
        assert(form.pTextures[i].guard == 0x1234abcd);
    }
    assert(form.guard == 0xdeadbeef && form.count == 17);
}
''')))


if __name__ == '__main__':
    run()
