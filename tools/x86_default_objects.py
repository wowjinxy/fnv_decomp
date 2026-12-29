"""Win32 0058DB10: use the typed default-object table and the TESForm flag."""
from x86_doors import edit


# Indices pushed by the PC callers, including the distinct child voice slots.
SLOTS = {
    'src/fallout/ai/actor_magic.cpp': (
        ('19', 'EVERY_ACTOR_ABILITY', 1), ('0x13', 'EVERY_ACTOR_ABILITY', 2)),
    'src/fallout/ai/highprocess.cpp': (('8', 'PERK_STRANGER_FACTION', 1),),
    'src/fallout/interface/menus/statsmenu.cpp': (
        ('0', 'STIMPAK', 1), ('0x15', 'DOCTOR_BAG', 1), ('2', 'RADX', 1), ('3', 'RADAWAY', 1)),
    'src/fallout/magic/magictarget.cpp': (('20', 'DRUG_EXPIRE_IMAGE_SPACE', 1),),
    'src/fallout_shared/tesdatahandler.cpp': (
        ('0x1f', 'SPOTTER_EFFECT', 1), ('0x20', 'ITEM_DETECTION_EFFECT', 1),
        ('0x21', 'CATEYE_MOBILE_EFFECT', 1)),
    'src/fallout_shared/tesnpc.cpp': (
        ('0x0e', 'PLAYERVOICE_MALE', 1), ('0x0f', 'PLAYERVOICE_MALE_CHILD', 1),
        ('0x10', 'PLAYERVOICE_FEMALE', 1), ('0x11', 'PLAYERVOICE_FEMALE_CHILD', 1)),
}


def default_objects(s, path):
    if path == 'include/BGSDefaultObjectManager.h':
        s = edit(s, 'enum DEFAULT_OBJECT;', '#include "DEFAULT_OBJECT.h"')
        s = edit(s, '    bool IsFormInitialized() const;\n', '')
        return edit(s, '    static TESForm* GetDefaultObjectByIndex(int aeObject);\n', '')
    if path == 'src/fallout_shared/bgsdefaultobjectmanager.cpp':
        # 004013E0 reads flag 8 at +8. Keep both original Instance calls.
        s = edit(s, 'if (!Instance()->IsFormInitialized())',
                 'if (!static_cast<const TESForm*>(Instance())->GetInitialized())')
        decl = 'TESForm* BGSDefaultObjectManager::GetDefaultObjectByIndex(DEFAULT_OBJECT aeObject)'
        return edit(s, decl, '''static_assert(sizeof(DEFAULT_OBJECT) == 4 && DEFAULT_OBJECT_DO_COUNT == 34);
static_assert(offsetof(TESForm, iFormFlags) == 8);
static_assert(offsetof(BGSDefaultObjectManager, m_apDefaultObjects) == 0x18);
static_assert(sizeof(BGSDefaultObjectManager) == 0xa0);

''' + decl)
    for value, name, count in SLOTS.get(path, ()):
        s = edit(s, f'GetDefaultObjectByIndex({value})',
                 f'GetDefaultObjectByIndex(DEFAULT_OBJECT_DO_{name})', count)
    return s
