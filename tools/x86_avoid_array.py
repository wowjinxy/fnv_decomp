"""Recover the Win32 PathingAvoidNodeArray primary and NiRefObject entries."""
from hashlib import sha256
from x86_doors import block, edit

ROOT = 'src/fallout_shared/pathfinding/pathingrequest'
ARRAY = 'include/PathingAvoidNodeArray.h'
STAGING = 'src/staging/blk_006e0000_od.cpp'

# Only this instantiation has its two tables and pre-base Clear verified.
OWNER = '''template<>
class BSSimpleArrayRefCounted<PathingAvoidNode, 1024> :
    public BSSimpleArray<PathingAvoidNode, 1024>, public NiRefObject {
public:
    BSSimpleArrayRefCounted();
    ~BSSimpleArrayRefCounted() override;
};

'''

LIFETIME = '''#include "fnv_win32_avoid_array.inl"
// 006E3960, 006E39D0. MSVC emits 006E3A50 and the -10h 006E3F10
// deleting entry. Clear before the NiRefObject destructor runs.
AvoidOwner::BSSimpleArrayRefCounted() = default;
AvoidOwner::~BSSimpleArrayRefCounted() { Clear(true); }

'''

DERIVED = '''#include "PathingAvoidNodeArray.h"
// 006E3850 and 006E38B0 own the two final tables, including the
// 006E3880 deleting destructor and its 006E3F20 NiRefObject entry.
PathingAvoidNodeArray::PathingAvoidNodeArray() = default;
PathingAvoidNodeArray::~PathingAvoidNodeArray() = default;
'''


def avoid_array(text, path):
    if path == ARRAY:
        text = edit(text, 'class PathingAvoidNode;\nclass PathingAvoidNode;\n',
                    'class PathingAvoidNode;\n' + OWNER)
        return block(text, '    // vftable 0x0106d1e4:', '    PathingAvoidNode* BSSimpleArray_', '')
    if path == ROOT + '_decls.h':
        return block(text, 'extern unsigned char DAT_0106d1d8;', 'class PathingAvoidPointerView', '')
    if path == ROOT + '.cpp':
        text = edit(text, 'reinterpret_cast<PathingAvoidNodeArray*>(new PathingAvoidNodeArrayStorage)',
                    'new PathingAvoidNodeArray')
        text = block(text, '// Calls Destruct on this, frees the object with operator delete',
                     'void __fastcall FUN_006e2620', LIFETIME)
        text = block(text, 'struct FUN_006e3a80\n', '// @fnv 0x006e2620', '')
        return block(text, 'struct BSSimpleArray_PathingAvoidNode_1024\n', '// @fnv 0x006dad70', '')
    if path == ROOT + '_o2_variant.cpp':
        if sha256(text.encode()).hexdigest() != '3926dad941f0bec038db10767e3aab34b9907b331e85ff0ce63fa26f5756834a':
            raise ValueError('Check 006E3F20 source coverage')
        return DERIVED
    if path == ROOT + 'los.cpp':
        return block(text, 'struct C006e39d0\n', '// @fnv 0x006e5890', '')
    if path == STAGING:
        text = block(text, 'struct FUN_006e3a80\n', '// @fnv 0x006e5ee0', '')
        return block(text, 'struct FUN_006e3ab0\n', 'void __cdecl operator delete(void*, void*);', '')
    return text
