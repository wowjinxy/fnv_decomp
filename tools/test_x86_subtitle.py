"""Win32 production interface, HUD, actor override and array with isolated services."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_subtitle import ARRAY, HUD, INTERFACE, RADIO
from x86_subtitle_options import ACTOR


def run():
    array = source(ARRAY)
    entry = 'BSSimpleArray<HUDMainMenu__SubtitleData*, 1024>::'
    assert '*static_cast<const TESObjectREFR*>(::_g_thePlayer)->GetPos()' in source(RADIO)
    check('subtitle', '\n'.join([
        FIXTURE,
        method(source(ACTOR), 'bool __fastcall FnvSubtitle::ActorOverride('),
        'template <> ' + method(array, entry + 'BSSimpleArray()\n{'),
        'template <> ' + method(array, entry + '~BSSimpleArray()\n{'),
        method(source(HUD), 'bool HUDMainMenu::ShowSubtitle('),
        method(source(INTERFACE), 'bool __cdecl Interface_ShowSubtitle('),
        TEST,
    ]))


FIXTURE = r'''
#include <cassert>
#include <cstdlib>
#include <cstring>
#include "fnv_win32_subtitle.h"
#include "BSSimpleArray.h"
template<> BSSimpleArray<HUDMainMenu__SubtitleData*, 1024>::~BSSimpleArray();
#include "fnv_win32_subtitle_array.inl"
static unsigned reserved, frees;
void* FormHeap_Allocate(unsigned bytes) {
    assert(!reserved && bytes == 16);
    reserved = bytes;
    return malloc(bytes);
}
void* Reallocate(void* buffer, unsigned bytes) {
    assert(buffer && bytes == (reserved > 4096 ? reserved + 4096 : reserved * 2));
    reserved = bytes;
    return realloc(buffer, bytes);
}
void FormHeapFreeAndLog_00401030(void* buffer) {
    assert(buffer && reserved);
    reserved = 0;
    ++frees;
    free(buffer);
}
static unsigned copied, released, contexts;
struct AutoMemContext {
    AutoMemContext(int id, bool track, const char*, int line) {
        assert(id == 13 && track && line == 0x8ec);
        ++contexts;
    }
    ~AutoMemContext() { --contexts; }
};
class BSSoundHandle {
public:
    int ms, spare[2];
    BSSoundHandle() : ms(0) {}
    BSSoundHandle(const BSSoundHandle& other) : ms(other.ms) { ++copied; }
    ~BSSoundHandle() { ++released; }
    int GetDuration() { return ms; }
};
static_assert(sizeof(BSSoundHandle) == 12);
class TESObjectREFR {
public:
    virtual bool IsActor() { return false; }
};
struct Actor : TESObjectREFR {
    char pad[0x13C];
    unsigned iMajorCrimes;
    bool IsActor() override { return true; }
};
namespace FnvSubtitle { bool __fastcall ActorOverride(const void*); }
struct { bool value; bool* Bool() { return &value; } } g_011d8928;
namespace FnvGame { struct { float value; float* Float() { return &value; } } Float1229{0.0625f}; }
Actor* _g_thePlayer;
struct HUDMainMenu {
    SubtitlePointers xSubtitles;
    struct { unsigned GetTime() { return 0xffeedd11u; } } HudTimer;
    bool ShowSubtitle(const char*, BSSoundHandle, NiPoint3, TESObjectREFR*, bool);
};
HUDMainMenu* HUDMainMenu_pme;
struct InterfaceManager { bool bStateFlag0; };
static InterfaceManager* ui;
static int queries;
InterfaceManager* InterfaceManager_GetSingleton() { ++queries; return ui; }
'''


TEST = r'''
int main() {
    {
        SubtitlePointers entries;
        HUDMainMenu__SubtitleData one, two;
        one.timestamp = 11;
        two.timestamp = 12;
        for (unsigned i = 0; i < 2049; ++i) {
            auto* entry = i % 2 ? &one : &two;
            assert(entries.Add(entry) == i && entries.iSize == i+1);
        }
        assert(entries.SimpleArrayStorage == 3072 && reserved == 12288);
        for (unsigned i = 0; i < 2049; ++i)
            assert(entries.pBuffer[i] == (i % 2 ? &one : &two));
        auto* buffer = entries.pBuffer;
        entries.Clear(false);
        assert(!entries.iSize && entries.pBuffer == buffer && !frees);
        auto* entry = &two;
        assert(entries.Add(entry) == 0 && entries.pBuffer == buffer);
        entries.Clear(true);
        assert(!entries.pBuffer && !entries.iSize && !entries.SimpleArrayStorage);
        assert(one.timestamp == 11 && two.timestamp == 12);
    }
    assert(frees == 1 && !reserved);
    {
        HUDMainMenu hud;
        InterfaceManager manager{false};
        BSSoundHandle handle;
        NiPoint3 pos;
        pos.x = -7; pos.y = 2; pos.z = 0.25f;
        Actor player{}, actor{};
        TESObjectREFR nonActor;
        _g_thePlayer = &player;
        auto& entries = hud.xSubtitles;
        auto call = [&](TESObjectREFR* target, bool force) {
            assert(!Interface_ShowSubtitle("text", handle, pos, target, force));
            assert(!contexts && copied == released);
        };
        call(&actor, false);
        assert(queries == 1 && copied == 1);
        ui = &manager;
        call(&actor, false);
        manager.bStateFlag0 = true;
        call(&actor, false);
        assert(copied == 3 && queries == 5);
        HUDMainMenu_pme = &hud;
        actor.iMajorCrimes = 0xbfffffffu;
        call(&actor, true);
        assert(!entries.iSize && copied == 5);
        actor.iMajorCrimes = 0x40000000;
        call(&actor, false);
        assert(entries.iSize == 1 && copied == 7);
        auto* first = entries.pBuffer[0];
        assert(first->visibility == 2 && !strcmp(first->text, "text"));
        assert(first->duration == .25f && first->timestamp == 0xffeedd11u);
        assert(first->position.x == -7 && first->position.y == 2 && first->position.z == .25f);
        g_011d8928.value = true;
        handle.ms = 1250;
        call(&player, false);
        call(nullptr, false);
        call(&nonActor, true);
        assert(entries.iSize == 4 && entries.pBuffer[1]->visibility == 0);
        assert(entries.pBuffer[1]->duration == 1.25f && entries.pBuffer[2]->visibility == 1);
        assert(entries.pBuffer[3]->visibility == 0x7fffffff);
        assert(!hud.ShowSubtitle(nullptr, handle, pos, &actor, false));
        assert(hud.ShowSubtitle("more", handle, pos, &nonActor, false));
        assert(entries.iSize == 5 && entries.pBuffer[4]->visibility == 2);
        for (unsigned i = 0; i != entries.iSize; ++i) delete entries.pBuffer[i];
    }
    assert(frees == 2 && !reserved);
}
'''


if __name__ == '__main__':
    run()
