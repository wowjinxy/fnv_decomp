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


ACTOR_ENTRIES = {
    ROOT + 'tesaiform_o2_variant.cpp': (
        '90fbe226b86651c29196bfba3c20bf9e0a66240c84bc4363ef59875d39bde0f0',
        'ActorAIEntry', 0x90, ('005fbf90', '005fc000', '005fbfc0')),
    ROOT + 'tesspelllist_o2_variant.cpp': (
        'c8bdbeca57953b8943bb64447bd04af96e277c0f4325418c820d42f5ffc31b68',
        'ActorSpellEntry', 0x7c, ('005fbfe0', '005fbf70', '005fc020')),
}


def actor_methods(owner, offset, addresses):
    size, save, load = addresses
    return f'''#include "TESActorBase.h"
#include "fnv_win32_form_secondary.h"

static TESActorBase* actor({owner}* part) {{
    return reinterpret_cast<TESActorBase*>(reinterpret_cast<unsigned char*>(part) - 0x{offset:x});
}}
// @fnv 0x{size}
unsigned short {owner}::SaveSize(unsigned flags) {{
    return actor(this)->GetSaveSize_005f16f0(flags);
}}
// @fnv 0x{save}
void {owner}::Save(unsigned flags) {{
    actor(this)->SaveGame_005f18c0(flags);
}}
// @fnv 0x{load}
void {owner}::Load(unsigned flags, unsigned current) {{
    actor(this)->LoadGame_005f1b30(flags, current);
}}
'''


def form_secondary(text, path):
    if path in ACTOR_ENTRIES:
        digest, *recipe = ACTOR_ENTRIES[path]
        if sha256(text.encode()).hexdigest() != digest:
            raise ValueError('Review changed actor entry: ' + path)
        return actor_methods(*recipe)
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
