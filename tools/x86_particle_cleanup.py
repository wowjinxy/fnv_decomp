"""Win32 geometry and particle data destruction. No second deleting wrapper."""
from x86_doors import block, edit
from x86_particle_pools import MAIN, PARTICLE

ALLOC = '#include "fnv_native_allocator.h"\n'


def particle_cleanup(text, path):
    if path == MAIN + 'nigeometrydata.cpp':
        # 00A68800 is the compiler's scalar deleting destructor; use the
        # class's existing NiMemObject sized delete and real base chain.
        text = block(text, 'void __cdecl __Dummy_00b6fef0(void*, unsigned int);',
                     'struct FUN_00a725d0_shell\n', '')
        text = block(text, 'void __cdecl _delete(void* p, unsigned int size);\nnamespace fnv_00a67c70',
                     'struct NiBoundProxy', '''// 00A67C70
NiGeometryData::~NiGeometryData()
{
    if (NiRenderer::ms_pRenderer)
        NiRenderer::ms_pRenderer->PurgeGeometryData(this);
    if (auto* extra = m_spAdditionalGeomData.m_pObject)
    {
        extra->DecRefCount();
        m_spAdditionalGeomData.m_pObject = nullptr;
    }
    if (geometryGroup)
    {
        if (m_pkVertex) geometryGroup->DecRefCount();
        if (m_pkNormal) geometryGroup->DecRefCount();
        if (m_pkColor) geometryGroup->DecRefCount();
        if (m_pkTexture) geometryGroup->DecRefCount();
    }
    else
    {
        g_memoryManager.Deallocate(m_pkVertex);
        g_memoryManager.Deallocate(m_pkNormal);
        g_memoryManager.Deallocate(m_pkColor);
        g_memoryManager.Deallocate(m_pkTexture);
    }
    // NiPointer releases any replacement installed during buffer cleanup.
    // NiObject/NiRefObject destructors then do the final accounting.
}

''')
        text = edit(text, 'extern NiObjectGroup* DAT_011f4880;', '', 3)
        text = edit(text, 'extern void* DAT_011f4880;', '')
        text = edit(text, '// @fnv 0x00a669c0',
                    'static NiObjectGroup* geometryGroup = nullptr; // 011F4880\n// @fnv 0x00a669c0')
        return edit(text, 'DAT_011f4880', 'geometryGroup', 4)
    if path == MAIN + 'niparticlesdata.cpp':
        text = edit(text, '    void* Destroy(unsigned int flags);', '')
        text = block(text, 'void __cdecl _delete(void*, unsigned int);', '// Copies the last active particle', '''
// 00A96800 -> 00A67C70. Array storage and NiMalloc buffers are distinct.
NiParticlesData::~NiParticlesData()
{
    _NiFree_00aa10f0(m_pfRadii);
    _NiFree_00aa10f0(m_pfSizes);
    g_memoryManager.Deallocate(m_pkRotations);
    _NiFree_00aa10f0(m_pfRotationAngles);
    g_memoryManager.Deallocate(m_pkRotationAxes);
    if (m_ausRenderOrder) g_memoryManager.Deallocate(m_ausRenderOrder);
    if (m_afDepths) g_memoryManager.Deallocate(m_afDepths);
    if (m_pucTextureIndices) _NiFree_00aa10f0(m_pucTextureIndices);
    if (m_pkSubTextureOffsets) _NiFree_00aa10f0(m_pkSubTextureOffsets);
}

''')
        text = edit(text, 'void __cdecl _NiFreeAlias(void* p);', '')
        return ALLOC + edit(text, '_NiFreeAlias(', '_NiFree_00aa10f0(')
    if path == PARTICLE + 'nipsysdata_o2_variant.cpp':
        text = block(text, 'extern int DAT_010be254;\nvoid _NiFreeAlias(void*);',
                     '// Reconstruction of FUN_00c24d20.', '''// 00C24EF0 -> 00A96800
NiPSysData::~NiPSysData()
{
    g_memoryManager.Deallocate(m_pkParticleInfo);
    _NiFree_00aa10f0(m_pfRotationSpeeds);
}

''')
        text = edit(text, 'extern int DAT_010be254;', '')
        text = edit(text, 'void _NiFreeAlias(void*) throw();', '')
        return ALLOC + edit(text, '_NiFreeAlias(', '_NiFree_00aa10f0(')
    if path == 'include/NiMeshPSysData.h':
        text = edit(text, '    void __thiscall FUN_00c309d0();', '')
        return edit(text, '    void* __thiscall FUN_00c30bd0(unsigned int);', '')
    if path == PARTICLE + 'nimeshpsysdata.cpp':
        text = block(text, 'void __cdecl operator delete(void* p, size_t size);',
                     '// Removes meshes from the new active count', '')
        text = edit(text, 'extern "C" void __cdecl _NiFreeC30(void* pvMem) throw();', '', 2)
        return ALLOC + edit(text, '_NiFreeC30(this->m_pBase);', '_NiFree_00aa10f0(this->m_pBase);')
    return text
