"""Win32 C1F550 mesh emitter: own paired arrays and dispatch by actual geometry skin."""
from x86_doors import block, edit
from x86_particle_loaders import PARTICLE
from x86_screen_camera import pointer_arrays


def mesh_emitter(text, path):
    if path == 'src/unmapped/nitarray.cpp':
        # Keep C1E9A0 and C1F360 here, including the existing tail initialization.
        text = block(text, 'GeometryPtr* FUN_00c1d740(unsigned int ItemUpdateArray);',
                     '// @fnv 0x00c1e9a0', '#include "fnv_win32_screen_arrays.h"\n')
        text = edit(text, 'FUN_00c1d740(this->m_usMaxSize)',
                    'FnvScreenCamera::Allocate<GeometryPtr>(this->m_usMaxSize)')
        i = text.index('// @fnv 0x00c1e9a0')
        end = text.index('\n}', i)
        return text[:i] + edit(text[i:end], 'ReleaseObjectArray(pSaveBase);',
                               'FnvScreenCamera::Release(pSaveBase);') + text[end:]
    if path == 'src/gamebryo2.2/corelibs/nimain/nidefaultavobjectpalette.cpp':
        # C1F550 was misfiled here, with a primitive second array and a zero axis.
        return block(text, 'struct BC1F550Point3', '#include "fnv_win32_palette.inl"', '')
    if path != PARTICLE + 'nipsysmeshemitter.cpp':
        return text

    text = '#define FNV64_NIPOINTER_INLINE_BODIES\n' + text
    text = block(text, 'extern int g_01202500;\n\n// @fnv 0x00c1f4f0', '// @fnv 0x00c1fa30', '')
    text = edit(text, 'extern double DAT_01011588;\nextern double DAT_01016ff0;',
                'static constexpr double DAT_01011588 = 0.5, DAT_01016ff0 = 1.5;')
    arrays = pointer_arrays([('EmitterGeometry', 'NiGeometry', '00c1d7e0'),
                             ('EmitterSkin', 'NiPSysMeshEmitter::NiSkinnedEmitterData', '00c1d8b0')],
                            external_resize=('EmitterGeometry',))
    text = block(text, 'void __cdecl ReleaseObjectArray(void*);', 'void* __cdecl Object_DispatchCommandFour(unsigned int);',
                 '#include "fnv_win32_mesh_emitter.h"\n' + arrays + '''
#include "fnv_win32_mesh_emitter.inl"
static constexpr double DAT_01029790 = 32767.0;
''')
    text = block(text, 'struct Host_c1d170', '// @fnv 0x00c1d170', '')
    text = edit(text, 'bool Host_c1d170::EnsureSkinPartition',
                'bool NiPSysMeshEmitter::NiSkinnedEmitterData::EnsureSkinPartition')
    text = edit(text, 'm_spPartition = pkPartition;', 'partition = reinterpret_cast<NiObject*>(pkPartition);')
    text = block(text, 'class C1E8E0Object;', 'typedef NiPoint3 (NiMatrix3::*SharedRotatePoint)', '')
    text = block(text, 'struct MeshEmitter_c1cf50', '// @fnv 0x00c1cf50', '')
    text = edit(text, 'void MeshEmitter_c1cf50::', 'void NiPSysMeshEmitter::')
    text = edit(text, '&object->m_kWorld', '&m_pkTarget->m_kWorld')
    text = edit(text, 'speed + speedVariation *', 'm_fSpeed + m_fSpeedVar *', 2)
    text = block(text, 'struct Sub54_c1f880', 'extern "C" void __cdecl FUN_00c31750();', '')
    text = block(text, 'extern int g_01202500;', '#include <math.h>', '')
    text = block(text, 'struct C1d9e0_Emitter :', '// @fnv 0x00c1d9e0', '')
    text = edit(text, 'C1d9e0_Emitter::PickRandomVertex', 'NiPSysMeshEmitter::EmitFromVertex')
    text = block(text, 'struct CloneOut', 'extern "C" void _ReadWriteBarrier(void);', '')
    text = unskinned(text)
    text = skinned(text)
    text = text.replace('extern int __cdecl FUN_00ecadb8();', '').replace('int __cdecl FUN_00ecadb8();', '')
    return text.replace('GetRandomNumber()', 'std::rand()').replace('FUN_00ecadb8()', 'std::rand()')


def unskinned(text):
    # C1DAE0 and C1EB20 have identical three-float arithmetic and geometry views.
    text = block(text, 'struct MeshEmitterCandidate : FUN_00c1f5f0_shell\n{\n    bool __thiscall PickEmitterParticle',
                 '// @fnv 0x00c1dae0', '')
    text = block(text, 'template <class T>\ninline unsigned int NiBinaryStreamLoad(',
                 '// @fnv 0x00c1eb20', '')
    text = edit(text, '}  // namespace fnv_00c1eb20', '')
    for old, new in [('PickEmitterParticle', 'EmitFromEdge'), ('EmitFromMesh', 'EmitFromFace')]:
        begin = text.index('bool MeshEmitterCandidate::' + old)
        end = text.index('\n}', begin) + 2
        body = text[begin:end]
        suffix = body[body.index('{')+1:]
        suffix = suffix.replace('reinterpret_cast<EmitterLayout*>(this)->velocityType', 'velocityMode')
        suffix = suffix.replace('reinterpret_cast<EmitterLayout*>(this)->emissionType', 'emissionMode')
        suffix = suffix.replace('return PickEmitterParticle(geometry, position, velocity);',
                                'return EmitFromEdge(geometry, point, motion);')
        suffix = suffix.replace('ComputeEmitterParticleTransform(geometry, position, velocity);',
                                'ComputeEmitterParticleTransform(geometry, point, motion);')
        text = edit(text, body, 'bool NiPSysMeshEmitter::' + new +
                    '''(NiGeometry* geometry, NiPoint3& point, NiPoint3& motion)
{
    static_assert(sizeof(MeshPoint) == sizeof(NiPoint3));
    auto& position = reinterpret_cast<MeshPoint&>(point);
    auto& velocity = reinterpret_cast<MeshPoint&>(motion);''' + suffix)
    return text


def skinned(text):
    # C1D230 takes the geometry's skin instance, NOT the emitter data record.
    # Narrow the three local partition views to the original 2Ch stride.
    text = block(text, 'namespace fnv_00c1dec0 {', 'struct SkinRecord', '''
template<class Record>
static void SampleVertex(NiPoint3& p, NiPoint3& v, NiGeometry* item, NiSkinInstance* skin,
                         Record* record, int index)
{
    static_assert(sizeof(Record) == 0x2c);
    SkinVertex(&p, &v, reinterpret_cast<Arg3Obj*>(item), reinterpret_cast<Arg4Obj*>(skin),
               reinterpret_cast<Arg5Obj*>(record), index);
}
''')
    text = block(text, 'struct GeometryExtra', '// @fnv 0x00c1dec0',
                 'NiPoint3 __cdecl FUN_004a3760(float, const NiPoint3&);\n')
    text = block(text, 'bool SkinEmitter::NiPSysMeshEmitter_EmitFromSkinnedVertex', '    if (!container)',
                 '''bool NiPSysMeshEmitter::EmitFromSkinnedVertex(NiSkinnedEmitterData* entry, NiGeometry* pkGeomEmitter,
                                               NiPoint3& kPosition, NiPoint3& kVelocity)
{
    if (!pkGeomEmitter || !pkGeomEmitter->IsTriBasedGeometry())
        return false;
    auto* container = reinterpret_cast<SkinContainer*>(entry->partition.m_pObject);
''')
    text = edit(text, 'pkSkinEmitterData->container->records', 'container->records')
    text = edit(text, 'UnitRandom()', 'float(double(std::rand()) / DAT_01029790)', 2)
    text = edit(text, 'NiSkinnedEmitterData* data = pkGeomEmitter->emitterData;',
                'auto* data = pkGeomEmitter->m_spSkinInstance.m_pObject;')
    text = edit(text, 'SkinVertex(&localPosition, &localVelocity,', 'SampleVertex(localPosition, localVelocity,')
    text = edit(text, 'unk74 == 0 && pkGeomEmitter->extra->hasData != 0',
                'velocityMode == 0 && pkGeomEmitter->m_spModelData.m_pObject->m_pkNormal != nullptr')
    text = edit(text, '}  // namespace fnv_00c1dec0', '')

    text = block(text, 'struct MySkinInstance', 'struct MyPoint3', '')
    text = block(text, 'struct EmitterAccessor', '// @fnv 0x00c1e4e0', '')
    text = edit(text, 'EmitterAccessor::SampleSkinPartitionTriangle(NiSkinInstance* pkSkinInstance',
                'NiPSysMeshEmitter::EmitFromSkinnedEdge(NiSkinnedEmitterData* entry')
    text = edit(text, '((MyGeomVtbl*)pkGeometry)->GetModelData()', 'pkGeometry->IsTriBasedGeometry()')
    text = edit(text, '((MySkinInstance*)pkSkinInstance)->m_pkSkinMeshPartition',
                'reinterpret_cast<MySkinPartition*>(entry->partition.m_pObject)', 3)
    text = edit(text, 'this->NiPSysMeshEmitter_EmitFromSkinnedVertex(pkSkinInstance,', 'EmitFromSkinnedVertex(entry,')
    text = edit(text, 'NiSkinnedEmitterData* pkData = reinterpret_cast<NiSkinnedEmitterData*>(pkGeometry->m_spSkinInstance.m_pObject);',
                'auto* pkData = pkGeometry->m_spSkinInstance.m_pObject;')
    text = edit(text, 'this->SkinVertex(', 'SampleVertex(', 2)
    text = edit(text, 'this->m_iEmissionDirection', 'velocityMode')
    text = edit(text, 'this->m_iEmissionType', 'emissionMode')

    text = block(text, 'class MeshReconstruction :', '// @fnv 0x00c1e080', '')
    text = edit(text, 'MeshReconstruction::NiPSysMeshEmitter_EmitFromSkinnedEdge(NiSkinInstance* pkSkinEmitterData',
                'NiPSysMeshEmitter::EmitFromSkinnedFace(NiSkinnedEmitterData* entry')
    text = edit(text, 'reinterpret_cast<GeometryCapability*>(pkGeomEmitter)->HasUsableSkinData()',
                'pkGeomEmitter->IsTriBasedGeometry()')
    text = edit(text, 'pkSkinEmitterData->m_pSkinData.m_pObject', 'entry->partition.m_pObject', 2)
    text = edit(text, 'NiPSysMeshEmitter_EmitFromSkinnedVertex(pkSkinEmitterData,', 'EmitFromSkinnedVertex(entry,')
    text = edit(text, 'NiSkinnedEmitterData* data = reinterpret_cast<NiSkinnedEmitterData*>(pkGeomEmitter->m_spSkinInstance.m_pObject);',
                'auto* data = pkGeomEmitter->m_spSkinInstance.m_pObject;')
    text = edit(text, 'SkinVertex(triangle.', 'SampleVertex(triangle.', 3)
    text = edit(text, 'GetVelocitySpaceMode()', 'velocityMode')
    return edit(text, 'GetVelocityMode()', 'emissionMode')
