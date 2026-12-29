"""Exercise production render-pass tree lifetime and request transfer without a viewer."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_pass_tree import ACCUM, MAIN, CONSOLE, OWNER


def run():
    accum, main, console = map(source, (ACCUM, MAIN, CONSOLE))
    assert OWNER in accum
    start = main.index('if (FnvPassTree::requested)')
    request = main[start:main.index('\n    }', start)+6]
    start = main.index('if (FnvPassTree::tree.node)')
    consume = main[start:main.index('\n    }', start)+6]
    start = accum.index('void __cdecl BSShaderAccumulator_FinishAccumulating_Standard_PreResolveDepth(void* receiver)')
    standard = accum[start:accum.index('        if (*(bool*)(raw + 0x164))', start)]
    start = accum.index('void __cdecl RenderAccumulationPasses(void* receiver)')
    first = accum[start:accum.index('    *(int*)((char*)apAccumWIP + 0x18)', start)]
    check('pass_tree', '\n'.join([r'''
#include <cassert>
#include "fnv_win32_pass_tree.h"
static unsigned creates, opens, increments, decrements;
class NiRefObject {
public:
    int refs=0;
    void IncRefCount() {
        assert(static_cast<void*>(FnvPassTree::tree.node) == this && !refs);
        ++refs; ++increments;
    }
    void DecRefCount() {
        assert(static_cast<void*>(FnvPassTree::tree.node) == this && refs == 1);
        --refs; ++decrements;
    }
};
class NiNode : public NiRefObject {};
static NiNode nodes[3];
NiNode* BSShaderAccumulator_CreateRenderPassTree() {
    assert(FnvPassTree::armed);
    return &nodes[creates++];
}
struct AccumWIP {
    unsigned prefix[2], m_pkCamera, rest[(0x19c-12)/4];
    int mode;
    void RenderBatches(unsigned,unsigned,bool,int) {}
    void ClearActivePasses() {}
    void SetShaderPassEnabled(int,bool) {}
};
''', OWNER,
        method(console, 'bool Cmd_ShowRenderPasses_Execute('),
        'void BeginFrame() {', request, '}',
        standard, '    }\n}', first, '}',
        r'''
struct TESForm { unsigned GetFormID() { return 5; } };
struct MainOffset08View { unsigned GetFlags() { return 6; } };
struct FUN_004d61b0 {
    FUN_004d61b0(unsigned, unsigned, unsigned ptr, const char*, unsigned, unsigned, int w, int h) {
        assert(ptr == reinterpret_cast<unsigned>(FnvPassTree::tree.node));
        assert(FnvPassTree::tree.node->refs == 1 && w == 800 && h == 600);
        ++opens;
    }
};
struct Draw : TESForm, MainOffset08View {
    void EndFrame() {
''', consume, r'''
    }
};
int main() {
    using namespace FnvPassTree;
    Draw d;
    AccumWIP a{};
    BeginFrame(); d.EndFrame();
    assert(!tree.node && !creates && !opens && !armed);
    assert(Cmd_ShowRenderPasses_Execute() && Cmd_ShowRenderPasses_Execute());
    assert(requested && !armed);
    BeginFrame(); BeginFrame();
    assert(armed && !requested);
    RenderAccumulationPasses(&a);
    a.m_pkCamera=1;
    for (int mode=7;mode<=8;mode++) {
        a.mode=mode;
        BSShaderAccumulator_FinishAccumulating_Standard_PreResolveDepth(&a);
    }
    assert(armed && !creates);
    a.mode=0;
    BSShaderAccumulator_FinishAccumulating_Standard_PreResolveDepth(&a);
    RenderAccumulationPasses(&a);
    assert(!armed && creates==1 && tree.node==nodes);
    tree.Assign(nodes);
    assert(increments==1 && !decrements);
    Cmd_ShowRenderPasses_Execute();
    BeginFrame();
    RenderAccumulationPasses(&a);
    assert(!armed && creates==2 && tree.node==nodes+1 && !nodes[0].refs);
    assert(decrements==1 && increments==2);
    d.EndFrame(); d.EndFrame();
    assert(!tree.node && opens==1 && decrements==2 && !nodes[1].refs);
    // Leave an owned node for the real process-exit destructor.
    tree.Assign(nodes+2);
}
''']))


if __name__ == '__main__':
    run()
