"""Win32 character and creature constructor effects at the actor boundary."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_actor_construction import CHARACTER, CREATURE, HANDLER


def run():
    handler = source(HANDLER)
    for model in ('Character', 'Creature'):
        assert handler.count('::new ::' + model + '(true)') == 2
    character = method(source(CHARACTER), 'Character::Character(bool addToProcesses)')
    creature = method(source(CREATURE), 'Creature::Creature(bool addToProcesses)')
    check('actor_construction', r'''
#include <cassert>
#include <cstring>
#include <new>
using ENUM_FORM_ID = int;
static int phase, kind;
static bool forwarded;
struct TESForm {
    void SetFormType(ENUM_FORM_ID id) {
        assert(phase == 1);
        kind = id;
        phase = 2;
    }
};
struct Actor : TESForm {
    unsigned char before[0x134];
    bool bAttackOnNextTheft;
    int iThiefCrimeStamp;
    unsigned iMinorCrimes, iMajorCrimes;
    bool bIgnoreCrime;
    unsigned char rest[0x6f];
    Actor(bool add) {
        assert(phase == 0);
        forwarded = add;
        ++phase;
        bAttackOnNextTheft = bIgnoreCrime = true;
        iThiefCrimeStamp = 16;
        iMinorCrimes = iMajorCrimes = 21;
    }
};
struct Character : Actor {
    void* pBiped;
    float fArmorRating, fArmorThreshold;
    bool bTrespassing, bGuard;
    unsigned short layoutPadding1C2;
    float fequippedweight;
    Character(bool);
};
struct Creature : Actor {
    bool bRagDoll;
    char _pdbpad_1b5[3];
    float fArmorRating, fArmorThreshold;
    Creature(bool);
};
static_assert(sizeof(Actor)==0x1b4 && sizeof(Character)==0x1c8 && sizeof(Creature)==0x1c0);
''' + character + creature + r'''
int main() {
    alignas(16) unsigned char storage[0x1d0];
    for (int i = 0; i < 2; ++i) {
        phase = 0;
        memset(storage, 0x73, sizeof storage);
        Character* c = ::new (storage) Character(i != 0);
        assert(phase == 2 && forwarded == (i != 0) && kind == 0x3b);
        assert(!c->bAttackOnNextTheft && !c->bIgnoreCrime && !c->iThiefCrimeStamp);
        assert(!c->iMinorCrimes && !c->iMajorCrimes && !c->pBiped && !c->bGuard && !c->bTrespassing);
        assert(c->fArmorRating == -1 && c->fArmorThreshold == -1 && c->fequippedweight == -1);
        assert(storage[0x1c2] == 0x73 && storage[0x1c3] == 0x73 && storage[0x1c8] == 0x73);
        c->~Character();
        phase = 0;
        memset(storage, 0x73, sizeof storage);
        Creature* r = ::new (storage) Creature(i != 0);
        assert(phase == 2 && forwarded == (i != 0) && kind == 0x3c);
        assert(r->bAttackOnNextTheft && r->bIgnoreCrime && r->iThiefCrimeStamp == 16);
        assert(!r->iMinorCrimes && !r->iMajorCrimes && !r->bRagDoll);
        assert(r->fArmorRating == -1 && r->fArmorThreshold == -1);
        assert(storage[0x1b5] == 0x73 && storage[0x1b6] == 0x73 && storage[0x1b7] == 0x73);
        assert(storage[0x1c0] == 0x73);
        r->~Creature();
    }
}
''')


if __name__ == '__main__':
    run()
