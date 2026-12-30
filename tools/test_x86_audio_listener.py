"""Exercise the PC listener value return and station distance boundary."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check


def run():
    audio = source('src/bsaudio/bsaudio.cpp')
    radio = source('src/fallout/audio/falloutradio.cpp')
    mixer = source('src/staging/blk_00820000_od.cpp')
    math = source('src/gamebryo2.2/corelibs/niparticle/nipsysturbulencefieldmodifier.cpp')
    assert 'if (aBound < (aLight - pos).Length())' in radio
    assert 'cpt = origin - ::BSAudio_QInstance()->GetListenerPosition();' in mixer
    assert 'const NiPoint3 NiPoint3::ZERO{};' in source('src/gamebryo2.2/corelibs/nimain/nipoint3.cpp')
    constructor = 'inline NiPoint3::NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ)\n{}'
    assert constructor in math
    check('audio_listener', '\n'.join((r'''
#include <cassert>
#include <cmath>
#include "NiPoint3.h"
const NiPoint3 NiPoint3::ZERO{};
struct Listener {
    NiPoint3 pos;
    unsigned reads = 0;
    virtual void slot0() {}
    virtual void slot4() {}
    virtual void slot8() {}
    virtual NiPoint3& GetPosition_00aeaad0() { ++reads; return pos; }
};
struct BSAudio {
    unsigned pad[4];
    Listener* pListener;
    NiPoint3 GetListenerPosition();
};
static_assert(offsetof(BSAudio, pListener) == 0x10 && sizeof(NiPoint3) == 12);
''', constructor, method(audio, 'NiPoint3 BSAudio::GetListenerPosition()'),
        method(math, 'inline NiPoint3 NiPoint3::operator-(const NiPoint3& point) const'),
        method(math, 'inline float NiPoint3::Length()\n'),
        r'''
int main()
{
    BSAudio audio{};
    auto zero = audio.GetListenerPosition();
    assert(!zero.x && !zero.y && !zero.z);
    Listener listener;
    listener.pos.x = 3; listener.pos.y = -4; listener.pos.z = 12;
    audio.pListener = &listener;
    const auto saved = audio.GetListenerPosition();
    assert(listener.reads == 1);
    listener.pos.z = 0;
    assert(saved.x == 3 && saved.y == -4 && saved.z == 12);
    auto distance = (saved - zero).Length();
    assert(distance == 13 && !(13.f < distance) && 12.99f < distance);
    auto diff = zero - audio.GetListenerPosition();
    assert(diff.x == -3 && diff.y == 4 && diff.z == 0 && diff.Length() == 5);
    audio.pListener = nullptr;
    assert(audio.GetListenerPosition().Length() == 0 && listener.reads == 2);
}
''')), headers=('include/NiPoint3.h',))


if __name__ == '__main__':
    run()
