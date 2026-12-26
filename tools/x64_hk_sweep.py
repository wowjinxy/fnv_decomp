"""Native Win32 16-bit broad-phase lifecycle, shared with hkpWorld."""
SWEEP = 'src/havok/physics/collide/broadphase/3axissweep/hkp3axissweep.cpp'
SCALE = SWEEP[:-4] + '_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp'
INTERVAL = SWEEP[:-4] + '_gs_ehsc_nogs_noehsc_variant.cpp'
RAY = SWEEP[:-4] + '_gs_nogs_variant.cpp'
RTM = SWEEP[:-4] + '_rtm_variant.cpp'
PHANTOM = 'src/havok/physics/dynamics/phantom/hkpphantom.cpp'
RADIX16 = 'src/havok/common/base/algorithm/sort/hkradixsort.cpp'
RADIX32 = 'src/staging/blk_00da0000_o2.cpp'


def _retire_batch(source, anchor, address):
    # The native implementations now live beside the shared query,
    # endpoint and marker methods in fnv_win32_hk_sweep.inl.
    head, tail = source.split(anchor)
    if tail.count('// @fnv ') != 1 or '// @fnv ' + address not in tail:
        raise ValueError(f'unexpected batch helper after {anchor}')
    return head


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
        return _retire_batch(source[:a] + source[b:], 'struct SweepDeltaPair {', '0x00d12b80')
    if path == RAY:
        return _quantization(_retire_batch(source, 'struct __declspec(align(16)) RayDirection {', '0x00d16300'))
    if path == SCALE:
        # This variant also carries unused inline copies of the query code.
        a = source.index('struct S4ef0Allocator {')
        b = source.index('inline void* __cdecl operator new(size_t, void* storage)', a)
        if '@fnv' in source[a:b]:
            raise ValueError(path)
        return _quantization(_retire_batch(source[:a] + source[b:], 'extern float DAT_0104da48;', '0x00d11020'))
    if path == PHANTOM:
        a = source.index('// Pair type used by the shared hkpBroadPhase')
        b = source.index('inline void hkpBroadPhase::lock()', a)
        if source[a:b].count('hkpBroadPhaseHandle* m_kPoint') != 2 or '@fnv' in source[a:b]:
            raise ValueError(path)
        return source[:a] + '#include "fnv_win32_hk_broad_pair.h"\n\n' + source[b:]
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
        template<int AxisIndex> void removeBatch(Node* base, const hkArrayBase<int>& remap);
        void remove(int lowIndex, int highIndex);''')
        start = source.index('    void hkp3AxisSweep_setBitsBasedOnXInterval(')
        end = source.index('    void hkp3AxisSweep_updateNodesAfterDelete', start)
        if source[start:end].count('setBitsBasedOnXInterval') != 3:
            raise ValueError(path)
        source = source[:start] + '''    void setBitsBasedOnXInterval(int count, int x, const Node* query,
                                 unsigned short index, unsigned* bits) const;
''' + source[end:]
        retired = ('removeObjectBatch(RemovedHandleList*', '_fixDeterministicOrderAfterNodeIdWasDecreased(int ',
                   'calcAabbCache(ItemList*', 'calcAabbCacheInternal(Blk*', 'void defragment();',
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
        replace_range('struct ObjPrefix {', '// @fnv 0x00d11000', '0x00d12040')
        replace_range('extern __m128 DAT_010c44d0;', 'void __cdecl ResizeAudioStream(void* mem,void* array,',
                      '0x00d10f00')
        replace_range('namespace fnv_00d16c50 {', 'void __cdecl ResizeAudioStream(void* mem,void* array,',
                      '0x00d16c50')
        replace_range('namespace fnv_00d159a0 {', '}  // namespace fnv_00d159a0', '0x00d159a0')
        source = source.replace('}  // namespace fnv_00d159a0\n', '')
        return _quantization(_retire_batch(source, 'extern float DAT_0104da48;', '0x00d18400'))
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
    source = _retire_batch(source, 'template<class T> struct Arr;', '0x00d193e0')
    source = source.replace('extern int DAT_011b37a4[];\n', '').replace('extern int DAT_011b37ac[2];\n', '')
    for i, suffix in enumerate(('a4', 'ac', 'b4')):
        source = source.replace('DAT_011b37' + suffix + '[', f'(fnv_sweep::positions + {2*i})[')
    replace_range('// Binary-searches a sorted Entry range', 'using S_00d1a180_EndPoint =',
                  '0x00d10ea0', '#include "fnv_win32_hk_search.inl"\n\n')
    replace_range('struct FUN_00d11da0_cls;', 'struct S_00d138a0_Pair {', '0x00d11da0')
    replace_range('struct S_00d138a0_Pair {', '#include "fnv_win32_hk_sweep.inl"', '0x00d138a0')
    replace_range('template <typename T>\nstatic void construct(T* p, int n)', '#include "fnv_asm_helpers.h"',
                  '0x00d13620')
    replace_range('struct SweepNodeX {', 'struct CacheNode {', '0x00d14600')
    replace_range('struct SweepEndpoint {', 'BSAudio* __cdecl hkMemoryRouter_getInstance() throw();', '0x00d13950')
    replace_range('struct CacheNode {', '#include <xmmintrin.h>', '0x00d15f10')
    replace_range('struct Entry4 { unsigned short value;', '// Retained: using the shared ShiftAllObjects',
                  '0x00d142b0')
    replace_range('// Retained: using the shared ShiftAllObjects', 'extern "C" void _ReadBarrier();', '0x00d175f0')
    replace_range('struct UnkRet {', '// @fnv 0x00d10ad0', '0x00d11bc0')
    replace_range('struct PairEntry {', 'struct FnvNode {', '0x00d11c10')
    replace_range('struct FnvNode {', 'namespace fnv_00d11d00 {', '0x00d11c60')
    replace_range('namespace fnv_00d11d00 {', '#include "fnv_win32_hk_sweep.inl"', '0x00d11d00')
    replace_range('struct S_00d19d90_Class {', '// hkp3AxisSweep endpoint (Havok', '0x00d19d90')
    replace_range('// hkp3AxisSweep endpoint (Havok', '// Recursive quicksort partition', '0x00d19ef0')
    replace_range('struct SweepMerge {', '// The compiler emits the scalar deleting', '0x00d19e40')
    replace_range('template <typename T>\nstruct HkDynamicArray {',
                  '// The compiler emits the scalar deleting', '0x00d15fc0')
    # D11790 still assigns the marker's ID at Y/Z index zero. There
    # is no preceding endpoint to compare there in the native array.
    compare = 'while (e[0].m_uiFilterValue == e[-1].m_uiFilterValue)'
    if source.count(compare) != 1:
        raise ValueError(path)
    source = source.replace(compare, 'while (i && e[0].m_uiFilterValue == e[-1].m_uiFilterValue)')
    replace_range('struct FUN_00d11e80_cls {', 'extern "C" void _ReadWriteBarrier(void);', '0x00d11e80')
    source = source.replace('using S_00d1a180_EndPoint = hkp3AxisSweep::EndPoint;\n', '')
    source = source.replace('void __cdecl hkArrayUtil__reserve(void* mem, void* array, int numElem, int sizeElem);\n', '')
    # The shared constructor uses the standard placement operator from <new>.
    return source.replace('inline void* operator new(size_t, void* p) { return p; }', '')
