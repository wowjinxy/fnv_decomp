"""Native Win32 16-bit broad-phase lifecycle, shared with hkpWorld."""
SWEEP = 'src/havok/physics/collide/broadphase/3axissweep/hkp3axissweep.cpp'
SCALE = SWEEP[:-4] + '_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp'
INTERVAL = SWEEP[:-4] + '_gs_ehsc_nogs_noehsc_variant.cpp'
PHANTOM = 'src/havok/physics/dynamics/phantom/hkpphantom.cpp'


def port_sweep(source, path):
    if path == SCALE:
        # Only the tail belongs to D11020. Keep the bit and search helpers.
        head, tail = source.split('extern "C" const float DAT_010cd5b0;')
        if tail.count('// @fnv ') != 1 or '// @fnv 0x00d11020' not in tail:
            raise ValueError(path)
        return head
    if path == PHANTOM:
        a = source.index('// Pair type used by the shared hkpBroadPhase')
        b = source.index('inline void hkpBroadPhase::lock()', a)
        if source[a:b].count('hkpBroadPhaseHandle* m_kPoint') != 2 or '@fnv' in source[a:b]:
            raise ValueError(path)
        return source[:a] + '#include "fnv_win32_hk_pair.h"\n\n' + source[b:]
    if path == 'include/hkp3AxisSweep.h':
        source = source.replace('    struct Axis\n    {', '''    struct Node;
    struct Axis
    {
        void insert(Node* nodes, unsigned id, unsigned short low, unsigned short high,
                    unsigned short* lowIndex, unsigned short* highIndex);
        void remove(int lowIndex, int highIndex);''')
        start = source.index('    void hkp3AxisSweep_setBitsBasedOnXInterval(')
        end = source.index('    void hkp3AxisSweep_updateNodesAfterDelete', start)
        if source[start:end].count('setBitsBasedOnXInterval') != 3:
            raise ValueError(path)
        source = source[:start] + '''    void setBitsBasedOnXInterval(int count, int x, const Node* query,
                                 unsigned short index, unsigned* bits) const;
''' + source[end:]
        retired = ('reQuerySingleObject(', 'hkp3AxisSweep_updateNodesAfterDelete(',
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
        return source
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
    replace_range('struct FUN_00d11da0_cls;', 'struct S_00d138a0_Pair {', '0x00d11da0')
    replace_range('struct SweepNodeX {', 'struct CacheNode {', '0x00d14600')
    replace_range('struct Entry4 { unsigned short value;', '// Retained: using the shared ShiftAllObjects',
                  '0x00d142b0')
    # The shared constructor uses the standard placement operator from <new>.
    return source.replace('inline void* operator new(size_t, void* p) { return p; }', '')
