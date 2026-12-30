"""Win32: Pip-Boy response selection and PC media arguments."""
from x86_doors import block, edit
from x86_radio_stations import RADIO
from x86_media_open import HEADER

PLAY = HEADER + 'int __cdecl BSsprintf(char*, int, const char*, ...);\n'


def radio_pipboy(s, path):
    if path != RADIO:
        return s
    s = PLAY + s
    s = edit(s, 'extern char* __cdecl _sprintf_s(char*, unsigned int, const char*, ...);\n', '')
    s = edit(s, '_sprintf_s(apDescription, aiBufferSize,',
             '::BSsprintf(apDescription, static_cast<int>(aiBufferSize),')
    s = edit(s, '#include "TESSound.h"\n', '')
    s = edit(s, '#include "TESTopicInfo.h"', '#include "TESTopicInfo.h"\n#include "TESSound.h"')
    s = block(s, 'struct SoundForm\n', 'struct Player\n', '')
    s = edit(s, 'unsigned int BSstrlen(const char*);\n', '')
    s = edit(s, 'int FUN_00ec7750(const char*, const char*);\n', '')
    s = edit(s, 'void BSsprintf(char*, unsigned int, const char*, ...);\n', '')
    s = edit(s, 'Track* track = reinterpret_cast<Node*>(DAT_011dd42c->station.conversation)->FUN_0083c820();',
             'DialogueItem* track = DAT_011dd42c->station.conversation->GetCurrentItem();')
    s = edit(s, 'track->FUN_0083c7b0()', 'track->SelectDefaultResponseList()')
    s = edit(s, 'track->FUN_0083c820()', 'track->GetActiveResponse()', 15)
    s = edit(s, 'track->GetActiveResponse()->BGSSaveFormBuffer_GetForm()', 'track->GetActiveResponse()->pVoiceSound', 7)
    s = edit(s, 'track->GetActiveResponse()->FUN_006815c0()->String()', 'track->GetActiveResponse()->cText.String()', 3)
    s = edit(s, 'kindB = BSstrlen(', 'kindB = ::strlen(')
    # 00700270 negates 007002A0: comparing against null is a pointer
    # presence test, not a test of the voice filename length.
    s = edit(s, 'track->GetActiveResponse()->TESDataHandler_GetWorldSpaceList()->FUN_00700270(0)',
             'track->GetActiveResponse()->cVoice.String() != nullptr')
    s = edit(s, 'track->GetActiveResponse()->TESDataHandler_GetWorldSpaceList()->Modelloader_GetReferencedThis()',
             'track->GetActiveResponse()->cVoice.String()')
    s = edit(s, 'FUN_00ec7750(track->', '::strstr(track->')
    s = edit(s, 'BSsprintf(path2, 260,', '::BSsprintf(path2, 260,')

    # 0083252C, 008348B7, 00835B1B pass null; 0083398D passes the
    # song path and force = true. Keep the locked null-path early return.
    for decl in ('void PlayAudioMedia(int, const char*, int, int, int, float, unsigned int);',
                 'void PlayAudioMedia(int, const char*, unsigned int, bool, bool, float, unsigned int);'):
        s = edit(s, decl + '\n', '')
    s = edit(s, '\nvoid __cdecl PlayAudioMedia(int, const char*, unsigned int, bool, bool, float, unsigned int);\nvoid __cdecl AdvanceConversation',
             '\nvoid __cdecl AdvanceConversation')
    s = edit(s, 'FalloutAudioMedia::PlayMedia(MEDIATYPE_MEDIA_RADIO, 0, 1000, false, false, 0.0f, 0);',
             '::fnv_008300c0::PlayAudioMedia(MEDIATYPE_MEDIA_RADIO, nullptr, 1000, false, false, 0.0f, 0);')
    s = edit(s, 'PlayAudioMedia(7, path2, 500, 0, 1,', '::fnv_008300c0::PlayAudioMedia(7, path2, 500, false, true,')
    for flags in ('false, false', '0, 0'):
        s = edit(s, f'PlayAudioMedia(7, 0, 1000, {flags}, 0.0f, 0);',
                 '::fnv_008300c0::PlayAudioMedia(7, nullptr, 1000, false, false, 0.0f, 0);')
    return s
