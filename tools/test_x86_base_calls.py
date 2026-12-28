"""PC base-call edges: isolated actor, effect and missile checks."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_base_calls import ACTOR, CASTER, EFFECT, VAMPIRE, MISSILE


def run():
    actor, caster, effect, vampire, missile = map(source, (ACTOR, CASTER, EFFECT, VAMPIRE, MISSILE))
    for caller, shadow in ((actor, 'void MagicCaster::CastSpellAtTarget('),
                           (vampire, 'void ActiveEffect::InitLoadGame(Actor*'),
                           (missile, 'void Projectile::RevertBGS_009c58e0(')):
        if shadow in caller:
            raise AssertionError(shadow)
    check('base_calls', r'''
#include <cassert>
#include <cstdint>
struct TESObjectREFR { virtual ~TESObjectREFR() {} };
struct Actor : TESObjectREFR {};
struct Character : Actor {};
struct TESForm { virtual ~TESForm() {} };
struct TESBoundObject : TESForm {};
struct MagicTarget {};
enum { MagicSystem__SpellType_DISEASE = 1 };
struct SpellItem {
    int kind;
    int GetSpellType() { return kind; }
};
struct MagicCaster {
    SpellItem* selected = nullptr;
    int shots = 0;
    bool loaded = false;
    void SetSelectedMagicItem(SpellItem* spell) { selected = spell; }
    void LaunchMagicProjectile(float a, void* p, bool flag, float b, bool last) {
        assert(selected && a == 0 && !p && b == 1 && !last);
        ++shots;
        loaded = flag;
    }
    void CastSpellAtTarget(SpellItem*, MagicTarget*, bool);
};
struct FUN_0094c890_Class : MagicCaster {
    void CastSpellAtTarget_Thunk(SpellItem*, MagicTarget*, bool);
};
struct ActiveEffect;
struct MagicHitEffect {
    int calls = 0;
    TESObjectREFR* lastActor = nullptr;
    void InitLoadGame(ActiveEffect* me, TESObjectREFR* a) {
        assert(me);
        ++calls;
        lastActor = a;
    }
};
template<class T> struct BSSimpleList {
    T item;
    BSSimpleList* next;
    bool IsEmpty() { return !item; }
    T GetItem() { return item; }
    BSSimpleList* GetNext() { return next; }
};
struct Game {
    unsigned version = 0x29;
    unsigned GetCurrentVersion() { return version; }
} game, *g_TESSaveLoadGame = &game;
struct ActiveEffect {
    MagicCaster* m_pEffectInstance = nullptr;
    MagicTarget* pTarget = nullptr;
    TESBoundObject* pSource = nullptr;
    BSSimpleList<MagicHitEffect*>* pHitEffectList = nullptr;
    void InitLoadGame(Actor*);
};
struct VampirismEffect : ActiveEffect {
    void InitLoadGame(Actor*);
};
MagicCaster caster;
MagicTarget target;
TESBoundObject original, remapped;
MagicCaster* FUN_00818c60(MagicCaster*) { return &caster; }
MagicTarget* FUN_00825550(MagicTarget*) { return &target; }
TESForm* TESForm_GetFormByNumericID(unsigned id) {
    assert(id == uintptr_t(&original));
    return &remapped;
}
struct BGSLoadFormBuffer {};
struct Projectile {
    int pad[0x150 / 4];
    void RevertBGS_009c58e0(BGSLoadFormBuffer*);
};
struct MissileProjectile : Projectile {
    int impact;
    void RevertBGS_009bab70(BGSLoadFormBuffer*);
};
static_assert(sizeof(Projectile)==0x150);
BGSLoadFormBuffer buffer;
int reverted = 0;
void Projectile::RevertBGS_009c58e0(BGSLoadFormBuffer* b) {
    assert(b == &buffer && static_cast<MissileProjectile*>(this)->impact == 9);
    ++reverted;
}
''' + '\n'.join([
        method(actor, 'void FUN_0094c890_Class::CastSpellAtTarget_Thunk('),
        method(caster, 'void MagicCaster::CastSpellAtTarget('),
        method(effect, 'void ActiveEffect::InitLoadGame(Actor*'),
        method(vampire, 'void VampirismEffect::InitLoadGame('),
        method(missile, 'void MissileProjectile::RevertBGS_009bab70('),
    ]) + r'''
int main() {
    MissileProjectile missile{};
    missile.impact = 9;
    missile.RevertBGS_009bab70(&buffer);
    assert(reverted == 1 && !missile.impact);
    FUN_0094c890_Class c;
    SpellItem spell{0};
    c.CastSpellAtTarget_Thunk(&spell, &target, true);
    spell.kind = 1;
    c.CastSpellAtTarget_Thunk(&spell, nullptr, true);
    assert(!c.shots && !c.selected);
    c.CastSpellAtTarget_Thunk(&spell, &target, false);
    assert(c.shots == 1 && c.selected == &spell && !c.loaded);
    c.CastSpellAtTarget_Thunk(&spell, &target, true);
    assert(c.shots == 2 && c.loaded);
    VampirismEffect v;
    Character player;
    MagicHitEffect h, i;
    BSSimpleList<MagicHitEffect*> last{&i, nullptr}, first{&h, &last};
    v.pHitEffectList = &first;
    v.m_pEffectInstance = &c;
    v.pSource = &original;
    v.InitLoadGame(&player);
    assert(!h.calls && !i.calls && v.pSource == &original && v.m_pEffectInstance == &caster);
    MagicTarget previous;
    v.pTarget = &previous;
    game.version = 0x2a;
    v.InitLoadGame(&player);
    assert(v.pSource == &remapped && v.pTarget == &target);
    assert(h.calls == 1 && i.calls == 1 && h.lastActor == &player && i.lastActor == &player);
}
''')


if __name__ == '__main__':
    run()
