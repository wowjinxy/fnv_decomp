"""Win32 shader manager startup, dispatch and finish routing (no GPU required)."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_shader_callbacks import ACCUM, DISPATCH, MANAGER, SUBMIT


def run():
    manager, dispatch, submit, accum = map(source, (MANAGER, DISPATCH, SUBMIT, ACCUM))
    start = manager.index('        ClearCallbackTables();')
    install = manager[start:manager.index('        BSBatchPass::currentShader', start)]
    storage = manager[manager.index('FnvShaderCallbacks::Finish DAT_011f9f38,'):
                      manager.index('FnvShaderCallbacks::Register DAT_011f9f3c,')].strip()
    registers = manager[manager.index('FnvShaderCallbacks::Register DAT_011f9f3c,'):].splitlines()[0]
    check('shader_callbacks', '\n'.join([r'''
#include <cassert>
#include <cstddef>
#include <cstring>
#include "fnv_win32_shader_callbacks.h"
#include "fnv_native_pointer_pool.inl"

struct BSShaderManager { static void SetRenderMode(unsigned); };
unsigned DAT_011f91b8;
// Exercise the generated methods on observable fields without constructing a
// renderer or the still-unlinked full accumulator.
struct Skin {
    virtual const void* GetRTTI() const { return nullptr; }
};
struct BSDismemberSkinInstance : Skin {
    static const int ms_kRTTI = 0;
    unsigned char bVisiblePartitions;
    const void* GetRTTI() const override { return &ms_kRTTI; }
};
const int BSDismemberSkinInstance::ms_kRTTI;
struct NiGeometry {
    struct { void* m_aspProps[7]; } m_PropertyState;
    struct { Skin* m_pObject; } m_spSkinInstance;
    void* m_spShader;
};
struct NiRenderer {
    static NiRenderer* ms_pRenderer;
    unsigned pad[3];
    void* m_pkCurrProp;
};
static NiRenderer renderer;
NiRenderer* NiRenderer::ms_pRenderer = &renderer;
struct BSShaderAccumulator {
    int eRenderMode;
    bool camera;
    void ClearCamera() { assert(!renderer.m_pkCurrProp); camera = false; }
    bool RegisterObject(NiGeometry*);
    void FinishAccumulating();
    virtual void FinishAccumulatingPreResolveDepth();
    virtual void FinishAccumulatingPostResolveDepth();
};
struct Ordered : BSShaderAccumulator {
    unsigned order = 0;
    void FinishAccumulatingPreResolveDepth() override { assert(!order); ++order; }
    void FinishAccumulatingPostResolveDepth() override { assert(order == 1); ++order; }
};
static unsigned calls, sequence, empty;
static void* args[5];
bool ProcessCommands(void* a, void* b, void* c, void* d, void* e) {
    ++calls;
    args[0]=a; args[1]=b; args[2]=c; args[3]=d; args[4]=e;
    return false;
}
bool AccumulateRenderPasses(void*,void*,void*,void*,void*) { assert(false); return false; }
bool AddEntriesToAccumulator(void*,void*,void*,void*,void*) { assert(false); return false; }
void Object_DoNothing() { ++empty; }
void RenderAccumulationPasses(void*) { sequence = 12; }
void BSShaderAccumulator_FinishAccumulating_Interface(void*) { sequence = 10; }
void BSShaderAccumulator_FinishAccumulating_WaterDepth(void*) { sequence = 14; }
void fnv_00b65ae0::BSShaderAccumulator_FinishAccumulating_Standard_PreResolveDepth(void*) {
    assert(!sequence); sequence = 1;
}
void fnv_00b65c60::BSShaderAccumulator_FinishAccumulating_Standard_PostResolveDepth(void*) {
    assert(sequence == 1); sequence = 2;
}
''', storage, registers,
        method(manager, '__forceinline void ClearCallbackTables('),
        method(manager, 'void BSShaderManager::SetRenderMode('),
        'void init() {', install, '}',
        method(accum, 'void __cdecl BSShaderAccumulator_FinishAccumulating_Standard('),
        accum[accum.index('struct NodePoolView'):accum.index('struct V42\n')],
        method(submit, 'bool __cdecl ThisCall_Ret1('),
        method(submit, 'void BSShaderAccumulator::FinishAccumulatingPreResolveDepth('),
        method(submit, 'void BSShaderAccumulator::FinishAccumulatingPostResolveDepth('),
        method(submit, 'void BSShaderAccumulator::FinishAccumulating('),
        method(submit, 'bool __cdecl BSShaderAccumulator_RegisterObject_ConstAlpha('),
        submit[submit.index('struct B64440Q\n'):submit.index('// @fnv 0x00b64440')],
        'struct RSPacket { unsigned m_uiFlags2; };',
        submit[submit.index('struct RSResponse\n'):submit.index('\n};', submit.index('struct RSResponse\n')) + 3],
        method(submit, 'bool __cdecl Object_ProcessAndReturnValue_00b64440('),
        method(dispatch, 'bool BSShaderAccumulator::RegisterObject('),
        r'''
int main() {
    for (auto& f : DAT_011f9f40) f = RenderAccumulationPasses;
    for (auto& f : DAT_011f9f80) f = ThisCall_Ret1;
    init();
    using namespace FnvShaderCallbacks;
    Register reg[16]{};
    Finish finish[16]{};
    reg[0]=ProcessCommands; reg[8]=BSShaderAccumulator_RegisterObject_ConstAlpha;
    reg[9]=Object_ProcessAndReturnValue_00b64440; reg[10]=InsertNodeAtHead;
    reg[11]=ThisCall_Ret1; reg[13]=AccumulateRenderPasses; reg[14]=AddEntriesToAccumulator;
    finish[0]=BSShaderAccumulator_FinishAccumulating_Standard;
    finish[10]=BSShaderAccumulator_FinishAccumulating_Interface;
    finish[12]=RenderAccumulationPasses; finish[13]=DAT_011f9f40[13]; assert(finish[13]);
    finish[14]=BSShaderAccumulator_FinishAccumulating_WaterDepth;
    assert(DAT_011f9f3c == reg[0] && DAT_011f9f38 == finish[0]);
    Ordered ordered;
    ordered.FinishAccumulating();
    assert(ordered.order == 2);
    BSShaderAccumulator accumulator{};
    for (unsigned mode=0; mode<16; ++mode) {
        assert(DAT_011f9f80[mode] == reg[mode] && DAT_011f9f40[mode] == finish[mode]);
        sequence = empty = 0;
        accumulator.eRenderMode = mode;
        renderer.m_pkCurrProp = &accumulator;
        accumulator.camera = true;
        accumulator.FinishAccumulatingPreResolveDepth();
        assert(DAT_011f91b8 == mode);
        assert(DAT_011f9f3c == (reg[mode] ? reg[mode] : reg[0]));
        assert(DAT_011f9f38 == (finish[mode] ? finish[mode] : finish[0]));
        assert(empty == (mode == 13));
        assert(sequence == (!mode ? 1 : mode == 13 ? 0 : finish[mode] ? mode : 2));
        assert(accumulator.camera && renderer.m_pkCurrProp);
        accumulator.FinishAccumulatingPostResolveDepth();
        assert(!accumulator.camera && !renderer.m_pkCurrProp);
        if (!mode) assert(sequence == 2);
    }

    BSShaderAccumulator receiver{};
    NiGeometry arg{};
    auto& state = arg.m_PropertyState;
    assert(receiver.RegisterObject(&arg) && !calls);
    RSResponse shader{};
    arg.m_spShader = &shader;
    assert(receiver.RegisterObject(&arg) && !calls);
    RSPacket packet{};
    state.m_aspProps[3] = &packet;
    arg.m_spShader = nullptr;
    assert(receiver.RegisterObject(&arg) && !calls);
    arg.m_spShader = &shader;
    BSDismemberSkinInstance cull{};
    cull.bVisiblePartitions = 0;
    arg.m_spSkinInstance.m_pObject = &cull;
    assert(receiver.RegisterObject(&arg) && !calls);
    cull.bVisiblePartitions = 1;
    receiver.eRenderMode = 12;
    assert(!receiver.RegisterObject(&arg) && calls == 1);
    assert(args[0]==&receiver && args[1]==&arg && args[2]==&state && args[3]==&packet && args[4]==&shader);
    Skin ordinary;
    arg.m_spSkinInstance.m_pObject = &ordinary;
    assert(!receiver.RegisterObject(&arg) && calls == 2);
    arg.m_spSkinInstance.m_pObject = nullptr;
    receiver.eRenderMode = 11;
    assert(receiver.RegisterObject(&arg) && calls == 2);
    receiver.eRenderMode = 8;
    shader.m_iType = 0x16;
    assert(receiver.RegisterObject(&arg) && calls == 2);
    shader.m_iType = 0;
    assert(!receiver.RegisterObject(&arg) && calls == 3);

    B64440Q bound{};
    B64440A2 geom{};
    geom.m_b8 = &bound;
    packet.m_uiFlags2 = 0x40000;
    auto check = [&] { return reg[9](&receiver,&geom,&state,&packet,&shader); };
    bound.m_1c = 49.99f; assert(check() && calls == 3);
    bound.m_1c = 50; assert(!check() && calls == 4);
    packet.m_uiFlags2 = 0; assert(check() && calls == 4);
    packet.m_uiFlags2 = 0x40000; shader.m_iType = 0x16; assert(check() && calls == 4);
    struct Node { Node *next, *prev; void* data; };
    struct List { unsigned pad[3]; Node *first, *last; NodePoolView pool; } list{};
    assert(reg[10](&list,&arg,nullptr,nullptr,nullptr) && !list.pool.m_uiCount);
    assert(reg[10](&list,&arg,nullptr,nullptr,&shader));
    assert(reg[10](&list,&geom,nullptr,nullptr,&shader));
    assert(list.pool.m_uiCount == 2 && list.first->data == &arg && list.last->data == &geom);
    assert(!list.first->prev && list.first->next == list.last && list.last->prev == list.first && !list.last->next);
    list.pool.DeallocateChain(list.first);
}
''']))


if __name__ == '__main__':
    run()
