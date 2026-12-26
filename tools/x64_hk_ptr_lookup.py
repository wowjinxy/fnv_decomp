"""Pointer map lookups used by platform conversion and tree activation."""
from x64_hk_layout import PLATFORM
from x64_hk_pack import POINTER_MAP

TREE = 'src/havok/physics/dynamics/world/util/aabbtree/hkpaabbtreeworldmanager.cpp'


def port_hk_ptr_lookup(source, path):
    if path not in (PLATFORM, POINTER_MAP, TREE):
        return source

    def change(old, new):
        nonlocal source
        if source.count(old) != 1:
            raise ValueError(f'Review {path} pointer map: {old}')
        source = source.replace(old, new)

    source = '#include "fnv_win32_hk_ptr_lookup.h"\n' + source
    if path == POINTER_MAP:
        start = source.index('struct FUN_00cb18f0_t\n')
        change(source[start:source.index('// @fnv 0x00cb1fb0', start)], '')
        start = source.index('struct DepthLimit\n')
        change(source[start:source.index('// @fnv 0x00cb1980', start)], '')
        change('LookupBucketValue(DepthLimit* self,', 'LookupBucketValue(FUN_00cb18f0_t* self,')
        change('iHash <= *(int*)((char*)self + 8)', 'iHash <= self->m_iPairCount')
        change('self->m_buckets[iHash * 2 + 1]', 'reinterpret_cast<int*>(self->m_uiStandInValue)[iHash * 2 + 1]')
    elif path == PLATFORM:
        change('    hkResultE02 Get(const char* pcName, hkObjectE02** ppkOut);\n', '')
        change('    int unk00;\n    int unk04;\n    int unk08;\n    int m_kOwner;',
               '    FUN_00cb18f0_t copies;\n    int m_kOwner;')
        change('    hkObjectE02* pkObject;\n    if (Get(klass, &pkObject) == HK_SUCCESS_E02)\n        return pkObject;',
               '''    static_assert(sizeof(hkLoaderE02) == 36 && offsetof(hkLoaderE02, copies) == 0);
    static_assert(offsetof(hkLoaderE02, m_kOwner) == 12);
    static_assert(offsetof(hkLoaderE02, m_kThirdFollowingStreamField) == 24);
    int value;
    if (LookupBucketValue(&copies, 0, reinterpret_cast<int>(klass), &value) == 0)
        return reinterpret_cast<hkObjectE02*>(value);''')
        change('// Looks up pcName via Get; if not found, creates the object, appends it to the array, tracks it with pkTracker, and returns it.',
               '// The key is the class address, never the contents of a name string.')
    else:
        start = source.index('struct hkObjectE02;\nstruct hkLoaderE02')
        change(source[start:source.index('struct Sink {', start)], '')
        change('    hkLoaderE02 loader;', '    FUN_00cb18f0_t activated;')
        change('// Looks up name via loader.Get and, on success, passes the arena router\'s heap allocator and name to the sink at offset 0x50.',
               '// Insert the collidable address at +50 only on a miss.')
        change('    hkObjectE02* obj;\n    if (loader.Get(c, &obj)) {',
               '''    static_assert(offsetof(FUN_00d08940_shell, activated) == 0x50);
    int value;
    if (LookupBucketValue(&activated, 0, reinterpret_cast<int>(c), &value)) {''')
        change('hkMemoryRouter* router = _FNV_e03300_arena();', 'hkMemoryRouter* router = &hkMemoryRouter::getInstance();')
    return source
