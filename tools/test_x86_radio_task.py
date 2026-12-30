"""Run the Win32 station conversation task with the native file worker."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT
from link_x64 import is_native_image
from test_player_animations import build_loading_objects
from test_vector_checks import release_image
from test_x86_actor_stop import method, source
from x86_radio_stations import RADIO
from x86_script_locals import LISTS


def harness():
    radio = source(RADIO)
    lists = source(LISTS)
    cleanup = (ROOT / 'tools/x64/fnv_native_radio_cleanup.inl').read_text(encoding='latin1')
    return '\n'.join([r'''
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <thread>
#include "fnv_world_loading.h"
#include "IOManager.h"
#include "MEM_CONTEXT.h"
#define FNV64_NIPOINTER_INLINE_BODIES
#include "fnv_win32_radio_task.inl"
#include "fnv_native_nirefobject.inl"

using namespace FnvStartup;
using Station = FalloutRadio::RadioStationState;
static int placed, hello, overrideToken;
static TESTopic* const defaultTopic = reinterpret_cast<TESTopic*>(&hello);
static TESTopic* const overrideTopic = reinterpret_cast<TESTopic*>(&overrideToken);
static unsigned created, destroyed, lookups;
static TESTopic* last;
static std::thread::id creator;

// No world data required: observe the job's calls into dialogue and formatting.
TESTopic* __cdecl FnvDefaultTopic(int type, int index)
{
    assert(type == 7 && index == 0);
    ++lookups;
    return defaultTopic;
}
int __cdecl BSsprintf(char* out, int n, const char* fmt, ...)
{
    assert(!std::strcmp(fmt, "Radio conversation task"));
    return std::snprintf(out, n, "%s", fmt);
}
''', lists[lists.index('template <class T> BSSimpleList<T>::BSSimpleList()'):lists.index('#include <windows.h>')],
    method(radio, 'FalloutRadio::RadioStationState::RadioStationState()'),
    method(cleanup, 'FalloutRadio::RadioStationState::~RadioStationState()'),
    method(radio, 'bool __thiscall RadioConvTask::GetDescription('), r'''
Conversation::Conversation(Character* a, PlayerCharacter* b, TESTopic* topic) : pCurrentItem(nullptr)
{
    assert(reinterpret_cast<void*>(a) == &placed && reinterpret_cast<void*>(b) == &placed);
    creator = std::this_thread::get_id();
    ++created;
    last = topic;
}
Conversation::~Conversation() { ++destroyed; }

static void exercise(IOManager& io)
{
    Station s;
    s.form = reinterpret_cast<TESObjectREFR*>(&placed);
    auto& current = s.station.conversation;
    auto& next = s.station.nextConversation;
    assert(!AdvanceConversation(&s, overrideTopic));
    assert(current && !next && last == overrideTopic && !lookups);
    assert(!AdvanceConversation(&s, nullptr));
    assert(current && !next && last == defaultTopic && lookups == 1 && destroyed == 1);
    assert(!io.Outstanding());

    RadioConvTask idle(nullptr);
    idle.Run();
    assert(!idle.pFileName && !idle.pFileEntry && created == 2 && lookups == 1);
    BSFileEntry entry{};
    entry.iOffset = 0x81234567;
    idle.pFileEntry = &entry;
    idle.GenerateKey();
    assert(idle.GetFileIndex() == 3 && (idle.Key >> 24) == 0x0301234567LL);
    idle.pFileEntry = nullptr;
    char text[32];
    assert(idle.GetDescription(text, sizeof(text)) && !std::strcmp(text, "Radio conversation task"));

    RadioConvTask fill(&s);
    fill.Run();
    const auto addr = reinterpret_cast<uintptr_t>(next);
    fill.Run();
    assert(next && created == 3 && lookups == 2);
    PauseWorldLoading();
    assert(AdvanceConversation(&s, overrideTopic));
    assert(io.Outstanding() == 1 && !next && destroyed == 3);
    // Observe the PC copy-then-delete without dereferencing or releasing it again.
    assert(reinterpret_cast<uintptr_t>(current) == addr);
    current = nullptr;
    ResumeWorldLoading();
    LoadAllQueuedPriorities();
    assert(!io.Outstanding() && next && !current && created == 4);
    assert(creator != std::this_thread::get_id() && last == defaultTopic && lookups == 3);
    NiPointer<QueuedFile> extra(new RadioConvTask(&s));
    assert(extra->BackgroundTask == 1);
    assert(io.AddTask(extra.m_pObject));
    LoadAllQueuedPriorities();
    assert(extra->BackgroundTask == 1 && !io.Outstanding() && created == 4 && lookups == 3);
}

int main()
{
    StartWorldLoadingServices(false);
    assert(DAT_01202d98);
    exercise(*DAT_01202d98);
    StopWorldLoadingServices();
    assert(!DAT_01202d98 && destroyed == created);
}
'''])


def run():
    with TemporaryDirectory(prefix='fnv-radio-worker-') as tmp:
        cl, env, out, sources, objects = build_loading_objects('x86', Path(tmp))
        unit = out / 'radio.cpp'
        unit.write_text(harness(), encoding='latin1')
        inc = sources / 'include'
        for opt in ('/Od', '/O2'):
            image = out / ('radio-' + opt[1:] + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/Gy', '/Zc:sizedDealloc-',
                            opt, '/wd4099', '/wd4201', '/FI' + str(inc / 'fnv_x64.h'),
                            '/I' + str(inc), '/I' + str(ROOT / 'tools/x64'), str(unit),
                            *map(str, objects), '/Fe:' + str(image), '/link', '/OPT:REF',
                            '/INCREMENTAL:NO', 'user32.lib', 'advapi32.lib'], cwd=out, env=env, check=True)
            try:
                assert is_native_image(image, 'x86')
                subprocess.run([image], cwd=out, env=env, check=True, timeout=15)
            finally:
                release_image(image)
            print('Win32', opt, 'radio conversation worker passed')


if __name__ == '__main__':
    run()
