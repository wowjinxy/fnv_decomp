"""Win32 PC C85750: thread-local Havok router, not the audio singleton."""
import re


# Verified against the calls in each mapped PC unit, not by symbol spelling.
# Pin the number of declarations/uses and the misidentified heap reads.
_ROUTER_USERS = {
    'src/havok/common/base/container/string/hkstringbuf.cpp': (3, 0),
    'src/havok/common/base/reflection/hkclassupdate.cpp': (5, 3),
    'src/havok/common/base/types/geometry/localframe/hklocalframeclass.cpp': (3, 2),
    'src/havok/common/scenedata/mesh/hkxindexbufferclass.cpp': (2, 1),
    'src/havok/common/serialize/tagfile/binary/hkbinarytagfilewriter.cpp': (21, 0),
    'src/havok/common/serialize/tagfile/binary/hkbinarytagfilewriter_ehsc_noehsc_variant.cpp': (7, 0),
    'src/havok/common/visualize/serialize/hkdisplayserializeistream.cpp': (4, 0),
    'src/havok/common/visualize/serialize/hkdisplayserializeistream_ehsc_noehsc_variant.cpp': (2, 0),
    'src/havok/physics/collide/agent/heightfieldagent/hkpheightfieldagent_gs_ehsc_nogs_noehsc_variant.cpp': (6, 0),
    'src/havok/physics/collide/agent/heightfieldagent/hkpheightfieldagent_rtm_variant.cpp': (5, 0),
    'src/havok/physics/collide/broadphase/3axissweep/hkp3axissweep.cpp': (7, 0),
    'src/havok/physics/collide/shape/compound/collection/extendedmeshshape/hkpextendedmeshshape.cpp': (6, 0),
    'src/havok/physics/dynamics/collide/filter/constraint/hkpconstraintcollisionfilter.cpp': (2, 1),
    'src/havok/physics/dynamics/world/util/hkpworldagentutil.cpp': (2, 1),
    'src/havok/physics/dynamics/world/util/hkpworldoperationqueue.cpp': (16, 11),
    'src/havok/physics/internal/collide/mopp/builder/splitter/hkpmoppdefaultsplitter.cpp': (4, 3),
    'src/havok/physics/utilities/serialize/display/hkpserializeddisplayrbtransformsclass.cpp': (2, 1),
    'src/staging/blk_00da0000_o2.cpp': (15, 2),
    'src/staging/blk_00e00000_o2.cpp': (23, 0),
}

_DECL = re.compile(
    r'^(?:extern (?:"C" )?)?(?:__declspec\(nothrow\) )?'
    r'(?:BSAudio\*|hkMemoryRouter[*&]|void\*) (?:__cdecl )?'
    r'hkMemoryRouter_getInstance\((?:void)?\)(?: throw\(\))?;$', re.M)


def port_router_users(source, path):
    if path not in _ROUTER_USERS:
        return source
    getter = 'hkMemoryRouter_getInstance'
    if (source.count(getter), source.count('->pListener')) != _ROUTER_USERS[path]:
        raise ValueError(f'{path}: recheck C85750 callers')

    def change(before, after, count=1):
        nonlocal source
        if source.count(before) != count:
            raise ValueError(f'{path}: expected {count} instances of {before}')
        source = source.replace(before, after)

    source = _DECL.sub('', source)
    # Only type locals assigned by the getter; BSAudio parameters on the
    # unclassified tag writer constructors have separate decorated names.
    source = re.sub(r'BSAudio\* (\w+)(\s*=\s*hkMemoryRouter_getInstance\(\))',
                    r'hkMemoryRouter* \1\2', source)
    if path.endswith('hkpworldoperationqueue.cpp'):
        change('inline BSAudio& GetMonitorStream()', 'inline hkMemoryRouter& GetMonitorStream()')
        change('GetStreamHeap(BSAudio& audio)', 'GetStreamHeap(hkMemoryRouter& router)')
        change('audio.pListener', 'router.m_heap')
    if path.endswith('hkbinarytagfilewriter.cpp'):
        change('typedef BSAudio*(__cdecl * GetAudioFn)();\n'
               '    GetAudioFn fn = (GetAudioFn)hkMemoryRouter_getInstance;\n'
               '    hkMemoryRouter* mgr = (hkMemoryRouter*)fn();',
               'hkMemoryRouter* mgr = hkMemoryRouter::getInstancePtr();')
        change('*(reinterpret_cast<int**>(r) + 4)', 'r->m_heap')
        change('((S_dbefc0_Router*)hkMemoryRouter_getInstance())->heap()',
               '*reinterpret_cast<S_dbefc0_Heap*>(hkMemoryRouter::getInstancePtr()->m_temp)')
    if 'hkbinarytagfilewriter' in path:
        # DBEFC0/DBF1A0's local "heap" is a +0C temporary allocator.
        change('((S_dbf1a0_Router*)hkMemoryRouter_getInstance())->heap()',
               '*reinterpret_cast<hkTempAlloc*>(hkMemoryRouter::getInstancePtr()->m_temp)',
               3 if path.endswith('writer.cpp') else 2)
    if path.endswith('blk_00da0000_o2.cpp'):
        # DBA3D0's local C declaration returned a reference, not a pointer.
        change('hkMemoryRouter_getInstance().heap()', 'hkMemoryRouter::getInstancePtr()->heap()', 2)
    if path.endswith('hkp3axissweep.cpp'):
        # D14A60 grows arrays of 16-bit IDs and two-handle pairs via C90940.
        change('ResizeAudioStream(h->m_heap, v, 2);', 'hkArrayUtil::_reserveMore(h->heap(), v, 2);', 2)
        change('ResizeAudioStream(r->m_heap, out, 8);', 'hkArrayUtil::_reserveMore(r->heap(), out, 8);')
    if path.endswith(('hkstringbuf.cpp', 'hkdisplayserializeistream.cpp')):
        # CBBDBC, D61D58/9F/D9 and DDAD1A/7B call C908C0 with an explicit
        # element count. Strings use the temporary allocator; geometry uses heap.
        change('extern "C" void __cdecl hkArrayUtil__reserve(void*, void*, int, int);', '')
        source = '#include "hkArray.h"\n' + source
        if path.endswith('hkstringbuf.cpp'):
            change('void* pAllocator = pHolder->m_temp;', 'hkMemoryAllocator* pAllocator = pHolder->m_temp;')
            change('hkArrayUtil__reserve(pAllocator, this,', 'hkArrayUtil::_reserve(*pAllocator, this,')
            change('hkArrayUtil__reserve(&alloc, this,', 'hkArrayUtil::_reserve(alloc, this,')
        else:
            change('hkArrayUtil__reserve(growFunction, array,', 'hkArrayUtil::_reserve(*growFunction, array,', 2)
    for name in set(re.findall(r'hkMemoryRouter\* (\w+)\s*=\s*hkMemoryRouter_getInstance\(\)', source)):
        source = source.replace(name + '->pListener', name + '->m_heap')
    source = source.replace('hkMemoryRouter_getInstance()->pListener', 'hkMemoryRouter_getInstance()->m_heap')
    if '->pListener' in source:
        raise ValueError(f'{path}: unverified heap access')
    source = source.replace('reinterpret_cast<hkMemoryRouter*>(hkMemoryRouter_getInstance())',
                            'hkMemoryRouter::getInstancePtr()')
    source = source.replace('(hkMemoryRouter*)hkMemoryRouter_getInstance()', 'hkMemoryRouter::getInstancePtr()')
    source = source.replace('hkMemoryRouter_getInstance()', 'hkMemoryRouter::getInstancePtr()')
    if getter in source:
        raise ValueError(f'{path}: unmatched C85750 reference')
    return '#include "hkMemoryRouter.h"\n' + source
