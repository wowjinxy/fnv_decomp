"""Win32: shared actor-value restoration and the fatigue zero crossing."""
from x86_doors import block, edit
from x86_process_phases import ACTOR


def actor_restore(text, path):
    if path == 'include/Actor.h':
        return edit(text, '    void RestoreFatigue(float);',
                    '    void RestoreFatigue(float);\n    void RestoreActorValue(int, float);')
    if path != ACTOR:
        return text

    text = block(text, 'struct FUN_0088b740_shell : public Actor', 'namespace ActorValue {', '')
    text = block(text, 'void FUN_0088b740_shell::Actor_RestoreActorValue(', '\n}', '''void Actor::RestoreActorValue(int which, float amount)
{
    const auto value = static_cast<ActorValue::Index>(which);
    // PC: +A4 slot 5 and actor slot EB. Test flag 200 before the sign
    // on the second path, including when the first path fails.
    if ((amount > 0.0f && GetTemporaryActorValue(value) < 0.0f) ||
        (ActorValue::GetFlag(value, 0x200) && amount < 0.0f))
        DamageActorValue(value, amount, nullptr);''')

    # Remove the short private actor/owner types; 0088B5A0 reads current
    # fatigue before applying the first amount, not afterwards.
    text = edit(text, 'extern "C" double gModifierZero;\n', '')
    text = block(text, 'class B88B5A0ValueOwner\n', '// @fnv 0x0088b5a0', '')
    text = block(text, 'void B88B5A0Actor::Actor_RestoreFatigue(', '\n}', '''void Actor::RestoreFatigue(float seconds)
{
    const auto fatigue = ActorValue::ActorValue__Index_FATIGUE;
    const float amount = GamePlayFormulas_CalcFatigueReturn(GetEndurance()) * seconds;
    const float previous = GetFatigue();
    RestoreActorValue(fatigue, amount);
    const float next = previous + amount;
    if (previous < 0.0 && next >= 0.0)
    {
        const float modifier = GetTemporaryActorValue(fatigue);
        if (modifier < 0.0)
            RestoreActorValue(fatigue, static_cast<float>(-modifier + 1.0));
    }''')

    # The reset shell is already derived from Actor. Keep all nine calls.
    text = edit(text, 'struct ActorAVResetShell : public FUN_0088b740_shell',
                'struct ActorAVResetShell : public Actor')
    start = text.index('void ActorAVResetShell::Actor_RestoreFullHealthAndConditions()')
    end = text.index('\n}', start)
    text = text[:start] + edit(text[start:end], 'Actor_RestoreActorValue(', 'RestoreActorValue(', 9) + text[end:]
    text = edit(text, '    void Actor_RestoreActorValue(int, float);\n    void SetScaledValue(float afSecondsElapsed);',
                '    void SetScaledValue(float afSecondsElapsed);')
    text = edit(text, 'this->Actor_RestoreActorValue(0x10, t1 + t2);',
                'reinterpret_cast<::Actor*>(this)->RestoreActorValue(ActorValue::ActorValue__Index_HEALTH, t1 + t2);')
    text = block(text, 'struct ActorValueCall\n', 'struct ValueOwnerView', '')
    return edit(text, 'reinterpret_cast<ActorValueCall*>(this)->Actor_RestoreActorValue(0xc, fAmount);',
                'RestoreActorValue(ActorValue::ActorValue__Index_ACTION_POINTS, fAmount);')
