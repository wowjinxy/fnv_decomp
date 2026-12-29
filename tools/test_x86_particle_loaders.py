"""Win32 particle registry lifetime and factory identity, without instantiating unfinished classes."""
import re
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_particle_loaders import SDM, FACTORIES, target


def run():
    sdm = source(SDM)
    pairs = re.findall(r'NiStream::RegisterObjectLoader\("([^"]+)", ([\w:]+)\);', sdm)
    assert len(pairs) == 53 and pairs == [(cls, target(a, fn)) for a, cls, fn, *_ in FACTORIES]
    shutdown = re.findall(r'static const char s_sz\d+\[\] = "([^"]+)";', sdm)
    assert len(shutdown) == 51 and shutdown == [name for name, _ in pairs[:51]]
    registry = source('tools/x64/fnv_native_nistream.cpp')
    callbacks = []
    for i, (key, path) in enumerate(pairs):
        # Unique addresses, none of which may be invoked while registering loaders.
        prefix, _, name = path.rpartition('::')
        definition = f'NiObject* __cdecl {name}() {{ assert(false); return reinterpret_cast<NiObject*>({i+1}); }}'
        if prefix:
            definition = f'namespace {prefix} {{ {definition} }}'
        callbacks.append(definition)
    tests = [f'assert(FnvNif::FindFactory("{key}") == {fn});' for key, fn in pairs]
    check('particle_loaders', '\n'.join([
        '#include <cassert>\n#include <windows.h>',
        registry[:registry.index('void RunPostProcess(')], '}',
        'static unsigned destroyed;',
        'void DestroyManager() { ++destroyed; }',
        *callbacks,
        sdm[sdm.index('bool DAT_012024d0;'):sdm.index('__declspec(selectany)')],
        'DWORD DAT_012024dc;',
        method(sdm, 'void __cdecl NiParticleSDM_Shutdown()'),
        method(sdm, 'void NiParticleSDM_Init()'),
        'int main() { NiStream__SDMInit(); NiParticleSDM_Shutdown(); assert(!destroyed);',
        'for (unsigned cycle=1; cycle<=2; ++cycle) {',
        'NiParticleSDM_Init(); assert(DAT_012024d0 && DAT_012024dc == GetCurrentThreadId());',
        *tests,
        'NiStream::UnregisterObjectLoader("NiParticleSystem"); DAT_012024dc = 0;',
        'NiParticleSDM_Init(); assert(!FnvNif::FindFactory("NiParticleSystem") && !DAT_012024dc);',
        'NiParticleSDM_Shutdown(); NiParticleSDM_Shutdown(); assert(!DAT_012024d0 && destroyed == cycle);',
        *(f'assert(!FnvNif::FindFactory("{name}"));' for name in shutdown),
        *tests[51:],
        '} NiStream__SDMShutdown();',
        'assert(!FnvNif::FindFactory("BSStripParticleSystem") && !FnvNif::FindFactory("BSStripPSysData")); }',
    ]), headers=('include/NiStream.h',))


if __name__ == '__main__':
    run()
