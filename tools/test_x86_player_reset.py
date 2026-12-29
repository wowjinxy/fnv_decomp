"""Isolate the Win32 game reset's player reads and parent detachments."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check


def run():
    text = source('src/fallout/misc/main.cpp')
    reset = method(text, 'void FUN_008774a0_shell::Main_PerformGameReset(')
    revert = reset.index('DAT_011ddf38->RevertAllChanges();')
    init = reset.index('::FnvAI::InitPackageLocations();')
    assert revert < init < reset.index('DAT_011c3f2c->UpdateAutoCalcNPCs();')
    assert reset.count('::FnvAI::InitPackageLocations();') == 1
    detach = reset[reset.index('    if (::_g_thePlayer->pParentCell)'):reset.index('    ::g_TES->TES_ClearAllCells(0, 0);')]
    heartbeat = method(text, 'bool __fastcall PlayerCharacter_StopHeartbeatSound(')
    stop = next(line for line in reset.splitlines() if '::PlayerCharacter_StopHeartbeatSound(' in line)
    check('player_reset', r'''
#include <cassert>
#include <cstddef>
struct BSSoundHandle {
    unsigned duration;
    bool FadeOutAndRelease(unsigned ms) { duration = ms; return true; }
};
struct FUN_009611e0_ctrl {
    void* detached;
    void v058(void* node) { assert(!detached); detached = node; }
};
struct NiAVObject {
    FUN_009611e0_ctrl* m_pkParent;
    NiAVObject* root;
    NiAVObject* v003() { return root; }
};
using FUN_008774a0_node = NiAVObject;
struct Player;
Player* _g_thePlayer;
struct FUN_0054ca90_cell {
    void* removed;
    Player* replacement;
    void TESObjectCELL_RemoveReference(void* actor) {
        removed = actor;
        if (replacement) _g_thePlayer = replacement;
    }
};
struct Player {
    FUN_0054ca90_cell* pParentCell;
    NiAVObject *first, *third;
    unsigned reads;
    unsigned char pad[0x77c - 16];
    BSSoundHandle heartbeat;
    NiAVObject* PlayerCharacter_Get3D_00950bb0(bool fp) {
        assert(fp == (reads == 0));
        ++reads;
        return fp ? first : third;
    }
};
static_assert(offsetof(Player, heartbeat) == 0x77c);
using FUN_008774a0_player = Player;
''' + heartbeat + '\nvoid detach() {\n' + stop + '\n' + detach + r'''
}
int main() {
    Player p{};
    _g_thePlayer = &p;
    detach();
    assert(p.heartbeat.duration == 1000 && p.reads == 2);

    Player q{};
    FUN_0054ca90_cell cell{ nullptr, &q };
    p.pParentCell = &cell;
    FUN_009611e0_ctrl parent1{}, parent3{};
    NiAVObject root1{ &parent1 }, root3{ &parent3 };
    NiAVObject first{ nullptr, &root1 }, third{ nullptr, &root3 };
    q.first = &first;
    q.third = &third;
    detach();
    assert(cell.removed == &p && q.reads == 2 && p.reads == 2);
    assert(parent1.detached == &first && parent3.detached == &third);
    assert(q.heartbeat.duration == 0);

    q.reads = 0;
    first.root = nullptr;
    root3.m_pkParent = nullptr;
    detach();
    assert(q.reads == 2 && q.heartbeat.duration == 1000);
}
''')


if __name__ == '__main__':
    run()
