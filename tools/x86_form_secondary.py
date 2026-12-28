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


CREATURE = ROOT + 'tescreature'
CREATURE_UNITS = {
    CREATURE + '.cpp': 'a8e159c2b5fc4ff053584d4a0d39590028a638be316081b09c5690322d70908b',
    CREATURE + '_o2_variant.cpp': '8ea6e5a4922f3ef17ff380f64e377e6fa71ea3aa1a030f4641662e7aa4ae2db8',
    CREATURE + '_rtti2_variant.cpp': '08f2486d48cf8f258698ce0b8c4d207e41adec5f3adb30716832e8bf46363cd6',
}


def creature_entries(text, path):
    if sha256(text.encode()).hexdigest() != CREATURE_UNITS[path]:
        raise ValueError('Review changed creature receivers: ' + path)
    if path.endswith('_o2_variant.cpp'):
        return '#include "fnv_win32_creature_entries.inl"\n'
    if path.endswith('_rtti2_variant.cpp'):
        # The PC's combat-style branch uses an identically zero mask.
        return text[:text.index('namespace fnv_005fb270 {')] + '''
#include "fnv_win32_creature_entries.h"
// @fnv 0x005fb270
void TESCreature::LoadGameLegacy(unsigned flags, unsigned current) {
    TESActorBase::LoadGame_005f1b30(flags, current);
    if (flags & 0x200) {
        TESForm::LoadGameDataOLD(&m_ucField00, 1);
        TESForm::LoadGameDataOLD(&m_ucField01, 1);
        TESForm::LoadGameDataOLD(&m_ucField02, 1);
    }
}
'''
    text = (text[:text.index('void __cdecl Deallocate(void*);')]
            + '#include "fnv_win32_creature_entries.h"\nnamespace p07 {\n'
            + text[text.index('// @fnv 0x005f75b0'):])
    text = edit(text, '((DtorStandIn*)this)->FUN_0083dec0();',
                'reinterpret_cast<TESCreature*>(this)->TESCreature::~TESCreature();')
    text = edit(text, '        Deallocate(this);', '        ::operator delete(this);')
    text = (text[:text.index('struct FUN_005f16f0_shell\n')]
            + text[text.index('// @fnv 0x005fb180'):])
    text = edit(text, 'isize += GetSaveSize_005f16f0(aiFlags);',
                'isize += reinterpret_cast<TESActorBase*>(this)->GetSaveSize_005f16f0(aiFlags);')
    start = text.index('struct FUN_00608e00_shell\n')
    end = text.index('\n}', text.index('void TESCreature::SaveGameLegacy(')) + 2
    return text[:start] + '''// @fnv 0x005fb1e0
void TESCreature::SaveGameLegacy(unsigned flags) {
    TESActorBase::SaveGame_005f18c0(flags);
    if (flags & 0x200) {
        TESForm::SaveGameDataOLD(&m_ucField00, 1);
        TESForm::SaveGameDataOLD(&m_ucField01, 1);
        TESForm::SaveGameDataOLD(&m_ucField02, 1);
    }
}''' + text[end:]


def light_record(text, path):
    if path == ROOT + 'teslight_o2_variant.cpp':
        if sha256(text.encode()).hexdigest() != '6cd100ab1ebf79a43b34bc7d4de6d029ab2298896929442d4092aba901a6d111':
            raise ValueError('Review light secondary entries')
        return '#include "fnv_win32_light_entries.inl"\n'
    if path == ROOT + 'teslight.cpp':
        start = text.index('struct LightRecordAccess : TESObjectLIGH\n')
        text = (text[:start] + '#include "fnv_win32_light_entries.h"\n#include "fnv_win32_form_flags.h"'
                + text[text.index('\n};', start) + 3:])
        text = edit(text, 'reinterpret_cast<FormRecordAccess*>(this)->GetRecordSaveSize(aiFlags)',
                    'reinterpret_cast<FUN_00484bf0_shell*>(this)->GetFlaggedDataSize(aiFlags)')
        text = edit(text, 'reinterpret_cast<FormRecordAccess*>(this)->BeginRecordSave(aiFlags)',
                    'TESForm::SaveGameLegacy(aiFlags)')
        text = edit(text, 'reinterpret_cast<FormRecordAccess*>(this)->LoadRecordArguments(aiFlags, aiCurrentFlags)',
                    'TESForm::LoadGameLegacy(aiFlags, aiCurrentFlags)')
        return edit(text, '        _Deallocate(this);', '        ::operator delete(this);')
    if path == ROOT + 'tesvalueform_od_variant.cpp':
        return edit(text, 'fnv_0048e9e0::g_TESSaveLoadGame->', '::g_TESSaveLoadGame->')
    if path == ROOT + 'tesform.cpp':
        text = edit(text, '''struct FUN_00484bf0_shell
{
    unsigned short __thiscall GetFlaggedDataSize(unsigned int aiFlags);
};''', '#include "fnv_win32_form_flags.h"')
        start = text.index('struct PC7d\n')
        end = text.index('\n}', text.index('void PC7d::TESForm_SaveGame(', start)) + 2
        text = text[:start] + '''// @fnv 0x00484c20
static_assert(offsetof(TESForm, iFormFlags) == 8);
void TESForm::SaveGameLegacy(unsigned flags) {
    if (flags & 1) SaveGameDataOLD(&iFormFlags, 4);
}''' + text[end:]
        start = text.index('namespace form_load_legacy {')
        end = text.index('\n}\n\n}', start) + 5
        return text[:start] + '''#include "TESObjectREFR.h"
// @fnv 0x00484c50
void TESForm::LoadGameLegacy(unsigned flags, unsigned) {
    if (flags & 1) {
        unsigned incoming;
        LoadGameDataOLD(&incoming, 4);
        iFormFlags = mergeLegacyFormFlags(iFormFlags, incoming, dynamic_cast<TESObjectREFR*>(this) != nullptr);
    }
}''' + text[end:]
    return text


def form_secondary(text, path):
    if path == ROOT + 'tesvalueform.cpp':
        if sha256(text.encode()).hexdigest() != '9542858e7ac211fbdb941d6e287cd9d71928a48baccf7aa60079399a3043517b':
            raise ValueError('Review value-form secondary entries')
        return '#include "fnv_win32_value_entries.inl"\n'
    text = light_record(text, path)
    if path in CREATURE_UNITS:
        return creature_entries(text, path)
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
