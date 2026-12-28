"""Win32 typed secondary entries: verify full receiver, flags, and bit inversion."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import function, unit
from test_vector_checks import release_image
from x64_sources import prepare_selected_tree
from x86_form_secondary import ACTOR_ENTRIES, ENTRIES, INGREDIENT
from x86_form_secondary import CREATURE


def run():
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='form-secondary-') as folder:
        temp = Path(folder)
        tree = temp / 'sources'
        paths = [*ENTRIES, *ACTOR_ENTRIES, CREATURE + '_o2_variant.cpp']
        prepare_selected_tree(ROOT, tree, paths, 'x86')
        ingredient = unit(INGREDIENT)
        source = r'''
#include <cassert>
#include <initializer_list>
#include "BGSConstructibleObject.h"
#include "TESActorBase.h"
#include "fnv_win32_movable_destroy.h"
#include "fnv_win32_ingredient_flag.h"
#include "fnv_win32_form_secondary.h"
#include "fnv_win32_creature_entries.h"
static void* expected;
static unsigned seen;
static unsigned second;
unsigned short TESActorBase::GetSaveSize_005f16f0(unsigned flags) {
    assert(this == expected && (flags & ~0x200u) == 0x80000001u);
    return 0xfedc;
}
void TESActorBase::SaveGame_005f18c0(unsigned flags) {
    assert(this == expected);
    seen = flags;
}
void TESActorBase::LoadGame_005f1b30(unsigned flags, unsigned current) {
    assert(this == expected);
    seen = flags;
    second = current;
}
template<class T> void actorCheck(T* part) {
    seen = second = 0;
    assert(part->SaveSize(0x80000001u) == 0xfedc);
    part->Save(0x12480001);
    assert(seen == 0x12480001);
    part->Load(0x76543210, 0xfedcba98);
    assert(seen == 0x76543210 && second == 0xfedcba98);
}
// Record deletion requests without constructing or destroying a live game form.
void* BGSConstructibleObject::Destroy(unsigned flags) {
    assert(this == expected);
    seen = flags;
    return this;
}
void* Unk004fc170::DestroyIfFlagged(unsigned flags) {
    assert(this == expected);
    seen = flags;
    return this;
}
'''
        source += function(ingredient, 'bool FUN_00409a30_shell::IngredientItem_GetFlag(')
        source += function(ingredient, 'bool FUN_00409a50_shell::IngredientItem_EffectItemList_GetIngredientFlag1(')
        main = unit(CREATURE + '.cpp')
        source += function(main, 'unsigned short CreatureSaveSize::GetSaveSize(')
        source += function(main, 'void TESCreature::SaveGameLegacy(')
        source += function(unit(CREATURE + '_rtti2_variant.cpp'), 'void TESCreature::LoadGameLegacy(')
        source += r'''
static unsigned char record[3];
static unsigned pos;
void TESForm::SaveGameDataOLD(void* p, unsigned size) {
    assert(this == expected && size == 1 && pos < 3 && seen == 0x80000201);
    record[pos++] = *static_cast<unsigned char*>(p);
}
void TESForm::LoadGameDataOLD(void* p, unsigned size) {
    assert(this == expected && size == 1 && pos < 3 && seen == 0x80000201 && second == 0xabc);
    *static_cast<unsigned char*>(p) = record[pos++];
}
void* p07::DelStandIn::FUN_005f75b0(unsigned flags) {
    assert(this == expected && flags == 3);
    return this;
}
template<class T> void creatureCheck(T* entry, unsigned char* data) {
    data[-1] = 8;
    data[3] = 9;
    for (unsigned mask : {0u, 0x200u}) {
        const unsigned flags = 0x80000001u | mask;
        assert(entry->SaveSize(flags) == 0xfedc + (mask ? 3 : 0));
        pos = seen = second = 0;
        data[0] = 17; data[1] = 28; data[2] = 39;
        entry->Save(flags);
        assert(seen == flags && pos == (mask ? 3 : 0));
        if (mask) assert(record[0] == 17 && record[1] == 28 && record[2] == 39);
        pos = seen = 0;
        data[0] = data[1] = data[2] = 0xff;
        entry->Load(flags, 0xabc);
        assert(seen == flags && second == 0xabc && pos == (mask ? 3 : 0));
        for (int i = 0; i < 3; ++i) assert(data[i] == (mask ? record[i] : 0xff));
        assert(data[-1] == 8 && data[3] == 9);
    }
}
int main() {
    alignas(16) unsigned char bytes[512]{};
    expected = bytes;
    creatureCheck(reinterpret_cast<CreatureSpellEntry*>(bytes+0x7c), bytes+0x12d);
    creatureCheck(reinterpret_cast<CreatureAIEntry*>(bytes+0x90), bytes+0x12d);
    assert(reinterpret_cast<CreatureDamageEntry*>(bytes+0xdc)->Destroy(3) == expected);
    actorCheck(reinterpret_cast<ActorSpellEntry*>(bytes+0x7c));
    actorCheck(reinterpret_cast<ActorAIEntry*>(bytes+0x90));
    for (unsigned flags = 0; flags < 4; ++flags) {
        seen = ~0u;
        assert(reinterpret_cast<ConstructibleModelEntry*>(bytes+0x3c)->Destroy(flags) == expected);
        assert(seen == flags);
        seen = ~0u;
        assert(reinterpret_cast<MovableStaticModelEntry*>(bytes+0x44)->Destroy(flags) == expected);
        assert(seen == flags);
    }
    for (int i = 0; i != 256; ++i) {
        bytes[0xa0] = static_cast<unsigned char>(i);
        assert(reinterpret_cast<IngredientMagicEntry*>(bytes+0x30)->InverseFlagOne() == !(i & 1));
    }
}
'''
        cpp = temp / 'check.cpp'
        cpp.write_text(source, encoding='ascii')
        for mode in ('Od', 'O2'):
            exe = temp / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/Gy', '/' + mode,
                            '/I' + str(tree / 'include'), '/FI' + str(tree / 'include/fnv_x64.h'),
                            str(cpp), *(str(tree / path) for path in paths),
                            '/Fe:' + str(exe), '/link', '/OPT:REF', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=temp, env=env, check=True)
            subprocess.run([exe], cwd=temp, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', mode, 'secondary entries and creature save/load bytes passed')


if __name__ == '__main__':
    run()
