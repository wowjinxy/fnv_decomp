"""Native Win32 16-bit broad-phase lifecycle, shared with hkpWorld."""
SWEEP = 'src/havok/physics/collide/broadphase/3axissweep/hkp3axissweep.cpp'
SCALE = SWEEP[:-4] + '_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp'


def port_sweep(source, path):
    if path == SCALE:
        # Only the tail belongs to D11020. Keep the bit and search helpers.
        head, tail = source.split('extern "C" const float DAT_010cd5b0;')
        if tail.count('// @fnv ') != 1 or '// @fnv 0x00d11020' not in tail:
            raise ValueError(path)
        return head
    if path != SWEEP:
        return source

    def replace_range(start, end, address, replacement=''):
        nonlocal source
        a = source.index(start)
        b = source.index(end, a)
        if source[a:b].count('// @fnv ') != 1 or '// @fnv ' + address not in source[a:b]:
            raise ValueError(f'{path}: unexpected sweep block at {address}')
        source = source[:a] + replacement + source[b:]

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
    # The shared constructor uses the standard placement operator from <new>.
    return source.replace('inline void* operator new(size_t, void* p) { return p; }', '')
