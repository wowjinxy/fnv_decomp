"""Win32 sound-list lifetime and handle padding on removal."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_curve_owners import definition
from x86_sound_list import MAP, REFERENCE, SOUND


def run():
    ctor = source(REFERENCE)
    check('sound_list', '\n'.join([
        '#include <cassert>\n#include <cstring>\n#include <new>\n#include "BSSoundHandle.h"\n#include "BSSimpleList.h"',
        ctor[ctor.index('// @fnv 0x0057bd10'):ctor.index('struct TESTopic;\nstruct FUN_0057bd40_shell')],
        method(source('src/fallout/interface/listbox.h'), 'BSSoundHandle& BSSoundHandle::operator=('),
        definition(source('src/bsmenu/tile_ob1_variant.cpp'), 'inline BSSoundHandle::~BSSoundHandle()'),
        'template<> BSSimpleList<BSSoundHandle>::~BSSimpleList();',
        method(source(MAP), 'template<> void BSSimpleList<BSSoundHandle>::RemoveAll()\n'),
        method(source(SOUND), 'template<> BSSimpleList<BSSoundHandle>::~BSSimpleList()\n'),
        TEST,
    ]), ('include/BSSimpleList.h',))


TEST = r'''
using Sounds = BSSimpleList<BSSoundHandle>;
template<> BSSimpleList<BSSoundHandle>::BSSimpleList() : m_item(17u), m_pkNext(nullptr) {}
int main()
{
    alignas(BSSoundHandle) unsigned char raw[12];
    memset(raw, 0x93, sizeof(raw));
    auto* handle = new(raw) BSSoundHandle(0xf1234567u);
    assert(handle->iSoundID == 0xf1234567u && !handle->bAssumeSuccess && !handle->eState);
    assert(raw[5] == 0x93 && raw[6] == 0x93 && raw[7] == 0x93);
    handle->~BSSoundHandle();
    Sounds root;
    auto* bytes = reinterpret_cast<unsigned char*>(&root.m_item);
    bytes[5] = bytes[6] = bytes[7] = 0xa6;
    root.m_item.bAssumeSuccess = true;
    root.m_item.eState = BSSoundHandle::ASSUMED_STATE_PAUSED;
    root.m_pkNext = new Sounds;
    root.m_pkNext->m_pkNext = new Sounds;
    root.RemoveAll();
    assert(!root.m_pkNext && !root.m_item.iSoundID && !root.m_item.bAssumeSuccess && !root.m_item.eState);
    assert(bytes[5] == 0xa6 && bytes[6] == 0xa6 && bytes[7] == 0xa6);
    root.RemoveAll();
    root.m_pkNext = new Sounds;
}
'''


if __name__ == '__main__':
    run()
