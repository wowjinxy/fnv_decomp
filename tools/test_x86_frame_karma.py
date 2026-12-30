"""Check the PC karma thresholds and the actual integer frame read separately."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_frame_receivers import BASE, FRAME


def run():
    main = method(source(FRAME), 'void MainLoop::Main_OnIdle()')
    read = main[main.index('    int mode4 = ::TESActorBaseData'):main.index('    Main_Swap();')]
    karma = method(source(BASE), 'int TESActorBaseData::GetAlignmentForKarma(')
    check('frame_karma', SETUP + karma + '\nint frame() {\n' + read + CASES, ['include/ActorValue.h'])


SETUP = r'''
#include <cassert>
#include <limits>
#include "ActorValue.h"
namespace FnvGame {
struct Setting { float value; float* Float() { return &value; } };
Setting Float20{-250}, Float21{250}, Float22{-750}, Float23{750};
}
struct TESActorBaseData { static int GetAlignmentForKarma(float); };
struct ActorValueOwner {
    virtual int GetActorValue(ActorValue::Index) = 0;
};
struct Base { virtual ~Base() {} int prefix[40]; };
struct Player : Base, ActorValueOwner {
    int value, reads;
    int GetActorValue(ActorValue::Index v) override {
        assert(v == 23);
        ++reads;
        return value;
    }
} player, *_g_thePlayer = &player;
'''

CASES = r'''
    return mode4;
}
int main() {
    auto classify = TESActorBaseData::GetAlignmentForKarma;
    assert(classify(std::numeric_limits<float>::quiet_NaN()) == 1);
    assert(classify(-749.75f) == 2 && classify(749.75f) == 0);
    for (int n = -1000; n <= 1000; ++n) {
        int expected = n <= -750 ? 4 : n <= -250 ? 2 : n < 250 ? 1 : n < 750 ? 0 : 3;
        player.value = n;
        assert(classify(float(n)) == expected);
        assert(frame() == (n <= -250 ? 2 : n >= 250 ? 0 : 1));
    }
    assert(player.reads == 2001);
    FnvGame::Float20.value = -50;
    FnvGame::Float21.value = 70;
    FnvGame::Float22.value = -100;
    FnvGame::Float23.value = 90;
    assert(classify(-100) == 4 && classify(-50) == 2 && classify(-49) == 1);
    assert(classify(69) == 1 && classify(70) == 0 && classify(90) == 3);
}
'''

if __name__ == '__main__':
    run()
