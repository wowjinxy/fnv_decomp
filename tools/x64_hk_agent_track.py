"""Bind the 128-byte Win32 agent records, their sector pool and both owners."""
from x64_hk_pair import MACHINE, OPS

HEADER = '#include "fnv_win32_hk_agent_track.h"\n'


def port_agent_track(s, path):
    def span(start, end, count, new=''):
        nonlocal s
        a = s.index(start)
        b = s.index(end, a)
        assert s[a:b].count('// @fnv ') == count
        s = s[:a] + new + s[b:]

    if path == MACHINE:
        span('namespace fnv_00cfeca0 {', 'extern const float DAT_01012054;', 2)
        span('extern "C" void _ReadWriteBarrier(void);\nstruct S_cfe020_Entry',
             '__forceinline hkMemoryAllocator& hkContainerHeapAllocator::get', 1)
        s = s.replace('extern "C" hkMemoryRouter& __cdecl hkMemoryRouter_getInstance();', '')
        s = s.replace('hkMemoryRouter_getInstance()', 'hkMemoryRouter::getInstance()')
        s = s.replace('void __cdecl ResizeAudioStream(void* mem, void* array, int sizeElem);', '')
        s = s.replace('ResizeAudioStream(&alloc, this,', 'hkArrayUtil::_reserveMore(alloc, this,')
        s = s.replace('void __cdecl _hkAgentNnMachine_InternalDeallocateEntry(void* track, hkpAgentNnEntry* entry);', '')
        s = s.replace('_hkAgentNnMachine_InternalDeallocateEntry(track, entry);',
                      '_hkAgentNnMachine_InternalDeallocateEntry(static_cast<hkpAgentNnTrack*>(track), entry);')
        s = s.replace('void __cdecl hkArrayUtil__reduce(void* mem, void* array, int sizeElem, void* inplaceMem, int newCapacity);', '')
        s = s.replace('hkArrayUtil__reduce(&', 'fnv_00c909d0::hkArrayUtil__reduce(')
        s = s.replace('void __cdecl hkAgentNnMachine_CopyAndRelinkAgentEntry(hkpAgentNnTrack* destTrack, hkpAgentNnEntry* entry);',
                      '#include "fnv_win32_hk_agent_track.inl"')
        # CD1E20 splice at the end; the tail memmove has zero length.
        span('track->m_sectors._insertAt(', 'track->m_bytesUsedInLastSector = appendee->', 0,
             '''auto& dest = track->m_sectors;
        auto& alloc = hkMemoryRouter::getInstance().heap();
        const int count = appendee->m_sectors.getSize();
        const int needed = dest.getSize() + count;
        if (needed > dest.getCapacity()) {
            const int twice = 2 * dest.getCapacity();
            hkArrayUtil::_reserve(alloc, &dest, needed > twice ? needed : twice, sizeof(hkpAgentNnSector*));
        }
        for (int i = 0; i < count; ++i)
            dest.m_data[dest.m_iElementCount++] = sectors[i];
        ''')
        return HEADER + s
    if path == OPS:
        s = s.replace('void __cdecl _hkAgentNnMachine_AppendTrack(void*, void*);', '')
        s = s.replace('void _hkAgentNnMachine_AppendTrack(void* m, void* w);', '')
        s = s.replace('void hkAgentNnMachine_CopyAndRelinkAgentEntry(int destTrack, int entry);', '')
        s = s.replace('void _hkAgentNnMachine_InternalDeallocateEntry(int track, int entry);', '')
        for left, right in (('&islandA->bytesUsedInLastSector', '&islandB->bytesUsedInLastSector'),
                            ('&apMotionObj->m_cc->bytesUsedInLastSector', '&esi')):
            s = s.replace('_hkAgentNnMachine_AppendTrack(' + left + ', ' + right + ');',
                          '_hkAgentNnMachine_AppendTrack(reinterpret_cast<hkpAgentNnTrack*>(' + left +
                          '), reinterpret_cast<hkpAgentNnTrack*>(' + right + '));')
        for target, operation in (('a3', 'CopyAndRelinkAgentEntry'), ('*(int*)(esi + 0xcc) + 0x58', 'CopyAndRelinkAgentEntry'),
                                  ('a1', 'InternalDeallocateEntry')):
            s = s.replace(operation + '(' + target + ', item);',
                          operation + '(reinterpret_cast<hkpAgentNnTrack*>(' + target +
                          '), reinterpret_cast<hkpAgentNnEntry*>(item));')
        return HEADER + s
    return s
