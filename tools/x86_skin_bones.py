"""Share the Win32 skin reads and borrowed bone array without changing its ownership."""
from x86_doors import block, edit
from x86_scene_lock import NI

SKIN = NI + 'niskininstance.cpp'
DISMEMBER = NI + 'bsdismemberskininstance_o2_variant.cpp'
HEADER = 'include/NiSkinInstance.h'
BIPED = 'src/fallout_shared/bipedanim.cpp'
ACTOR = 'src/fallout/ai/actor.cpp'
FACE = 'src/fallout_shared/tesnpc.cpp'
DECAL = 'src/fallout_shared/tempeffects/bstempeffectgeometrydecal.cpp'
FACE_MODEL = 'src/staging/blk_00640000_od.cpp'

READS = '''
#include <cstddef>
#include "NiSkinPartition.h"
static_assert(offsetof(NiSkinInstance, m_pSkinData) == 0x08);
static_assert(offsetof(NiSkinInstance, m_pkSkinMeshPartition) == 0x0c);
static_assert(offsetof(NiSkinInstance, m_ppBones) == 0x14);
static_assert(offsetof(NiSkinData, m_uiBoneCount) == 0x44);

// The skin uses these otherwise unrelated shared PC reads:
// 005585E0: NiPointer at +8, 008041A0: count at +44, 00825C00: array at +14.
NiSkinData* NiSkinInstance::GetSkinData()
{
    return static_cast<NiSkinData*>(m_pSkinData.m_pObject);
}

unsigned int NiSkinData::GetBoneCount()
{
    return m_uiBoneCount;
}

NiAVObject** NiSkinInstance::GetBones()
{
    return m_ppBones;
}

// 0043B230 reads the pointer at +0C, 004ADDC0 assigns it via 0066B0D0.
NiSkinPartition* NiSkinInstance::GetSkinPartition()
{
    return static_cast<NiSkinPartition*>(m_pkSkinMeshPartition.m_pObject);
}

void NiSkinInstance::SetSkinPartition(NiSkinPartition* partition)
{
    m_pkSkinMeshPartition = partition;
}
'''

SET_BONE = '''// @fnv 0x004adda0
void NiSkinInstance::SetBone(unsigned int uiIndex, NiAVObject* pkBone)
{
    m_ppBones[uiIndex] = pkBone;
}

'''


def skin_bones(text, path):
    if path == HEADER:
        text = block(text, '    NiSkinPartition* NiObjectNET_GetControllers();\n',
                     '    FaceObject** FUN_00825c00();\n', '    void SetSkinPartition(NiSkinPartition*);\n')
        text = edit(text, '    FaceObject* GetControllers() const;\n', '')
        text = edit(text, '    NiSkinData* GetData();\n', '')
        text = edit(text, '    FaceObject** FUN_00825c00();\n', '')
        text = edit(text, '    void SetBone(unsigned int index, FaceObject* bone);\n', '')
        return edit(text, 'NiObject** m_ppBones;', 'NiAVObject** m_ppBones;')
    if path == SKIN:
        text = edit(text, 'm_ppBones = (NiObject**)', 'm_ppBones = (NiAVObject**)', 2)
        text = edit(text, 'm_ppBones[i] = kStream.GetLoadedObject();',
                    'm_ppBones[i] = static_cast<NiAVObject*>(kStream.GetLoadedObject());')
        text = edit(text, '? pkClonedObject : m_ppBones[i];',
                    '? static_cast<NiAVObject*>(pkClonedObject) : m_ppBones[i];')
        return text + READS
    if path == DISMEMBER:
        text = edit(text, 'm_ppBones = (NiObject**)', 'm_ppBones = (NiAVObject**)')
        return edit(text, 'm_ppBones[i] = (NiObject*)', 'm_ppBones[i] = (NiAVObject*)')
    if path == ACTOR:
        return edit(text, 'reinterpret_cast< ::NiAVObject**>(geometry->FUN_00825c00())',
                    'geometry->GetBones()')
    if path == BIPED:
        text = block(text, 'struct FUN_004adda0_shell : public NiSkinInstance\n', 'struct DummyArr\n', SET_BONE)
        text = block(text, 'struct DummyArr\n', '#include "fnv_scene_names.h"', '')
        text = edit(text, '((NiSkinPartition*)((NiObjectNET*)skinned.geom->GetSkinInstance())->GetControllers())',
                    'skinned.geom->GetSkinInstance()->GetSkinPartition()', 2)
        text = edit(text, '->BSMultiBound_SetShape(', '->SetSkinPartition(')
        text = block(text, 'struct SkinDataProbe\n', 'struct SkinInstanceProbe : NiSkinInstance\n', '')
        text = edit(text, '(unsigned int)((LowProcess*)skinned.skin->GetSkinData())->LowProcess::GetActiveCombatTarget()',
                    'skinned.skin->GetSkinData()->GetBoneCount()')
        text = edit(text, '(NiAVObject**)((TimeGlobal*)skinned.skin)->GetTimeStamp()', 'skinned.skin->GetBones()')
        return edit(text, 'reinterpret_cast<SkinDataProbe*>(geometry->GetData())->FUN_008041a0()',
                    'geometry->GetSkinData()->GetBoneCount()')
    if path == FACE:
        text = edit(text, '->NiGeometry_GetSkinInstance()->GetControllers()',
                    '->NiGeometry_GetSkinInstance()->GetSkinPartition()', 2)
        text = edit(text, '->BSMultiBound_SetShape((NiSkinInstance*)', '->SetSkinPartition((NiSkinPartition*)')
        text = block(text, 'struct FaceSkinData\n', 'struct FaceExtraModel\n', '')
        text = edit(text, '#include "../../include/NiSkinInstance.h"',
                    '#include "../../include/NiSkinInstance.h"\n#include "../../include/NiSkinData.h"')
        text = edit(text, 'FaceObject** ba = l->FUN_00825c00();', 'NiAVObject** ba = l->GetBones();')
        return edit(text, 'reinterpret_cast<FaceSkinData*>(l->GetSkinData())->FUN_008041a0()',
                    'l->GetSkinData()->GetBoneCount()')
    if path == FACE_MODEL:
        text = edit(text, 'pObjectInstance->NiObjectNET_GetControllers()', 'pObjectInstance->GetSkinPartition()', 2)
        return edit(text, 'pObjectInstance->BSMultiBound_SetShape(', 'pObjectInstance->SetSkinPartition(')
    if path == DECAL:
        return edit(text, 'arr1->BSMultiBound_SetShape(', 'arr1->SetSkinPartition(', 2)
    return text
