"""Win32 008A1800 dependencies: fade transitions, process queries and face animation."""
from x86_doors import block, edit

AI = 'src/fallout/ai/'
MENUS = 'src/fallout/interface/menus/'


def actor_fade(text, path):
    if path == AI + 'highprocess.cpp':
        return block(text, 'struct C\n{\n    char pad[0x3e8];\n    int m_uiContentCount;',
                     '// Returns a string name for the kind value', '''static_assert(offsetof(HighProcess, eFadeState) == 0x3E8);
static_assert(offsetof(HighProcess, fFadeAlpha) == 0x3EC);
static_assert(offsetof(HighProcess, pTeleportFadeRef) == 0x3F0);

// @fnv 0x008fe8f0
void HighProcess::ProcessActorWithFlag(Actor*, bool teleport)
{
    if (eFadeState == BaseProcess::FADE_OUT_DELETE || eFadeState == BaseProcess::FADE_OUT_DISABLE)
        return;
    eFadeState = teleport ? BaseProcess::FADE_TELEPORT_IN : BaseProcess::FADE_IN;
    pTeleportFadeRef = nullptr;
    if (fFadeAlpha >= 1.0f)
        fFadeAlpha = 0.0f;
}

''')
    if path == AI + 'actor.cpp':
        text = block(text, 'struct FUN_008adcb0_shell : public Actor\n', 'struct FUN_008ae600_get :',
                     '''static_assert(offsetof(Actor, pCurrentProcess) == 0x68);
static_assert(offsetof(BaseProcess, m_eProcessType) == 0x28);

// @fnv 0x008adcb0
BSFaceGenAnimationData* Actor::GetActorFaceGenData()
{
    return pCurrentProcess ? pCurrentProcess->GetActorFaceGenData(this) : nullptr;
}

''')
        text = edit(text, '((::HighProcess*)pCurrentProcess)->GetProcessLevel() != 0',
                    'pCurrentProcess->m_eProcessType != 0')
        return edit(text, '::HighProcess* phighProcess = (::HighProcess*)((::TES*)this)->GetLogDate();',
                    'auto* phighProcess = static_cast<::HighProcess*>(pCurrentProcess);')
    if path == AI + 'actor_magic.cpp':
        return edit(text, '((HighProcess*)pCurrentProcess)->GetProcessLevel() == 0',
                    'pCurrentProcess->m_eProcessType == 0', 3)
    # 0045CD60 is a folded 32-bit field read, not always a process level.
    if path == MENUS + 'containermenu.cpp':
        text = edit(text, 'reinterpret_cast<HighProcess*>(apTarget)->GetProcessLevel() == (int)m_pTiles',
                    'apTarget->pParent == m_pTiles', 2)
        return text + '\nstatic_assert(offsetof(Tile, pParent) == 0x28);\n'
    if path == MENUS + 'dialogmenu.cpp':
        before = 'reinterpret_cast<PlayerQuestData*>(m_pDialogueSpeaker)->GetLogDate()'
        process = 'reinterpret_cast<::MobileObject*>(m_pDialogueSpeaker)->pCurrentProcess'
        text = edit(text, 'reinterpret_cast<HighProcess*>(' + before + ')\n            ->GetProcessLevel()',
                    process + '->m_eProcessType')
        text = edit(text, 'reinterpret_cast<BaseProcess*>(' + before + ')\n                    ->GetCurrentFadeState()',
                    process + '->GetCurrentFadeState()', 2)
        text = edit(text, 'if (!' + before + ' ||', 'if (!' + process + ' ||')
        text = edit(text, 'if (' + before + ' &&', 'if (' + process + ' &&')
        return '#include "MobileObject.h"\n' + text
    if path == 'src/fallout/magic/valuemodifiereffect.cpp':
        text = edit(text, '    void* m_pEffectInstance;', '    MagicCaster* m_pEffectInstance;')
        text = edit(text, '((MagicCaster*)((HighProcess*)this)->GetProcessLevel())->GetCasterActor()',
                    'm_pEffectInstance->GetCasterActor()', 5)
        text = edit(text, '((HighProcess*)this)->GetProcessLevel()', 'm_pEffectInstance', 5)
        return text + '\nstatic_assert(offsetof(ActiveEffect, m_pEffectInstance) == 0x28);\n' \
                      'static_assert(offsetof(Cls, m_pEffectInstance) == 0x28);\n'
    return text
