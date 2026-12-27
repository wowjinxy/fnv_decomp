"""Keep the Win32 player methods in their units.json owners."""
from x86_curve_owners import definition


PLAYER = 'src/fallout/ai/playercharacter'
VARIANTS = tuple(PLAYER + suffix + '.cpp' for suffix in (
    '_gf_variant', '_o2_variant', '_o2_variant_rtm_variant',
))


def player_owners(text, path):
    if path in VARIANTS:
        # Windows resolves the quoted include to the local header containing
        # bodies. Only playercharacter_h_unit.cpp should include those.
        include = '#include "PlayerCharacter.h"'
        if text.count(include) != 1:
            raise ValueError('Recheck local player header in ' + path)
        return text.replace(include, '#include "playercharacter_decls.h"')
    if path == PLAYER + '.cpp':
        for prefix in ('ActorCombatGroup* PlayerCharacter::GetCombatGroup(',
                       'void PlayerCharacter::ResetActorValueModifiers(',
                       'void PlayerCharacter::SetActionGroupFlags('):
            text = text.replace(definition(text, prefix), '', 1)
    elif path == PLAYER + '_rtti2_variant.cpp':
        # The main translation unit owns the item count loop at 0x969040.
        text = text.replace(definition(text, 'int PlayerView::PlayerCharacter_GetNumRockItAmmo('), '', 1)
    return text
