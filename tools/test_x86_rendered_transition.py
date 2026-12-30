"""Exercise the Win32 rendered-menu setter and its real FIFO, lock and pointer pool."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_vector_checks import release_image
from test_x86_actor_stop import method, source
from x86_rendered_transition import MENU, TERRAIN


def run():
    cl, env = find_msvc('x86')
    getter = method(source(MENU), 'bool FORenderedMenu::GetInitialized()')
    terrain = source(TERRAIN)
    check = method(terrain, 'unsigned char __thiscall FUN_006fea10_Class::BGSTerrainNode_CheckMeshSolid(bool abCheckIfLoadedOnly)')
    chunk = terrain[terrain.index('struct TerrainChunkStatus\n'):terrain.index('// @fnv 0x006fea10')]
    with TemporaryDirectory(prefix='fnv-rendered-') as tmp:
        cpp = Path(tmp) / 'rendered.cpp'
        cpp.write_text(r'''
#include <cassert>
#include <cstring>
#include <thread>
#include "fnv_native_pointer_pool.inl"
#include "fnv_win32_rendered_queue.h"
FnvWin32CriticalSection g_011d8c18;
FnvRenderedMenuQueue g_011d8b2c;
struct Tile { void Set(int, int); };
struct FORenderedMenu {
    virtual ~FORenderedMenu();
    unsigned char pad[0x14]{};
    Tile* pMenuTile = nullptr;
    unsigned char more[12]{};
    bool bInitialized = false;
    int id;
    FORenderedMenu* enqueue = nullptr;
    explicit FORenderedMenu(int id) : id(id) {}
    bool GetInitialized();
    void OnMenuOpen();
    void v12();
    void v13();
    void SetScreenTexture(int);
};
struct FOPipboyManager : FORenderedMenu { FOPipboyManager() : FORenderedMenu(8) {} };
struct InterfaceManager {
    unsigned char pad[0x168]{};
    bool byte168 = false;
    unsigned char guard[3]{11, 13, 15};
    FORenderedMenu* pRenderedMenu = nullptr;
    unsigned sentinel = 0xaabbccdd;
    FOPipboyManager* pPipboyManager = nullptr;
    void SetCurrentRenderedMenu(FORenderedMenu*);
} manager;
#include "fnv_win32_rendered_queue.inl"
#include "fnv_win32_rendered_transition.inl"
''' + getter + '\n' + chunk + check + r'''
bool fallback;
unsigned char FUN_006fea10_Class::BGSTerrainNode_CheckMeshSolidUnderMe(bool loaded)
{
    fallback = true;
    return loaded ? 2 : 3;
}
int destroyed, order, opens, starts, resets, closes, writes;
FORenderedMenu* replaceOnReset;
FORenderedMenu* replaceOnClose;
auto& fifo = g_011d8b2c;
FORenderedMenu::~FORenderedMenu()
{
    if (id == 8) return; // stack-owned Pip-Boy
    assert(fifo.m_pkHead ? !fifo.m_pkHead->m_pkPrev : !fifo.m_pkTail);
    assert(!fifo.m_pkHead || fifo.m_pkHead->m_element != this);
    bool acquired = false;
    std::thread other([&] {
        acquired = g_011d8c18.TryLock();
        if (acquired) g_011d8c18.Unlock();
    });
    other.join();
    assert(!acquired);
    ++destroyed;
    order = order * 10 + id;
    if (enqueue)
        QueueRenderedMenuDelete(enqueue); // recursive critical section
}
void FORenderedMenu::OnMenuOpen()
{
    assert(!bInitialized && !manager.byte168 && !manager.pRenderedMenu);
    bInitialized = true;
    ++opens;
}
void FORenderedMenu::v12()
{
    assert(bInitialized && !manager.byte168 && !manager.pRenderedMenu);
    ++starts;
}
void Tile::Set(int trait, int value)
{
    assert(trait == 0xfa3 && !value && manager.byte168 && !manager.pRenderedMenu);
    ++writes;
}
void FORenderedMenu::SetScreenTexture(int texture)
{
    assert(!texture && manager.byte168 && manager.pRenderedMenu == this && resets == closes);
    ++resets;
    if (replaceOnReset) manager.pRenderedMenu = replaceOnReset;
}
void FORenderedMenu::v13()
{
    assert(manager.byte168 && manager.pRenderedMenu == this && resets == closes + 1);
    ++closes;
    if (replaceOnClose) manager.pRenderedMenu = replaceOnClose;
}
int main()
{
    TerrainChunkStatus chunk{};
    FUN_006fea10_Class node{};
    assert(node.BGSTerrainNode_CheckMeshSolid(false) == 3);
    node.chunk = &chunk;
    assert(node.BGSTerrainNode_CheckMeshSolid(true) == 2);
    fallback = false;
    chunk.flag28 = 1;
    assert(node.BGSTerrainNode_CheckMeshSolid(false) == 1 && !fallback);
    chunk.flag29 = 1;
    chunk.flag28 = 0;
    assert(node.BGSTerrainNode_CheckMeshSolid(true) == 1 && !fallback);

    FOPipboyManager pipboy;
    manager.pPipboyManager = &pipboy;
    manager.SetCurrentRenderedMenu(nullptr);
    Tile tile;
    pipboy.pMenuTile = &tile;
    for (int i=0; i<2; ++i) {
        manager.SetCurrentRenderedMenu(&pipboy);
        assert(manager.pRenderedMenu == &pipboy && manager.byte168);
        manager.SetCurrentRenderedMenu(nullptr);
        assert(!manager.pRenderedMenu && !manager.byte168 && !fifo.m_pkHead);
    }
    assert(opens == 1 && starts == 2 && writes == 2 && resets == 2 && closes == 2);
    auto* first = new FORenderedMenu(1);
    first->enqueue = new FORenderedMenu(3);
    manager.SetCurrentRenderedMenu(first);
    manager.SetCurrentRenderedMenu(nullptr);
    assert(!destroyed && fifo.m_pkHead->m_element == first && fifo.m_pkTail == fifo.m_pkHead);
    QueueRenderedMenuDelete(nullptr);
    auto* second = new FORenderedMenu(2);
    manager.SetCurrentRenderedMenu(&pipboy);
    replaceOnReset = second;
    replaceOnClose = &pipboy;
    manager.SetCurrentRenderedMenu(nullptr);
    assert(fifo.m_kItemCount.m_uiCount == 2);
    QueueRenderedMenuDelete(second);
    assert(fifo.m_pkTail->m_element == second && !fifo.m_pkTail->m_pkNext);
    assert(fifo.m_pkTail->m_pkPrev == fifo.m_pkHead->m_pkNext);
    ClearRenderedMenuDeleteList();
    ClearRenderedMenuDeleteList();
    assert(order == 123 && destroyed == 3);
    assert(!fifo.m_pkHead && !fifo.m_pkTail && !fifo.m_kItemCount.m_uiCount);
    assert(manager.sentinel == 0xaabbccdd && manager.pPipboyManager == &pipboy);
    assert(manager.guard[0] == 11 && manager.guard[1] == 13 && manager.guard[2] == 15);
    void* recycled;
    {
        FnvRenderedMenuQueue late;
        late.Push(&pipboy);
        recycled = late.m_pkHead;
    }
    assert(FormPointerPool().free == recycled && destroyed == 3);
    void* payload;
    std::memcpy(&payload, static_cast<char*>(recycled) + 8, sizeof(payload));
    assert(!payload);
}
''', encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(ROOT / 'tools/x64'), '/I' + str(ROOT / 'include'), str(cpp),
                            '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=tmp, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise RuntimeError('Expected a Win32 rendered menu test')
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: rendered menu order, lock, FIFO, CRT and terrain flags passed')


if __name__ == '__main__':
    run()
