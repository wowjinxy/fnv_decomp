"""Exercise 00AD8DA0/00AD8DE0 through the real Win32 00ADC560 message builder."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_audio_fade import HANDLES, MANAGER


def run():
    handles = source(HANDLES)
    bodies = '\n'.join((
        method(source(MANAGER), 'void BSAudioManager::BSAudioManager_FadeOut('),
        method(handles, 'bool BSSoundHandle::FadeOutAndRelease('),
        method(handles, 'bool BSSoundHandle::FadeOut('),
    ))
    check('audio_fade', r'''
#include <cassert>
#include "BSSoundHandle.h"
BSSoundHandle::BSSoundHandle() : iSoundID(~0u), bAssumeSuccess(true), eState(ASSUMED_STATE_PLAYING) {}
BSSoundHandle::~BSSoundHandle() = default;
struct NiPoint3 {
    float x, y, z;
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
};
template<class T> struct NiPointer { T* value = nullptr; };
static BSSoundHandle handle;
static unsigned lookups, calls, lastID, lastDuration, stateOnPost;
static float followUp;
struct BSAudioManager {
    static BSAudioManager& GetRandomGenerator() {
        ++lookups;
        static BSAudioManager manager;
        return manager;
    }
    void BSAudioManager_FadeOut(int, int, unsigned);
    void BSAudioManager_ComposeMessage(int message, unsigned id, int data, unsigned duration,
                                       NiPointer<NiAVObject> node, NiPoint3 v) {
        assert(message == 9 && !data && !node.value && !v.y && !v.z);
        assert(id == handle.iSoundID);
        ++calls;
        lastID = id;
        lastDuration = duration;
        stateOnPost = handle.eState;
        followUp = v.x;
    }
};
''' + bodies + r'''
int main() {
    assert(!handle.FadeOut(1000) && !handle.FadeOutAndRelease(1000));
    assert(!calls && !lookups && handle.eState == 1);
    handle.iSoundID = 0x80000042u;
    assert(handle.FadeOut(0xfedcba98u));
    assert(calls == 1 && lookups == 1 && lastID == 0x80000042u && lastDuration == 0xfedcba98u);
    assert(followUp == 0 && handle.iSoundID == lastID && stateOnPost == 2 && handle.eState == 2);
    handle.eState = BSSoundHandle::ASSUMED_STATE_PLAYING;
    assert(handle.FadeOutAndRelease(1000));
    assert(calls == 2 && lookups == 2 && lastID == 0x80000042u && lastDuration == 1000);
    assert(followUp == 38 && stateOnPost == 1 && handle.eState == 1 && handle.iSoundID == ~0u);
    assert(!handle.FadeOutAndRelease(1000) && calls == 2 && lookups == 2);
    handle.iSoundID = 0;
    BSAudioManager::GetRandomGenerator().BSAudioManager_FadeOut(0, 0, 0x80000000u);
    assert(followUp == 2147483648.0f && calls == 3 && !lastID && !lastDuration);
    assert(handle.bAssumeSuccess);
}
''')


if __name__ == '__main__':
    run()
