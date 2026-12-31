"""Exercise the Win32 particle task pool with build_niobject's real providers."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_niobject import BUILD, PROVIDERS
from build_x64 import ROOT, find_msvc
from test_vector_checks import release_image
from test_x86_actor_stop import source, method
from x86_particle_tasks import BASE, PARTICLES, VARIANT


def run(libraries=None):
    libraries = libraries or {name: BUILD for name in PROVIDERS}
    libs = [libraries[name] / (name + '.lib') for name in PROVIDERS]
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='particle-tasks-') as folder:
        work = Path(folder)
        for header in ('NiTask', 'NiPSysUpdateTask', 'NiObject', 'NiRefObject', 'NiMemObject', 'NiRTTI'):
            (work / (header + '.h')).write_text(source('include/' + header + '.h'), encoding='latin1')

        def unit(path):
            return source(path).replace('../../../../include/', '').replace('../../../include/', '')

        code = '\n'.join([
            '#include <cassert>\n#include <cstring>\n#include "fnv_x64.h"',
            unit(BASE), unit(VARIANT), unit(PARTICLES),
            source('src/unmapped/nitset.cpp'),
            method(source('src/gamebryo2.2/corelibs/nianimation/nicontrollersequence.cpp'),
                   'unsigned int ActiveArray::FindOrAdd('),
            TEST,
        ])
        (work / 'pool.cpp').write_text(code, encoding='latin1')
        for mode in ('Od', 'O2'):
            exe = work / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/Zc:sizedDealloc-',
                            '/' + mode, '/I' + str(ROOT / 'tools/x64'), '/I' + str(ROOT / 'include'),
                            'pool.cpp', *libs, '/Fe:' + str(exe), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=work, env=env, check=True)
            subprocess.run([exe], cwd=work, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', mode, 'particle tasks passed')


TEST = r'''
unsigned char FnvParallel::timedOut;
struct SystemFixture : NiObject {
''' + ''.join(f'    virtual void unused{i}() {{ assert(false); }}\n' for i in range(35, 61)) + r'''
    virtual void Update(float delta) { assert(delta == 0.5f); ++updates; }
    int updates = 0;
};

int main() {
    const auto baseline = NiRefObject::ms_lObjectCount;
    auto& pool = particlePool;
    auto& list = pool.freeList;
    assert(!list.size && !pool.blocks && nextBatch == 8);
    DestroyManager();
    auto* first = PopNiPSysUpdateTask();
    assert(pool.blocks->data == first && list.size == 7 && list.capacity == 8);
    assert(!first->m_eStatus && !first->m_pkParticleSystem && !first->m_fUpdateTime);
    assert(first->GetRTTI() == &NiPSysUpdateTask::ms_RTTI);
    assert(first->GetRTTI()->m_pkBaseRTTI == &NiTask::ms_RTTI);
    assert(NiTask::ms_RTTI.m_pkBaseRTTI == &NiObject::ms_RTTI);
    for (int n = 0; n <= 5; ++n) {
        first->m_eStatus = n;
        assert(first->vf36() && first->NiTask::vf37() == (n == 3 || n == 4));
    }
    for (int i = 7; i; --i) assert(PopNiPSysUpdateTask() == first + i);
    auto* second = PopNiPSysUpdateTask();
    assert(second == pool.blocks->data && pool.blocks->next->data == first);
    assert(list.size == 15 && list.capacity == 16 && nextBatch == 32);
    assert(NiRefObject::ms_lObjectCount == baseline + 24);
    auto* system = new SystemFixture;
    system->IncRefCount();
    auto* target = reinterpret_cast<NiParticleSystem*>(system);
    first->AssignRefAndValue(target, 0.25f);
    first->AssignRefAndValue(target, 0.5f);
    assert(system->GetRefCount() == 2);
    first->vf35();
    assert(system->updates == 1 && system->GetRefCount() == 1 && !first->m_pkParticleSystem);
    assert(first->vf37() && list.size == 16); // duplicate return
    second->AssignRefAndValue(target, 0.5f);
    FnvParallel::timedOut = 1;
    second->vf35();
    assert(system->updates == 1 && system->GetRefCount() == 1 && !second->m_pkParticleSystem);
    assert(list.size == 17 && list.capacity == 32);
    auto* held = PopNiPSysUpdateTask();
    held->AssignRefAndValue(target, 0.5f);
    assert(system->GetRefCount() == 2);
    auto** pointers = list.items;
    auto* head = pool.blocks;
    DestroyManager();
    assert(list.items == pointers && list.size == 0 && list.capacity == 32);
    assert(nextBatch == 8 && pool.blocks == head && system->GetRefCount() == 1);
    // PC C25AC0 leaves a stale head. Isolate the CRT test from that case.
    pool.blocks = nullptr;
    system->DecRefCount();
    assert(NiRefObject::ms_lObjectCount == baseline);
    {
        ParticlePool other{};
        other.AppendRecords(0);
        other.AppendRecords(3);
        assert(other.freeList.size == 3 && NiRefObject::ms_lObjectCount == baseline + 3);
    }
    assert(NiRefObject::ms_lObjectCount == baseline);
}
'''


if __name__ == '__main__':
    run()
