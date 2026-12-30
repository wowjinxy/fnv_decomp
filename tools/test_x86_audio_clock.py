"""PC 0063D040: same offset, different return types; no lifetime changes."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_audio_clock import AUDIO, INTERFACE, MEDIA, MENU, REGION, TERMINAL


def run():
    terminal = source(TERMINAL)
    manager = source(INTERFACE)
    media = source(MEDIA)
    assert 'GetSynchTime()' not in terminal + manager
    assert terminal.count('GetRenderedMenuObject()') == 2
    assert '->GetRenderedMenuObject()' in manager
    assert media.count('->GetSynchTime()') == 4
    assert source(REGION).count('->GetSynchTime()') == 2
    timer = source('src/bsaudio/bsaudiosynchtimer.cpp')
    check('audio_clock', r'''
#include <cassert>
#include <cstddef>
#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiPointer.h"
#include "BSAudioSyncTimer.h"
static unsigned ticks;
static unsigned GetTickCount() { return ticks; }
struct BSAudio {
    unsigned prefix[5];
    BSAudioSyncTimer SynchTimer;
    unsigned int GetSynchTime();
};
class NiAVObject {
public:
    unsigned refs = 0;
    void IncRefCount() { ++refs; }
    void DecRefCount() { assert(refs); --refs; }
};
struct FORenderedMenu {
    unsigned prefix[5];
    NiPointer<NiAVObject> m_pRenderedMenuObject;
    NiAVObject* GetRenderedMenuObject();
};
''' + '\n'.join([
        method(timer, 'void BSAudioSyncTimer::BSAudioSynchTimer_Update()'),
        method(source(AUDIO), 'unsigned int BSAudio::GetSynchTime()'),
        method(source(MENU), 'NiAVObject* FORenderedMenu::GetRenderedMenuObject()'),
    ]) + r'''
int main() {
    BSAudio audio{};
    auto& timer = audio.SynchTimer;
    timer.m_uiValueAt00 = 0xfffffff8u;
    timer.m_uiValueAt04 = 0xfffffffeu;
    ticks = 5;
    timer.BSAudioSynchTimer_Update();
    assert(audio.GetSynchTime() == 0xffffffffu && timer.m_uiValueAt04 == 5);
    timer.iFlags = 1;
    ticks = 123;
    timer.BSAudioSynchTimer_Update();
    assert(audio.GetSynchTime() == 0xffffffffu && timer.m_uiValueAt04 == 123);
    timer.iFlags = 2;
    ticks = 127;
    timer.BSAudioSynchTimer_Update();
    assert(audio.GetSynchTime() == 3 && timer.iFlags == 2 && timer.m_uiValueAt04 == 127);
    NiAVObject node;
    {
        FORenderedMenu menu{};
        assert(!menu.GetRenderedMenuObject());
        menu.m_pRenderedMenuObject = &node;
        assert(node.refs == 1);
        assert(menu.GetRenderedMenuObject() == &node && menu.GetRenderedMenuObject() == &node);
        assert(node.refs == 1 && audio.GetSynchTime() == 3);
    }
    assert(!node.refs);
}
''')


if __name__ == '__main__':
    run()
