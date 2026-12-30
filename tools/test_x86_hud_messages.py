"""Win32 HUD routing with real list, message, string, and dispatch routines."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_hud_messages import HUD, SAVE, LIST


def run():
    hud, save, nodes = map(source, (HUD, SAVE, LIST))
    for field in ('pTiles', 'xMessages'):
        assert 'static_assert(offsetof(HUDMainMenu, ' + field in hud
    check('hud_messages', '\n'.join((
        r'''
#include <cassert>
#include <cstring>
#include <cstddef>
#include "BSSimpleList.h"
#include "fnv_string_compare.inl"
''',
        nodes[nodes.index('template <class T> BSSimpleList<T>::BSSimpleList()'):nodes.index('#include <windows.h>')],
        nodes[nodes.index('class HUDMainMenu__MessageData;'):],
        hud[hud.index('class HUDMainMenu__MessageData\n'):hud.index('static_assert(offsetof(HUDMainMenu, xMessages)')],
        method(source('src/effectsetting.cpp'), 'int __cdecl BSstrcmp(const char* apString1'),
        'struct TaskQueueInterface { static void CopyStringToBuffer(char*, unsigned, const char*); };',
        method(source('src/fallout/misc/taskqueueinterface.cpp'), 'void TaskQueueInterface::CopyStringToBuffer('),
        r'''
static int lookups, scopes, calls, plays, writes;
struct InterfaceManager { bool bStateFlag0; };
static InterfaceManager* manager;
static InterfaceManager* InterfaceManager_GetSingleton() { ++lookups; return manager; }
struct AutoMemContext {
    AutoMemContext(int id, bool active, const char* file, int line) {
        assert(id == 13 && active && strstr(file, "Interface.cpp") && line == 0x901);
        ++scopes;
    }
    ~AutoMemContext() { --scopes; }
};
struct Tile {
    int id;
    const char* value;
    void Set(int key, const char* text, bool propagate) {
        assert(id == key && propagate);
        value = text;
        ++writes;
    }
};
struct Sound {
    void Play(bool loop) { assert(!loop); ++plays; }
};
struct Audio {
    Sound GetSoundHandleByEditorID(const char* name, unsigned flags) {
        assert(!strcmp(name, "Radio") && flags == 0x121);
        ++calls;
        return {};
    }
};
Audio* BSAudio_QInstance() { static Audio audio; return &audio; }
struct HUDMainMenu {
    Tile* pTiles[87];
    BSSimpleList<HUDMainMenu__MessageData*> xMessages;
    bool ShowMessage(const char*, unsigned, const char*, const char*, float, bool);
};
HUDMainMenu* HUDMainMenu_pme;
''',
        method(hud, 'bool HUDMainMenu::ShowMessage('),
        method(save, 'bool __cdecl QueueUIMessage(const char* text,'),
        r'''
int main()
{
    InterfaceManager game = {};
    assert(!QueueUIMessage("missing", 0, nullptr, nullptr, 1, false));
    assert(lookups == 1 && !scopes);
    manager = &game;
    game.bStateFlag0 = true;
    assert(!QueueUIMessage("no hud", 0, nullptr, nullptr, 1, false));
    assert(lookups == 3 && !scopes);
    HUDMainMenu hud = {};
    HUDMainMenu_pme = &hud;
    auto& q = hud.xMessages;
    Tile icon = {0xfcc}, text = {0xfc4};
    hud.pTiles[25] = &icon;
    hud.pTiles[26] = &text;
    game.bStateFlag0 = false;
    assert(!QueueUIMessage("disabled", 0, nullptr, nullptr, 1, false));
    assert(lookups == 5 && !scopes && q.IsEmpty());
    game.bStateFlag0 = true;
    assert(!hud.ShowMessage(nullptr, 1, nullptr, nullptr, 1, true));
    assert(q.IsEmpty() && !writes);
    assert(!QueueUIMessage("alpha", 3, "custom.dds", "Radio", 2, false));
    auto* a = q.GetItem();
    assert(a && !strcmp(text.value, "alpha") && !strcmp(icon.value, "custom.dds"));
    assert(lookups == 7 && writes == 2 && calls == 1 && plays == 1 && !scopes);
    assert(a->fDisplayTime == 2 && !strcmp(a->cSoundPath, "Radio"));
    assert(hud.ShowMessage("beta", 2, "", nullptr, 4, false));
    auto* b = q.GetNext()->GetItem();
    assert(strstr(b->cIconPath, "sad.dds") && !*b->cSoundPath);
    assert(hud.ShowMessage("beta", 1, nullptr, "ignored", 7, true));
    assert(q.GetItem() == a && a->fDisplayTime == 2 && !q.GetNext()->GetNext());
    assert(hud.ShowMessage("alpha", 0, nullptr, nullptr, 6, true));
    auto* urgent = q.GetItem();
    assert(urgent != a && strstr(urgent->cIconPath, "neutral.dds"));
    assert(q.GetNext()->GetItem() == a && !a->fDisplayTime);
    assert(q.GetNext()->GetNext()->GetItem() == b);
    assert(writes == 2 && plays == 1 && calls == 1);
    q.Remove(a);
    assert(q.GetNext()->GetItem() == b && !strcmp(a->cMessage, "alpha"));
    q.Remove(a);
    delete a;
    q.Remove(urgent);
    assert(q.GetItem() == b && !q.GetNext());
    delete urgent;
    q.Remove(b);
    assert(q.IsEmpty());
    delete b;
    for (unsigned emotion = 1; emotion <= 3; emotion += 2) {
        assert(hud.ShowMessage("single", emotion, nullptr, nullptr, 1, false));
        assert(strstr(icon.value, emotion == 1 ? "very_happy.dds" : "in_pain.dds"));
        auto* last = q.GetItem();
        q.Remove(last);
        delete last;
    }
    assert(q.IsEmpty() && plays == 1 && calls == 1 && writes == 6);
}
''')), headers=('include/BSSimpleList.h',))


if __name__ == '__main__':
    run()
