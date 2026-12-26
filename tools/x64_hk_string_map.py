"""Bind Win32 hkStringMap callers to the cached-hash table, not the pointer map."""

MAP = 'src/havok/unplaced/hkstringmap.cpp'
FIRST = 'src/staging/blk_00d80000_o2.cpp'
REGISTRY = 'src/havok/common/serialize/util/hkbuiltintyperegistry.cpp'


def port_string_map(source, path):
    if path not in (MAP, FIRST, REGISTRY):
        return source

    def section(start, end, replacement=''):
        nonlocal source
        begin = source.index(start)
        finish = source.index(end, begin)
        source = source[:begin] + replacement + source[finish:]

    def change(old, new, count=1):
        nonlocal source
        if source.count(old) != count:
            raise ValueError(f'Review Win32 map in {path}: {old}')
        source = source.replace(old, new)

    if path == FIRST:
        section('class hkSetD874 {', '// @fnv 0x00d87410', '#include "fnv_win32_hk_string_map.h"\n')
        start = source.index('// @fnv 0x00d87410')
        end = source.index('struct FUN_00d87910_cls {', start)
        body = source[start:end].replace(
            'hkSetD874::hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getIterator',
            'FnvHkStringMap::first')
        return source[:start] + body.replace('m_iPairCount', 'mask').replace(
            'm_kPrimitiveElement', 'words') + source[end:]

    if path == MAP:
        # Leave the unrelated world container destructor between the two groups intact.
        section('struct FUN_00d87430_class\n', 'namespace fnv_00dc8080 {')
        section('int __cdecl hkString_strCmp(const char*, const char*);', 'struct EntryE028\n',
                '#include "fnv_win32_hk_string_map.inl"\n#include "fnv_win32_hk_dup.h"\n'
                '#include <new>\nnamespace fnv_00e02800 {\n')
        change('StringMapE028*', 'FnvHkStringMap*', 2)
        change('        m_pkPool = new StringMapE028();', '''    {
        void* mem = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(FnvHkStringMap));
        FnvHkStringMap* pool = mem ? ::new (mem) FnvHkStringMap : nullptr;
        if (pool)
            pool->init(0);
        m_pkPool = pool;
    }''')
        change('pkPool->FindStringKey', 'pkPool->find')
        change('if (!pkPool->isValid(iIt))', 'char found;\n    if (!*pkPool->valid(&found, iIt))')
        change('pkPool->hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert', 'pkPool->insert')
        change('(const char*)pkPool->GetEntry', 'pkPool->keyAt')
        change('pkPool->SetElement', 'pkPool->setValue')
        for ns in ('hkRouterE028', 'fnvc_adapt'):
            change(f'reinterpret_cast<hkMemoryAllocator&>({ns}::hkMemoryRouter_getInstance().heap())',
                   'hkMemoryRouter::getInstance().heap()')
        return source

    source = '#include "fnv_win32_hk_string_map.h"\n#include "hkClass.h"\n' + source
    section('struct D481D0Class\n', 'struct FUN_00d47aa0_s\n')
    section('struct FUN_00d87440_Class\n', 'struct FUN_00d47ad0_class\n')
    section('struct FUN_00d87430_Class\n', 'struct FUN_00d47970_Class\n')
    section('    FUN_00d87410_Class* registry = ', 'class hkObjD47A', '''    auto* registry = reinterpret_cast<const FnvHkStringMap*>((char*)mergeFrom + 8);
    char valid;
    for (int i = registry->first(); *registry->valid(&valid, i); i = registry->next(i))
    {
        int value = registry->valueAt(i);
        m_map08.insert(registry->keyAt(i), value);
    }
}

''')
    change('FUN_00d874d0_s', 'FnvHkStringMap', 3)
    change('((D481D0Class*)klass)', '((const hkClass*)klass)')
    change('hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(', 'insert(', 2)
    change('FUN_00d874b0_class* mergeFromMap', 'const FnvHkStringMap* mergeFromMap', 2)
    change('((FUN_00d87410_Class*)mergeFromMap)->hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getIterator()', 'mergeFromMap->first()')
    change('mergeFromMap->SetBoolFromThreshold', 'mergeFromMap->valid', 2)
    change('((FUN_00d87440_Class*)mergeFromMap)->hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getValue', 'mergeFromMap->valueAt')
    change('((SlotBitmap*)mergeFromMap)->FindNextUsedSlot', 'mergeFromMap->next')
    return source
