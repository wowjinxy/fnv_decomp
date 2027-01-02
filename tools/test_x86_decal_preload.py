"""Run the PC decal queue owner with the native file task and allocator."""

from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT
from link_x64 import is_native_image
from test_player_animations import build_loading_objects
from test_vector_checks import release_image
from test_x86_actor_stop import method, source
from x86_media_access import GLOBALS, GLOBAL_HEADER
from x86_sky_roots import MAIN


def harness():
    decal = source('src/fallout_shared/tempeffects/bstempeffectsimpledecal.cpp')
    assert 'g_011d6c40' not in source(GLOBALS) + source(GLOBAL_HEADER)
    assert '::g_TES->PreloadForms();\n    ::BSTempEffectSimpleDecal::PreloadDecalData();' in source(MAIN)
    assert '->UnPreloadForms();\n    ::BSTempEffectSimpleDecal::UnloadDecalData();' in source(
        'src/staging/blk_00440000_od.cpp')
    return '\n'.join([
        r'''
#include <cassert>
#include "fnv_native_allocator.h"
#include "AutoMemContext.h"
#include "MEM_CONTEXT.h"
#define FNV64_NIPOINTER_INLINE_BODIES
#include "QueuedFile.h"
#include "BSTempEffectSimpleDecal.h"
#include "fnv_native_nirefobject.inl"
static_assert(sizeof(QueuedFile) == 0x28);
static_assert(offsetof(QueuedFile, BackgroundTask) == 8);
''',
        decal[decal.index('const char kBSTempEffectSimpleDecalFileLabel'):decal.index('// @fnv 0x0068b3e0')],
        method(decal, 'void BSTempEffectSimpleDecal::PreloadDecalData()'),
        method(decal, 'void BSTempEffectSimpleDecal::UnloadDecalData()'),
        r'''
int main() {
    using Decal = BSTempEffectSimpleDecal;
    auto& slot = Decal::ms_pPreloadDecalDataFile;
    assert(!slot.m_pObject);
    Decal::UnloadDecalData();
    const int before = FnvMemory::SetContext(11);
    for (int pass = 0; pass != 2; ++pass) {
        Decal::PreloadDecalData();
        auto* first = slot.m_pObject;
        assert(first && first->BackgroundTask == 1 && first->GetPriority() == 5);
        assert(first->eContext == 7 && FnvMemory::Context() == 11);
        assert(!first->GetChildCount() && first->eState == BS_TASK_STATE_PENDING);
        Decal::PreloadDecalData();
        assert(slot.m_pObject == first && first->BackgroundTask == 1);
        NiPointer<QueuedFile> held(first);
        assert(first->BackgroundTask == 2);
        Decal::UnloadDecalData();
        assert(!slot.m_pObject && first->BackgroundTask == 1);
        Decal::UnloadDecalData();
        assert(!slot.m_pObject && held->BackgroundTask == 1 && FnvMemory::Context() == 11);
    }
    FnvMemory::SetContext(before);
}
'''])


def run():
    with TemporaryDirectory(prefix='fnv-decal-worker-') as tmp:
        cl, env, out, sources, objects = build_loading_objects('x86', Path(tmp))
        unit = out / 'decal.cpp'
        unit.write_text(harness(), encoding='latin1')
        inc = sources / 'include'
        for opt in ('/Od', '/O2'):
            image = out / ('decal-' + opt[1:] + '.exe')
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
            print('Win32', opt, 'decal preload passed')


if __name__ == '__main__':
    run()
