"""Win32 Main audio bootstrap and the master-file settings callback."""
from x86_doors import edit


SOUND = 'src/staging/blk_00820000_od.cpp'
MASK = 'src/staging/blk_005e0000_od.cpp'
MAIN = 'src/staging/blk_00860000_od.cpp'


def sound_settings(s, path):
    if path == MAIN:
        # 0086CE81 installs 0082D400 in the settings slot, not a void() hook.
        return edit(s, 'void __cdecl ApplySoundFormToGameSound();', '''class BSSoundHandle;
unsigned int __cdecl ApplySoundFormToGameSound(BSSoundHandle*, void*, unsigned int*);
static_assert(offsetof(BSAudio, pfnSettingsCallback) == 0x2c);''')
    if path == MASK:
        # Retain the existing global 005E39B0 owner and its priority order.
        start = s.index('int __cdecl GetFlagMask(unsigned int flags)\n{')
        end = s.index('\n}', start) + 2
        return s[:end] + '''

unsigned int TESSound::GetPlaybackFlags(unsigned int flags)
{
    return static_cast<unsigned int>(GetFlagMask(flags));
}''' + s[end:]
    if path != SOUND:
        return s
    s = '#include <cstring>\n' + s
    return edit(s, '''// The shared TESSound declaration does not expose the accessor at 0x0082d680.
unsigned short __fastcall GetSoundStaticAttenuation(TESSound* sound);''', '''// 0082D680: sound attenuation, not the unrelated grass getter.
static_assert(offsetof(TESSound, data) == 0x44);
static_assert(offsetof(TESSound__SOUND_DATA, staticAttenuation) == 8);
static unsigned short __fastcall GetSoundStaticAttenuation(TESSound* sound)
{
    return sound->data.staticAttenuation;
}

// 004E75D0 copies nine DWORDs; the trailing byte at +68 stays with the form.
TESSound::SoundPlaybackParameters TESSound::CopyBig()
{
    static_assert(sizeof(SoundPlaybackParameters) == 0x24);
    static_assert(offsetof(TESSound__SOUND_DATA, frequencyVariance) == 0x24);
    static_assert(offsetof(SoundPlaybackParameters, iFlags) == 4);
    static_assert(offsetof(SoundPlaybackParameters, m_cPitchAdjustment) == 2);
    SoundPlaybackParameters result;
    std::memcpy(&result, &data, sizeof(result));
    return result;
}''')
