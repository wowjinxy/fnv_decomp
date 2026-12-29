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
struct ShaderAccumulatorLocal {
    unsigned pad[0x19c / 4], eRenderMode;
    void ApplyRenderMode();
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
        method(submit, 'void ShaderAccumulatorLocal::ApplyRenderMode('),
        method(submit, 'bool __cdecl BSShaderAccumulator_RegisterObject_ConstAlpha('),
        submit[submit.index('struct B64440Q\n'):submit.index('// @fnv 0x00b64440')],
        'struct RSPacket { unsigned m_uiFlags2; };',
        submit[submit.index('struct RSResponse\n'):submit.index('\n};', submit.index('struct RSResponse\n')) + 3],
        method(submit, 'bool __cdecl Object_ProcessAndReturnValue_00b64440('),
        dispatch[dispatch.index('struct FUN_00b63f10_Kind\n'):],
        r'''
FUN_00b63f10_Kind g_011f49d8;
void FUN_00b63f10_Target::vf00() {}
void FUN_00b63f10_Target::vf04() {}
const void* FUN_00b63f10_Target::GetKind() { return &g_011f49d8; }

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
    ShaderAccumulatorLocal accumulator{};
    for (unsigned mode=0; mode<16; ++mode) {
        assert(DAT_011f9f80[mode] == reg[mode] && DAT_011f9f40[mode] == finish[mode]);
        sequence = empty = 0;
        accumulator.eRenderMode = mode;
        accumulator.ApplyRenderMode();
        assert(DAT_011f91b8 == mode);
        assert(DAT_011f9f3c == (reg[mode] ? reg[mode] : reg[0]));
        assert(DAT_011f9f38 == (finish[mode] ? finish[mode] : finish[0]));
        assert(empty == (mode == 13));
        assert(sequence == (!mode ? 1 : mode == 13 ? 0 : finish[mode] ? mode : 2));
    }

    FUN_00b63f10_CH receiver{};
    FUN_00b63f10_Arg arg{};
    auto& state = arg.m_9c;
    assert(receiver.DispatchHandler(&arg) && !calls);
    RSResponse shader{};
    state.m_24 = &shader;
    assert(receiver.DispatchHandler(&arg) && !calls);
    RSPacket packet{};
    state.m_0c = &packet;
    state.m_24 = nullptr;
    assert(receiver.DispatchHandler(&arg) && !calls);
    state.m_24 = &shader;
    FUN_00b63f10_Target cull{};
    cull.m_3c = 0;
    state.m_20 = &cull;
    assert(receiver.DispatchHandler(&arg) && !calls);
    cull.m_3c = 1;
    receiver.m_19c = 12;
    assert(!receiver.DispatchHandler(&arg) && calls == 1);
    assert(args[0]==&receiver && args[1]==&arg && args[2]==&state && args[3]==&packet && args[4]==&shader);
    receiver.m_19c = 11;
    assert(receiver.DispatchHandler(&arg) && calls == 1);
    receiver.m_19c = 8;
    shader.m_iType = 0x16;
    assert(receiver.DispatchHandler(&arg) && calls == 1);
    shader.m_iType = 0;
    assert(!receiver.DispatchHandler(&arg) && calls == 2);

    B64440Q bound{};
    B64440A2 geom{};
    geom.m_b8 = &bound;
    packet.m_uiFlags2 = 0x40000;
    auto check = [&] { return reg[9](&receiver,&geom,&state,&packet,&shader); };
    bound.m_1c = 49.99f; assert(check() && calls == 2);
    bound.m_1c = 50; assert(!check() && calls == 3);
    packet.m_uiFlags2 = 0; assert(check() && calls == 3);
    packet.m_uiFlags2 = 0x40000; shader.m_iType = 0x16; assert(check() && calls == 3);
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
