"""Win32 legacy particle data loaders and default construction."""
from x86_doors import block, edit
from x86_particle_pools import MAIN, PARTICLE


def particle_factories(text, path):
    if path == MAIN + 'nimainsdm.cpp':
        # 00A89DB2 / 00A89F53, 00A89FB0, 00A89F35.
        for old, new, labels in (
            ('NiParticlesData_CreateObject', 'NiParticlesData_CreateObject',
             ('NiAutoNormalParticlesData', 'NiParticlesData')),
            ('CreateObj_a96', 'CreateOldRotatingParticlesData', ('NiRotatingParticlesData',)),
            ('NiParticleMeshesData_CreateObject', 'NiParticleMeshesData_CreateObject', ('NiParticleMeshesData',)),
        ):
            text = edit(text, f'void __cdecl {old}();', f'NiObject* __cdecl {new}();')
            for label in labels:
                text = edit(text, f'FUN_00a64900("{label}", {old});',
                            f'NiStream::RegisterObjectLoader("{label}", {new});')
        return text
    if path == 'include/NiGeometryData.h':
        return edit(text, '    NiGeometryData(unsigned short,', '    NiGeometryData();\n    NiGeometryData(unsigned short,')
    if path == MAIN + 'nigeometrydata.cpp':
        # The ID and bound are not initialized by this overload.
        return '#define FNV_X86_POINTER_DEFAULT\n#define FNV_X86_POINTER_DTOR\n' + block(
            text, 'struct NiAdd\n', 'void __cdecl __Dummy_00b6fef0(', '''// 00A67C00
NiGeometryData::NiGeometryData()
    : m_usVertices(0), m_usDataFlags(0), m_usDirtyFlags(0), m_pkVertex(nullptr),
      m_pkNormal(nullptr), m_pkColor(nullptr), m_pkTexture(nullptr),
      m_pkBuffData(nullptr), m_ucKeepFlags(0), m_ucCompressFlags(0),
      m_bVBLocked(false), m_bVBLockWrite(false), m_bSaveVertexData(true)
{
    SetDataConsistency(MUTABLE);
}

static_assert(sizeof(NiGeometryData) == 0x40);
static_assert(offsetof(NiGeometryData, m_spAdditionalGeomData) == 0x30);
static_assert(offsetof(NiGeometryData, m_bSaveVertexData) == 0x3c);

''')
    if path == PARTICLE + 'nipsysdata_o2_variant.cpp':
        return block(text, '// The default geometry constructor is not declared', '// @fnv 0x00a967e0', '')
    if path == MAIN + 'niparticlesdata.cpp':
        text = '#include <new>\n' + block(text, 'void __fastcall FUN_00a67c00(void* object);',
                                         'void __cdecl _delete(void*, unsigned int);', '''
// 00A963F0: render-order and depth scratch pointers are not written here.
NiParticlesData::NiParticlesData()
    : m_bIsOldRotatingParticlesObject(false), m_pfRadii(nullptr), m_usActive(0),
      m_pfSizes(nullptr), m_pkRotations(nullptr), m_pfRotationAngles(nullptr),
      m_pkRotationAxes(nullptr), m_pucTextureIndices(nullptr), m_pkSubTextureOffsets(nullptr),
      m_ucSubTextureOffsetCount(0)
{
    SetDataConsistency(MUTABLE);
    m_bSaveVertexData = false;
}

static_assert(sizeof(NiParticlesData) == 0x70);
static_assert(offsetof(NiParticlesData, m_bIsOldRotatingParticlesObject) == 0x40);
static_assert(offsetof(NiParticlesData, m_pfRadii) == 0x4c);
static_assert(offsetof(NiParticlesData, m_ucSubTextureOffsetCount) == 0x6c);

// 00A96600
NiObject* __cdecl NiParticlesData_CreateObject()
{
    void* storage = NiMemObject::operator new(sizeof(NiParticlesData));
    return storage ? ::new (storage) NiParticlesData : nullptr;
}

''')
        return block(text, 'void* __cdecl Object_DispatchCommandFour(unsigned int uiSize);',
                     'inline bool EqualParticleRotation(', '''// 00A96660. The PC writes +40 unconditionally after the allocation branch.
NiObject* __cdecl CreateOldRotatingParticlesData()
{
    auto* data = static_cast<NiParticlesData*>(NiParticlesData_CreateObject());
    data->m_bIsOldRotatingParticlesObject = true;
    return data;
}

''')
    if path == PARTICLE + 'nimeshpsysdata.cpp':
        return edit(text, 'kStream.ReadLinkIDStub();', 'kStream.ReadLinkID();')
    if path == 'include/NiParticleMeshesData.h':
        for name in ('LoadBinary_00a98a10', 'RegisterStreamables_00a98a80', 'SaveBinary_00a98ab0',
                     'LinkObject_00a98d60', 'IsMeshNodeEqual'):
            line, = (s for s in text.splitlines() if ' ' + name + '(' in s)
            text = edit(text, line + '\n', '')
        return text
    if path == MAIN + 'niparticlemeshesdata.cpp':
        text = edit(text, '#include "../../../../include/NiLinesData.h"', '')
        text = edit(text, 'stream.ResetStreamState();', 'stream.ReadLinkID();')
        text = edit(text, 'base NiLinesData streamables', 'base NiParticlesData streamables')
        text = edit(text, '((NiLinesData*)this)->NiLinesData::', 'NiParticlesData::', 2)
        for name in ('LoadBinary_00a98a10', 'RegisterStreamables_00a98a80', 'SaveBinary_00a98ab0',
                     'LinkObject_00a98d60'):
            text = edit(text, 'NiParticleMeshesData::' + name, 'NiParticleMeshesData::' + name.split('_')[0])
        text = block(text, 'bool NiParticleMeshesData::IsMeshNodeEqual(', '// @fnv 0x00a98d60', '''
bool NiParticleMeshesData::IsEqual(NiObject* object) const
{
    if (!NiParticlesData::IsEqual(object))
        return false;
    auto* other = static_cast<NiParticleMeshesData*>(object);
    return m_spParticleMeshes.m_pObject->IsEqual(other->m_spParticleMeshes.m_pObject);
}

''')
        return block(text, 'NiParticleMeshesData* __cdecl NiParticleMeshesData_CreateObject()',
                     'struct FUN_0096ad30_This', '''NiObject* __cdecl NiParticleMeshesData_CreateObject()
{
    static_assert(sizeof(NiParticleMeshesData) == 0x78);
    static_assert(offsetof(NiParticleMeshesData, m_spParticleMeshes) == 0x70);
    void* storage = NiMemObject::operator new(sizeof(NiParticleMeshesData));
    auto* data = storage ? ::new (storage) NiParticleMeshesData : nullptr;
    data->m_bIsOldRotatingParticlesObject = true;
    return data;
}

''')
    return text
