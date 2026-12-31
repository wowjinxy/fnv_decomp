"""Win32 Gamebryo map-pair lifetime and default copy policy."""
from x86_doors import block, edit

BIPED = 'src/fallout_shared/bipedanim.cpp'
DEFAULTS = 'src/staging/blk_00440000_od.cpp'
HEADER = '#include "fnv_win32_clone_process.h"\n'
VIEWS = {
    'src/bsshader/bsshadermanager.cpp': ('struct CopyMap', 'struct Color3', 'NiObjectCopyInfo'),
    'src/bsshader/watershaderproperty.cpp': ('struct B6AB20Map', 'struct B6AB20Object', 'B6AB20CloningProcess'),
    'src/fallout/interface/menus/racesexmenu.cpp': ('class FGNameBuffer', 'struct FGPoint2', 'FGNameBuffer'),
    'src/fallout/misc/main.cpp': ('struct NiObjectCopyInfo', 'struct FUN_00875e40_Clone', 'NiObjectCopyInfo'),
    'src/staging/blk_004e0000_od.cpp': ('class CopyInfo4EE', 'class Base4EE;', 'CopyInfo4EE'),
}
OBJECT = 'src/staging/blk_00a40000_o2.cpp'
SHAPE = 'src/staging/blk_00ca0000_o2_rtm_variant.cpp'


def biped(s):
    s = block(s, 'struct PA\n{', 'struct FUN_004ad240_c\n{', '''#include "NiTPointerMap.h"
static_assert(sizeof(NiTPointerMap<NiObject*, NiObject*>) == 0x10);
static_assert(sizeof(NiTPointerMap<NiObject*, bool>) == 0x10);

// @fnv 0x004ad0c0
void FnvCloneState::Initialize(unsigned int hashSize)
{
    m_pCloneMap = new NiTPointerMap<NiObject*, NiObject*>(hashSize);
    m_pProcessMap = new NiTPointerMap<NiObject*, bool>(hashSize);
    m_eCloneCopyMode = NiObjectNET_GetDefaultCopyType();
    m_cAppendChar = NiObjectNET_GetDefaultAppendCharacter();
}

// @fnv 0x004ad1d0
void FnvCloneState::Release()
{
    delete m_pCloneMap;
    delete m_pProcessMap;
}

''')
    s = edit(s, 'struct FUN_004ad240_c\n{\n    char pad[0x10];',
             'struct FUN_004ad240_c : FnvCloneMaps\n{\n    using FnvCloneMaps::FnvCloneMaps;')
    s = edit(s, 'void __fastcall Bipedanim_ReleaseStorage_004ad1d0(void*);',
             'static_assert(sizeof(FUN_004ad240_c) == 0x1c && offsetof(FUN_004ad240_c, x) == 0x10);')
    s = edit(s, 'Bipedanim_ReleaseStorage_004ad1d0(p);', 'static_cast<FnvCloneState*>(p)->Release();')
    s = edit(s, 'extern int DAT_011f4300;\n', '')
    s = block(s, 'namespace fnv_004ad1c0 {', 'extern ::NiFixedString* DAT_011c61e8;', '''static char DAT_011a94a8 = '$';

// @fnv 0x004ad1c0
char __cdecl NiObjectNET_GetDefaultAppendCharacter()
{
    return DAT_011a94a8;
}

''')
    s = block(s, 'namespace fnv_004ad050 {', '}  // namespace fnv_004ad050', '''namespace fnv_004ad050 {
struct FUN_004ad050 : FUN_004ad240_c
{
    explicit FUN_004ad050(float);
};

// @fnv 0x004ad050
FUN_004ad050::FUN_004ad050(float afScale) : FUN_004ad240_c(257)
{
    SetScale(afScale);
}
''')
    return s


def clone_process(s, relative):
    if relative == DEFAULTS:
        return HEADER + edit(s, 'extern int DAT_011f4300;', 'int DAT_011f4300 = 0;')
    if relative == BIPED:
        return HEADER + biped(s)
    if relative in VIEWS:
        # Preserve each existing reference type at the downstream call boundary.
        begin, end, view = VIEWS[relative]
        tag = 'class' if begin.startswith('class') else 'struct'
        return HEADER + block(s, begin + '\n{', end, f'''{tag} {view} : public FnvCloneMaps
{{
  public:
    using FnvCloneMaps::FnvCloneMaps;
}};
static_assert(sizeof({view}) == 0x10);
''')
    if relative == OBJECT:
        # Do not emit ~CloningProcess: that label also occurs on the longer
        # BS process elsewhere. A5D6xx already has explicit inline cleanup.
        s = block(s, 'class CloneMapA5d6\n{', '// Constructs a CloningProcess', '''class CloningProcess : public FnvCloneState
{
  public:
    explicit CloningProcess(unsigned int n) { Initialize(n); }
};
static_assert(sizeof(CloningProcess) == 0x10);

''')
        return HEADER + edit(s, 'delete kCloning.m_pCloneMap;\n    delete kCloning.m_pProcessMap;',
                             'kCloning.Release();')
    if relative == SHAPE:
        s = block(s, 'struct CopyMap\n{', 'struct ScaleShapeData\n{', '')
        s = edit(s, 'struct CloneProcess : Init', 'struct CloneProcess : FnvCloneMaps')
        s = edit(s, 'CloneProcess(unsigned n) : Init(n)', 'CloneProcess(unsigned n) : FnvCloneMaps(n)')
        return HEADER + edit(s, 'extern "C" void __cdecl hkMalleableConstraintCinfo_ApplyScale',
                             'static_assert(sizeof(CloneProcess) == 0x1c && offsetof(CloneProcess, scaleX) == 0x10);\n'
                             'extern "C" void __cdecl hkMalleableConstraintCinfo_ApplyScale')
    return s
