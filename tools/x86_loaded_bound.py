"""Recover the Win32 LoadedAreaBound lifetime and its four Clear callers."""
from x86_doors import block, edit

OWNER = 'src/havok/unplaced/loadedareabound.cpp'
HEADER = 'include/LoadedAreaBound.h'
UPDATE = 'src/staging/blk_00620000_o2_od_oy_noo2_variant.cpp'
OLD = 'src/staging/blk_00620000_od.cpp'


def loaded_bound(text, path):
    if path == HEADER:
        text = block(text, '// pdb: class LoadedAreaBound,', '    void LoadedAreaBound_Update(', '''\
#include "NiPointer.h"
#include "NiTMap.h"
class bhkRigidBody;

class LoadedAreaBound : public NiRefObject
{
  public:
    LoadedAreaBound(float offset, float depth, float height, float damping);
    ~LoadedAreaBound() override;
    void Clear();
    NiPointer<NiRefObject> layers[6]; // Only the intrusive base is needed for release.
    TESObjectCELL* cell;
    NiTMap<bhkRigidBody*, unsigned short> bodies;
    float boundOffset, boundDepth, sideWallHeightOffset, velocityDampen;
''')
        return text + '''
static_assert(sizeof(LoadedAreaBound) == 0x44);
static_assert(offsetof(LoadedAreaBound, layers) == 8);
static_assert(offsetof(LoadedAreaBound, cell) == 0x20);
static_assert(offsetof(LoadedAreaBound, bodies) == 0x24);
static_assert(offsetof(LoadedAreaBound, boundOffset) == 0x34);
static_assert(offsetof(LoadedAreaBound, velocityDampen) == 0x40);
'''
    if path == OWNER:
        return '#define FNV64_NIPOINTER_INLINE_BODIES\n' + block(
            text, '// Calls FUN_006270f0, then deletes this', 'struct Refr;\n',
            '#include "fnv_win32_loaded_bound.inl"\n\n')
    if path == OLD:
        # The two table addresses certify the map instantiation even where the
        # adjacent guessed PDB comment describes a different key/value pair.
        text = block(text, 'extern "C" int DAT_0104e130;', 'struct Tmp\n', '')
        text = block(text, 'extern int DAT_0104e150;', 'extern int DAT_0104e190;', '')
        text = block(text, 'struct Unk629a50\n', 'namespace fnv_00629b40 {', '')
        text = block(text, 'extern int DAT_0104e170;\n// Sets the vtable, stores count',
                     'struct FUN_00629f10_Class\n', '')
        text = block(text, '// RTTI at vtable 0x0104e170 identifies', 'extern "C" void NiFreeAlias', '')
        return block(text, "// Destructor for the map class that calls RemoveAll to clear all entries.\n"
                     "// RTTI at vtable 0x0104e150", "// Forward this container's begin iterator", '')
    if path == 'src/fallout_shared/tes.cpp':
        text = block(text, 'namespace fnv_00628da0 {', 'struct CellOutdoorQuery :', '')
        text = block(text, 'struct ResX\n', '// @fnv 0x00459750', '')
        text = edit(text, '(*(fnv_00459750::SubX*)((char*)this + 0xc0)).Modelloader_GetReferencedThis()->FUN_00628da0();',
                    'spLoadedAreaBound->Clear();')
        text = block(text, 'struct ReloadLoaded\n', 'struct ReloadPlayerCheck\n', '')
        text = edit(text, '    ReloadNode loadedNode;', '    NiPointer<LoadedAreaBound> loadedNode;')
        text = edit(text, 'if (loadedNode.Modelloader_GetReferencedThis())', 'if (loadedNode.m_pObject)')
        return edit(text, 'reinterpret_cast<ReloadLoaded*>(loadedNode.Modelloader_GetReferencedThis())->FUN_00628da0();',
                    'loadedNode->Clear();')
    if path == 'src/fallout_shared/teswater.cpp':
        return edit(text, '((LoadedAreaBound*)spLoadedAreaBound)->FUN_00628da0();',
                    'spLoadedAreaBound->Clear();')
    if path == UPDATE:
        text = '#include "LoadedAreaBound.h"\n' + edit(text, '    void FUN_00628da0();\n', '')
        return edit(text, '        FUN_00628da0();', '''        reinterpret_cast<LoadedAreaBound*>(this)->Clear();''')
    return text
