"""Win32 registration and shutdown with the real stream registry and recorded factory identities."""
import re

from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_startup_loaders import ANIM, MAIN, MAIN_LOADERS, ANIM_LOADERS, SCOPES


def run():
    registry = source('tools/x64/fnv_native_nistream.cpp')
    main = source(MAIN + 'nimainsdm.cpp')
    anim = source(ANIM + 'nianimationsdm.cpp')
    persistent = source(MAIN + 'nipersistentsrctexturerendererdata.cpp')
    keys = dict(re.findall(r'static const char (s_sz\d+)\[\] = "(\w+)";', anim))
    assert len(keys) == 71
    main_pairs = re.findall(r'NiStream::RegisterObjectLoader\("(\w+)", ([\w:]+)\);', main)
    anim_pairs = [(keys[key], fn) for key, fn in
                  re.findall(r'NiStream::RegisterObjectLoader\((s_sz\d+), ([\w:]+)\);', anim)]
    assert len(main_pairs) == 76 and len(anim_pairs) == 71
    assert 'FUN_00a64900' not in main + anim
    assert 'NiStream_UnregisterLoader' not in anim
    for key, _, fn, path, *_ in MAIN_LOADERS + ANIM_LOADERS:
        qualified = SCOPES[fn] + '::' + fn if fn in SCOPES else fn
        assert 'NiObject* __cdecl ' + fn + '(' in source(path)
        if isinstance(key, int):
            assert anim_pairs[key] == (keys[f's_sz{key}'], qualified)
        else:
            assert (key, qualified) in main_pairs
    callbacks = []
    # No allocator, renderer or game object should run during registration.
    for i, fn in enumerate(sorted({fn for _, fn in main_pairs + anim_pairs})):
        scope, _, name = fn.rpartition('::')
        body = f'NiObject* __cdecl {name}() {{ assert(false); return reinterpret_cast<NiObject*>({i+1}); }}'
        if scope:
            body = f'namespace {scope} {{ {body} }}'
        callbacks.append(body)
    check('startup_loaders', '\n'.join([
        '#include <cassert>', registry[:registry.index('void RunPostProcess(')], '}',
        *callbacks,
        'static int start, stop, clear, reset;',
        'namespace ActorManagerPacket { void NiActorManager__SDMInit(){ ++start; }',
        'void NiActorManager__SDMShutdown(){ ++stop; } }',
        'void ClearNodeList(){ ++clear; } void ResetRegistry(){ ++reset; }',
        'void NiOldAnimationConverter_Convert(NiStream&, NiObject*) { assert(false); }',
        anim[anim.index('static bool g_bInitialized_011f369d;'):anim.index('__declspec(selectany)')],
        method(anim, 'void NiAnimationSDM_Init()'), method(anim, 'void __cdecl ShutdownAnimationClasses()'),
        method(persistent, 'void __cdecl RegisterNiStreamFactory()'),
        'int main() { NiStream__SDMInit(); ShutdownAnimationClasses(); assert(!stop);',
        *(line for line in main.splitlines() if 'NiStream::RegisterObjectLoader(' in line),
        'NiStream::UnregisterObjectLoader("NiPersistentSrcTextureRendererData");',
        'RegisterNiStreamFactory(); RegisterNiStreamFactory();',
        'for(int i=1;i<=2;++i) { NiAnimationSDM_Init(); NiAnimationSDM_Init(); assert(start==i);',
        *(f'assert(FnvNif::FindFactory("{name}")=={fn});' for name, fn in anim_pairs),
        'ShutdownAnimationClasses(); ShutdownAnimationClasses();',
        'assert(stop==i && clear==i && reset==i);',
        *(f'assert(!FnvNif::FindFactory("{name}"));' for name, _ in anim_pairs),
        *(f'assert(FnvNif::FindFactory("{name}")=={fn});' for name, fn in main_pairs),
        '} NiStream__SDMShutdown(); assert(!FnvNif::FindFactory("NiLines")); }',
    ]), headers=('include/NiStream.h',))


if __name__ == '__main__':
    run()
