"""Use the same Win32 property lock in traversal, geometry and cloning."""
from x86_atomic_exchange import EXTRA
from x86_doors import edit, block

NI = 'src/gamebryo2.2/corelibs/nimain/'
AV = NI + 'niavobject.cpp'
GEOMETRY = NI + 'nigeometry.cpp'
CLONE = 'src/staging/blk_00a40000_o2.cpp'
HEADER = '#include "fnv_win32_scene_lock.h"\n'
STORAGE = 'FUN_0040fbf0_shell g_scenePropertyLock;'
LOCK = 'g_scenePropertyLock.BSSpinLock_Lock(nullptr);'
UNLOCK = 'g_scenePropertyLock.Unlock();'


def scene_lock(text, path):
    if path == EXTRA:
        text = edit(text, '''struct FUN_0040fbf0_shell : public RecursiveSpinLock
{
    void BSSpinLock_Lock(char*);
};''', HEADER.rstrip())
        return text
    if path == AV:
        # FB5640 initializes both words to zero, as does RecursiveSpinLock.
        text = edit(text, '''struct FUN_0040fbf0_shell
{
    void BSSpinLock_Lock(char* name);
};''', STORAGE)
        text = edit(text, 'extern unsigned int DAT_011f42a0;\nextern unsigned int DAT_011f42a4;\n', '')
        text = edit(text, '((FUN_0040fbf0_shell*)&DAT_011f42a0)->BSSpinLock_Lock(0);', LOCK)
        text = edit(text, '''DAT_011f42a4--;
    if (DAT_011f42a4 == 0)
    {
        DAT_011f42a0 = 0;
    }''', UNLOCK)
        text = block(text, 'struct A170Lock\n', 'struct A170Heap\n', '')
        text = edit(text, 'fnv_00a5a170::DAT_011f42a0.BSSpinLock_Lock(0);', LOCK)
        text = edit(text, 'fnv_00a5a170::DAT_011f42a0.Unlock();', UNLOCK)
    elif path == GEOMETRY:
        text = edit(text, 'extern unsigned int DAT_011f42a0;\n', '', 2)
        text = edit(text, 'extern unsigned int DAT_011f42a4;\n', '')
        text = edit(text, '((RecursiveSpinLock*)&DAT_011f42a0)->Lock(0);', LOCK)
        # A80B13 pushes the zero register on the non-exact-type branch.
        text = edit(text, '((RecursiveSpinLock*)&DAT_011f42a0)->Lock((const char*)shader);', LOCK)
        text = edit(text, 'if (--DAT_011f42a4 == 0)\n        DAT_011f42a0 = 0;', UNLOCK)
        text = edit(text, 'if (--DAT_011f42a4 == 0)\n                DAT_011f42a0 = (unsigned int)shader;', UNLOCK)
    elif path == CLONE:
        text = block(text, 'struct FUN_00a5abe0_lock\n', 'struct FUN_00a5abe0_node\n', '')
        text = edit(text, 'DAT_011f42a0.BSSpinLock_Lock(0);', LOCK)
        text = edit(text, '''DAT_011f42a0.m_uiItemCount--;
    if (DAT_011f42a0.m_uiItemCount == 0)
    {
        DAT_011f42a0.m_pOwnerObject = 0;
    }''', UNLOCK)
    else:
        return text
    return HEADER + text
