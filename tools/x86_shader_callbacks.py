"""Recover the two PC shader callback tables without casting function pointers."""
from x86_doors import block, edit

SHADER = 'src/bsshader/'
MANAGER = SHADER + 'bsshadermanager.cpp'
ACCUM = SHADER + 'bsshaderaccumulator.cpp'
SUBMIT = 'src/staging/blk_00b60000_o2.cpp'
DISPATCH = 'src/unmapped/bstpersistentlist.cpp'
HEADER = '#include "fnv_win32_shader_callbacks.h"\n'
PRE = 'BSShaderAccumulator_FinishAccumulating_Standard_PreResolveDepth'
POST = 'BSShaderAccumulator_FinishAccumulating_Standard_PostResolveDepth'


def manager(text, owner):
    storage = '''FnvShaderCallbacks::Finish DAT_011f9f38, DAT_011f9f40[16];
FnvShaderCallbacks::Register DAT_011f9f3c, DAT_011f9f80[16];
'''
    text = edit(text, '''extern void (*DAT_011f9f38)(), (*DAT_011f9f3c)();
extern void (*DAT_011f9f40[16])(), (*DAT_011f9f80[16])();
''', storage if owner else '')
    if not owner:
        return text
    text = block(text, 'void ProcessCommands();\n', 'struct GlobalShaderInit\n', '')
    text = edit(text, 'void Object_DoNothing();\n', '')
    text = edit(text, '        Object_DoNothing();', '        ::Object_DoNothing();')
    text = edit(text, 'reinterpret_cast<void (**)()>(DAT_011f9f80)', 'DAT_011f9f80', 7)
    text = edit(text, 'reinterpret_cast<void (**)()>(DAT_011f9f40)', 'DAT_011f9f40', 5)
    # Mode 13 has an explicit empty finish, NOT the slot-zero fallback.
    return edit(text, 'DAT_011f9f40[13] = Object_DoNothing;',
                'DAT_011f9f40[13] = [](void*) { ::Object_DoNothing(); };')


def dispatch(text):
    # This TU contains only the B63F10 receiver view, not the pooled
    # list cleanup at B63E90 (which is already in BSBatchRenderer).
    if text.count('// @fnv ') != 1 or '// @fnv 0x00b63f10' not in text:
        raise ValueError('Review B63F10 ownership')
    return '''#include "BSShaderAccumulator.h"
#include "NiGeometry.h"
#include "BSDismemberSkinInstance.h"

static_assert(offsetof(BSShaderAccumulator, eRenderMode) == 0x19c);
static_assert(offsetof(NiGeometry, m_PropertyState) == 0x9c);
static_assert(offsetof(NiGeometry, m_PropertyState) + offsetof(NiPropertyState, m_aspProps) + 3 * sizeof(void*) == 0xa8);
static_assert(offsetof(NiGeometry, m_spSkinInstance) == 0xbc && offsetof(NiGeometry, m_spShader) == 0xc0);
static_assert(offsetof(BSDismemberSkinInstance, bVisiblePartitions) == 0x3c);

// @fnv 0x00b63f10
bool BSShaderAccumulator::RegisterObject(NiGeometry* geometry)
{
    auto* skin = geometry->m_spSkinInstance.m_pObject;
    if (skin && skin->GetRTTI() == &BSDismemberSkinInstance::ms_kRTTI &&
        !static_cast<BSDismemberSkinInstance*>(skin)->bVisiblePartitions)
        return true;

    auto* shader = geometry->m_spShader;
    auto& state = geometry->m_PropertyState;
    auto* property = state.m_aspProps[3];
    if (!shader || !property)
        return true;

    auto callback = DAT_011f9f80[eRenderMode];
    if (!callback)
        callback = DAT_011f9f80[0];
    return callback(this, geometry, &state, property, shader);
}
'''


def finish(text, accum):
    for name, ns in ((PRE, 'fnv_00b65ae0'), (POST, 'fnv_00b65c60')):
        text = edit(text, f'void __cdecl {name}(void*);\n', '')
        text = edit(text, '    ' + name + '(', f'    {ns}::{name}(')
        if accum:
            text = view(text, name, 'AccumWIP', 'apAccumulator')
    return text


def view(text, name, cls, local):
    return edit(text, f'{name}({cls}* {local})\n{{',
                f'{name}(void* receiver)\n{{\n    auto* {local} = static_cast<{cls}*>(receiver);')


def accumulator(text):
    text = finish(text, True)
    text = view(text, 'RenderAccumulationPasses', 'AccumWIP2', 'apAccumWIP')
    text = edit(text, 'struct NodePoolView\n', 'struct NodePoolView : NiTPointerAllocator<unsigned>\n')
    text = edit(text, '    void* AddHead();\n};', '''};
static_assert(offsetof(NodePoolView, m_uiCount) == 0 && sizeof(NodePoolView) == 4);''')
    text = edit(text, 'pHead->AddHead()', 'pHead->Allocate()')
    text = edit(text, 'void* arg4, int bInsert)', 'void* arg4, void* shader)')
    text = edit(text, 'if (!bInsert)', 'if (!shader)')
    text = edit(text, 'extern void __fastcall BSShaderAccumulator_RenderTiles(void*);\n', '')
    start = text.index('void __cdecl BSShaderAccumulator_FinishAccumulating_Interface(void* apAccumulator)')
    end = text.index('\n}', start) + 2
    body = text[start:end]
    body = edit(body, 'BSShaderAccumulator_RenderTiles(apAccumulator);',
                'static_cast<fnv_00b64f90::AccumS*>(apAccumulator)->BSShaderAccumulator_RenderTiles();')
    return text[:start] + text[end:] + '\n' + body + '\n'


def submit(text):
    text = finish(text, False)
    # Slots A8/AC follow the inherited A4 Sort. Don't leave the same
    # declarations on the local subclass: that would move both slots.
    text = block(text, '    virtual void PreparePasses();', '    void BSShaderAccumulator_ClearBloodSplatter();', '')
    text = edit(text, '    void BSShaderAccumulator_FinishAccumulating();\n', '')
    text = edit(text, 'void ShaderAccumulatorLocal::BSShaderAccumulator_FinishAccumulating()',
                'void BSShaderAccumulator::FinishAccumulating()')
    text = edit(text, '    PreparePasses();\n    FinishPasses();',
                '    FinishAccumulatingPreResolveDepth();\n    FinishAccumulatingPostResolveDepth();')
    text = edit(text, 'void ShaderAccumulatorLocal::ApplyRenderMode()',
                'void BSShaderAccumulator::FinishAccumulatingPreResolveDepth()')
    text = edit(text, 'void ShaderAccumulatorLocal::BSShaderAccumulator_FinishAccumulatingPostResolveDepth()',
                'void BSShaderAccumulator::FinishAccumulatingPostResolveDepth()')
    text = edit(text, '*(int*)((char*)this + 0x19c)', 'eRenderMode', 2)
    text = edit(text, '*(unsigned int*)((char*)this + 0x19c)', 'eRenderMode', 2)
    text = edit(text, '*(int*)((char*)NiRenderer::ms_pRenderer + 0xc) = 0;',
                'static_assert(offsetof(NiRenderer, m_pkCurrProp) == 0xc);\n'
                '    NiRenderer::ms_pRenderer->m_pkCurrProp = nullptr;')
    text = edit(text, '((NiAccumulator*)this)->ClearCamera();', 'ClearCamera();')
    text = view(text, 'BSShaderAccumulator_FinishAccumulating_WaterDepth', 'AccumWIP', 'apAccumulator')
    text = edit(text, 'extern void(__cdecl* DAT_011f9f40[])(void*);\n', '')
    text = edit(text, 'void __cdecl ProcessCommands(void* a, void* b, void* c, void* d, void* e);\n', '')
    text = edit(text, '    ProcessCommands(apAccumulator, apGeometry, apState, apShaderProp, apShader);',
                '    return ProcessCommands(apAccumulator, apGeometry, apState, apShaderProp, apShader);')
    text = edit(text, 'unsigned char __cdecl ThisCall_Ret1()',
                'bool __cdecl ThisCall_Ret1(void*, void*, void*, void*, void*)')
    text = edit(text, 'AddEntriesToAccumulator(B644B0Shape* pkShape, void* pvKey, int iUnused, B644B0Owner* pkOwner)\n{',
                '''AddEntriesToAccumulator(void* accumulator, void* pvKey, void*, void* property, void*)
{
    auto* pkShape = static_cast<B644B0Shape*>(accumulator);
    auto* pkOwner = static_cast<B644B0Owner*>(property);''')
    text = edit(text, 'AccumulateRenderPasses(BSShaderAccumulator* pkAccum, int iArg, int iUnused, BB63F90Geometry* pkGeometry)\n\n{',
                '''AccumulateRenderPasses(void* accumulator, void* iArg, void*, void* property, void*)
{
    auto* pkAccum = static_cast<BSShaderAccumulator*>(accumulator);
    auto* pkGeometry = static_cast<BB63F90Geometry*>(property);''')
    text = edit(text, 'ProcessCommands(RSSettings* pSettings, void* pRef, void* pUnused, RSPacket* pPacket, RSResponse* pResponse)\n{',
                '''ProcessCommands(void* accumulator, void* pRef, void* pUnused, void* property, void* shader)
{
    auto* pSettings = static_cast<RSSettings*>(accumulator);
    auto* pPacket = static_cast<RSPacket*>(property);
    auto* pResponse = static_cast<RSResponse*>(shader);''')
    text = edit(text, 'Object_ProcessAndReturnValue_00b64440(RSSettings* apSettings, B64440A2* a2, void* a3, RSPacket* apPacket, RSResponse* apResponse)\n{',
                '''Object_ProcessAndReturnValue_00b64440(void* apSettings, void* geometry, void* a3, void* property, void* shader)
{
    auto* a2 = static_cast<B64440A2*>(geometry);
    auto* apPacket = static_cast<RSPacket*>(property);
    auto* apResponse = static_cast<RSResponse*>(shader);''')
    text = edit(text, 'extern unsigned char DAT_011f91d8;\n', '')
    text = edit(text, 'CreateRenderPasses(int iArg, unsigned int uiFlags, unsigned int* puiCount, void* pvCamera,',
                'CreateRenderPasses(void* arg, unsigned int uiFlags, unsigned int* puiCount, int mode,')
    text = edit(text, 'static __forceinline void* BatchCamera(', 'static __forceinline int BatchRenderMode(')
    text = edit(text, 'return *(void* const*)&accumulator->eRenderMode;', 'return accumulator->eRenderMode;')
    text = edit(text, 'BatchCamera(pkAccum)', 'BatchRenderMode(pkAccum)')
    text = edit(text, 'void* m_pData;\n};\nstruct RSThreadData', 'int mode;\n};\nstruct RSThreadData')
    text = edit(text, 'pSettings->m_pData', 'pSettings->mode')
    text = edit(text, 'GetCommands(void* pRef, void* pGlobalForm, unsigned int* puiCount, void* pData,',
                'GetCommands(void* pRef, unsigned mask, unsigned int* puiCount, int mode,')
    for cast in ('*(unsigned int*)&', '*(void**)&'):
        text = edit(text, cast + 'DAT_011f91d8', 'static_cast<unsigned>(DAT_011f91d8)')
    return '#include "fnv_win32_render_passes.h"\n' + text


def shader_callbacks(text, relative):
    if relative in (MANAGER, SHADER + 'bsshadermanager_nogf_variant.cpp',
                    SHADER + 'bsshadermanager_od_variant.cpp'):
        return HEADER + manager(text, relative == MANAGER)
    transform = {ACCUM: accumulator, SUBMIT: submit, DISPATCH: dispatch}.get(relative)
    return HEADER + transform(text) if transform else text
