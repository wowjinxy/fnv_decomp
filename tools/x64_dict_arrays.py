"""Win32 storage operations of hkDataObjectDict, not its object factories."""

from x64_startup_tasks import replace_region


def port_dict_arrays(source, path):
    if path != 'src/havok/common/serialize/data/dict/hkdataobjectdict.cpp':
        return source
    for address in ('dc9b20', 'dc9b60', 'dc9cd0', 'dc9d70', 'dca4e0', 'dca5f0'):
        ns = 'namespace fnv_00' + address
        start = source.index(ns + ' {')
        stop = source.index('}  // ' + ns, start) + len('}  // ' + ns)
        if source[start:stop].count('// @fnv ') != 1:
            raise ValueError(f'Review dictionary array methods in {ns}')
        source = source[:start] + source[stop:]

    # DC9C20 uses reserveMore instead of reserving an explicit count.
    source = replace_region(source, 'namespace fnv_00dc9c20 {', 'struct FnvNodeValue\n',
                            'namespace fnv_00dc9c20 {\n')
    for old, new in [
        ('void __cdecl ResizeAudioStream(FnvAllocator*, FnvEntries*, unsigned int);',
         'static_assert(sizeof(FnvEntry) == 8 && sizeof(FnvEntries) == 12);'),
        ('FnvMemoryRouter* router = hkMemoryRouter_getInstance();',
         'static_assert(offsetof(FnvObjectHolder, m_entries) == 12);\n    auto* router = hkMemoryRouter::getInstancePtr();'),
        ('ResizeAudioStream(router->m_pStreamAllocator, entries, sizeof(FnvEntry));',
         'hkArrayUtil::_reserveMore(router->heap(), entries, sizeof(FnvEntry));'),
    ]:
        if source.count(old) != 1:
            raise ValueError(f'Review DC9C20: {old}')
        source = source.replace(old, new)
    return '#include "fnv_win32_dict_arrays.inl"\n' + source
