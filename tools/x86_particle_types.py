"""Shared Win32 RTTI for particle data, not the scene objects using it."""
from x86_doors import block, edit
from x86_particle_pools import MAIN, PARTICLE

TYPES = '#include "fnv_win32_particle_types.h"\n'
VIEW = TYPES + '#include "NiViewerStrings.h"\n'
COMBAT = 'src/fallout/ai/combat/'

# 0043B300 -> 006532C0 checks null, then walks virtual slot 2's parent
# chain. Only use this for the three verified GetModelData() results.
CHECK = '''
namespace {
bool IsBeamParticleData(const NiObject* data)
{
    for (auto* type = data ? data->GetRTTI() : nullptr; type; type = type->m_pkBaseRTTI)
        if (type == &FnvParticleTypes::systemData)
            return true;
    return false;
}
}
'''


def particle_types(text, path):
    # Return the descriptor itself, but pass its name to the viewer.
    if path == PARTICLE + 'nipsysairfieldmodifier.cpp':
        decl = 'extern "C" void* g_012027a8;'
        if text.count(decl) != 2:
            raise ValueError('Review air field RTTI consumers')
        text = text.replace(decl, '')
        text = edit(text, 'void* __cdecl NiPSysAirFieldModifier_GetRTTI()', 'const NiRTTI* __cdecl NiPSysAirFieldModifier_GetRTTI()')
        text = edit(text, 'return &g_012027a8;', 'return &FnvParticleTypes::airField;')
        text = edit(text, 'void* __cdecl NiViewerStrings_NiGetViewerString_Title(void* g);',
                    'char* __cdecl NiViewerStrings_NiGetViewerString_Title(const char*);')
        return TYPES + edit(text, 'Title(g_012027a8)', 'Title(FnvParticleTypes::airField.m_pcName)')
    if path == PARTICLE + 'nipsysfieldmodifier.cpp':
        text = edit(text, 'extern char const* const g_01202688_arg1;', '')
        text = edit(text, 'char const* const* __cdecl NiPSysFieldModifier_GetRTTI()', 'const NiRTTI* __cdecl NiPSysFieldModifier_GetRTTI()')
        text = edit(text, 'return &g_01202688_arg1;', 'return &FnvParticleTypes::field;')
        text = edit(text, 'extern const char* DAT_012027e0;', '')
        return TYPES + edit(text, 'Title(DAT_012027e0)', 'Title(FnvParticleTypes::field.m_pcName)')
    if path == PARTICLE + 'nipsysgravitymodifier.cpp':
        text = edit(text, 'extern NiMemObject g_01202548;', '')
        text = edit(text, 'NiMemObject* __cdecl NiPSysGravityModifier_GetRTTI()', 'const NiRTTI* __cdecl NiPSysGravityModifier_GetRTTI()')
        text = edit(text, 'return &g_01202548;', 'return &FnvParticleTypes::gravity;')
        text = edit(text, 'extern NiRTTI g_kGravityModifierRTTI_01202548;', '')
        return TYPES + edit(text, 'Title(g_kGravityModifierRTTI_01202548.m_pcName)', 'Title(FnvParticleTypes::gravity.m_pcName)')
    if path == 'src/nipsysrotationmodifier.cpp':
        text = edit(text, 'extern "C" void* g_01202528;', '')
        text = edit(text, 'void* NiPSysRotationModifier_GetRTTI();', 'const NiRTTI* NiPSysRotationModifier_GetRTTI();')
        text = edit(text, 'void* FUN_00c206a0_shell::NiPSysRotationModifier_GetRTTI()',
                    'const NiRTTI* FUN_00c206a0_shell::NiPSysRotationModifier_GetRTTI()')
        text = edit(text, 'return &g_01202528;', 'return &FnvParticleTypes::rotation;')
        text = edit(text, 'char* _FUN_00a7d330(char const*);', 'char* NiViewerStrings_NiGetViewerString_Title(char const*);')
        return TYPES + edit(text, '_FUN_00a7d330(static_cast<char const*>(g_01202528))',
                            'NiViewerStrings_NiGetViewerString_Title(FnvParticleTypes::rotation.m_pcName)')
    if path == 'src/generated/global_object_initializers_o2.cpp':
        return TYPES + text + '''
// PC 00FB58F0, 00FB63B0, 00FB6410, 00FBB0B0, 00FBB620.
namespace FnvParticleTypes
{
    const NiRTTI geometryData("NiGeometryData", &NiObject::ms_RTTI);
    const NiRTTI particlesData("NiParticlesData", &geometryData);
    const NiRTTI particleMeshesData("NiParticleMeshesData", &particlesData);
    const NiRTTI systemData("NiPSysData", &particlesData);
    const NiRTTI meshSystemData("NiMeshPSysData", &systemData);
    // FBB6A0, FBB5C0, FBB070 and FBAFF0.
    const NiRTTI field("NiPSysFieldModifier", &NiPSysModifier::ms_RTTI);
    const NiRTTI airField("NiPSysAirFieldModifier", &field);
    const NiRTTI gravity("NiPSysGravityModifier", &NiPSysModifier::ms_RTTI);
    const NiRTTI rotation("NiPSysRotationModifier", &NiPSysModifier::ms_RTTI);
}
'''
    if path == MAIN + 'nigeometrydata.cpp':
        text = block(text, 'extern const char* const g_011f5b88_arg1;', 'struct NiAdd\n',
                     '''// 00A67BF0
const NiRTTI* NiGeometryData_GetRTTI()
{
    return &FnvParticleTypes::geometryData;
}

''')
        text = edit(text, 'extern char* DAT_011f4884;', '')
        text = edit(text, 'char* __cdecl NiViewerStrings_NiGetViewerString_Title(char* pName);', '')
        return VIEW + edit(text, 'Title(DAT_011f4884)', 'Title(FnvParticleTypes::geometryData.m_pcName)')
    if path == MAIN + 'niparticlesdata.cpp':
        text = block(text, 'extern const char* const g_011f5f0c_arg1;', '// Methods absent', '''// 00A967D0
const NiRTTI* NiParticlesData::GetRTTI() const
{
    return &FnvParticleTypes::particlesData;
}

''')
        text = edit(text, 'extern const char* g_pcParticlesDataName;', '')
        text = edit(text, 'CreateDebugString(g_pcParticlesDataName)',
                    'CreateDebugString(FnvParticleTypes::particlesData.m_pcName)')
        text = block(text, 'extern char NiParticleMeshesData_ms_RTTI;', 'struct Axis12 : ArrNew', '')
        text = block(text, 'struct RTTILink\n', 'template <class T> inline T* NewArray', '')
        text = edit(text, 'RTTILink* pRttiChain = ((RTTIView*)this)->GetRTTIChain();',
                    'const NiRTTI* pRttiChain = GetRTTI();')
        text = edit(text, '(void*)&NiParticleMeshesData_ms_RTTI', '&FnvParticleTypes::particleMeshesData')
        return TYPES + edit(text, 'pRttiChain->base', 'pRttiChain->m_pkBaseRTTI')
    if path == MAIN + 'niparticlemeshesdata.cpp':
        text = block(text, 'struct GlobalObjectO2_00a7b610;', '// @fnv 0x00a98a10', '''// 00A98B00
const NiRTTI* NiParticleMeshesData::GetRTTI() const
{
    return &FnvParticleTypes::particleMeshesData;
}

''')
        text = edit(text, 'void* __cdecl NiViewerStrings_NiGetViewerString_Title(void*);', '')
        return VIEW + edit(text, 'Title(*(void**)&NiParticleMeshesData_ms_RTTI)',
                           'Title(FnvParticleTypes::particleMeshesData.m_pcName)')
    if path == PARTICLE + 'nipsysdata_o2_variant.cpp':
        text = block(text, '// @fnv 0x00c24e90', 'extern int DAT_010be254;', '''// 00C24E90
const NiRTTI* NiPSysData::GetRTTI() const
{
    return &FnvParticleTypes::systemData;
}

''')
        text = edit(text, 'extern const char* const g_01202680_arg1;', '', 2)
        return TYPES + edit(text, 'Title(g_01202680_arg1)', 'Title(FnvParticleTypes::systemData.m_pcName)')
    if path == PARTICLE + 'nimeshpsysdata.cpp':
        text = block(text, 'extern "C"\n{\n    extern void* g_012027c0;', 'void __cdecl operator delete(', '''// 00C30A80
const NiRTTI* NiMeshPSysData::GetRTTI() const
{
    return &FnvParticleTypes::meshSystemData;
}

''')
        return TYPES + edit(text, '(const char*)g_012027c0', 'FnvParticleTypes::meshSystemData.m_pcName')
    if path == PARTICLE + 'nipsysboundupdatemodifier.cpp':
        text = edit(text, 'extern NiRTTI g_012027c0;', '')
        return TYPES + edit(text, '&g_012027c0', '&FnvParticleTypes::meshSystemData')
    if path == COMBAT + 'beamprojectile.cpp':
        text = edit(text, 'extern const NiRTTI g_01202680_arg1;', CHECK)
        text = edit(text, 'extern char DAT_01202558;', '')
        text = edit(text, 'NiObject_IsKindOf(&g_01202680_arg1, (NiAVObject*)data)', 'IsBeamParticleData(data)')
        return TYPES + edit(text, 'NiObject_IsKindOf(&DAT_01202558, actor)', 'IsBeamParticleData(actor)')
    if path == COMBAT + 'continuousbeamprojectile.cpp':
        text = edit(text, 'extern ScRTTI g_kRTTI_01202558;', CHECK)
        return TYPES + edit(text, 'NiObject_IsKindOf(&g_kRTTI_01202558, pkGeom)',
                            'IsBeamParticleData(reinterpret_cast<const NiGeometryData*>(pkGeom))')
    return text
