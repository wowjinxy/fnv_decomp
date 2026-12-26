"""Native Win32 16-bit broad-phase lifecycle, shared with hkpWorld."""
SWEEP = 'src/havok/physics/collide/broadphase/3axissweep/hkp3axissweep.cpp'
SCALE = SWEEP[:-4] + '_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp'
INTERVAL = SWEEP[:-4] + '_gs_ehsc_nogs_noehsc_variant.cpp'
RAY = SWEEP[:-4] + '_gs_nogs_variant.cpp'
RTM = SWEEP[:-4] + '_rtm_variant.cpp'
PHANTOM = 'src/havok/physics/dynamics/phantom/hkpphantom.cpp'
RADIX16 = 'src/havok/common/base/algorithm/sort/hkradixsort.cpp'
RADIX32 = 'src/staging/blk_00da0000_o2.cpp'


def _sort_keys(source, path):
    decl = 'void __cdecl hkRadixSort_sort16(void* a, int numObjects, void* buffer);'
    if source.count(decl) != 1:
        raise ValueError(path)
    source = source.replace(decl, '')
    if source.count('hkRadixSort_sort16(') != (2 if path in (SWEEP, INTERVAL) else 0):
        raise ValueError(path)
    source = source.replace('struct Key { unsigned short key, idx; };', 'using Key = SweepSortKey;')
    source = source.replace('struct BatchSweepKey { unsigned short val,idx; };', 'using BatchSweepKey = SweepSortKey;')
    return '#include "fnv_win32_hk_radix.h"\n' + source.replace('hkRadixSort_sort16(', 'sortSweepKeys(')


def _sort_records(source):
    # DB077D calls DA0010 with 8-byte key/value records, not D9FCF0.
    a = source.index('inline hkMemoryRouter* s06c0_mgr()')
    b = source.index('struct S06c0_Quad', a)
    c = source.index('struct MaskArg', b)
    part = source[b:c]
    if part.count('// @fnv ') != 1 or '// @fnv 0x00db06c0' not in part or part.count('keys[i].index') != 2:
        raise ValueError(RADIX32)
    part = part.replace('void __cdecl RadixSort(S06c0_Key* keys, int count, S06c0_Key* scratch);',
                        'static_assert(sizeof(RadixRecord) == 8 && offsetof(RadixRecord, value) == 4);\n'
                        'static_assert(sizeof(S06c0_Rec) == 32);')
    part = part.replace('S06c0_Key*', 'RadixRecord*').replace('keys[i].index', 'keys[i].value')
    return source[:a] + part.replace('s06c0_mgr()->temp()', 'hkMemoryRouter::getInstance().temp()') + source[c:]


def _quantization(source):
    for suffix in ('70', '90'):
        source = source.replace(f'extern float DAT_011b37{suffix}[4];\n', '')
        source = source.replace(f'extern __m128 DAT_011b37{suffix};\n', '')
    source = source.replace('_mm_load_ps(DAT_011b3790)', 'fnv_sweep::clip')
    source = source.replace('const Vec33& bias=*(const Vec33*)DAT_011b3770;',
                            'Vec33 bias; bias.data=fnv_sweep::bias;')
    source = source.replace('DAT_011b3790', 'fnv_sweep::clip').replace('DAT_011b3770', 'fnv_sweep::bias')
    source = source.replace('static const __m128 batchSweepBias={65536.0f,65536.0f,65536.0f,65536.0f};\n', '')
    return '#include "fnv_win32_hk_quant.h"\n' + source.replace('batchSweepBias', 'fnv_sweep::bias')


def _searches(source, path):
    def remove(start, end, replacement=''):
        nonlocal source
        a = source.index(start)
        b = source.index(end, a)
        if '// @fnv' in source[a:b]:
            raise ValueError(f'{path}: unexpected mapped helper')
        source = source[:a] + replacement + source[b:]

    remove('void __fastcall ToggleBit(int index,void* storage)',
           'struct Holder {' if path == SCALE else 'struct BatchSweepKey {')
    remove('__declspec(noinline) void* SortArr15::LowerBoundEntry(', 'union PackedBatchBounds')
    remove('struct SortArr15 {', 'union PackedBatchBounds', '''#include "hkp3AxisSweep.h"
static_assert(sizeof(SweepBatchNode) == sizeof(hkp3AxisSweep::Node));
static_assert(offsetof(SweepBatchNode, minX) == 8 && offsetof(SweepBatchNode, maxX) == 10 &&
              offsetof(SweepBatchNode, minY) == 0 && offsetof(SweepBatchNode, maxY) == 4 &&
              offsetof(SweepBatchNode, minZ) == 2 && offsetof(SweepBatchNode, maxZ) == 6);
''')
    source = source.replace('SortArr15', 'hkp3AxisSweep::Axis')
    source = source.replace('sa->data', 'sa->m_data').replace('sa->size', 'sa->m_iElementCount')
    source = source.replace('axes[0].data', 'reinterpret_cast<Endpoint*>(axes[0].m_data)')
    if path == INTERVAL:
        source = source.replace('void* baseA0 = arrA0.data;',
                                'auto* baseA0 = reinterpret_cast<hkp3AxisSweep::Node*>(arrA0.data);')
        remove('        outArr[i] = sa->hkp3AxisSweep_hkpBpAxis_insertTail(', '    if(m_iMarkerCount)', '''
        outArr[i] = sa->insertTail(baseA0, i, ptrs[i], endPointCount);
    }
    axes[0].mergeBackward<0>(baseA0, outArr[0], b1.data, endPointCount);
    axes[1].mergeBackward<1>(baseA0, outArr[1], b2.data, endPointCount);
    axes[2].mergeBackward<2>(baseA0, outArr[2], b3.data, endPointCount);
''')
        a = source.index('    Endpoint* ptrs[3];')
        b = source.index('    if(m_iMarkerCount)', a)
        batch = source[a:b].replace('Endpoint*', 'hkp3AxisSweep::EndPoint*')
        batch = batch.replace('SweepBuffer<Endpoint>', 'SweepBuffer<hkp3AxisSweep::EndPoint>')
        if batch.count('.value=') != 6 or batch.count('.handle=') != 6:
            raise ValueError(f'{path}: expected two endpoints per axis')
        batch = batch.replace('.value=', '.m_uiFilterValue=').replace('.handle=', '.m_usIndex=')
        source = source[:a] + batch + source[b:]
        source = source.replace('void __cdecl hkArrayUtil__reserve(void* mem, void* array, int numElem, int sizeElem);',
                                'static_assert(offsetof(Sweep15, axes) == 0xac && sizeof(hkp3AxisSweep::Axis) == 12);')
        source = source.replace('hkArrayUtil__reserve(reinterpret_cast<BatchSweepAllocator*>(h->m_temp),',
                                'hkArrayUtil::_reserve(h->temp(),')
        source = source.replace('void* growArg = h->m_heap;', 'auto& growArg = h->heap();')
        source = source.replace('hkArrayUtil__reserve(growArg,', 'hkArrayUtil::_reserve(growArg,')
        remove('    int collide1Axis(void* pa, int numA,', '};')
        remove('void __cdecl hkp3AxisSweep_collide1Axis(void* a,', '__forceinline void Sweep15::collectSweepCandidates')
        remove('    hkp3AxisSweep_collide1Axis(this, sortedNew.data,', '    {\n        hkMemoryRouter* h =', '''
    auto* sweep = reinterpret_cast<hkp3AxisSweep*>(this);
    auto& output = *reinterpret_cast<hkArray<BroadPhaseCastCollector>*>(newPairs);
    auto* added = reinterpret_cast<hkp3AxisSweep::Node*>(sortedNew.data);
    auto* prior = reinterpret_cast<hkp3AxisSweep::Node*>(sortedOld.data);
    hkp3AxisSweep::collide1Axis(sweep, added, savedN, output);
    sweep->collide1Axis(added, savedN, prior, cntC, 0, output);
''')
    source = source.replace('sa->LowerBoundEntry(', 'sweepLowerBoundRaw(')
    remove('struct EndpointOrder { };', 'void __cdecl hkRadixSort_sort16(', '''struct EndpointOrder { };
__forceinline void sortSweepEndpoints(void* p, int count, EndpointOrder) {
    if (count > 1)
        hkAlgorithm_quickSortRecursive_class_hkp3AxisSweep_hkpBpEndPoint_class_hkAlgorithm_less_class_hkp3AxisSweep_hkpBpEndPoint(
            static_cast<unsigned*>(p), 0, count - 1, 0);
}
''')
    if (source.count('LowerBoundEntry(') != 1 or source.count('sweepLowerBoundRaw(') != 4 or
            source.count('sweepLowerBound(') != 0):
        raise ValueError(f'{path}: sweep search callers changed')
    remove('struct S_00d19d90_Class {', 'void __cdecl hkAlgorithm_quickSortRecursive_class_hkp3AxisSweep_', '''static_assert(sizeof(Entry) == 4 && offsetof(Entry, key) == 0);
static_assert(sizeof(Endpoint) == 4 && offsetof(Endpoint, value) == 0);
''')
    return source.replace('Entry* __stdcall LowerBoundEntry(Entry* first, Entry* last, unsigned short key);',
                          '#include "fnv_win32_hk_search.h"')


def port_sweep(source, path):
    if path == RADIX16:
        return '#include "fnv_win32_hk_radix.h"\n' + source
    if path == RADIX32:
        return _sort_records(source)
    if path == RTM:
        a = source.index('struct CacheOwner {')
        b = source.index('#include <xmmintrin.h>', a)
        if '@fnv' in source[a:b] or source[a:b].count('CacheOwner::calcAabbCacheInternal') != 1:
            raise ValueError(path)
        return _sort_keys(source[:a] + source[b:], path)
    if path == RAY:
        return _quantization(source)
    if path == SCALE:
        # This variant also carries unused inline copies of the query code.
        a = source.index('struct S4ef0Allocator {')
        b = source.index('inline void* __cdecl operator new(size_t, void* storage)', a)
        if '@fnv' in source[a:b]:
            raise ValueError(path)
        source = _quantization(_searches(source[:a] + source[b:], path))
        head, tail = source.split('extern "C" const float DAT_010cd5b0;')
        if tail.count('// @fnv ') != 1 or '// @fnv 0x00d11020' not in tail:
            raise ValueError(path)
        return _sort_keys(head, path)
    if path == PHANTOM:
        a = source.index('// Pair type used by the shared hkpBroadPhase')
        b = source.index('inline void hkpBroadPhase::lock()', a)
        if source[a:b].count('hkpBroadPhaseHandle* m_kPoint') != 2 or '@fnv' in source[a:b]:
            raise ValueError(path)
        return source[:a] + '#include "fnv_win32_hk_pair.h"\n\n' + source[b:]
    if path == 'include/hkp3AxisSweep.h':
        source = source.replace('    void collide1Axis(Node* pa, int numA, Node* pb, int numB, int markerHandlingForNodesB, BroadPhasePairArray& pairsOut);',
                                '''    static void __cdecl collide1Axis(const hkp3AxisSweep*, const Node*, int,
                                     hkArray<BroadPhaseCastCollector>&);
    void collide1Axis(const Node*, int, const Node*, int, int, hkArray<BroadPhaseCastCollector>&);''')
        source = source.replace('    struct Axis\n    {', '''    struct Node;
    struct EndPoint;
    struct Axis
    {
        int insertTail(Node* nodes, int axis, const EndPoint* batch, int count);
        template<int A> void mergeBackward(Node* nodes, int out, const EndPoint* batch, int count);
        void insert(Node* nodes, unsigned id, unsigned short low, unsigned short high,
                    unsigned short* lowIndex, unsigned short* highIndex);
        template<int AxisIndex> void removeBatch(Node* base, const int* remap);
        void remove(int lowIndex, int highIndex);''')
        start = source.index('    void hkp3AxisSweep_setBitsBasedOnXInterval(')
        end = source.index('    void hkp3AxisSweep_updateNodesAfterDelete', start)
        if source[start:end].count('setBitsBasedOnXInterval') != 3:
            raise ValueError(path)
        source = source[:start] + '''    void setBitsBasedOnXInterval(int count, int x, const Node* query,
                                 unsigned short index, unsigned* bits) const;
''' + source[end:]
        retired = ('calcAabbCache(ItemList*', 'calcAabbCacheInternal(Blk*',
                   'reQuerySingleObject(', 'hkp3AxisSweep_updateNodesAfterDelete(',
                   'Hkp3axissweepGsEhscNogsNoehsc_ProcessEntries_00d10b30(',
                   'addObject_00d142b0(', 'removeObject(unsigned int* object,')
        return ''.join(line for line in source.splitlines(keepends=True)
                       if not any(name in line for name in retired))
    if path not in (SWEEP, INTERVAL):
        return source

    def replace_range(start, end, address, replacement=''):
        nonlocal source
        a = source.index(start)
        b = source.index(end, a)
        if source[a:b].count('// @fnv ') != 1 or '// @fnv ' + address not in source[a:b]:
            raise ValueError(f'{path}: unexpected sweep block at {address}')
        source = source[:a] + replacement + source[b:]

    if path == INTERVAL:
        replace_range('// Axis0 candidate-bitset sweep.', 'extern float DAT_011b3770[4];', '0x00d112c0')
        replace_range('__declspec(align(16)) struct S00d10b30_Node', '__declspec(align(16)) struct BpRefBounds',
                      '0x00d10b30')
        replace_range('struct BpBoundNode {', 'int fnv_FloatToInt(float fValue);', '0x00d10d10')
        replace_range('int fnv_FloatToInt(float fValue);', 'extern float DAT_011b3770[4];', '0x00d114e0')
        replace_range('struct S4ef0Allocator {', 'inline void* __cdecl operator new(size_t, void* storage)',
                      '0x00d14ef0')
        replace_range('namespace fnv_00d154a0 {', '// @fnv 0x00d11000', '0x00d154a0')
        replace_range('namespace fnv_00d159a0 {', '}  // namespace fnv_00d159a0', '0x00d159a0')
        source = source.replace('}  // namespace fnv_00d159a0\n', '')
        return _sort_keys(_quantization(_searches(source, path)), path)
    replace_range('struct SpawnedObject {', '// Writes the smallest of v[0]', '0x00d182a0',
                  '#include "fnv_win32_hk_sweep.inl"\n\n')
    replace_range('void __cdecl hkMemoryRouter_easyFree(void*, void*) throw();',
                  '// Returns 0.\n// @fnv 0x00d10ac0', '0x00d182e0')
    replace_range('namespace fnv_00d13bd0 {', '}  // namespace fnv_00d13bd0', '0x00d13bd0')
    source = source.replace('}  // namespace fnv_00d13bd0\n', '')
    replace_range('// @fnv 0x00d11630', '// @fnv 0x00d19d70', '0x00d11630')
    replace_range('// @fnv 0x00d11620', '// Reconstructed source for FUN_00d119c0', '0x00d11620')
    replace_range('// Returns 0.\n// @fnv 0x00d10ac0', '// Empty function that does nothing', '0x00d10ac0')
    replace_range('// Empty function that does nothing and returns immediately.\n// @fnv 0x00d10ff0',
                  'template <typename T>\nstatic void constructWithCopy', '0x00d10ff0')
    replace_range('extern __m128 DAT_010c44d0;', '// @fnv 0x00d10e80', '0x00d10e10')
    replace_range('// Copies the two __m128 members m_v70', '// The compiler emits the scalar deleting',
                  '0x00d1a2a0')
    replace_range('// Reconstructed source for FUN_00d119c0', 'struct PairEntry {', '0x00d119c0')
    replace_range('struct S00d11470_Entry {', 'void __cdecl hkArrayUtil__reserve(void* mem,', '0x00d11470')
    replace_range('typedef hkArrayBase<char> d11Out;', 'struct SweepEndpoint {', '0x00d11fa0')
    replace_range('namespace fnv_00d11650 {', 'extern "C" void _ReadWriteBarrier();', '0x00d11650')
    replace_range('// Havok axis sweep. Based on community near miss', 'struct SweepNodeX {', '0x00d14100')
    replace_range('struct FUN_00d11960_cls {', 'namespace fnv_00d1a040 {', '0x00d11960')
    replace_range('namespace fnv_00d1a040 {', 'extern "C" hkMemoryRouter& __cdecl D1A0E0GetMemoryRouter', '0x00d1a040')
    replace_range('extern "C" hkMemoryRouter& __cdecl D1A0E0GetMemoryRouter', 'struct S_00d1a180_ArrayUtil {', '0x00d1a0e0')
    replace_range('struct S_00d1a180_ArrayUtil {', '// @fnv 0x00d10af0', '0x00d1a180',
                  'using S_00d1a180_EndPoint = hkp3AxisSweep::EndPoint;\n')
    for i, suffix in enumerate(('040', '0e0', '180')):
        name = 'Stub_00d1a' + suffix
        declaration, call = [line for line in source.splitlines() if name in line]
        if not declaration.startswith('struct ') or f'(m_axis{i})' not in call or '&view' not in call:
            raise ValueError(path)
        source = source.replace(declaration + '\n', '').replace(call, f'    m_axis{i}.removeBatch<{i}>(nodes, view.data);')
    source = source.replace('extern int DAT_011b37a4[];\n', '').replace('extern int DAT_011b37ac[2];\n', '')
    for i, suffix in enumerate(('a4', 'ac', 'b4')):
        source = source.replace('DAT_011b37' + suffix + '[', f'(fnv_sweep::positions + {2*i})[')
    replace_range('// Binary-searches a sorted Entry range', 'using S_00d1a180_EndPoint =',
                  '0x00d10ea0', '#include "fnv_win32_hk_search.inl"\n\n')
    replace_range('struct FUN_00d11da0_cls;', 'struct S_00d138a0_Pair {', '0x00d11da0')
    replace_range('struct S_00d138a0_Pair {', '#include "fnv_win32_hk_sweep.inl"', '0x00d138a0')
    replace_range('template <typename T>\nstatic void construct(T* p, int n)', '#include "fnv_asm_helpers.h"',
                  '0x00d13620')
    source = source.replace('void __cdecl hkp3AxisSweep_collide1Axis(void*, Box*, int, int);',
                            'static_assert(sizeof(Box) == 16 && offsetof(Box, loZ) == 8 && offsetof(Box, ref) == 12);')
    a = source.index('    hkp3AxisSweep_collide1Axis(this, pSortedBoxes,')
    b = source.index('    m_axis0.removeBatch<0>', a)
    if source[a:b].count('collide1Axis(') != 2 or 'iOverlapCount, 1,' not in source[a:b]:
        raise ValueError(path)
    source = source[:a] + '''    auto& output = *reinterpret_cast<hkArray<BroadPhaseCastCollector>*>(delPairsOut);
    auto* removed = reinterpret_cast<Node*>(pSortedBoxes);
    collide1Axis(this, removed, count, output);
    collide1Axis(removed, count, reinterpret_cast<Node*>(pOverlapBoxes), iOverlapCount, 1, output);
''' + source[b:]
    replace_range('struct SweepNodeX {', 'struct CacheNode {', '0x00d14600')
    replace_range('struct SweepEndpoint {', 'BSAudio* __cdecl hkMemoryRouter_getInstance() throw();', '0x00d13950')
    replace_range('struct CacheNode {', '#include <xmmintrin.h>', '0x00d15f10')
    replace_range('struct Entry4 { unsigned short value;', '// Retained: using the shared ShiftAllObjects',
                  '0x00d142b0')
    replace_range('struct S_00d19d90_Class {', '// hkp3AxisSweep endpoint (Havok', '0x00d19d90')
    replace_range('// hkp3AxisSweep endpoint (Havok', '// Recursive quicksort partition', '0x00d19ef0')
    replace_range('struct SweepMerge {', '// The compiler emits the scalar deleting', '0x00d19e40')
    replace_range('struct FUN_00d11e80_cls {', 'extern "C" void _ReadWriteBarrier(void);', '0x00d11e80')
    source = source.replace('using S_00d1a180_EndPoint = hkp3AxisSweep::EndPoint;\n', '')
    source = source.replace('void __cdecl hkArrayUtil__reserve(void* mem, void* array, int numElem, int sizeElem);\n', '')
    # The shared constructor uses the standard placement operator from <new>.
    return _sort_keys(source.replace('inline void* operator new(size_t, void* p) { return p; }', ''), path)
