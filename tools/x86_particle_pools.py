"""Win32 mesh-particle factory, pool reservation and stream dispatch."""
from x86_doors import block, edit

MAIN = 'src/gamebryo2.2/corelibs/nimain/'
PARTICLE = 'src/gamebryo2.2/corelibs/niparticle/'


def particle_pools(text, path):
    if path == MAIN + 'niparticlesdata.cpp':
        return text + '''
// 010A05E4 slots 20/21: 00A8A9A0/00A8A9B0 tail calls.
void NiParticlesData::LinkObject(NiStream& stream)
{
    NiGeometryData::LinkObject(stream);
}

bool NiParticlesData::RegisterStreamables(NiStream& stream)
{
    return NiGeometryData::RegisterStreamables(stream);
}
'''
    if path == PARTICLE + 'nipsysdata_o2_variant.cpp':
        return text + '''
// 010BE254 slots 20/21: 00A7B7D0/00A75F00 tail calls.
void NiPSysData::LinkObject(NiStream& stream)
{
    NiParticlesData::LinkObject(stream);
}

bool NiPSysData::RegisterStreamables(NiStream& stream)
{
    return NiParticlesData::RegisterStreamables(stream);
}

// Slot 42 (00C24EA0) reserves an index, despite the reconstructed name.
// The helper zero-extends the 16-bit result, including 0xffff on failure.
unsigned short NiPSysData::GetParticleVertexCount()
{
    return static_cast<unsigned short>(GetAvailableParticleIndex(this));
}

void NiPSysData::vf43()
{
    NiPSysData::ResolveAddedParticles();
}
'''
    if path == 'include/NiMeshPSysData.h':
        for name in ('WriteToStream', 'ProcessClone_00c30920', 'RegisterStreamables_00c30940',
                     'IsEqual_00c30970', 'ResolveAddedParticles_00c30a90', 'LinkObject_00c30b70',
                     'FUN_00c30c00', 'CreateClone_00c30c50'):
            line, = (s for s in text.splitlines() if ' ' + name + '(' in s)
            text = edit(text, line + '\n', '')
        return text
    if path != PARTICLE + 'nimeshpsysdata.cpp':
        return text
    # 00C30CA0 / 00C30C50 both construct the same 0x98-byte object.
    text = '#include <new>\n' + text
    for owner in ('BSFadeNode', 'NiMemObject'):
        text = edit(text, owner + '::operator new(0x98)',
                    'NiMemObject::operator new(sizeof(NiMeshPSysData))')
    text = edit(text, '((NiMeshPSysData*)pMemory)->FUN_00c30c00()',
                '::new (pMemory) NiMeshPSysData')
    text = edit(text, 'static_cast<NiMeshPSysData*>(object)->FUN_00c30c00()',
                '::new (object) NiMeshPSysData')
    # 010C07EC: use the actual virtuals, not similarly named nonvirtual methods.
    for old, new in (('CreateClone_00c30c50', 'MakeClone'), ('LinkObject_00c30b70', 'LinkObject'),
                     ('RegisterStreamables_00c30940', 'RegisterStreamables'),
                     ('ProcessClone_00c30920', 'ProcessClone'), ('WriteToStream', 'SaveBinary'),
                     ('ResolveAddedParticles_00c30a90', 'vf43')):
        text = edit(text, 'NiMeshPSysData::' + old + '(', 'NiMeshPSysData::' + new + '(')
    text = edit(text, '((NiPSysData*)this)->NiPSysData::RegisterStreamables', 'NiPSysData::RegisterStreamables')
    return block(text, 'struct Mesh308Compat', 'class C30AE0ObjectPtr', '''
// 00C30970: PC checks the parent first, then invokes slot 23 on the node.
bool NiMeshPSysData::IsEqual(NiObject* object) const
{
    if (!NiPSysData::IsEqual(object))
        return false;
    auto* other = static_cast<NiMeshPSysData*>(object);
    return m_spParticleMeshes.m_pObject->IsEqual(other->m_spParticleMeshes.m_pObject);
}

static_assert(sizeof(NiMeshPSysData) == 0x98);
static_assert(offsetof(NiMeshPSysData, m_spParticleMeshes) == 0x7c);
static_assert(offsetof(NiMeshPSysData, m_bFillPoolsOnLoad) == 0x80);
static_assert(offsetof(NiMeshPSysData, m_uiDefaultPoolSize) == 0x84);
static_assert(offsetof(NiMeshPSysData, m_kPools) == 0x88);

''')
