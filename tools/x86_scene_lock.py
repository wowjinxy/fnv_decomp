"""Share Win32 lock acquisition, keeping the scene and pool locks distinct."""
from x86_atomic_exchange import EXTRA, POOL_LOCK
from x86_curve_owners import definition
from x86_doors import edit, block

NI = 'src/gamebryo2.2/corelibs/nimain/'
AV = NI + 'niavobject.cpp'
GEOMETRY = NI + 'nigeometry.cpp'
CLONE = 'src/staging/blk_00a40000_o2.cpp'
HEADER = '#include "fnv_win32_scene_lock.h"\n'
STORAGE = 'RecursiveSpinLock g_scenePropertyLock;'
LOCK = 'g_scenePropertyLock.Lock(nullptr);'
UNLOCK = 'g_scenePropertyLock.Unlock();'


def scene_lock(text, path):
    if path == EXTRA:
        text = edit(text, '''struct FUN_0040fbf0_shell : public RecursiveSpinLock
{
    void BSSpinLock_Lock(char*);
};''', HEADER.rstrip())
        # 40FBF0 is the same acquisition routine for all lock instances.
        return edit(text, 'void FUN_0040fbf0_shell::BSSpinLock_Lock(char* apName)',
                    'void RecursiveSpinLock::Lock(const char* apName)')
    if path == POOL_LOCK:
        # The C5C160 variant carried its own inline copy. Keep its distinct
        # allocator pool storage, not a second definition of the method.
        text = edit(text, 'unsigned int __cdecl FUN_0040fc90();\n', '')
        return edit(text, definition(text, 'inline void RecursiveSpinLock::Lock('), '')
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
        # Other units use these helpers too. Emit them independently of
        # the removed property's private casts, even with /Zc:inline.
        text = edit(text, '__forceinline NP::~NP()', 'NP::~NP()')
        # A5AAC0 and A5B230 are the same property-list operation. The
        # private AnimIdle / RefObjB versions do not describe its types.
        text = block(text, 'template <> NiPointer<AnimIdle>&\nNiPointer<AnimIdle>::operator=',
                     'extern int DAT_0101dce4;',
                     'template NiPointer<AnimIdle>& NiPointer<AnimIdle>::operator=(AnimIdle*);\n\n')
        text = '#include <new>\n' + block(
            text, 'struct FUN_00a5abe0_lock\n', 'struct FUN_00a5b790_cls\n',
            '#include "fnv_win32_clone_properties.inl"\n#include "fnv_win32_remove_property.inl"\n\n')
    elif path == 'src/fallout_shared/havok/teshavokutilities.cpp':
        return block(text, 'class Target62B\n', 'struct BGSAcousticSpace;\n',
                     '#include "fnv_win32_assign_collision.inl"\n\n')
    else:
        return text
    return HEADER + text
