"""PC 008304C0/00830750/008308C0, radio media state and completion callback."""
from x86_doors import edit, block
from x86_media_state import DECLS, MEDIA, START
from x86_radio_stations import RADIO

HEADER = '#include "fnv_win32_media_playback.h"\n'
VARIANT = 'src/fallout/audio/falloutradio_decl_variant.cpp'
RTM = 'src/fallout/interface/menus/startmenu_rtm_variant.cpp'
SET = 'src/fallout_shared/mediaset.cpp'
SCRIPTS = 'src/fallout_shared/tesscriptfunctions.cpp'

CALLBACK = '''static_assert(offsetof(FalloutRadio::RadioStationState, station) +
              offsetof(FalloutRadio::RadioConversation, state) == 0x10);
void __cdecl FalloutRadio_SoundCompletionCallback(void* context, bool skip)
{
    if (!skip && context)
        static_cast<FalloutRadio::RadioStationState*>(context)->station.state = 1;
}

'''


def replace_media_class(s, replacement):
    start = s.index('class FalloutAudioMedia\n{')
    end = s.index('\n};', start) + 3
    return edit(s, s[start:end], replacement)


def media_playback(s, path):
    if path in (DECLS, 'src/fallout_shared/mediaset_decls.h', RADIO, VARIANT, SCRIPTS):
        s = replace_media_class(s, HEADER)
    if path == MEDIA:
        s = edit(s, 'bool FUN_00830ad0();\n', '')
        return edit(s, '!FUN_00830ad0()', '!FalloutAudioMedia::IsRadioPlaying()')
    if path == START:
        # EndCredits used a private class. Other menu views are unrelated.
        s = replace_media_class(s, '')
        s = edit(s, 'struct FalloutAudioMedia\n{\n};\n', '')
        s = edit(s, 'FalloutAudioMedia::IsMediaPlaying((MEDIATYPE)8, true)',
                 '::FalloutAudioMedia_MediaIsPlaying(MEDIATYPE_MEDIA_MAINMENU, true)')
        s = edit(s, 'FalloutAudioMedia::EndMediaUpdate();', '::FalloutAudioMedia::EndMediaUpdate();')
        s = HEADER + s
    if path == RTM:
        s = HEADER + s
    if path == SET:
        for cdecl in ('', '__cdecl '):
            s = edit(s, 'unsigned int ' + cdecl + 'FalloutAudioMedia_MediaGetDuration(unsigned long);\n', '')
            s = edit(s, 'bool ' + cdecl + 'FalloutAudioMedia_MediaIsPlaying(unsigned long, bool);\n', '')
        s = edit(s, 'FalloutAudioMedia::IsMediaPlaying(', '::FalloutAudioMedia_MediaIsPlaying(')
    if path in (RADIO, VARIANT, START, RTM, SET):
        for decl in ('void FUN_008304c0();\n', 'void __cdecl FUN_008304c0();\n'):
            if decl in s:
                s = edit(s, decl, '')
        s = edit(s, 'FUN_008304c0();', '::FalloutAudioMedia::EndMediaUpdate();',
                 2 if path in (RADIO, VARIANT) else 1)
    if path not in (RADIO, VARIANT):
        return s
    s = edit(s, 'void FalloutAudioMedia_MediaSetRadio(bool);\n', '')
    s = edit(s, 'bool FalloutRadio_GetIsDialogueOnlyRadio();\n', '')
    if path == VARIANT:
        return s
    for decl in ('bool FalloutAudio_IsRadioMute();', 'unsigned char __cdecl FalloutRadio_GetIsDialogueOnlyRadio();',
                 'void __cdecl FalloutAudioMedia_MediaSetRadio(int);', 'bool FalloutAudioMedia_MediaIsPlaying(int, int);',
                 'unsigned int FalloutAudioMedia_MediaGetDuration(int);', 'int __cdecl FalloutAudioMedia_MediaGetDuration(int);',
                 'void __cdecl FUN_008324e0(bool enabled);', 'void __cdecl FUN_008324e0(int);',
                 'void Callback57e0(void*);', 'void FalloutRadio_SoundCompletionCallback(Station*);'):
        s = edit(s, decl + '\n', '')
    s = edit(s, 'void FUN_008324e0(int);\n', '', 2)
    s = edit(s, 'FUN_008324e0(0);', '::FalloutRadio::SetRadioEnabled(false);', 3)
    s = edit(s, 'FUN_008324e0(DAT_011dd434);', '::FalloutRadio::SetRadioEnabled(DAT_011dd434);')
    s = edit(s, 'FalloutAudioMedia_MediaIsPlaying(7, 1)', '::FalloutAudioMedia_MediaIsPlaying(MEDIATYPE_MEDIA_RADIO, true)')
    s = edit(s, 'FalloutAudioMedia_MediaGetDuration(7)', '::FalloutAudioMedia_MediaGetDuration(MEDIATYPE_MEDIA_RADIO)', 4)
    s = block(s, 'void FalloutRadio_SoundCompletionCallback(int* p, bool abSkip)', 'namespace fnv_00835b90 {', CALLBACK)
    for name in ('Callback57e0', 'FalloutRadio_SoundCompletionCallback'):
        s = edit(s, 'reinterpret_cast<BSSoundHandle::CompletionCallback>(' + name + ')',
                 '::FalloutRadio_SoundCompletionCallback')
    return s
