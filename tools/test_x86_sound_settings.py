"""Win32 master-file audio settings: real callback and list of recorded handle writes."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_sound_settings import MASK, SOUND


def run():
    sounds = source(SOUND)
    masks = source(MASK)
    header = source('include/TESSound.h')
    playback = header[header.index('    struct SoundPlaybackParameters'):header.index('    TESSound();')]
    code = [r'''
#include <cassert>
#include <cstring>
#include <cstddef>
#include "TESSound__SOUND_DATA.h"
class TESSound {
public:
    char pad[0x44];
    TESSound__SOUND_DATA data;
''', playback, r'''
    SoundPlaybackParameters CopyBig();
    static unsigned GetPlaybackFlags(unsigned);
    char GetByteAtOffset44();
    unsigned char GetField45();
    unsigned char GetHighByteOfField4E();
    unsigned char GetEndTime_0082d700();
    unsigned short GetShortAt(int);
    unsigned short GetShortAtOffset5A();
    unsigned GetPriority_0082d720();
};
struct BSSoundHandle {
    unsigned attenuation, pitch, priority, time, curve[5], reverb;
    float low, high;
    bool SetStaticAttenuation(unsigned short x) { attenuation=x; return true; }
    bool SetFrequencyVariance(unsigned char x) { pitch=x; return true; }
    void SetMinMax(float a, float b) { low=a; high=b; }
    void SetTimeConstraints(unsigned char a, unsigned char b) { time=(a<<8)|b; }
    void SetAttenuationCurve(unsigned short a,unsigned short b,unsigned short c,
                             unsigned short d,unsigned short e) {
        curve[0]=a; curve[1]=b; curve[2]=c; curve[3]=d; curve[4]=e;
    }
    void SetReverbAttenuation(unsigned short x) { reverb=x; }
    void SetPriority(unsigned x) { priority=x; }
};
''', method(masks, 'int __cdecl GetFlagMask('),
        method(masks, 'unsigned int TESSound::GetPlaybackFlags('),
        method(source('src/fallout_shared/tesobjectcell.cpp'), 'unsigned char TESSound::GetField45(')]
    for signature in ('char TESSound::GetByteAtOffset44(', 'unsigned char TESSound::GetHighByteOfField4E(',
                      'unsigned char TESSound::GetEndTime_0082d700(', 'unsigned short TESSound::GetShortAt(',
                      'unsigned short __thiscall TESSound::GetShortAtOffset5A(',
                      'unsigned int __thiscall TESSound::GetPriority_0082d720(',
                      'static unsigned short __fastcall GetSoundStaticAttenuation(',
                      'TESSound::SoundPlaybackParameters TESSound::CopyBig(',
                      'unsigned int __cdecl ApplySoundFormToGameSound('):
        code.append(method(sounds, signature))
    code.append(r'''
int main() {
    BSSoundHandle handle{};
    TESSound sound{};
    auto& data=sound.data;
    for (int i=0; i<36; ++i)
        reinterpret_cast<unsigned char*>(&data)[i]=static_cast<unsigned char>(i+1);
    data.frequencyVariance=77;
    auto snapshot=sound.CopyBig();
    assert(sizeof(snapshot)==36 && !memcmp(&snapshot,&data,36) && data.frequencyVariance==77);
    data={};
    assert(snapshot.iMin==1 && snapshot.iMax==2);
    unsigned flags=8;
    assert(!ApplySoundFormToGameSound(nullptr,nullptr,&flags) && flags==8);
    handle.pitch=21;
    handle.time=38;
    assert(!ApplySoundFormToGameSound(&handle,&sound,nullptr));
    assert(handle.low==70 && handle.high==6000 && handle.time==38 && handle.pitch==21);
    data.minAttenuation=3;
    data.maxAttenuation=5;
    data.staticAttenuation=0xfedc;
    data.stopTime=0x1234;
    data.frequencyAdjustment=-3;
    data.unk18=0x1bc;
    data.reverbAttenuation=0x321;
    for (int i=0; i<5; ++i) data.attenuationCurve[i]=i+1;
    data.soundFlags=0x3e11;
    assert(ApplySoundFormToGameSound(&handle,&sound,&flags)==0x08000050);
    assert(flags==11 && handle.pitch==253 && handle.time==0x1234);
    assert(handle.low==15 && handle.high==500 && handle.attenuation==0xfedc);
    assert(handle.priority==0xbc && handle.reverb==0x321);
    for (int i=0; i<5; ++i) assert(handle.curve[i]==i+1);
    data.soundFlags=0x600;
    assert(ApplySoundFormToGameSound(&handle,&sound,nullptr)==0x02000000);
    data.soundFlags=0x400;
    assert(ApplySoundFormToGameSound(&handle,&sound,nullptr)==0x04000000);
}
''')
    check('sound_settings', '\n'.join(code), headers=['include/TESSound__SOUND_DATA.h'])


if __name__ == '__main__':
    run()
