"""Win32 renderer ownership at startup and in the world draw path."""
from build_x64 import ROOT
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_accumulator import MAIN


def run():
    main = source(MAIN)
    assert main.count('::FnvAccumulator::SetRendererAccumulator(') == 2
    assert 'NiTexturingProperty_Map_SetTexture' not in main
    header = (ROOT / 'tools/x64/fnv_win32_renderer_accumulator.h').read_text()
    check('renderer_accumulator', r'''
#include <cassert>
#include <cstddef>
struct NiRefObject {
    unsigned refs = 0;
    void IncRefCount();
    void DecRefCount();
};
struct NiObject : NiRefObject {};
struct NiRenderer {
    unsigned guard[2] = {123, 321};
    NiObject* m_spAccum = nullptr;
    unsigned tail = 444;
    static NiRenderer* ms_pRenderer;
};
NiRenderer first, other, *NiRenderer::ms_pRenderer = &first;
unsigned operations;
void NiRefObject::IncRefCount() {
    assert(first.m_spAccum == this);
    ++operations;
    ++refs;
}
void NiRefObject::DecRefCount() {
    assert(first.m_spAccum == this && refs);
    ++operations;
    if (!--refs)
        NiRenderer::ms_pRenderer = &other; // reentrant release must not redirect the store
}
''' + method(header, 'inline void SetRendererAccumulator') + r'''
int main() {
    NiObject a, b;
    b.refs = 1; // already held by the manager
    SetRendererAccumulator(nullptr);
    SetRendererAccumulator(&a);
    SetRendererAccumulator(&a);
    assert(operations == 1 && a.refs == 1);
    SetRendererAccumulator(&b);
    assert(operations == 3 && !a.refs && b.refs == 2);
    assert(first.m_spAccum == &b && !other.m_spAccum);
    NiRenderer::ms_pRenderer = &first;
    SetRendererAccumulator(nullptr);
    SetRendererAccumulator(nullptr);
    assert(operations == 4 && b.refs == 1 && !first.m_spAccum);
    assert(first.guard[0] == 123 && first.guard[1] == 321 && first.tail == 444);
}
''')


if __name__ == '__main__':
    run()
