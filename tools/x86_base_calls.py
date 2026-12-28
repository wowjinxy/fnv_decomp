"""Route PC base calls to their owning units, not empty caller definitions."""
from x86_doors import edit

MISSILE = 'src/fallout/ai/combat/missileprojectile.cpp'
PROJECTILE = 'src/fallout/ai/combat/projectile.cpp'
VAMPIRE = 'src/fallout/magic/vampirismeffect.cpp'
EFFECT = 'src/fallout/magic/activeeffect.cpp'
ACTOR = 'src/fallout/ai/actor.cpp'
CASTER = 'src/fallout/magic/magiccaster.cpp'


def base_calls(text, path):
    if path == MISSILE:
        # 009BAB70 calls 009C58E0 before clearing the missile's +150.
        return edit(text, '''// src: COMMUNITY 0x009c58e0
void Projectile::RevertBGS_009c58e0(BGSLoadFormBuffer* apLoadGameBuffer)
{}
''', '')
    if path == VAMPIRE:
        # 0082D110 calls 00805670, not the load-buffer path at 008066D0.
        return edit(text, '''void ActiveEffect::InitLoadGame(Actor* apActor)
{
    (void)apActor;
}
''', '')
    if path == ACTOR:
        # The qualified call at 0094C890 dispatches to 008157A0.
        return edit(text, '''void MagicCaster::CastSpellAtTarget(::SpellItem* apSpell, MagicTarget* apDesiredTarget, bool abLoadCast)
{}
''', '')
    return text
