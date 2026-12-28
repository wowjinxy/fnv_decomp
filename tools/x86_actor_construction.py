"""Route Win32 TESDataHandler allocation through the real actor hierarchy."""
from x86_doors import block, edit

ACTOR = 'src/fallout/ai/actor.cpp'
CHARACTER = 'src/fallout/ai/character.cpp'
CREATURE = 'src/fallout/ai/creature.cpp'
HANDLER = 'src/fallout_shared/tesdatahandler.cpp'
STAGING = 'src/staging/blk_008c0000_od.cpp'


def actor_construction(text, path):
    if path == ACTOR:
        # The native Actor(bool) already calls all five base constructors,
        # both modifier lists, both pointer lists, NiPoint3 and 87D890.
        text = block(text, 'struct BForm_S\n', 'namespace fnv_008805f0 {', '')
        return edit(text, 'Actor::Actor(bool addToProcesses)', '''// @fnv 0x0087d4a0
Actor::Actor(bool addToProcesses)''')
    if path == CHARACTER:
        # 8D1D30 passes true to 87D4A0; 8D1F40 forwards its bool.
        # Neither clears the intervening padding bytes.
        return edit(text, '''Character::Character(bool addToProcesses) : Actor(addToProcesses), pBiped(nullptr),
    fArmorRating(-1.0f), fArmorThreshold(-1.0f), bTrespassing(false), bGuard(false),
    layoutPadding1C2(0), fequippedweight(-1.0f)
{
    TESForm::SetFormType(static_cast<ENUM_FORM_ID>(0x3b));
    bAttackOnNextTheft = bIgnoreCrime = false;
    iThiefCrimeStamp = iMinorCrimes = iMajorCrimes = 0;
}''', '''// @fnv 0x008d1f40
Character::Character(bool addToProcesses) : Actor(addToProcesses)
{
    TESForm::SetFormType(static_cast<ENUM_FORM_ID>(0x3b));
    pBiped = nullptr;
    fArmorRating = -1.0f;
    fArmorThreshold = -1.0f;
    bGuard = false;
    fequippedweight = -1.0f;
    bTrespassing = false;
    bAttackOnNextTheft = false;
    iThiefCrimeStamp = 0;
    iMinorCrimes = 0;
    iMajorCrimes = 0;
    bIgnoreCrime = false;
}''')
    if path == CREATURE:
        # 8D43A0 is the true-argument form of 8D4500.
        return edit(text, '''Creature::Creature(bool addToProcesses) : Actor(addToProcesses), bRagDoll(false),
    _pdbpad_1b5{}, fArmorRating(-1.0f), fArmorThreshold(-1.0f)
{
    TESForm::SetFormType(static_cast<ENUM_FORM_ID>(0x3c));
    iMinorCrimes = iMajorCrimes = 0;
}''', '''// @fnv 0x008d4500
Creature::Creature(bool addToProcesses) : Actor(addToProcesses)
{
    TESForm::SetFormType(static_cast<ENUM_FORM_ID>(0x3c));
    bRagDoll = false;
    fArmorRating = -1.0f;
    fArmorThreshold = -1.0f;
    iMajorCrimes = 0;
    iMinorCrimes = 0;
}''')
    if path == STAGING:
        return block(text, 'struct FUN_0087d4a0\n', 'struct FUN_008d56c0_class\n', '')
    if path == HANDLER:
        text = block(text, 'struct FUN_0087d4a0\n', 'struct Arr86\n', '')
        text = block(text, 'class FUN_008d1d30 : public TESObjectREFR\n',
                     'struct HandlerView : TESDataHandler\n', '')
        text = block(text, 'struct NPCRef : RefView\n', 'struct PlainRef : RefView\n', '')
        text = edit(text, '#include "../../include/Actor.h"', '''#include "../../include/Actor.h"
#include "../../include/Character.h"
#include "../../include/Creature.h"
static_assert(sizeof(Actor) == 0x1b4 && sizeof(Character) == 0x1c8 && sizeof(Creature) == 0x1c0);
static_assert(offsetof(Actor, bAttackOnNextTheft) == 0x134 && offsetof(Actor, iThiefCrimeStamp) == 0x138);
static_assert(offsetof(Actor, iMinorCrimes) == 0x13c && offsetof(Actor, iMajorCrimes) == 0x140);
static_assert(offsetof(Actor, bIgnoreCrime) == 0x144);
static_assert(offsetof(Character, pBiped) == 0x1b4 && offsetof(Character, fArmorRating) == 0x1b8);
static_assert(offsetof(Character, fArmorThreshold) == 0x1bc && offsetof(Character, bGuard) == 0x1c1);
static_assert(offsetof(Character, bTrespassing) == 0x1c0 && offsetof(Character, fequippedweight) == 0x1c4);
static_assert(offsetof(Creature, bRagDoll) == 0x1b4 && offsetof(Creature, fArmorRating) == 0x1b8);
static_assert(offsetof(Creature, fArmorThreshold) == 0x1bc);''')
        for old, model, cls in [('FUN_008d1d30', 'NPCRef', 'Character'), ('CreatureRef', 'CreatureRef', 'Creature')]:
            text = edit(text, f'b = new {old};', f'b = ::new ::{cls}(true);')
            text = edit(text, f'ref = new {model};', f'ref = reinterpret_cast<RefView*>(::new ::{cls}(true));')
        return text
    return text
