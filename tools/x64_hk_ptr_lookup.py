"""Pointer map lookups used by platform conversion and tree activation."""
from x64_hk_layout import PLATFORM
from x64_hk_pack import POINTER_MAP
from x64_hk_writers import MONITOR, MONITORS
from hashlib import sha256

STATS = 'src/havok/common/visualize/process/hkstatisticsprocess.cpp'

TREE = 'src/havok/physics/dynamics/world/util/aabbtree/hkpaabbtreeworldmanager.cpp'


def port_hk_ptr_lookup(source, path):
    if path not in MONITORS and path not in (PLATFORM, POINTER_MAP, TREE, STATS):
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
        for addr in ('cb1870', 'cb1ac0'):
            tag = 'namespace fnv_00' + addr
            end = '}  // ' + tag
            block = source[source.index(tag + ' {'):source.index(end) + len(end)]
            if block.count('// @fnv ') != 1 or '// @fnv 0x00' + addr not in block:
                raise ValueError('Review pointer insertion unit')
            change(block, '#include "fnv_win32_hk_ptr_insert.inl"' if addr == 'cb1870' else '')
    elif path in MONITORS:
        # All three units contain the same body; only 1796 owns E0CD20.
        start = source.index('struct Singleton\n')
        marker = source.index('// @fnv 0x00e0cd20', start)
        body = source.index('void __cdecl ProcessRecords(', marker)
        end = source.index('\n}', body) + 2
        records = source[body:end]
        if sha256(records.encode()).hexdigest() != 'fd15ef71e181e3735d5aadd1a33624da2945a917b3a599dc71d6efeead2f4e0a':
            raise ValueError('Review monitor variant')
        if path != MONITOR + '.cpp':
            change(source[start:end], '')
        else:
            change(source[start:marker], '#include "hkMemoryRouter.h"\n')
            change('end, Sink* sink)', 'end, FUN_00cb18f0_t* sink)')
            for var, key in [('pSingleton', '(int)v'), ('g', 'w')]:
                old = (f'Singleton* {var} = (Singleton*)hkMemoryRouter_getInstance();\n'
                       + ('        ' if var == 'pSingleton' else '            ')
                       + f'sink->hkMapBase_unsigned_long_unsigned_long_hkMapOperations_unsigned_long_insert({var}->unk10, {key}, {key});')
                source = source.replace(old, f'sink->insert(hkMemoryRouter::getInstance().heap(), {key}, {key});')
            if source.count('sink->insert(hkMemoryRouter::getInstance().heap()') != 3:
                raise ValueError('Review monitor inserts')
    elif path == STATS:
        start = source.index('struct ObjA\n')
        change(source[start:source.index('struct Sub8\n', start)], '')
        start = source.index('    ObjA objRecords;')
        change(source[start:source.index('    int vecProcessedStorage', start)], '''    FUN_00cb18f0_t objRecords{0, 0, -1};
    objRecords.rehash(hkMemoryRouter::getInstance().heap(), 8);
''')
        change('ProcessRecords(vecStarts.m_pData[i], vecEnds.m_pData[i], &objRecords);',
               '''ProcessRecords(reinterpret_cast<unsigned char*>(vecStarts.m_pData[i]),
                       reinterpret_cast<unsigned char*>(vecEnds.m_pData[i]), &objRecords);''')
        change('        int iRecordIdx = objRecords.first();\n        while (objRecords.valid(iRecordIdx))\n        {',
               '''        auto* pairs = reinterpret_cast<int*>(objRecords.m_uiStandInValue);
        for (int iRecordIdx = 0; iRecordIdx <= objRecords.m_iPairCount; ++iRecordIdx)
        {
            if (pairs[iRecordIdx * 2] == -1) continue;''')
        change('objRecords.m_pData[iRecordIdx].a', 'pairs[2 * iRecordIdx]')
        change('objRecords.m_pData[iRecordIdx].b', 'pairs[2 * iRecordIdx + 1]')
        change('            iRecordIdx = objRecords.next(iRecordIdx);\n', '')
        change('''    {
        hkMemoryRouter* pSingleton8 = GetSingleton();
        objRecords.ProcessArgument(reinterpret_cast<Allocator*>(pSingleton8->m_heap));
    }
    objRecords.Object_DoNothing();''', '    objRecords.release(hkMemoryRouter::getInstance().heap());')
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
        change(source[start:source.index('struct FUN_00d08940_shell {', start)], '')
        change('    hkLoaderE02 loader;', '    FUN_00cb18f0_t activated;')
        change('// Looks up name via loader.Get and, on success, passes the arena router\'s heap allocator and name to the sink at offset 0x50.',
               '// Insert the collidable address at +50 only on a miss.')
        change('    hkObjectE02* obj;\n    if (loader.Get(c, &obj)) {',
               '''    static_assert(offsetof(FUN_00d08940_shell, activated) == 0x50);
    int value;
    if (LookupBucketValue(&activated, 0, reinterpret_cast<int>(c), &value)) {''')
        start = source.index('        hkMemoryRouter* router = _FNV_e03300_arena();')
        change(source[start:source.index('\n    }', start)],
               '        activated.insert(hkMemoryRouter::getInstance().heap(), reinterpret_cast<int>(c), 1);')
    return source
