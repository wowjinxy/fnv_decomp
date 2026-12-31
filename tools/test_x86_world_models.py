"""Test PC model selection with controlled paths and sparse extra data."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_world_models import ACTOR, EXTRA, LOOKUP


def run():
    assert '#include "fnv_win32_world_models.inl"' in source(LOOKUP)
    font = source('src/bsmenu/font.cpp')
    face = source('src/fallout_shared/facegen/bsfacegenmanager.cpp')
    extra = source(EXTRA)
    code = '\n'.join([r'''
#include <cassert>
#include <cstddef>
#include <cstring>
#include "SEX.h"
template<class T> struct BSStringT {
    const T* pString;
    unsigned short sLen, capacity;
    unsigned Length() const;
};
''',
        next(l for l in font.splitlines() if l.startswith('inline unsigned int FontStringRuntimeLength(')),
        method(font, 'template <class T> __forceinline unsigned int BSStringT<T>::Length() const'),
        FIXTURES,
        method(extra, 'TESModel* ExtraDataList::ExtraDataList_GetModelSwap()'),
        method(extra, 'unsigned char ExtraDataList::GetWeaponModIndex()'),
        method(face, 'SEX TESActorBase::GetSex() const'),
        method(source(ACTOR), 'SEX TESActorBase::GetSex()'),
        '#include "fnv_win32_world_models.inl"',
        TEST,
    ])
    check('world_models', code)


FIXTURES = r'''
struct TESModel {
    virtual const char* GetModelFilePath() { return m_kModelFilePath.pString; }
    BSStringT<char> m_kModelFilePath{"",0,0};
    char pad[12]{};
    unsigned GetModelLength();
    unsigned GetModelLength() const;
};
struct TESModelTextureSwap : TESModel { char unused[8]{}; };
struct TESBipedModelForm {
    char prefix[0x4c];
    TESModelTextureSwap groundModel[2];
    TESModelTextureSwap* GetWorldModel(int);
    TESModel* GetWeaponModel(SEX);
};
struct Form {
    virtual ~Form() = default;
    unsigned id;
    char pad[0x34];
    unsigned GetFormID() { return id; }
};
struct TESObjectWEAP : Form, TESModelTextureSwap {
    char pad1[0xf4 - 0x5c];
    signed char data;
    char pad2[0x200 - 0xf5];
    TESModel WorldModel;
    char pad3[0x270 - 0x218];
    TESModelTextureSwap WorldModelMod1, WorldModelMod2, WorldModelMod3;
    TESModelTextureSwap WorldModelMod12, WorldModelMod13, WorldModelMod23, WorldModelMod123;
    int GetWeaponType() const { return data; }
    TESModel* GetWeaponModel();
    TESModel* GetModTESModel(unsigned char, bool);
};
struct BSExtraData { unsigned prefix[3]; };
struct ExtraWeaponModFlags : BSExtraData { unsigned char m_ucWeaponModFlags; unsigned char tail[3]; };
struct Swap : BSExtraData { TESModel* model; TESModel* other; };
struct ExtraDataList {
    Swap* swap;
    ExtraWeaponModFlags* flags;
    BSExtraData* GetExtraData(unsigned char k) {
        if (k == 0x5b) return swap;
        assert(k == 0x8d);
        return flags;
    }
    TESModel* ExtraDataList_GetModelSwap();
    unsigned char GetWeaponModIndex();
};
constexpr int ENUM_FORM_ID_NPC__ID = 42;
struct TESActorBaseData {
    unsigned flags;
    bool GetFlag(unsigned bit) const { return flags & bit; }
};
struct TESActorBase : TESActorBaseData {
    int form;
    int GetFormType() const { return form; }
    SEX GetSex();
    SEX GetSex() const;
};
'''


TEST = r'''
int main() {
    TESObjectWEAP weapon{};
    TESModel* base = &weapon;
    assert(reinterpret_cast<char*>(base) - reinterpret_cast<char*>(&weapon) == 0x3c);
    TESModel* mods[] = {base, &weapon.WorldModelMod1, &weapon.WorldModelMod2, &weapon.WorldModelMod12,
        &weapon.WorldModelMod3, &weapon.WorldModelMod13, &weapon.WorldModelMod23, &weapon.WorldModelMod123};
    ExtraDataList list{};
    assert(!list.ExtraDataList_GetModelSwap() && !list.GetWeaponModIndex());
    ExtraWeaponModFlags flags{};
    memset(flags.tail, 0xff, 3);
    Swap swap{};
    swap.model = mods[3];
    swap.other = mods[7];
    list = {&swap, &flags};
    assert(list.ExtraDataList_GetModelSwap() == mods[3]);
    for (unsigned bits = 0; bits < 256; ++bits) {
        flags.m_ucWeaponModFlags = static_cast<unsigned char>(bits);
        assert(list.GetWeaponModIndex() == bits);
        for (int mode = 0; mode < 32; ++mode) {
            weapon.data = (mode & 1) ? -1 : 0;
            bool noWorld = mode & 2;
            bool special = mode & 4;
            weapon.id = special ? 0x1735d4 : 0x1735d5;
            weapon.WorldModel.m_kModelFilePath.pString = (mode & 8) ? "world" : "";
            for (unsigned i = 1; i < 8; ++i)
                mods[i]->m_kModelFilePath.pString = (mode & 16) ? "mod" : "";
            TESModel* world = (mode & 8) ? &weapon.WorldModel : base;
            TESModel* expected = (!weapon.data && !noWorld) ? world :
                ((mode & 16) && !special ? mods[bits % 8] : base);
            assert(weapon.GetWeaponModel() == world);
            assert(weapon.GetModTESModel(list.GetWeaponModIndex(), noWorld) == expected);
        }
    }
    TESBipedModelForm biped{};
    TESActorBase actor{};
    assert(actor.GetSex() == SEX_SEX_NONE);
    actor.form = 42;
    actor.flags = 2;
    assert(biped.GetWeaponModel(actor.GetSex()) == &biped.groundModel[0]);
    actor.flags = 3;
    assert(actor.GetSex() == SEX_SEX_FEMALE);
    assert(biped.GetWeaponModel(actor.GetSex()) == &biped.groundModel[0]);
    auto& second = biped.groundModel[1];
    second.m_kModelFilePath = {"abc", 0xffff, 0};
    assert(second.GetModelLength() == 3 && biped.GetWeaponModel(actor.GetSex()) == &second);
    second.m_kModelFilePath = {"", 1, 1};
    assert(second.GetModelLength() == 1 && biped.GetWorldModel(1) == &second);
}
'''


if __name__ == '__main__':
    run()
