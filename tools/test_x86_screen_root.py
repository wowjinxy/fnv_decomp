"""PC screen ownership: CRT slot, repeated initialization and release before shutdown."""
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_screen_geometry import STARTUP, GLOBALS, GLOBAL_HEADER


def run():
    main = source(STARTUP)
    shutdown = source('tools/x64/fnv_native_main.inl')
    slot = 'NiPointer<NiScreenElements> g_011dec94(0);'
    assert source(GLOBALS).count(slot) == 1
    assert 'extern NiPointer<NiScreenElements> g_011dec94;' in source(GLOBAL_HEADER)
    assert 'DAT_011dec94' not in main
    begin = main.index('    if (!g_011dec94.m_pObject)')
    end = main.index('        ::FnvScreen::Insert(', begin)
    assert main.count('g_011dec94.m_pObject->NiAVObject::NiAVObject_AttachProperty(') == 2
    clear = '    g_011dec94 = nullptr;'
    assert shutdown.index('MainTarget::MenuBackground, nullptr);') < shutdown.index(clear) < shutdown.index('    ::DestroyMessageHandler();')
    # Isolate the root's ownership; test_x86_screen_insert runs the actual data constructors.
    check('screen_root', '\n'.join([r'''
#include <cassert>
#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiPointer.h"
int made, dropped;
struct NiScreenElementsData {
    NiScreenElementsData(bool n, bool c, unsigned short sets, int p, int pg, int v, int vg, int t, int tg) {
        assert(!n && !c && sets==1 && p==1 && pg==1 && v==4 && vg==1 && t==2 && tg==1);
    }
};
class NiScreenElements {
public:
    NiScreenElementsData* data;
    int refs = 0;
    explicit NiScreenElements(NiScreenElementsData* d) : data(d) { ++made; }
    void IncRefCount() { ++refs; }
    void DecRefCount();
};
''', slot, r'''
void NiScreenElements::DecRefCount() {
    assert(refs > 0);
    if (!--refs) {
        ++dropped;
        delete data;
        delete this;
    }
}
void start() {
''', main[begin:end], 'assert(g_011dec94.m_pObject->refs == 1); } }',
        'void stop() {', clear, '}', r'''
int main() {
    assert(!g_011dec94.m_pObject);
    start();
    auto* first = g_011dec94.m_pObject;
    start();
    assert(first == g_011dec94.m_pObject && made == 1);
    NiPointer<NiScreenElements> external(first);
    stop();
    stop();
    assert(!g_011dec94.m_pObject && !dropped && first->refs == 1);
    start();
    assert(made == 2 && first != g_011dec94.m_pObject);
    stop();
    assert(dropped == 1 && !g_011dec94.m_pObject);
    external = nullptr;
    assert(dropped == 2);
}
''']), headers=('include/NiPointer.h',))


if __name__ == '__main__':
    run()
