"""Win32 secondary form entries: forward to the complete-object PC target."""
from hashlib import sha256

from x86_doors import edit

ROOT = 'src/fallout_shared/'
MOVABLE = ROOT + 'bgsmovablestatic.cpp'
INGREDIENT = ROOT + 'magic/ingredientitem.cpp'
ENTRIES = {
    ROOT + 'bgsconstructibleobject_o2_variant.cpp': (
        '0ea988bd1593d0f406e6969af728110b647eb5832486445d9dd72613bbd670c0',
        '''#include "BGSConstructibleObject.h"
// @fnv 0x004f9cb0 -> 004f9480
void* ConstructibleModelEntry::Destroy(unsigned flags) {
    auto* root = reinterpret_cast<unsigned char*>(this) - 0x3c;
    return reinterpret_cast<BGSConstructibleObject*>(root)->Destroy(flags);
}'''),
    MOVABLE[:-4] + '_o2_variant.cpp': (
        'f3a25e01419889a53fd7b9c7dc4dac659f1e64bf8261a10d0b3a36ab00d9994f',
        '''#include "fnv_win32_movable_destroy.h"
// @fnv 0x004fc1a0 -> 004fc170
void* MovableStaticModelEntry::Destroy(unsigned flags) {
    auto* root = reinterpret_cast<unsigned char*>(this) - 0x44;
    return reinterpret_cast<Unk004fc170*>(root)->DestroyIfFlagged(flags);
}'''),
    INGREDIENT[:-4] + '_o2_variant.cpp': (
        '166fb13735d79ddac977bd2132731ea3a546b16c759179410ab4d2c2c22b5a9d',
        '''#include "fnv_win32_ingredient_flag.h"
// @fnv 0x0040a120 -> 00409a50
bool IngredientMagicEntry::InverseFlagOne() {
    auto* root = reinterpret_cast<unsigned char*>(this) - 0x30;
    return reinterpret_cast<FUN_00409a50_shell*>(root)->IngredientItem_EffectItemList_GetIngredientFlag1();
}'''),
}


def form_secondary(text, path):
    if path in ENTRIES:
        digest, body = ENTRIES[path]
        if sha256(text.encode()).hexdigest() != digest:
            raise ValueError('Review changed form entry: ' + path)
        return '#include "fnv_win32_form_secondary.h"\n' + body + '\n'
    if path == ROOT + 'bgsconstructibleobject.cpp':
        return edit(text, '    FUN_004f94b0();', '    this->BGSConstructibleObject::~BGSConstructibleObject();')
    if path == MOVABLE:
        text = edit(text, '''struct MovableStaticObject : TESFullName, BGSDestructibleObjectForm, TESObjectSTAT
{
    MovableStaticObject();
    virtual ~MovableStaticObject();
};''', '#include "fnv_win32_movable_destroy.h"')
        text = edit(text, '''void _Deallocate(void*);
struct Unk004fc170
{
    void FUN_004fbac0();
    void* DestroyIfFlagged(unsigned int);
};''', '')
        return edit(text, '''    FUN_004fbac0();
    if (flags & 1)
        _Deallocate(this);''', '''    reinterpret_cast<MovableStaticObject*>(this)->MovableStaticObject::~MovableStaticObject();
    if (flags & 1)
        ::operator delete(this);''')
    if path == INGREDIENT:
        text = edit(text, '''struct FUN_00409a30_shell
{
    bool IngredientItem_GetFlag(unsigned int aFlag);
};''', '#include "fnv_win32_ingredient_flag.h"')
        text = edit(text, '''struct FUN_00409a50_shell : FUN_00409a30_shell
{
    bool IngredientItem_EffectItemList_GetIngredientFlag1();
};''', '')
    return text
