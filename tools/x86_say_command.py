"""Keep the mapped script Say command, including its essential-down check."""
import hashlib

from x86_curve_owners import definition
from x86_doors import edit

SAY = 'src/fallout/interface/menus/companionwheelmenu.cpp'
RTTI = SAY[:-4] + '_rtti_variant.cpp'
SIG = 'bool Cmd_Say_Execute('


def say_command(text, path):
    if path == RTTI:
        body = definition(text, SIG)
        if hashlib.sha256(' '.join(body.split()).encode()).hexdigest() != (
                '0d778943bd429377938abb267bb4de79c9656598de6bb701335c4e0cbf4a7c5d'):
            raise ValueError('Recompare RTTI Say variant with the mapped 005C8A50 implementation')
        text = edit(text, '''// 0x004f8960: no arguments on the stack; ECX carries the Actor.
int __fastcall GetActorAnimationAction(Actor*);''', '')
        start = text.index('// @fnv 0x005c8a50')
        return text[:start] + text[text.index(body, start) + len(body):]
    if path != SAY:
        return text
    text = '#include "../../../../include/ACTOR_LIFE_STATE.h"\n' + text
    # 5C8CA5, 5C8EF2 and 5C9020 all call 57AD20 on the reference.
    text = edit(text, 'actor->TESObjectREFR_SetSayToTopic(idleVal);',
                'reinterpret_cast<Reference*>(actor)->TESObjectREFR_SetSayToTopic(idleVal);')
    # 5C8D75 calls 4F8960 (dword +108) only after GetEssential succeeded.
    text = edit(text, 'int __fastcall GetActorKnockState(::Actor*);',
                '''static_assert(offsetof(::Actor, eLifeState) == 0x108);
static_assert(sizeof(::Actor::eLifeState) == 4);
static_assert(ACTOR_LIFE_STATE_ACTOR_LIFE_STATE_ESSENTIAL_DOWN == 6);''')
    return edit(text, 'GetActorKnockState(actor) == 6',
                'actor->eLifeState == ACTOR_LIFE_STATE_ACTOR_LIFE_STATE_ESSENTIAL_DOWN')
