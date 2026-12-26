"""Win32 D2D890 tree traversal, shape access and key ordering."""
from x64_hk_flip_input import TREE_AGENT
from x64_hk_transformed import PROCESS

QUERY = TREE_AGENT[:-4] + '_rtm_variant.cpp'
PAIR = 'src/havok/physics/collide/agent3/collectioncollection3/hkpcollectioncollectionagent3_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp'
GROUP = 'src/havok/physics/collide/filter/group/hkpgroupfilter.cpp'
SAVED = 'src/havok/physics/utilities/dynamics/savecontactpoints/hkpsavecontactpointsutil.cpp'
TREE_HEADER = '#include "fnv_win32_hk_bvtree.h"\n'
PROCESS_HEADER = '#include "fnv_win32_hk_bvprocess.h"\n'
LABELS = '#include "fnv_win32_hk_tree_labels.h"\n'
STREAM = 'src/havok/physics/collide/agent/compoundagent/bvtreestream/hkpbvtreestreamagent_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp'
MANAGER = 'src/havok/physics/dynamics/world/util/aabbtree/hkpaabbtreeworldmanager.cpp'
STAGE = 'src/staging/blk_00d80000_o2.cpp'


def port_bv_tree(s, path):
    def change(old, new=''):
        nonlocal s
        if s.count(old) != 1:
            raise ValueError(f'{path}: recheck {old}')
        s = s.replace(old, new)

    def span(start, end, new=''):
        pos = s.index(start)
        change(s[pos:s.index(end, pos)], new)

    if path == STREAM:
        change('extern "C" const char str_010ce7d4[];')
        change('str_010ce7d4', 'FnvHkTreeLabels::narrow')
        return LABELS + s
    if path in (STAGE, MANAGER):
        if path == MANAGER:
            change(', str_01076f38[];', ';')
            change('extern const char str_01076f38[];')
        else:
            change('extern "C" char str_01076f38[];')
        if s.count('str_01076f38') != (3 if path == MANAGER else 1):
            raise ValueError(path)
        return LABELS + s.replace('str_01076f38', 'FnvHkTreeLabels::endList')
    if path == SAVED:
        change('void __fastcall hkBvTreeAgent3_process(void*, int, void*, int);')
        return PROCESS_HEADER + s
    if path == PROCESS:
        return PROCESS_HEADER + s
    if path == PAIR:
        change('struct __declspec(align(16)) hkpShapeBuffer { char m_data[HK_SHAPE_BUFFER_SIZE]; };')
        for result in ('Container', 'Collection'):
            change(f'const hkpShape{result}*__cdecl Get{result}FromBody(const hkpCdBody*body,hkpShapeBuffer&buffer);')
        return TREE_HEADER + s
    if path == GROUP:
        change('typedef __declspec(align(16)) unsigned int ShapeCollectionScratchBuffer[128];')
        change('const hkpShapeContainer* __cdecl Hkpbvtreeagent3_ForwardCall_00d2d4b0(const hkpCdBody* pkBody, ShapeCollectionScratchBuffer& kBuffer) throw();')
        change('ShapeCollectionScratchBuffer kBuffer;', 'hkpShapeBuffer kBuffer;')
        change('Hkpbvtreeagent3_ForwardCall_00d2d4b0(pkParent, kBuffer)', 'hkBvTreeAgent3::GetContainerFromBody(pkParent, kBuffer)')
        return TREE_HEADER + s
    if path not in (QUERY, TREE_AGENT):
        return s
    change('void __fastcall hkBvTreeAgent3_process(void* input, int, void*, int);')
    for address, label in [('010ce7ec', 'tree'), ('010ce7e0', 'query'), ('010ce7d4', 'narrow'), ('01076f38', 'endList')]:
        change(f'extern "C" const char str_{address}[];')
        if path == TREE_AGENT:
            change('str_' + address, 'FnvHkTreeLabels::' + label)
    if path == QUERY:
        span('// Exe 0x00d2da70: unit-local', 'struct ValueSource')
        span('void __cdecl Object_ForwardCall_00d2d460(int a, int b, int c)', 'extern "C" void _ReadWriteBarrier')
        span('char** hkMemoryRouter_getInstance();', '__declspec(noinline) void hkBvTreeAgent3_process_UpdateState')
        span('const hkpShapeContainer* __cdecl GetContainerFromBody', '\n}')
        span('namespace AlgorithmUtilities {', '// @fnv 0x00d2d4f0')
        change('extern __declspec(align(16)) const hkUint32 DAT_010c44d0[4];',
               'alignas(16) static const hkUint32 DAT_010c44d0[4] = {0x80000000u, 0x80000000u, 0x80000000u, 0x80000000u};')
        change('AlgorithmUtilities::quickSort(hitListOut, numHits);\n    hitListOut[numHits] = 0xffffffff;\n    return numHits;',
               'return finishTreeHits(hitListOut, numHits);')
        return TREE_HEADER + PROCESS_HEADER + s

    span('// Exe 0x00d2d4b0: unit-local', '// Partitions pArr', '''// @fnv 0x00d2d4b0
const hkpShapeContainer* __cdecl hkBvTreeAgent3::GetContainerFromBody(const hkpCdBody* body, hkpShapeBuffer&)
{
    static_assert(offsetof(hkpCdBody, m_shape) == 0);
    return body->m_shape->GetShapeContainer();
}

''')
    change('void* __cdecl GetSpawnedObjectPointer(void** holder)\n{\n    SpawnedObject* obj = (SpawnedObject*)*holder;',
           '''const hkpShapeCollection* __cdecl hkBvTreeAgent3::GetCollectionFromBody(const hkpCdBody* body, hkpShapeBuffer&)
{
    static_assert(offsetof(SpawnedObject, m_kind) == 12 && offsetof(SpawnedObject, m_flag) == 16);
    static_assert(offsetof(SpawnedObject, m_ptr18) == 24 && offsetof(SpawnedObject, m_ptr34) == 52);
    const auto* obj = reinterpret_cast<const SpawnedObject*>(body->m_shape);''')
    for field in ('m_ptr18', 'm_ptr34'):
        change(f'return obj->{field};', f'return static_cast<const hkpShapeCollection*>(obj->{field});')
    span('struct S00d2d890_Hits\n', 'struct S00d2d890_Rec3')
    span('char** hkMemoryRouter_getInstance();', '// Takes 0x4000')
    span('    char** arena = hkMemoryRouter_getInstance();', '    S00d2d890_Local loc;', '''    static_assert(offsetof(hkMemoryRouter, m_stack) == 0 && offsetof(hkStackMemory, m_next) == 0);
    auto& stack = hkMemoryRouter::getInstance().stack();
    auto* mark = static_cast<unsigned*>(stack.m_next.val());
    stack.m_next = mark + 0x1000;
''')
    span('    S00d2d890_Hits hits;', '    t = (S00d2d890_Buf*)', '''    const auto* bodyA = *reinterpret_cast<const hkpCdBody* const*>(input);
    const auto* bodyB = *reinterpret_cast<const hkpCdBody* const*>(input + 4);
    const auto* context = *reinterpret_cast<const GskAgentInput* const*>(input + 12);
    int numHits = hkBvTreeAgent3_calcAabbAndQueryTree(*bodyA, *bodyB,
        reinterpret_cast<const hkTransform&>(loc), *reinterpret_cast<const hkVector4*>(input + 0x70),
        *context, nullptr, mark, 0x1000);
    hkpShapeBuffer scratch;
    const auto* container = hkBvTreeAgent3::GetContainerFromBody(
        *reinterpret_cast<const hkpCdBody* const*>(input + 4), scratch);
''')
    span('    char* cond = numHits', '    t = (S00d2d890_Buf*)', '''    fnv_00da4aa0::hkAgent1nMachine_Process(*reinterpret_cast<AgentSectorPointerArray*>(agentData),
        *reinterpret_cast<const fnv_00da4aa0::Q14*>(input), container, numHits < 0 ? nullptr : mark,
        *reinterpret_cast<fnv_00da4aa0::Q6*>(output));
''')
    change('*hkMemoryRouter_getInstance() = mark;', 'hkMemoryRouter::getInstance().stack().m_next = mark;')
    return TREE_HEADER + PROCESS_HEADER + LABELS + '''#include "hkMemoryRouter.h"
#include "hkpCdBody.h"
#include "hkpShape.h"
namespace FnvHkTreeLabels {
const char tree[] = "LtBvTree3", query[] = "StQueryTree", narrow[] = "StNarrow", endList[] = "lt";
}
''' + s
