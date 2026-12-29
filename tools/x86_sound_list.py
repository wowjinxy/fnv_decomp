"""Win32: own the embedded sound handle separately from queue node types."""
from x86_doors import block, edit

MAP = 'src/fallout/interface/menus/mapmenu.cpp'
SOUND = 'src/staging/blk_00760000_od.cpp'
CONTAINER = 'src/staging/blk_00740000_od.cpp'
REFERENCE = 'src/fallout_shared/tesobjectrefr.cpp'
HANDLES = 'src/bsaudio/bssoundhandle.cpp'


def sound_list(text, path):
    if path == REFERENCE:
        return block(text, 'struct FUN_0057bd10_S\n', 'struct TESTopic;\nstruct FUN_0057bd40_shell',
                     '#include "../../include/BSSoundHandle.h"\n')
    if path == HANDLES:
        return text + '''
// @fnv 0x0057bd10
BSSoundHandle::BSSoundHandle(unsigned int id)
    : iSoundID(id), bAssumeSuccess(false), eState(ASSUMED_STATE_INITIALIZED)
{
}
'''
    if path == CONTAINER:
        text = block(text, 'struct FUN_0057bd10_S\n', 'extern int DAT_011d93fc;',
                     '#include "../../include/BSSoundHandle.h"\n')
        text = edit(text, '    GlobalObject_0041a250 obj100;', '    BSSoundHandle obj100;')
        text = edit(text, '        FUN_0057bd10_S tmp(0);\n        obj100.Assign(tmp);',
                    '        obj100 = BSSoundHandle(0u);')
        return edit(text, '// @fnv 0x0075b0d0',
                    'static_assert(offsetof(FUN_0075b0d0, obj100) == 0x100);\n// @fnv 0x0075b0d0')
    if path not in (MAP, SOUND):
        return text
    depth = '../../../../' if path == MAP else '../../'
    text = f'''#include "{depth}include/BSSoundHandle.h"
#include "{depth}include/BSSimpleList.h"
template<> void BSSimpleList<BSSoundHandle>::RemoveAll();
template<> BSSimpleList<BSSoundHandle>::~BSSimpleList();
static_assert(sizeof(BSSimpleList<BSSoundHandle>) == 16);
static_assert(offsetof(BSSimpleList<BSSoundHandle>, m_pkNext) == 12);
''' + text
    if path == MAP:
        # The first twelve bytes are the value, not a task pointer at +4.
        return block(text, 'struct HandlerRegistration\n', '// @fnv 0x00796a80',
                     '''// @fnv 0x0076b7a0
template<> void BSSimpleList<BSSoundHandle>::RemoveAll()
{
    while (m_pkNext) {
        auto* next = m_pkNext->m_pkNext;
        m_pkNext->m_pkNext = nullptr;
        delete m_pkNext;
        m_pkNext = next;
    }
    m_item = BSSoundHandle(0u);
}

''')
    return block(text, 'struct FUN_0076b8a0_class\n', 'namespace fnv_0076b900 {',
                 '''// @fnv 0x0076b8a0
template<> BSSimpleList<BSSoundHandle>::~BSSimpleList()
{
    RemoveAll();
}

''')
