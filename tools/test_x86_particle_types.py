"""Native Win32 particle RTTI identity. See test_x86_rtti_owners for CRT linkage."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_particle_types import MAIN, PARTICLE, COMBAT


def run():
    records = source('src/generated/global_object_initializers_o2.cpp')
    beam = source(COMBAT + 'beamprojectile.cpp')
    continuous = source(COMBAT + 'continuousbeamprojectile.cpp')
    check_type = method(beam, 'bool IsBeamParticleData(')
    assert check_type == method(continuous, 'bool IsBeamParticleData(')
    assert beam.count('if (IsBeamParticleData(') == 2
    assert continuous.count('if (IsBeamParticleData(') == 1
    loader = source(MAIN + 'niparticlesdata.cpp')
    assert 'pRttiChain == &FnvParticleTypes::particleMeshesData' in loader
    check('particle_types', '\n'.join([r'''
#include <cassert>
#include <cstring>
#include "fnv_win32_particle_types.h"
NiRTTI::NiRTTI(const char* n, const NiRTTI* b) : m_pcName(n), m_pkBaseRTTI(b) {}
struct NiObject {
    static const NiRTTI ms_RTTI;
    virtual const NiRTTI* GetRTTI() const { return &ms_RTTI; }
};
const NiRTTI NiObject::ms_RTTI("NiObject",nullptr);
struct NiPSysModifier : NiObject { static const NiRTTI ms_RTTI; };
const NiRTTI NiPSysModifier::ms_RTTI("NiPSysModifier", &NiObject::ms_RTTI);
struct NiParticlesData : NiObject { const NiRTTI* GetRTTI() const override; };
struct NiParticleMeshesData : NiParticlesData { const NiRTTI* GetRTTI() const override; };
struct NiPSysData : NiParticlesData {
    const NiRTTI* GetRTTI() const override;
    bool IsKindOfType(const NiRTTI*) const;
};
struct NiMeshPSysData : NiPSysData { const NiRTTI* GetRTTI() const override; };
struct NiTriBasedGeomData : NiObject { static const NiRTTI ms_kRTTI; const NiRTTI* GetRTTI() const override; };
struct NiTriShapeData : NiTriBasedGeomData { static const NiRTTI ms_kRTTI; const NiRTTI* GetRTTI() const override; };
struct NiTriStripsData : NiTriBasedGeomData { static const NiRTTI ms_kRTTI; const NiRTTI* GetRTTI() const override; };
struct NiScreenElementsData : NiTriShapeData { static const NiRTTI ms_kRTTI; const NiRTTI* GetRTTI() const override; };
''',
        method(records, 'namespace FnvParticleTypes\n'),
        *(next(line for line in records.splitlines() if line.startswith(f'const NiRTTI {typ}::ms_kRTTI('))
          for typ in ('NiTriBasedGeomData', 'NiTriShapeData', 'NiTriStripsData', 'NiScreenElementsData')),
        *(method(source(MAIN + rel), f'const NiRTTI* {typ}::GetRTTI()')
          for typ, rel in [('NiTriBasedGeomData', 'nitribasedgeomdata.cpp'),
                           ('NiTriShapeData', 'nitrishapedata.cpp'),
                           ('NiTriStripsData', 'nitristripsdata_o2_nood_variant.cpp'),
                           ('NiScreenElementsData', 'niscreenelementsdata.cpp')]),
        method(loader, 'const NiRTTI* NiParticlesData::GetRTTI('),
        method(source(MAIN + 'niparticlemeshesdata.cpp'), 'const NiRTTI* NiParticleMeshesData::GetRTTI('),
        method(source(PARTICLE + 'nipsysdata_o2_variant.cpp'), 'const NiRTTI* NiPSysData::GetRTTI('),
        method(source(PARTICLE + 'nimeshpsysdata.cpp'), 'const NiRTTI* NiMeshPSysData::GetRTTI('),
        method(source(PARTICLE + 'nipsysboundupdatemodifier.cpp'), 'inline bool NiPSysData::IsKindOfType('),
        check_type,
        r'''
struct SameName : NiObject {
    NiRTTI copy{"NiPSysData", &FnvParticleTypes::particlesData};
    const NiRTTI* GetRTTI() const override { return &copy; }
};
int main() {
    using namespace FnvParticleTypes;
    assert(airField.m_pkBaseRTTI == &field && field.m_pkBaseRTTI == &NiPSysModifier::ms_RTTI);
    assert(gravity.m_pkBaseRTTI == &NiPSysModifier::ms_RTTI && rotation.m_pkBaseRTTI == &NiPSysModifier::ms_RTTI);
    NiParticlesData data;
    NiParticleMeshesData old;
    NiPSysData system;
    NiMeshPSysData mesh;
    SameName copy;
    assert(geometryData.m_pkBaseRTTI==&NiObject::ms_RTTI);
    NiTriBasedGeomData tri;
    NiTriShapeData shape;
    NiTriStripsData strips;
    NiScreenElementsData screen;
    assert(tri.GetRTTI()->m_pkBaseRTTI == &geometryData);
    assert(shape.GetRTTI()->m_pkBaseRTTI == tri.GetRTTI());
    assert(strips.GetRTTI()->m_pkBaseRTTI == tri.GetRTTI());
    assert(screen.GetRTTI()->m_pkBaseRTTI == shape.GetRTTI());
    assert(!IsBeamParticleData(&screen) && !IsBeamParticleData(&strips));
    assert(data.GetRTTI()==&particlesData && particlesData.m_pkBaseRTTI==&geometryData);
    assert(old.GetRTTI()==&particleMeshesData && particleMeshesData.m_pkBaseRTTI==data.GetRTTI());
    assert(system.GetRTTI()==&systemData && systemData.m_pkBaseRTTI==data.GetRTTI());
    assert(mesh.GetRTTI()==&meshSystemData && meshSystemData.m_pkBaseRTTI==system.GetRTTI());
    assert(!IsBeamParticleData(nullptr) && !IsBeamParticleData(&old) && !IsBeamParticleData(&data));
    assert(!strcmp(copy.GetRTTI()->m_pcName, system.GetRTTI()->m_pcName));
    assert(!IsBeamParticleData(&copy) && IsBeamParticleData(&system) && IsBeamParticleData(&mesh));
    assert(!system.IsKindOfType(&meshSystemData) && mesh.IsKindOfType(&meshSystemData));
    assert(mesh.IsKindOfType(&geometryData) && !mesh.IsKindOfType(&particleMeshesData));
}
''']))


if __name__ == '__main__':
    run()
