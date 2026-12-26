"""Bind PC contact restoration to the native physics system, entry and world."""
from x64_hk_entry import CONTACT, UTIL


def port_contact_load(s, path):
    def span(begin, end, count, replacement=''):
        nonlocal s
        start = s.index(begin)
        stop = s.index(end, start)
        assert s[start:stop].count('// @fnv ') == count, (path, begin)
        s = s[:start] + replacement + s[stop:]

    if path in (UTIL + 'serialize/hkpphysicsdata.cpp', UTIL + 'serialize/hkpphysicsdata_ehsc_noehsc_variant.cpp'):
        s = s.replace('void __cdecl RunWithLocalContext(void*, void*, void*) throw();',
                      '#include "fnv_win32_hk_contact_load.h"')
        span('struct ContactOptions\n', 'struct PhysicsDataExt :', 0)
        s = s.replace('ContactOptions opts;', 'ContactLoadInput opts;')
        for offset, name in zip(('00', '01', '04', '08', '09', '0a'),
                                ('removeFailed', 'clearUserData', 'resolve', 'fireAdded', 'fireCallback', 'includeCollidables')):
            s = s.replace('opts.m_' + offset, 'opts.' + name)
        return s.replace('RunWithLocalContext(&opts, this->m_systems.m_data[i], world);',
                         'hkpSaveContactPointsUtil_loadContactPoints(&opts, '
                         'static_cast<hkpPhysicsSystemWithContacts*>(this->m_systems.m_data[i]), world);')
    if path == CONTACT + 'hkpsavecontactpointsutil_ehsc_noehsc_variant.cpp':
        span('struct LocalContext\n', 'struct BSAudio', 0, '#include "fnv_win32_hk_contact_load.h"\n')
    if path != CONTACT + 'hkpsavecontactpointsutil.cpp':
        return s

    span('struct FUN_00dce8d0_class\n', 'void __cdecl hkBoxBoxAgent3_process(', 1)
    span('struct LocalContext\n', 'void __cdecl hkArrayUtil__reserve(void* mem, void* array, unsigned int', 3)
    span('namespace fnv_00dce8f0 {', 'int __cdecl hkpSaveContactPointsUtil_deserializeCollisionEntry(Resolver*', 1)
    span('int __cdecl hkpSaveContactPointsUtil_deserializeCollisionEntry(Resolver*',
         '#include "fnv_win32_hk_track.inl"', 1, '#include "fnv_win32_hk_contact_load.inl"\n')
    span('struct Arg0\n', 'struct P5\n', 0)
    span('struct S_00dcda40_Block\n', '#include "fnv_win32_hk_contact_load.inl"', 1)
    restore = '#include "fnv_win32_hk_restore_entry.inl"'
    assert s.count(restore) == 1
    s = s.replace(restore, restore + '\n#include "fnv_win32_hk_contact_save.inl"')
    span('// The memory router stores its heap allocator at offset 0x10.',
         'void __cdecl hkBoxBoxAgent3_process(', 0)
    span('namespace DceAccess {', 'struct ContactListDce\n', 0)
    s = s.replace('#include "../../../../../../include/BSAudio.h"\n', '')
    s = s.replace('BSAudio* __cdecl _FUN_00c85750();', '')
    s = s.replace('DceAccess::hkMemoryRouter_getInstance()', 'hkMemoryRouter::getInstancePtr()')
    for name in ('pSvc', 'rf'):
        s = s.replace('BSAudio* ' + name + ' =', 'auto* ' + name + ' =')
    s = s.replace('hkArrayUtil__reserve(&alloc, this, newcap, 1);',
                  'hkArrayUtil::_reserve(alloc, this, newcap, 1);')
    s = '\n'.join(line for line in s.split('\n') if 'void hkArrayUtil__reserve(' not in line
                  and 'void __cdecl hkArrayUtil__reserve(' not in line)
    s = s.replace('NodeDce* entity', 'hkpEntity* entity')
    s = s.replace('(NodeDce*)pResolved', 'reinterpret_cast<hkpEntity*>(pResolved)')
    s = s.replace('Arg0* input, NodeDce* serializedEntryIn', 'ContactLoadInput* input, hkpSerializedAgentNnEntry* serializedEntryIn')
    for body in ('entityA', 'entityB'):
        s = s.replace(body + '->m_0cc', 'reinterpret_cast<int>(' + body + '->m_simulationIsland)')
        s = s.replace(body + '->m_0e8', 'static_cast<int>(' + body + '->m_motion.m_type)')
        s = s.replace(body + '->u010', body + '->m_kCollidable')
        s = s.replace(body + '->m_008', body + '->m_world')
        s = s.replace(body + '->m_204', body + '->m_contactListeners.m_iElementCount')
    for old, new in {'01': 'clearUserData', '08': 'fireAdded', '09': 'fireCallback', '0a': 'includeCollidables'}.items():
        s = s.replace('input->m_' + old, 'input->' + new)
    s = s.replace('reinterpret_cast<hkpSerializedAgentNnEntry*>(serializedEntryIn)', 'serializedEntryIn')
    s = s.replace('reinterpret_cast<hkpSerializedTrack1nInfo*>(&serializedEntryIn->unk0114)',
                  '&serializedEntryIn->m_trackInfo')
    s = s.replace('c->m_3c->m_block = serializedEntryIn->m_030;',
                  'static_assert(sizeof(Big30) == 32 && offsetof(NodeG, m_block) == 16);\n'
                  '            std::memcpy(&c->m_3c->m_block, &serializedEntryIn->m_atom.m_info, sizeof(Big30));')
    for old, new in {
        '019': 'agentType', '024': 'atom.m_numContactPoints', '02c': 'atom.m_maxNumContactPoints',
        '028': 'atom.m_numUserDatasForBodyA', '029': 'atom.m_numUserDatasForBodyB',
        '050': 'propertiesStream.m_data', '05c': 'contactPoints.m_data',
        '068': 'cpIdMgr.m_data', '06c': 'cpIdMgr.m_iElementCount',
    }.items():
        s = s.replace('serializedEntryIn->m_' + old, 'serializedEntryIn->m_' + new)
    return s
