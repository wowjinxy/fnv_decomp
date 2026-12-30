"""Win32: the 008300C0 playback calls and the byte at 011DCFA5."""
from x86_doors import edit
from x86_media_state import MEDIA, START
from x86_media_playback import VARIANT, RTM as CHOOSE, SET
from x86_warning import HEADER as WARNING

LOADING = 'src/fallout/interface/menus/loadingmenu.cpp'
CREDITS = 'src/fallout/interface/menus/creditsmenu.cpp'
HEADER = '#include "fnv_win32_media_open.h"\n'
PLAY = '::fnv_008300c0::PlayAudioMedia('


def media_open(s, path):
    if path not in (MEDIA, START, LOADING, CREDITS, CHOOSE, SET, VARIANT):
        return s
    if path == MEDIA:
        s = WARNING + edit(s, 'void _FNV_Warning(char const*, ...);\nfloat __cdecl ComputeAttenuatedVolume(int, float);\n\nextern unsigned char DAT_011dcfa5;\n', '')
        s = edit(s, '_FNV_Warning("FalloutAudioMedia:', '::FNV_Warning("FalloutAudioMedia:', 2)
        s = edit(s, ' = ComputeAttenuatedVolume(aeMediaType, afAttenuation);',
                 ' = ::ComputeAttenuatedVolume(aeMediaType, afAttenuation);', 2)
        s = edit(s, '        PlayMedia(MEDIATYPE_MEDIA_SPECIAL,', '        ' + PLAY + 'MEDIATYPE_MEDIA_SPECIAL,')
        s = edit(s, 'FalloutAudioMedia::PlayMedia(MEDIATYPE_MEDIA_SPECIAL,', PLAY + 'MEDIATYPE_MEDIA_SPECIAL,')
    if path == VARIANT:
        s = edit(s, 'FalloutAudioMedia::PlayMedia(MEDIATYPE_MEDIA_RADIO,', PLAY + 'MEDIATYPE_MEDIA_RADIO,', 2)
    if path == CREDITS:
        s = edit(s, 'extern unsigned char DAT_011dcfa5;', 'unsigned char DAT_011dcfa5;')
    if path in (CREDITS, START, CHOOSE):
        s = edit(s, 'void __cdecl FalloutAudio_SetMainMenuMusic(bool);\n', '')
    if path == LOADING:
        s = edit(s, 'void FalloutAudio_SetMainMenuMusic(bool);\n', '')
        s = edit(s, 'void __cdecl FalloutAudio_SetMainMenuMusic(unsigned char);\n', '')
        s = edit(s, 'fnv_007887a0::FalloutAudio_SetMainMenuMusic(0);', '::FalloutAudio_SetMainMenuMusic(0);')
        s = edit(s, 'FalloutAudioMedia::PlayMedia(MEDIATYPE_MEDIA_MAINMENU,', PLAY + 'MEDIATYPE_MEDIA_MAINMENU,', 2)
    if path == START:
        for name in ('abFlag', 'abEnable'):
            s = edit(s, f'void __cdecl FalloutAudio_SetMainMenuMusic(bool {name});\n', '')
        s = edit(s, 'fnv_007cb5b0::FalloutAudio_SetMainMenuMusic(false);', '::FalloutAudio_SetMainMenuMusic(false);')
        s = edit(s, 'FalloutAudioMedia::PlayMedia((MEDIATYPE)8,', PLAY + '8,')
        s = edit(s, 'void PlayAudioMedia(int, const char*, int, bool, bool, float, int);\n', '')
        s = edit(s, 'PlayAudioMedia(8, musicPath,', PLAY + '8, musicPath,')
    if path in (SET, CHOOSE):
        s = edit(s, 'void __cdecl PlayAudioMedia(int, const char*, unsigned int, bool, bool, float, unsigned int);\n', '')
        if path == SET:
            s = edit(s, 'FalloutAudioMedia::PlayMedia(', PLAY, 3)
            s = edit(s, 'PlayAudioMedia(3,', PLAY + '3,', 2)
        else:
            s = edit(s, 'PlayAudioMedia(8, acMusicPath,', PLAY + '8, acMusicPath,')
    return HEADER + s
