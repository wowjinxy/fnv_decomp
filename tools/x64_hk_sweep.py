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
        start = source.index('    void hkp3AxisSweep_setBitsBasedOnXInterval(')
        end = source.index('    void hkp3AxisSweep_updateNodesAfterDelete', start)
        if source[start:end].count('setBitsBasedOnXInterval') != 3:
            raise ValueError(path)
        source = source[:start] + '''    void setBitsBasedOnXInterval(int count, int x, const Node* query,
                                 unsigned short index, unsigned* bits) const;
''' + source[end:]
        return source.replace('    void reQuerySingleObject(int* object, EventList* pairs_out);\n', '')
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
    source = source.replace(
        'hkp3AxisSweep_setBitsBasedOnXInterval(count,reinterpret_cast<SweepAxisX*>(m_kAxisEndPoints)[0].data[alloc->lowZ].value,alloc,base,index);',
        '''static_assert(sizeof(SweepNodeX) == sizeof(Node) && offsetof(SweepNodeX, lowZ) == 8 &&
               offsetof(SweepNodeX, highZ) == 10);
 setBitsBasedOnXInterval(count, axis0[nodes[base].m_usValue08].m_uiFilterValue,
                         nodes + base, static_cast<unsigned short>(base), index);''')
    source = source.replace(
        'hkp3AxisSweep_setBitsBasedOnXInterval(nodeCount, mins.x, node, oldSize, bufData);',
        '''static_assert(sizeof(Node16) == sizeof(Node) && offsetof(Node16, minX) == 8 &&
                  offsetof(Node16, maxX) == 10);
    setBitsBasedOnXInterval(nodeCount, mins.x, this->nodes + oldSize,
                            static_cast<unsigned short>(oldSize), reinterpret_cast<unsigned*>(bufData));''')
    if source.count('setBitsBasedOnXInterval(') != 2 or 'hkp3AxisSweep_setBitsBasedOnXInterval(' in source:
        raise ValueError(path)
    # The shared constructor uses the standard placement operator from <new>.
    return source.replace('inline void* operator new(size_t, void* p) { return p; }', '')
