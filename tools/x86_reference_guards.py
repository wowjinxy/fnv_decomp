"""Separate the unrelated Guard classes in the Win32 build."""
import re
from x86_curve_owners import definition
from x86_doors import edit

CELL = 'src/fallout_shared/tesobjectcell.cpp'
LOCK = 'src/fallout/interface/menus/lockpickmenu.cpp'
LOCAL = {
    'src/fallout_shared/speedtree/bstreenode_o2_variant.cpp': ('MultiSphereConstructionGuard', 4),
    'src/staging/blk_00aa0000_od_ob1_variant.cpp': ('RequestListGuard', 4),
    'src/staging/blk_00ac0000_od_ob1_variant.cpp': ('InputStreamGuard', 3),
}


def reference_guards(text, path):
    if path in LOCAL:
        name, expected = LOCAL[path]
        result, count = re.subn(r'\bGuard\b', name, text)
        if count != expected:
            raise ValueError(f'Unexpected Guard references in {path}')
        return result
    # PC 552526 / 78E858 -> 633C90; 55254A / 78E8EC -> 45CEC0.
    # Preserve the cell queue's argument type and one-pointer ABI.
    if path == CELL:
        text = edit(text, definition(text, 'struct Guard\n') + ';',
                    '''struct Guard : NiPointer<NiRefObject>
{
    explicit Guard(void* node) : NiPointer<NiRefObject>(static_cast<NiRefObject*>(node)) {}
};
static_assert(sizeof(Guard) == 4);''')
        text = edit(text, definition(text, 'Guard::Guard('), '')
        text = edit(text, definition(text, 'Guard::~Guard('), '')
    if path == LOCK:
        text = '#define FNV64_NIPOINTER_INLINE_BODIES\n' + text
        text = edit(text, definition(text, 'struct Guard : SingletonGetter') + ';',
                    'static_assert(sizeof(NiPointer<NiRefObject>) == 4);')
        expr = 'reinterpret_cast<ObjD*>(InterfaceManager_GetSingleton())->RaceSexMenu_GetProjectorFile()'
        text = edit(text, 'Guard g(' + expr + ');',
                    'NiPointer<NiRefObject> g(static_cast<NiRefObject*>(' + expr + '));')
        text = edit(text, 'g.Modelloader_GetReferencedThis()', 'g.m_pObject', 2)
        # 78E8D5 -> 66B0D0 clears the accumulator before popping cull mode.
        text = edit(text, 'g.FUN_0066b0d0(0);', 'g = static_cast<NiRefObject*>(nullptr);')
    return text
