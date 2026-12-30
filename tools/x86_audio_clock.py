"""Separate the two PC 0063D040 reads by the receiver, not the address."""
from x86_doors import block, edit

AUDIO = 'src/bsaudio/bsaudio.cpp'
REGION = 'src/fallout/audio/falloutaudio.cpp'
MEDIA = 'src/fallout/audio/falloutaudiomedia.cpp'
MENU = 'src/fallout/interface/forenderedmenu.cpp'
TERMINAL = 'src/fallout/interface/forenderedterminal.cpp'
INTERFACE = 'src/fallout/interface/interfacemanager.cpp'
CLOCK = '''
static_assert(offsetof(BSAudio, SynchTimer) == 0x14);
static_assert(offsetof(BSAudioSyncTimer, m_uiValueAt00) == 0);
static_assert(sizeof(BSAudioSyncTimer) == 12);

// @fnv 0x0063d040
unsigned int BSAudio::GetSynchTime()
{
    return SynchTimer.m_uiValueAt00;
}
'''
NODE = '''static_assert(offsetof(FORenderedMenu, m_pRenderedMenuObject) == 0x14);

// @fnv 0x0063d040
NiAVObject* FORenderedMenu::GetRenderedMenuObject()
{
    return m_pRenderedMenuObject;
}

'''


def audio_clock(s, path):
    if path == AUDIO:
        return s + CLOCK
    if path == 'include/FORenderedMenu.h':
        return edit(s, 'unsigned int GetCurrentTimeMilliseconds();', 'NiAVObject* GetRenderedMenuObject();')
    if path == MENU:
        return block(s, '// @fnv 0x0063d040', '// Enables the burst,', NODE)
    if path == TERMINAL:
        s = edit(s, 'struct FUN_007ff7c0_shell : public BSAudio,', 'struct FUN_007ff7c0_shell : public FORenderedMenu,')
        s = edit(s, 'proot = (NiAVObject*)GetSynchTime();', 'proot = GetRenderedMenuObject();')
        s = edit(s, 'return UpdateScreenEffect(this);', 'return ::UpdateScreenEffect(this);')
        return edit(s, 'proot = (NiAVObject*)((BSAudio*)this)->GetSynchTime();',
                    'proot = reinterpret_cast<FORenderedMenu*>(this)->GetRenderedMenuObject();')
    if path == INTERFACE:
        field = '(*(FORenderedMenu**)(DAT_011d8a80 + 0x16c))'
        s = edit(s, '*(BSAudio**)(DAT_011d8a80 + 0x16c)', '*(FORenderedMenu**)(DAT_011d8a80 + 0x16c)', 2)
        return edit(s, '(unsigned int)node == ' + field + '->GetSynchTime()',
                    'static_cast<void*>(node) == ' + field + '->GetRenderedMenuObject()')
    if path == REGION:
        s = 'class BSAudio;\nBSAudio* BSAudio_QInstance();\n' + s
        s = edit(s, 'TESLandTexture::GetSoundSystem()', '::BSAudio_QInstance()', 20)
        # UpdateRegionSounds compares a signed difference with 1000.
        return edit(s, '::BSAudio_QInstance()->GetCurrentTimeMilliseconds()',
                    'static_cast<int>(::BSAudio_QInstance()->GetSynchTime())', 2)
    if path == MEDIA:
        s = block(s, 'class AudioClock\n', 'class WorldSpace\n', '')
        s = 'class BSAudio;\nBSAudio* BSAudio_QInstance();\n' + s
        for cast in ('((FORenderedMenu*){0})', 'reinterpret_cast<FORenderedMenu*>({0})',
                     'reinterpret_cast<FORenderedMenu*>(\n        {0})'):
            s = edit(s, cast.format('TESLandTexture::GetSoundSystem()') + '->GetCurrentTimeMilliseconds()',
                     '::BSAudio_QInstance()->GetSynchTime()')
        return edit(s, '((BSAudio*)TESLandTexture::GetSoundSystem())', '::BSAudio_QInstance()', 3)
    if path == 'src/fallout/audio/falloutradio.cpp':
        return edit(s, 'unsigned int age = BSAudio_QInstance()->FUN_0063d040()',
                    'unsigned int age = ::BSAudio_QInstance()->GetSynchTime()')
    return s
