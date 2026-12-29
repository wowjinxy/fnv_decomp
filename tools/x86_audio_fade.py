"""Win32: both handle fades call 00ADC560, not a playback seek."""
from x86_doors import block, edit

HANDLES = 'src/bsaudio/bssoundhandle.cpp'
MANAGER = 'src/bsaudio/bsaudiomanager_ob1_variant.cpp'


def audio_fade(text, path):
    if path == HANDLES:
        for action in ('0x26', '0'):
            text = edit(text, f'.SetPlaybackTime(iSoundID, aiMilliseconds, {action});',
                        f'.BSAudioManager_FadeOut(iSoundID, aiMilliseconds, {action});')
        return text + '''
static_assert(offsetof(BSSoundHandle, iSoundID) == 0);
static_assert(offsetof(BSSoundHandle, eState) == 8);
static_assert(BSSoundHandle::ASSUMED_STATE_STOPPED == 2);
'''
    if path == MANAGER:
        text = block(text, 'struct FUN_00adc560_cls\n', '// @fnv 0x00adc560', '')
        text = edit(text, 'void FUN_00adc560_cls::BSAudioManager_FadeOut(',
                    'void BSAudioManager::BSAudioManager_FadeOut(')
        # The last argument is an unsigned action converted to float.
        # The preceding smart pointer is constructed empty, not borrowed.
        return edit(text, 'BSAudioManager_ComposeMessage(9, aiID, 0, aiMilliseconds, 0, '
                    'NiPoint3((float)aiFollowUpAction, 0.0f, 0.0f));',
                    '''BSAudioManager_ComposeMessage(9, aiID, 0, aiMilliseconds, NiPointer<NiAVObject>(),
                                  NiPoint3(static_cast<float>(aiFollowUpAction), 0.0f, 0.0f));''')
    return text
