"""Use the actual Win32 geometry and face model receivers in decal and NPC code."""
from x86_doors import block, edit
from x86_skin_bones import DECAL, FACE

MODEL = 'src/fallout_shared/facegen/bsfacegenmodel.cpp'
HEADER = 'include/BSFaceGenModel.h'
MODEL_READ = '''
#include <cstddef>
static_assert(offsetof(BSFaceGenModel, pMeshData) == 0x08);
static_assert(offsetof(FaceGenGeometryModel, m_pRenderedNodeEntry) == 0x10);

// @fnv 0x006072c0
NiSkinInstance* BSFaceGenModel::GetSkinInstance()
{
    if (!pMeshData || !pMeshData->m_pRenderedNodeEntry.m_pObject)
        return nullptr;
    return pMeshData->m_pRenderedNodeEntry.m_pObject->GetSkinInstance();
}
'''


def face_geometry(text, path):
    if path == HEADER:
        return edit(text, '    bool HasMorphs();',
                    '    bool HasMorphs();\n    class NiSkinInstance* GetSkinInstance();')
    if path == MODEL:
        return text + MODEL_READ
    if path == FACE:
        # Keep the three calls through slot +94; this is a model, not a path.
        text = block(text, 'namespace fnv_006072c0 {', 'struct FUN_008b78c0_shell\n',
                     '#include "BSFaceGenModel.h"\n\n')
        text = block(text, 'struct FaceExtraModel\n', 'struct FaceExtraData\n', '')
        text = edit(text, 'virtual FaceExtraModel* GetModelFilePath();',
                    'virtual BSFaceGenModel* GetModel();', 2)
        text = edit(text, 'extra->GetModelFilePath()', 'extra->GetModel()', 3)
        text = edit(text, '->BSFaceGenModel_GetSkinInstance()', '->GetSkinInstance()', 2)
        text = edit(text, '    NiSkinInstance* NiGeometry_GetSkinInstance();\n', '')
        text = edit(text, '    FaceGeometryData* NiGeometry_GetModelData();\n', '')
        text = edit(text, 'aNode5->NiGeometry_GetSkinInstance()',
                    'reinterpret_cast<NiTriBasedGeom*>(aNode5)->GetSkinInstance()', 5)
        return edit(text, 'aNode5->NiGeometry_GetModelData()',
                    'reinterpret_cast<FaceGeometryData*>(reinterpret_cast<NiTriBasedGeom*>(aNode5)->GetModelData())', 2)
    if path == DECAL:
        # The returned objects still have local views for the data iterators.
        text = block(text, 'struct GeomObj\n', 'struct CtrlObj\n', '')
        text = block(text, 'struct MidObj\n', 'struct Entry4\n', '')
        text = edit(text, '    DSkin* NiGeometry_GetSkinInstance();\n', '')
        text = edit(text, '    DGeometryData* NiGeometry_GetModelData();\n', '')
        geom = 'static_cast<NiGeometry*>(spTargetGeom.operator->())'
        text = edit(text, '((GeomObj*)((const char*)spTargetGeom.operator->()))->NiGeometry_GetSkinInstance()',
                    geom + '->GetSkinInstance()')
        text = edit(text, '((DGeometry*)spTargetGeom.operator->())->NiGeometry_GetSkinInstance()',
                    'reinterpret_cast<DSkin*>(' + geom + '->GetSkinInstance())')
        text = edit(text, '(SkinX*)geom->NiGeometry_GetSkinInstance()',
                    'reinterpret_cast<SkinX*>(reinterpret_cast<NiGeometry*>(geom)->GetSkinInstance())')
        text = edit(text, '((MidObj*)((const char*)spTargetGeom.operator->()))->NiGeometry_GetModelData()',
                    'reinterpret_cast<ChainObj*>(' + geom + '->GetModelData())', 8)
        return edit(text, '((DGeometry*)spTargetGeom.operator->())->NiGeometry_GetModelData()',
                    'reinterpret_cast<DGeometryData*>(' + geom + '->GetModelData())', 4)
    return text
