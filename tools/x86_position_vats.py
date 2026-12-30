"""Separate 009C6C30's VATS receiver from the 32-byte point interpolator."""
from x86_doors import block, edit
from x86_position_data import POINT
from x86_vats_state import AI, HEADER

VATS = AI + 'combat/vats.cpp'
LOAD = 'src/fallout/misc/saveload/bgssaveloadmanager.cpp'
DECL = POINT.removesuffix('.cpp') + '_create.h'


def position_vats(text, path):
    if path == 'include/NiPoint3Interpolator.h':
        text = edit(text, 'size 0x20 (here 0x48)', 'size 0x20')
        text = edit(text, '    void CreateObject(int mode, bool force);\n', '')
        return block(text, '    union\n', '\n};', '''    NiPoint3 m_kValue;
    NiPosData* m_spPosData;
    unsigned int m_uiLastKeyIndex;''')
    if path == DECL:
        text = block(text, 'class StateNode\n', '#include "../../../../include/SettingT_GameSettingCollection_.h"',
                     HEADER + 'class ImageSpaceModifierInstance;\n'
                     'void ImageSpaceModifierInstance_Stop(ImageSpaceModifierInstance*);\n')
        text = block(text, '// pdb: class VATS,', 'class LightTarget\n', '')
        return edit(text, 'extern VATS DAT_011f2250;\n', '')
    if path == VATS:
        text = edit(text, 'reinterpret_cast<NiPoint3Interpolator*>(&DAT_011f2250)->CreateObject(0, true);',
                    'DAT_011f2250.FUN_009c6c30(0, true);')
        return edit(text, '((NiPoint3Interpolator*)this)->CreateObject(4, false);',
                    'reinterpret_cast<VATS*>(this)->FUN_009c6c30(4, false);')
    if path == LOAD:
        return edit(text, 'reinterpret_cast<NiPoint3Interpolator*>(&DAT_011f2250)->CreateObject(0, false);',
                    'DAT_011f2250.FUN_009c6c30(0, false);')
    if path != POINT:
        return text
    text = edit(text, '// The original point3 allocation is 0x20 bytes; the shared union also describes VATS state.',
                '// Only position, data and the cached key index follow the base.')
    text = block(text, '// Switches on state (and force)', '    if (state != reinterpret_cast<int&>',
                 '''// @fnv 0x009c6c30
// PC +08 is VATS::eMode. The callers in the VATS menu already use this name.
void VATS::FUN_009c6c30(int state, bool force)
{
''')
    text = edit(text, 'reinterpret_cast<int&>(m_fLastTime)', 'eMode', 3)
    text = edit(text, 'state10->BGSCameraShot_FreeCamera();', 'FnvReleaseVATSCamera(pCamera);')
    for suffix, field, count in (
        ('0c', 'pCameraList', 1), ('10', 'pCamera', 2), ('14', 'fCameraTimer', 1),
        ('18', 'fCameraMinTimer', 1), ('1c', 'pFirstProjectile', 1), ('20', 'pLastProjectile', 1),
        ('28', 'pImagespaceMod', 6), ('2c', 'pTransitionImagespaceMod', 9),
        ('38', 'bFirstVatsAttack', 1), ('3c', 'iKillCount', 1),
        ('40', 'pUnEquipWeapon', 6), ('44', 'pUnEquipExtra', 5),
    ):
        text = edit(text, 'state' + suffix, field, count)
    for field in ('pImagespaceMod', 'pTransitionImagespaceMod'):
        text = edit(text, f'ImageSpaceModifierInstance_Stop({field});',
                    f'ImageSpaceModifierInstance_Stop(reinterpret_cast<ImageSpaceModifierInstance*>({field}));', 2)
    # Keep the existing trigger and setter ABI until their local DOF views
    # can be replaced together with the other users of 0052A440 / 005BBD60.
    text = edit(text, 'pTransitionImagespaceMod = ImageSpaceModifierInstanceRB_Trigger(',
                'pTransitionImagespaceMod = reinterpret_cast<ImageSpaceModifierInstanceRB*>(ImageSpaceModifierInstanceRB_Trigger(')
    text = edit(text, '&NiPoint2(DAT_01016248, DAT_01016248), 0.0f);',
                '&NiPoint2(DAT_01016248, DAT_01016248), 0.0f));')
    text = edit(text, 'pTransitionImagespaceMod->ImageSpaceModifierInstance_SetPermanent(true);',
                'reinterpret_cast<ImageSpaceModifierInstanceDOF*>(pTransitionImagespaceMod)'
                '->ImageSpaceModifierInstance_SetPermanent(true);')
    return edit(text, '#include "nipoint3interpolator_create.h"', '''#include "nipoint3interpolator_create.h"
static_assert(sizeof(NiPoint3Interpolator) == 0x20);
static_assert(offsetof(NiPoint3Interpolator, m_kValue) == 0x0c);
static_assert(offsetof(NiPoint3Interpolator, m_spPosData) == 0x18);
static_assert(offsetof(NiPoint3Interpolator, m_uiLastKeyIndex) == 0x1c);''')
