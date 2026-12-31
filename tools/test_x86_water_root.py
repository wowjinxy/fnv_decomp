"""PC water root creation, borrowing and cleanup. The scene parent records attachment."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_water_root import OWNER, WATER, GLOBALS


def run():
    water = source(WATER)
    assert 'TESWaterSystem_GetWaterRoot(float)' not in water
    assert water.count('->CreateWaterShaderNode(') == 2
    assert 'NiPointer<NiNode> g_011c7c28(0);' in source(GLOBALS)
    assert '#include "fnv_win32_water_root.inl"' in source(OWNER)
    texture = source('src/fallout_shared/testexture.cpp')
    form = source('src/fallout_shared/teswaterform.cpp')
    font = source('src/bsmenu/font.cpp')
    check('water_paths', '\n'.join([r'''
#include <cassert>
#include <cstring>
#include <cstddef>
template<class T> struct BSStringT {
    T* pString;
    unsigned short sLen, capacity;
    unsigned Length() const;
};
struct TESTexture {
    unsigned tag;
    BSStringT<char> FullNameComponent;
    char* GetTextureResourceName();
    unsigned GetTextureNameLength();
};
struct TESWaterForm {
    char prefix[0x64];
    TESTexture NoiseTexture;
    unsigned GetNoiseTextureNameLength();
    const char* GetNoiseTextureName() const;
};
''',
        next(l for l in font.splitlines() if l.startswith('inline unsigned int FontStringRuntimeLength(')),
        method(font, 'template <class T> __forceinline unsigned int BSStringT<T>::Length() const'),
        method(texture, 'char* TESTexture::GetTextureResourceName()'),
        method(texture, 'unsigned TESTexture::GetTextureNameLength()'),
        method(form, 'unsigned int TESWaterForm::GetNoiseTextureNameLength()'),
        method(form, 'char const* TESWaterForm::GetNoiseTextureName() const'),
        r'''
int main() {
    TESWaterForm water{};
    assert(water.GetNoiseTextureName() && !*water.GetNoiseTextureName());
    assert(!water.GetNoiseTextureNameLength());
    static char path[65542];
    memset(path, 'x', sizeof(path) - 1);
    auto& value = water.NoiseTexture.FullNameComponent;
    value = {path, 0xfffe, 0xffff};
    assert(water.GetNoiseTextureName() == path && water.GetNoiseTextureNameLength() == 65534);
    value.sLen = 0xffff;
    assert(water.GetNoiseTextureNameLength() == sizeof(path) - 1);
    assert(value.sLen == 0xffff && value.pString == path);
}
''']))
    check('water_root', r'''
#include <cassert>
#include <cstddef>
#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiPointer.h"
#include "fnv_win32_water_root.h"
static unsigned creates, clears, destroyed;
class NiAVObject {};
class NiNode : public NiAVObject {
public:
    unsigned refs = 0;
    NiAVObject* child = nullptr;
    char pad[0xac - 8];
    explicit NiNode(unsigned short n) { assert(!n); ++creates; }
    void IncRefCount() { ++refs; }
    void DecRefCount() {
        assert(refs);
        if (--refs == 0) {
            assert(clears == destroyed + 1);
            ++destroyed;
            delete this;
        }
    }
    void NiNode_RemoveAllChildren() {
        assert(TESWaterSystem_GetWaterRoot() == this);
        ++clears;
    }
    void AttachChildInAvailableSlot(NiAVObject* item, bool first) {
        assert(!child && first && item == TESWaterSystem_GetWaterRoot());
        child = item;
    }
};
struct TES { char pad[12]; NiNode* pObjRoot; };
TES* g_TES;
NiPointer<NiNode> g_011c7c28;
#include "fnv_win32_water_root.inl"

int main()
{
    NiNode parent(0);
    TES world = {{}, &parent};
    g_TES = &world;
    TESWaterSystem_ClearWaterRoot();
    for (unsigned i = 1; i <= 2; ++i)
    {
        assert(!TESWaterSystem_GetWaterRoot());
        EnsureWaterRoot();
        auto* node = TESWaterSystem_GetWaterRoot();
        assert(parent.child == node && node->refs == 1);
        EnsureWaterRoot();
        assert(creates == i + 1 && TESWaterSystem_GetWaterRoot() == node && node->refs == 1);
        node->IncRefCount();
        TESWaterSystem_ClearWaterRoot();
        TESWaterSystem_ClearWaterRoot();
        assert(!TESWaterSystem_GetWaterRoot() && clears == i && node->refs == 1);
        parent.child = nullptr;
        node->DecRefCount();
        assert(destroyed == i);
    }
}
''')


if __name__ == '__main__':
    run()
