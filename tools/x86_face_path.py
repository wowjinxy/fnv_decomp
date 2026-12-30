"""Bind the PC 28-byte filename and the four independent cleanup paths."""
from x86_doors import block, edit
from x86_face_dimensions import MANAGER

MODEL = 'src/fallout_shared/facegen/bsfacegenmodel.cpp'
STAGE = 'src/staging/blk_00640000_od.cpp'
HEADER = '#include "fnv_win32_face_path.h"\n'
IMPORT = HEADER + 'using FnvFace::NarrowString;\n'


def face_path(s, path):
    if path == MANAGER:
        # Keep the unverified CTL reader's formal type and name local.
        return HEADER + block(s, 'struct NarrowString\n', '}  // namespace fnv_00650ea0', '''struct NarrowString : FnvFace::NarrowString
{
    using FnvFace::NarrowString::NarrowString;
};
static_assert(sizeof(NarrowString) == 28);

''')
    if path in (MODEL, MODEL.replace('.cpp', '_decls.h')):
        return IMPORT + block(s, 'class NarrowString\n', 'extern ModelLoader* g_modelLoader;', '')
    if path == 'src/staging/blk_00440000_od.cpp':
        return IMPORT + edit(s, 'struct NarrowString\n{\n    ~NarrowString();\n};\n', '')
    if path != STAGE:
        return s
    s = IMPORT + edit(s, 'struct NarrowString\n{\n    char* p;\n    ~NarrowString();\n};\n', '')
    s = edit(s, 'struct NarrowString\n{\n    ~NarrowString();\n};\n', '', 2)
    s = edit(s, '    char m_auiShapeKeys[27];\n    S_0065c6a0 m_data;', '    S_0065c6a0 m_data;')
    s = edit(s, '    FUN_0065edd0_t m_obj;', '    unsigned field1c;\n    FUN_0065edd0_t m_obj;')
    s = edit(s, '    ((FUN_0065edd0_t*)((char*)this + 0x20))->FUN_0044a040();', '    m_obj.FUN_0044a040();')
    s = edit(s, '// @fnv 0x0065ed70', 'static_assert(offsetof(FUN_0065ed70, m_data) == 0x1c);\n// @fnv 0x0065ed70')
    s = edit(s, '// @fnv 0x0065edd0', 'static_assert(offsetof(FUN_0065edd0_class, m_obj) == 0x20);\n// @fnv 0x0065edd0')
    # 65ED30 and 65ED50 destroy different embedded string fields.
    s = block(s, 'struct CIdvFilenameDestructorHelper\n', '// @fnv 0x0065ed30', '')
    s = block(s, 'struct CIdvFilenameDtorHelper\n', '// @fnv 0x0065ed50', '')
    s = edit(s, 'reinterpret_cast<CIdvFilenameDestructorHelper*>(reinterpret_cast<unsigned char*>(this) + 4)->NarrowString();',
             'reinterpret_cast<NarrowString*>(reinterpret_cast<char*>(this) + 4)->~NarrowString();')
    s = edit(s, '((CIdvFilenameDtorHelper*)((char*)this + 0x10))->Dtor();',
             'reinterpret_cast<NarrowString*>(reinterpret_cast<char*>(this) + 0x10)->~NarrowString();')
    s = edit(s, 'namespace fnv_0065ec10 {', '''struct FUN_0065ed30_class { void NarrowString_Thunk(); };
struct FUN_0065ed50_Class { void Dtor_Thunk(); };
namespace fnv_0065ec10 {''')
    s = edit(s, '    void* NarrowString_Thunk();\n', '')
    s = edit(s, '    NarrowString_Thunk();', '    reinterpret_cast<FUN_0065ed30_class*>(this)->NarrowString_Thunk();')
    s = edit(s, '    void Dtor_Thunk();\n', '')
    s = edit(s, '    Dtor_Thunk();\n    if (flags & 1)\n        Deallocate(this);',
             '    reinterpret_cast<FUN_0065ed50_Class*>(this)->Dtor_Thunk();\n    if (flags & 1)\n        operator delete(this);')
    # Move ecA0 below the destructor it actually calls, retaining its symbol.
    first = s.index('struct FUN_0065eca0_class\n')
    end = s.index('struct FUN_0065ecd0_class\n', first)
    tail = s[first:end]
    s = s[:first] + s[end:]
    tail = edit(tail, '    void __thiscall FUN_0065edd0();\n', '')
    tail = edit(tail, '    FUN_0065edd0();', '''    using fnv_0065edd0::FUN_0065edd0_class;
    reinterpret_cast<FUN_0065edd0_class*>(this)->~FUN_0065edd0_class();''')
    mark = '}  // namespace fnv_0065edd0\n'
    s = edit(s, mark, mark + '\n' + tail)
    s = edit(s, '    void __thiscall FUN_0065ed70();\n', '')
    return edit(s, '    FUN_0065ed70();', '''    using fnv_0065ed70::FUN_0065ed70;
    reinterpret_cast<FUN_0065ed70*>(this)->~FUN_0065ed70();''')
