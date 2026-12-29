"""PC 452490: bracket both tree passes and optional purge with the palette lock."""
from test_x86_actor_stop import source, method
from test_x86_atomic_exchange import lock_support
from test_x86_pair_map import check
from x86_atomic_exchange import OWNER, EXTRA
from x86_texture_purge import WORLD, LOCK, RENDERER


def run():
    world, lock, renderer = map(source, (WORLD, LOCK, RENDERER))
    script = source('src/fallout_shared/tesscriptfunctions.cpp')
    assert 'offsetof(TES, bAllowUnusedPurge) == 0xb5' in lock
    assert 'namespace fnv_00452490' not in world
    check('texture_activity', '\n'.join([
        lock_support(source(OWNER), source(EXTRA)),
        SETUP,
        'namespace fnv_005d4a40 {',
        method(script[script.index('// @fnv 0x005d4a40'):], 'char Cmd_Default_Execute()'),
        '}',
        method(renderer, 'bool Renderer::CanRender()'),
        method(lock, 'void LockSpinLock()'),
        method(lock, 'void __cdecl BSTexturePalette_Unlock()'),
        method(lock, 'bool TES::GetAllowUnusedPurge()'),
        method(world, 'void TES::SetTESActive('),
        TEST,
    ]))


SETUP = r'''
RecursiveSpinLock g_spinLock;
bool DAT_011c70e9;
struct Renderer { static bool CanRender(); };
struct TES {
    unsigned char pad[0xb5];
    bool bAllowUnusedPurge;
    bool GetAllowUnusedPurge();
    void SetTESActive(bool);
};
unsigned events, depth;
void record(unsigned digit) {
    assert(g_spinLock.m_uiOwningThreadID == GetCurrentThreadId());
    assert(g_spinLock.m_uiRecursionCount == depth + 1);
    events = events * 10 + digit;
}
void BSTreeManager_ClearModelCache(bool managerOnly) {
    assert(managerOnly);
    record(1);
}
void BSTexturePalette_PurgeUnusedTextures() {
    record(2);
    g_spinLock.Lock(nullptr);
    assert(g_spinLock.m_uiRecursionCount == depth + 2);
    g_spinLock.Unlock();
}
'''

TEST = r'''
int main() {
    TES tes{};
    tes.pad[0xb4] = 1;
    for (unsigned i = 0; i < 16; ++i) {
        events = 0;
        depth = i >> 3;
        if (depth)
            g_spinLock.Lock(nullptr);
        DAT_011c70e9 = (i & 4) != 0;
        tes.bAllowUnusedPurge = (i & 2) != 0;
        tes.SetTESActive((i & 1) != 0);
        assert(events == ((i & 3) ? 121u : 11u));
        assert(g_spinLock.m_uiRecursionCount == depth);
        if (depth)
            g_spinLock.Unlock();
        assert(!g_spinLock.m_uiOwningThreadID && !g_spinLock.m_uiRecursionCount);
    }
}
'''


if __name__ == '__main__':
    run()
