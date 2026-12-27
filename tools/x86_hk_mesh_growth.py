"""Use the native Win32 hkArrayUtil providers for verified mesh/shape calls."""
from x64_hk_tracer import ARRAY
from x64_hk_sweep import RADIX32
from x86_hk_geometry_arrays import MESH, port_geometry_arrays
from x86_doors import block, edit

WELD = ARRAY[:-4] + '_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp'
CAPSULE = 'src/havok/common/geometryutilities/misc/hkgeometryutils_gs_nogs_variant_rtm_variant.cpp'

PHYSICS = 'src/havok/physics/'
# Exact Win32 units and first arguments for the allocator-reference overload.
# Repetitions are significant. Pointer and integer overloads in the same
# translation units must not silently bind to the reference implementation.
TYPED_RESERVE = {
    'src/havok/animation/animation/animation/splinecompressed/hkasplinecompressedanimationctor_gs_ehsc_nogs_noehsc_variant.cpp': 'alloc',
    'src/havok/common/scenedata/mesh/hkxvertexbuffer.cpp': 'alloc',
    'src/havok/common/serialize/packfile/hkpackfiledata.cpp': 'kAlloc',
    'src/havok/common/serialize/tagfile/binary/hkbinarytagfilereader.cpp': 'kAlloc',
    'src/havok/common/serialize/tagfile/binary/hkbinarytagfilewriter.cpp': 'alloc heap',
    'src/havok/common/serialize/version/hkversionpatchmanager.cpp': 'kAlloc',
    'src/havok/common/visualize/process/hkinspectprocess_ehsc_noehsc_variant.cpp': 'heap',
    'src/havok/common/visualize/shape/hkdisplaybox.cpp': 'alloc',
    'src/havok/common/visualize/shape/hkdisplaybox_rtm_variant.cpp': 'alloc',
    'src/havok/physics/collide/agent/heightfieldagent/hkpheightfieldagent.cpp': 'alloc',
    'src/havok/physics/collide/shape/compound/collection/compressedmesh/hkpcompressedmeshshape.cpp': 'alloc',
    'src/havok/physics/collide/shape/compound/collection/extendedmeshshape/hkpextendedmeshshape.cpp': 'alloc alloc',
    'src/havok/physics/dynamics/world/util/kdtree/hkpkdtreeworldmanager.cpp': 'alloc',
    'src/havok/physics/utilities/constraint/chain/hkpconstraintchainutil_gs_ehsc_nogs_noehsc_variant.cpp': 'a alloc',
    'src/havok/physics/vehicle/hkpvehicledata_rtm_variant.cpp': 'alloc',
    'src/havok/physics/vehicle/hkpvehicleinstance.cpp': 'kAlloc kAlloc',
    'src/havok/physics/vehicle/hkpvehicleinstance_rtmfull_variant.cpp': 'kAlloc',
    'src/havok/physics/vehicle/wheelcollide/linearcast/hkpvehiclelinearcastwheelcollide.cpp': 'alloc',
    'src/staging/blk_00ce0000_od_o2_nood_variant.cpp': 'alloc',
    'src/staging/blk_00d60000_o2.cpp': 'kAlloc',
    'src/staging/blk_00d60000_o2_gs_nogs_variant.cpp': 'alloc',
}
EXTENDED = PHYSICS + 'collide/shape/compound/collection/storageextendedmesh/hkpstorageextendedmeshshape_gs_ehsc_nogs_noehsc_variant.cpp'
STORAGE = PHYSICS + 'collide/shape/deprecated/storagemesh/hkpstoragemeshshape.cpp'
COLLAPSE = PHYSICS + 'utilities/collide/shapeutils/collapsetransform/hkptransformcollapseutil_ehsc_noehsc_variant.cpp'
INERTIA = PHYSICS + 'utilities/visualdebugger/viewer/dynamics/hkprigidbodyinertiaviewer.cpp'
AGENT = PHYSICS + 'collide/agent/compoundagent/shapecollection/hkpshapecollectionagent.cpp'
LIST = PHYSICS + 'collide/shape/compound/collection/list/hkplistshape.cpp'
RAGDOLL = 'src/havok/animation/ragdoll/penetration/hkadetectragdollpenetration.cpp'
PHANTOM = PHYSICS + 'dynamics/phantom/'
CACHE = PHANTOM + 'hkpcachingshapephantom.cpp'
PUSH = {
    RAGDOLL,  # D1FD1C
    PHANTOM + 'hkpaabbphantom.cpp',  # CF2B83
    CACHE,  # D4CF5B
    PHANTOM + 'hkpphantom.cpp',  # D07DC1 / D07E01
    PHYSICS + 'utilities/dynamics/inertia/hkpinertiatensorcomputer_ehsc_noehsc_variant_gs_nogs_rtm_variant.cpp',  # CEF9C8
    PHYSICS + 'utilities/weapons/hkpprojectilegun.cpp',  # E44F8D
}


def port_capsule(s):
    # DA16D0: exact initial vertex reserve, followed by normal full-array
    # appends. Geometry uses blockAlloc; the two backing arrays use buffers.
    s = edit(s, '#include "../../../../../include/hkThreadMemory.h"',
             '#include "hkMemoryRouter.h"\n#include "hkArray.h"')
    s = block(s, 'struct hkMemory\n', 'extern const float DAT_01016248;', '''
static_assert(offsetof(hkMemoryRouter, m_heap) == 0x10);
static_assert(sizeof(hkGeometry) == 24 && offsetof(hkGeometry, m_triangles) == 12);
static_assert(sizeof(hkGeometry::Triangle) == 16 && sizeof(hkVector4) == 16);
''')
    s = edit(s, 'array, hkMemory& memory)', 'array, hkMemoryAllocator& memory)')
    s = edit(s, 'memory.deallocate(', 'memory.bufFree(')
    s = edit(s, 'hkThreadMemory* memory = getThreadMemory();',
             'hkMemoryRouter& router = hkMemoryRouter::getInstance();', 2)
    s = edit(s, 'hkArrayUtil__reserve(memory->m_pMemoryAllocator,', 'hkArrayUtil::_reserve(router.heap(),')
    s = edit(s, 'FUN_00c90940(memory->m_pMemoryAllocator,', 'hkArrayUtil::_reserveMore(router.heap(),')
    s = edit(s, 'hkMemory* memory = getThreadMemory()->m_pMemoryAllocator;',
             'hkMemoryAllocator& memory = hkMemoryRouter::getInstance().heap();')
    s = edit(s, 'memory->deallocate(', 'memory.bufFree(')
    s = edit(s, 'memory->allocateChunk(&reqBytes)', 'memory.bufAlloc(reqBytes)')
    s = edit(s, '*getThreadMemory()->m_pMemoryAllocator', 'hkMemoryRouter::getInstance().heap()')
    return edit(s, 'getThreadMemory()->m_pMemoryAllocator->allocate(size)',
                'hkMemoryRouter::getInstance().heap().blockAlloc(size)')


def port_mesh_growth(s, path):
    if path == CAPSULE:
        return port_capsule(s)
    if path == MESH:
        return port_geometry_arrays(s)
    if path == WELD:
        # This matching variant has just the weld worker, not the copied
        # audio/trace declarations from the neighbouring array helpers.
        if [l for l in s.splitlines() if l.startswith('// @fnv ')] != ['// @fnv 0x00da0f10']:
            raise ValueError(path)
        return '#include "fnv_win32_hk_weld.inl"\n'
    if path == RADIX32:
        # DB0060 and DB06C0 use the same two-quad record. Do not read the
        # fourth coordinate of either bound, or write the last output word.
        s = block(s, 'struct FUN_00db0060_class\n', '// @fnv 0x00db0060',
                  '#include "fnv_win32_hk_weld_record.h"\n')
        s = edit(s, 'FUN_00db0060_class::hk1AxisSweep_AabbInt_set(int*',
                 'S06c0_Rec::hk1AxisSweep_AabbInt_set(const int*')
        a, b = s.index('// @fnv 0x00db0060'), s.index('struct DB7570Pair')
        part = s[a:b]
        for i, field in enumerate(('first.x', 'first.y', 'first.z', 'first.w',
                                   'second.x', 'second.y', 'second.z')):
            part = edit(part, f'unk{i*4:02X} =', field + ' =')
        s = s[:a] + part + s[b:]
        return block(s, 'struct S06c0_Quad\n', 'static_assert(sizeof(RadixRecord)',
                     '#include "fnv_win32_hk_weld_record.h"\n')
    if path == 'src/havok/common/internal/geometryprocessing/convexhull/hkgpconvexhull.cpp':
        # Only the erased T-array helper, not the private vector overload.
        return edit(s, 'hkArrayUtil__reserve(static_cast<void*>(&alloc), this, newSize, sizeof(T))',
                    'hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T))')
    if path == 'src/havok/common/visualize/serialize/hkobjectserialize.cpp':
        # D6424B: preserve the volatile heap read and masked-capacity branch.
        s = edit(s, 'hkArrayUtil__reserve(pAllocator, pArray,',
                 'hkArrayUtil::_reserve(*static_cast<hkMemoryAllocator*>(pAllocator), pArray,')
        return edit(s, 'hkArrayUtil__reserve(&alloc, &a, newCap, sizeof(T))',
                    'hkArrayUtil::_reserve(alloc, &a, newCap, sizeof(T))')
    if path == 'src/staging/blk_00cc0000_o2_rtm_variant.cpp':  # CC933B
        return edit(s, 'hkArrayUtil__reserve(&allocator, this, n < doubled ? doubled : n, sizeof(Cc9VectorPair))',
                    'hkArrayUtil::_reserve(allocator, this, n < doubled ? doubled : n, sizeof(Cc9VectorPair))')
    if path == 'src/staging/blk_00d20000_o2.cpp':  # D3674F
        return edit(s, 'hkArrayUtil__reserve(mgr, r18, maxSize(0, sz), 0x10)',
                    'hkArrayUtil::_reserve(*static_cast<hkMemoryAllocator*>(mgr), r18, maxSize(0, sz), 0x10)')
    if path == 'src/havok/common/serialize/tagfile/binary/hkbinarytagfilereader.cpp':
        # DC6D5F: 16-byte items. DC61A2 and DC62CB: byte and float buffers.
        s = edit(s, 'hkArrayUtil__reserve(ctx, &entry.s.m_items,', 'hkArrayUtil::_reserve(*ctx, &entry.s.m_items,')
        s = edit(s, 'hkArrayUtil__reserve(a, this, count >= grown', 'hkArrayUtil::_reserve(*a, this, count >= grown')
    if path in TYPED_RESERVE:
        names = TYPED_RESERVE[path].split()
        for name in sorted(set(names)):
            s = edit(s, 'hkArrayUtil__reserve(' + name + ',', 'hkArrayUtil::_reserve(' + name + ',', names.count(name))
        if path.endswith('/hkpvehicledata_rtm_variant.cpp'):
            s = '#include "hkArray.h"\n' + s
        return s
    more = 'void __cdecl ResizeAudioStream(void* mem, void* array, int sizeElem);'
    reserve = 'void __cdecl hkArrayUtil__reserve(void* mem, void* array, int numElem, int sizeElem);'
    typed = 'void __cdecl hkArrayUtil__reserve(hkMemoryAllocator& mem, void* array, int numElem, int sizeElem)'
    if path == ARRAY:
        # The native memory unit owns C908C0 and C90940. Both of the
        # old typed bodies were unreferenced; mesh users had void* imports.
        a = s.index('struct SpawnedArray\n')
        b = s.index('#include "fnv_win32_hk_calltree.inl"', a)
        if [line for line in s[a:b].splitlines() if line.startswith('// @fnv ')] != [
                '// @fnv 0x00c908c0', '// @fnv 0x00c90940']:
            raise ValueError('Review hkArrayUtil owners')
        s = s[:a] + '#include "hkMemoryRouter.h"\n' + s[b:]
        s = block(s, 'struct Holder\n', 'extern "C" void _ReadWriteBarrier', '')
        # C70DE0 and DA12B0 both read the heap at router+10h.
        s = block(s, 'struct S00c70de0_Router\n', 'int __cdecl CreateFromSource(',
                  'static_assert(offsetof(hkMemoryRouter, m_heap) == 0x10);\n')
        s = edit(s, 'S00c70de0_getInstance()->heap()', 'hkMemoryRouter::getInstance().heap()', 4)
        s = edit(s, '    Holder* holder = hkMemoryRouter_getInstance();\n    return (hkMemoryAllocator*)holder->unk10;',
                 '    return &hkMemoryRouter::getInstance().heap();')
        s = edit(s, 'hkArrayUtil__reserve(&a, this,', 'hkArrayUtil::_reserve(a, this,')
        s = edit(s, 'ResizeAudioStream(&a,', 'hkArrayUtil::_reserveMore(a,', 2)
        s = block(s, 'static __forceinline hkMemoryAllocator* getMeshAllocator()',
                  'struct ScriptProgram\n', '#include "fnv_win32_hk_weld.h"\n')
        s = edit(s, 'void __cdecl hkMemoryRouter_getInstance_ProcessEntries_00da0f10('
                 'ScriptProgram*, MeshArray<MeshVertex>*, MeshArray<int>*, float);',
                 'static_assert(offsetof(ScriptProgram, vertices) == 0 && offsetof(ScriptProgram, triangles) == 12);')
        s = edit(s, 'hkMemoryRouter_getInstance_ProcessEntries_00da0f10(mesh,',
                 'hkWeldVertices(&mesh->vertices,')
        s = edit(s, '{0, 0, 0x80000000};', '{0, 0, int(0x80000000u)};', 3)
        s = edit(s, 'ResizeAudioStream(a, &compact,', 'hkArrayUtil::_reserveMore(*a, &compact,')
    elif path in (EXTENDED, STORAGE, COLLAPSE, INERTIA):
        # D4A2B0, D4B480, D738F0/D739F0, D671B0/D67340. Keep the
        # caller's exact size, stride and choice of allocator.
        s = edit(s, 'void hkArrayUtil__reserve(void*, void*, int, int);' if path in (EXTENDED, COLLAPSE)
                 else reserve, '')
        s = edit(s, 'void ResizeAudioStream(void*, void*, int);' if path == EXTENDED else more, '')
        s = edit(s, 'hkArrayUtil__reserve(&', 'hkArrayUtil::_reserve(')
        if path == EXTENDED:
            s = edit(s, 'ResizeAudioStream(manager.m_heap,', 'hkArrayUtil::_reserveMore(*manager.m_heap,', 3)
        else:
            s = edit(s, 'ResizeAudioStream(&', 'hkArrayUtil::_reserveMore(', 2 if path == COLLAPSE else 1)
            if path == STORAGE:
                s = edit(s, 'ResizeAudioStream(router.m_heap,', 'hkArrayUtil::_reserveMore(*router.m_heap,')
    elif path in PUSH:
        if path == RAGDOLL:
            s = edit(s, '__declspec(nothrow) ' + typed + ';', '')
            s = edit(s, 'hkArrayUtil__reserve(alloc, this,', 'hkArrayUtil::_reserve(alloc, this,')
            more = '__declspec(nothrow) ' + more
        elif path == CACHE:
            more = 'void ResizeAudioStream(void* mem, void* array, int sizeElem) throw();'
        s = edit(s, more, '')
        s = edit(s, 'ResizeAudioStream(&alloc, this, sizeof(T));', 'hkArrayUtil::_reserveMore(alloc, this, sizeof(T));')
    elif path == LIST:  # CF5502, CF5697
        s = edit(s, typed + ' throw();', '')
        s = edit(s, reserve, '')
        s = edit(s, 'hkArrayUtil__reserve(kAlloc, this,', 'hkArrayUtil::_reserve(kAlloc, this,')
        s = edit(s, 'hkArrayUtil__reserve(&heap, &children,', 'hkArrayUtil::_reserve(heap, &children,')
    elif path == AGENT:  # D44177 and D43FEA, both 8-byte records
        s = edit(s, reserve.replace('__cdecl ', ''), '#include "hkArray.h"')
        s = edit(s, more, '')
        s = edit(s, 'hkArrayUtil__reserve(alloc, this, newSize,',
                 'hkArrayUtil::_reserve(*static_cast<hkMemoryAllocator*>(alloc), this, newSize,')
        s = edit(s, 'ResizeAudioStream(&a, this, sizeof(KeyAgentPairA));',
                 'hkArrayUtil::_reserveMore(a, this, sizeof(KeyAgentPairA));')
    else:
        return s
    if 'ResizeAudioStream' in s or 'hkArrayUtil__reserve' in s:
        raise ValueError('Review remaining Havok array calls in ' + path)
    return s
