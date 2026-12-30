"""Route the Win32 audio manager's producer and play paths to the native message pool."""
from x86_audio_fade import MANAGER
from x86_doors import block, edit

QUEUE = '''static_assert(offsetof(BSAudio, bInitialized) == 5);
static_assert(offsetof(BSAudioManager, iMessageListIndex) == 4);
static_assert(offsetof(BSAudioManager, Messages) == 0x0c);
static_assert(sizeof(BSAudioManager::Messages) == 2 * 12);
static_assert(offsetof(BSAudioManager, FreeMessages) == 0x24);
static_assert(offsetof(BSAudioManager, MessageCritSection) == 0xac);
static_assert(sizeof(BSAudioManager::MessageCritSection) == sizeof(CritSecA));

// @fnv 0x00adb1a0
void BSAudioManager::BSAudioManager_ComposeMessage(int type, unsigned id, int data, unsigned argument,
                                                  NiPointer<NiAVObject> object, NiPoint3 position)
{
    if (!DAT_011f6d98->bInitialized)
        return;

    AutoMemContext context(11);
    auto* lock = reinterpret_cast<CritSecA*>(MessageCritSection);
    EnterCriticalSection(lock);
    if (auto* msg = AudioMessageStack_Pop())
    {
        {
            // The PC's inlined Set takes a second owning copy. 006E5CC0
            // releases the old object before publishing the new one.
            NiPointer<NiAVObject> held(object);
            msg->type = type;
            msg->id = id;
            msg->argument1 = data;
            msg->argument2 = argument;
            if (msg->sceneObject != held.m_pObject)
            {
                if (msg->sceneObject)
                    msg->sceneObject->NiRefObject::DecRef();
                msg->sceneObject = held.m_pObject;
                if (msg->sceneObject)
                    msg->sceneObject->NiRefObject::AcquireReference();
            }
            msg->vector[0] = position.x;
            msg->vector[1] = position.y;
            msg->vector[2] = position.z;
        }
        Messages[iMessageListIndex].Push(msg);
    }
    LeaveCriticalSection(lock);
}

// @fnv 0x00adb3e0
bool BSAudioManager::BSAudioManager_Play(unsigned id, bool loop)
{
    if (IsPlaying(id))
        return true;
    if (loop)
        BSAudioManager_ComposeMessage(0x2d, id, 0, 0, NiPointer<NiAVObject>(), NiPoint3::ZERO);
    BSAudioManager_ComposeMessage(1, id, 0, 0, NiPointer<NiAVObject>(), NiPoint3::ZERO);
    return true;
}

// @fnv 0x00adb610
bool BSAudioManager::BSAudioManager_Stop(unsigned id)
{
    BSAudioManager_ComposeMessage(4, id, 0, 0, NiPointer<NiAVObject>(), NiPoint3::ZERO);
    return false; // PC returns zero even when the message was posted.
}

'''

RELEASE = '''// @fnv 0x00adbf50
bool BSAudioManager::BSAudioManager_Release(unsigned id)
{
    BSAudioManager_ComposeMessage(0x26, id, 0, 0, NiPointer<NiAVObject>(), NiPoint3::ZERO);
    return true;
}

'''


CONTROLS = '''
// @fnv 0x00adb590
bool BSAudioManager::BSAudioManager_Pause(unsigned id)
{
    BSAudioManager_ComposeMessage(3, id, 0, 0, NiPointer<NiAVObject>(), NiPoint3::ZERO);
    return false;
}

// @fnv 0x00adb970
bool BSAudioManager::BSAudioManager_SetPosition(unsigned id, float x, float y, float z)
{
    BSAudioManager_ComposeMessage(0x1e, id, 0, 0, NiPointer<NiAVObject>(), NiPoint3(x, y, z));
    return false;
}

// @fnv 0x00adba70
void BSAudioManager::SetMinMax(unsigned id, float minimum, float maximum)
{
    // The PC truncates into two 64-bit integers and passes the low 32 bits of each.
    int low = static_cast<int>(static_cast<long long>(minimum * 1000.0));
    unsigned high = static_cast<unsigned>(static_cast<long long>(maximum * 1000.0));
    BSAudioManager_ComposeMessage(0x23, id, low, high, NiPointer<NiAVObject>(), NiPoint3::ZERO);
}

// @fnv 0x00adbfd0
bool BSAudioManager::BSAudioManager_SetCompletionCallback(unsigned id, BSSoundHandle::CompletionCallback callback,
                                                         void* context)
{
    BSAudioManager_ComposeMessage(0x3a, id, reinterpret_cast<int>(context), reinterpret_cast<unsigned>(callback),
                                  NiPointer<NiAVObject>(), NiPoint3::ZERO);
    return true;
}

// @fnv 0x00adc0d0
bool BSAudioManager::BSAudioManager_SetVolume(int id, float volume)
{
    BSAudioManager_ComposeMessage(0x10, id, static_cast<int>(volume * 1000.0), 0,
                                  NiPointer<NiAVObject>(), NiPoint3::ZERO);
    return true;
}

// @fnv 0x00adc360
void BSAudioManager::BSAudioManager_Seek(unsigned id, unsigned startTime)
{
    BSAudioManager_ComposeMessage(0x3c, id, static_cast<int>(startTime), startTime,
                                  NiPointer<NiAVObject>(), NiPoint3::ZERO);
}

'''


def audio_queue(text, path):
    if path == 'include/BSAudioManager.h':
        text = edit(text, '    void BSAudioManager_SetCompletionCallback(',
                    '    bool BSAudioManager_SetCompletionCallback(')
        text = edit(text, '#include "fnv_audio_message.h"',
                    '#include "fnv_audio_message.h"\n#include "../src/bscore/bs_pooled_pointer_list_base.h"')
        return edit(text, '    unsigned char Messages[24];', '    BSPooledPointerList<SoundMessageRecord> Messages[2];')
    if path == MANAGER:
        text = block(text, 'namespace fnv_00adb1a0 {', 'namespace fnv_00adb690 {', QUEUE)
        text = block(text, 'namespace fnv_00adbf50 {', 'namespace fnv_00adbfd0 {', RELEASE)
        # DetectOwner is still used by frequency variance and underwater.
        text = edit(text, '    bool BSAudioManager_Pause(int aiSoundID);\n', '')
        text = block(text, '// @fnv 0x00adb590', 'struct NiAVObjPtr\n', '')
        for addr in ('00adb970', '00adba70', '00adbfd0', '00adc0d0', '00adc360'):
            end = '}  // namespace fnv_' + addr
            text = block(text, 'namespace fnv_' + addr + ' {', end, '')
            text = edit(text, end, '')
        return text + CONTROLS
    return text
