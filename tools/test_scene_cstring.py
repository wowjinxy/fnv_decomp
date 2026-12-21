"""Check the Win32 C-string scene lookup at 00C4B310, including temporary handle lifetime."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_pass_pool import prepare_headers, section

SOURCE = 'src/fallout_shared/bipedanim_ob1_variant.cpp'

PROBE = r'''
#include <cassert>
#include <cstring>
#include "NiFixedString.h"
#include "fnv_native_allocator.h"
#include "fnv_native_string_table.inl"

// Record only the lookup boundaries. These views do not model scene-object offsets.
struct NiRTTI {} DAT_011f36ac;
struct NiTimeController {};
struct NiAVObject {
    NiTimeController* GetController(const NiRTTI*);
    NiAVObject* GetObjectByName(const NiFixedString&) const;
};
struct NiAVObjectPalette {
    virtual NiAVObject* FindAVObject(const NiFixedString&);
    NiAVObject* FindAVObject(NiFixedString&) = delete; // Not the virtual overload.
};
struct NiControllerManager : NiTimeController {
    struct { NiAVObjectPalette* m_pObject; } m_spControllerManager;
};

#include "scene_search.inl"

static NiAVObject scene, paletteHit, graphHit;
static NiAVObjectPalette palette;
static NiControllerManager manager;
static NiControllerManager* controller;
static NiAVObject *fromPalette, *fromGraph;
static const char *events, *text;
static const NiFixedString* firstName;
static char* pinned;

// Single-threaded probe, with at most one interned name before each sweep.
static char* entry() {
    char* result = nullptr;
    for (auto& bucket : Table().buckets)
        for (char* item : bucket) {
            assert(!result);
            result = item;
        }
    return result;
}

NiTimeController* NiAVObject::GetController(const NiRTTI* type) {
    assert(this == &scene && type == &DAT_011f36ac && *events++ == 'C');
    assert(entry() == pinned && (!pinned || StringRecord(pinned)->refs == 1));
    return controller;
}

static void observe(char event, const NiFixedString& name) {
    assert(*events++ == event && name.m_kHandle && name.m_kHandle == entry());
    assert(!std::strcmp(name.m_kHandle, text));
    assert(!pinned || pinned == name.m_kHandle);
    assert(StringRecord(name.m_kHandle)->refs == (pinned ? 2 : 1));
    if (firstName) assert(firstName == &name);
    firstName = &name;
}

NiAVObject* NiAVObjectPalette::FindAVObject(const NiFixedString& name) {
    assert(this == &palette);
    observe('P', name);
    return fromPalette;
}
NiAVObject* NiAVObject::GetObjectByName(const NiFixedString& name) const {
    assert(this == &scene);
    observe('G', name);
    return fromGraph;
}

static void check(bool graph, const char* order, NiAVObject* result) {
    events = order;
    firstName = nullptr;
    auto* actual = BSUtilities_GetObjectByName_00c4b310(&scene, text, graph);
    assert(actual == result && !*events);
    char* handle = entry();
    assert(handle && !std::strcmp(handle, text));
    auto* record = StringRecord(handle);
    assert(FnvMemory::Size(record) && record->refs == (pinned ? 1 : 0));
    NiGlobalStringTable_FreeUnusedStrings();
    assert(entry() == pinned && (FnvMemory::Size(record) != 0) == (pinned != nullptr));
}

int main() {
    assert(FnvMemory::Initialize());
    NiGlobalStringTable__SDMInit();
    events = "";
    assert(!BSUtilities_GetObjectByName_00c4b310(nullptr, "unused", true));
    assert(!BSUtilities_GetObjectByName_00c4b310(&scene, nullptr, true));
    assert(!BSUtilities_GetObjectByName_00c4b310(nullptr, nullptr, false));
    assert(!entry());

    manager.m_spControllerManager.m_pObject = &palette;
    const char* cases[] = {"Bip01 Spine", ""};
    for (const char* input : cases) {
        text = input;
        controller = nullptr;
        fromGraph = &graphHit;
        check(false, "C", nullptr);
        check(true, "CG", &graphHit);
        controller = &manager;
        fromPalette = &paletteHit;
        check(true, "CP", &paletteHit);
        {
            NiFixedString held(input);
            pinned = held.m_kHandle;
            for (int repeat = 0; repeat < 3; ++repeat) {
                fromPalette = &paletteHit;
                fromGraph = &graphHit;
                check(false, "CP", &paletteHit);
                check(true, "CP", &paletteHit);
                fromPalette = nullptr;
                check(false, "CP", nullptr);
                check(true, "CPG", &graphHit);
                fromGraph = nullptr;
                check(true, "CPG", nullptr);
            }
        }
        assert(StringRecord(pinned)->refs == 0);
        pinned = nullptr;
        NiGlobalStringTable_FreeUnusedStrings();
        assert(!entry());
    }
    NiGlobalStringTable__SDMShutdown();
}
'''


def run():
    cl, env = find_msvc('x86')
    runtime = ROOT / 'tools/x64'
    (ROOT / 'out').mkdir(exist_ok=True)
    with TemporaryDirectory(prefix='scene-cstring-', dir=ROOT / 'out') as folder:
        out = Path(folder)
        env.update(TEMP=folder, TMP=folder)
        probe = out / 'scene.cpp'
        probe.write_text(PROBE)
        prepare_headers(out, runtime, probe)
        lookup = section(SOURCE, 'NiAVObject* __cdecl BSUtilities_GetObjectByName_00c4b310(')
        (out / 'scene_search.inl').write_text(lookup, encoding='latin1')
        exe = out / 'scene.exe'
        for mode in ('/Od', '/O2'):
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/UNDEBUG', mode,
                            '/FI' + str(runtime / 'fnv_x64.h'), '/I' + folder, '/I' + str(runtime),
                            str(probe), str(runtime / 'fnv_native_allocator.cpp'),
                            str(runtime / 'fnv_native_global_new.cpp'), '/Fe:' + str(exe),
                            '/link', '/INCREMENTAL:NO', '/MACHINE:X86'], cwd=out, env=env, check=True)
            if not is_native_image(exe, 'x86'):
                raise RuntimeError('Expected a Win32 scene lookup test')
            subprocess.run([exe], cwd=out, env=env, check=True, timeout=20)
            print(f'Win32 {mode}: C-string scene lookup order, palette fallback and name lifetime passed')


if __name__ == '__main__':
    run()
