"""Isolate the real modifier, fixed-string copy, scale and strip methods."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_particle_loaders import PARTICLE


def run():
    base = source(PARTICLE + 'nipsysmodifier.cpp')
    glow = source(PARTICLE + 'nipsysgrowfademodifier.cpp')
    staging = source('src/staging/blk_00c40000_od.cpp')
    trail = source('src/staging/blk_00c20000_o2.cpp')
    records = source(PARTICLE + 'bsstrippsysdata.cpp')
    swap = source('src/fallout_shared/tesmodeltextureswap.cpp')
    # Only the unrelated object and stream services are fixtures. Keep
    # the class declarations and the actual ownership/dispatch code.
    shell = source('include/NiPSysModifier.h')
    color = source(PARTICLE + 'nipsysgrowfademodifier_decls.h')
    code = [r'''
#include <cassert>
#include <cfloat>
#include <cstring>
#include <type_traits>
#include <new>
#include <intrin.h>
#include "NiRTTI.h"
#include "NiViewerStrings.h"
#include "fnv_win32_particle_trail.h"
#define FNV_X86_EXTERNAL_FIXED_COPY
#include "NiFixedString.h"
char* NiGlobalStringTable::ms_pcEmptyString = nullptr;
class CloningProcess;
struct NiStream;
static int live;
struct NiObject {
    static const NiRTTI ms_RTTI;
    unsigned refs = 0;
    NiObject() { ++live; }
    virtual ~NiObject() { --live; }
    virtual const NiRTTI* GetRTTI() const { return &ms_RTTI; }
    virtual void GetViewerStrings(NiViewerStringsArray*) {}
    virtual bool IsEqual(NiObject* rhs) const { return rhs && rhs->GetRTTI() == GetRTTI(); }
};
NiRTTI::NiRTTI(const char* name, const NiRTTI* parent) : m_pcName(name), m_pkBaseRTTI(parent) {}
const NiRTTI NiObject::ms_RTTI("NiObject",nullptr);
''',
        method(swap, 'NiFixedString::NiFixedString(const NiFixedString&'),
        shell[shell.index('class NiPSysData;'):],
        r'''
static const char* lines[4];
static int count;
void AppendViewerString(NiViewerStringsArray&,const char* text) { lines[count++]=text; }
char* NiViewerStrings_NiGetViewerString_Title(const char* s) { return const_cast<char*>(s); }
char* NiGetViewerString_00a7d5e0(const char* k,const char* v) {
    assert(!strcmp(k,"Name") && !strcmp(v,"fx"));
    return const_cast<char*>(k);
}
char* NiGetViewerString_00a7d510(const char* k,unsigned v) {
    assert(!strcmp(k,"Order") && v==44); return const_cast<char*>(k);
}
char* NiGetViewerString(const char* k,bool v) {
    assert(!strcmp(k,"Active") && v); return const_cast<char*>(k);
}
template<class T> class NiTPrimitiveArray {};
void NiPSysModifier::LoadBinary(NiStream&) { assert(false); }
void NiPSysModifier::LinkObject(NiStream&) { assert(false); }
void NiPSysModifier::SaveBinary(NiStream&) { assert(false); }
bool NiPSysModifier::RegisterStreamables(NiStream&) { assert(false); return false; }
void NiPSysModifier::ProcessClone(CloningProcess&) { assert(false); }
#include "fnv_win32_particle_modifier.inl"
static_assert(std::is_abstract_v<NiPSysModifier>);
struct Probe : NiPSysModifier {
    using NiPSysModifier::NiPSysModifier;
    void Update(float, NiPSysData*) override { assert(false); }
};
''',
        method(base, 'void NiPSysModifier::SetTargetSystem('),
        method(base, 'bool NiPSysModifier::IsEqual('),
        method(color, 'class NiPSysGrowFadeModifier :') + ';',
        'void NiPSysGrowFadeModifier::LoadBinary(NiStream&) { assert(false); }',
        glow[glow.index('static constexpr float DAT_010c09c0'):glow.index('template <class T> inline void NiBinaryStreamSave')],
        method(staging, 'class BSPSysStripUpdateModifier :') + ';',
        method(staging, 'BSPSysStripUpdateModifier::BSPSysStripUpdateModifier()'),
        method(staging, 'void BSPSysStripUpdateModifier::Initialize('),
        method(staging, 'void BSPSysStripUpdateModifier::Update('),
        method(records, 'float TrailSystem::GetEntryFloat('),
        records[records.index('union FUN_00c25d40_bits'):records.index('extern "C" void __cdecl NiFree', records.index('union FUN_00c25d40_bits'))],
        method(trail, 'struct TrailFrame\n') + ';',
        r'''
static int frames;
void NiRenderer_PackParticleStripUtil_GetVerts(TrailFrame*,TrailRecord*,TrailVector*,
                                              float,TrailVector*,TrailVector*,TrailVector*) { ++frames; }
''',
        method(trail, 'void TrailSystem::AddTrailPoint('),
        r'''
void lifetime() {
    struct { long refs; int metadata; char name[4]; } shared{1,0,"fx"};
    {
        NiFixedString name(shared.name, 0);
        alignas(Probe) unsigned char raw[sizeof(Probe)];
        memset(raw,0xCC,sizeof(raw));
        Probe* initial = ::new(raw) Probe;
        assert(!initial->m_kName.m_kHandle && !initial->m_uiUpdateOrder && !initial->m_pkTarget);
        assert(initial->m_bModifierActive && !initial->IsDeferred());
        initial->Initialize(nullptr,65535);
        initial->HandleReset();
        initial->SetActive(false);
        assert(!raw[20] && raw[21]==0xCC && raw[22]==0xCC && raw[23]==0xCC);
        initial->~Probe();
        assert(!live);
        Probe a(name,44), b(name,44);
        assert(live==2 && shared.refs==3 && a.IsEqual(&b) && !a.IsEqual(nullptr));
        assert(a.GetRTTI()->m_pkBaseRTTI==&NiObject::ms_RTTI);
        b.SetTargetSystem(reinterpret_cast<NiParticleSystem*>(&a));
        assert(a.IsEqual(&b) && !a.m_pkTarget && (void*)b.m_pkTarget==&a);
        b.SetActive(false);
        assert(!a.IsEqual(&b));
        b.SetActive(true);
        ++b.m_uiUpdateOrder;
        assert(!a.IsEqual(&b));
        NiViewerStringsArray output;
        a.GetViewerStrings(&output);
        assert(count==4 && !strcmp(lines[0],"NiPSysModifier"));
    }
    assert(!live && shared.refs==0);
}
void scales() {
    NiPSysGrowFadeModifier m{};
    m.m_fGrowTime=2; m.m_fFadeTime=4;
    ParticleData_00c2a390 data{};
    ParticleInfo_00c2a390 items[4]{};
    float out[5]{0,0,0,0,-7};
    data.activeCount=4; data.particles=items; data.scales=out;
    for(auto& v:items) v.lifeSpan=12;
    items[1].age=1; items[2].age=11; items[3].generation=1;
    m.Update(0,reinterpret_cast<NiPSysData*>(&data));
    assert(out[0]==0.0001f && out[1]==0.5f && out[2]==0.25f && out[3]==1 && out[4]==-7);
}
void strips() {
    BSPSysStripUpdateModifier m;
    m.fUpdateDeltaTime=2;
    NiPSysModifier& dispatch=m;
    TrailSystem s{};
    TrailParticle particles[2]{};
    TrailVector points[2]{{1,2,3},{4,5,6}};
    TrailBuffer buffers[2]{};
    TrailRecord slots[2]{};
    float scales[2]{1,2}, sizes[2]{3,4};
    s.particles=particles; s.buffers=buffers; s.positions=points;
    s.sizes=sizes; s.scales=scales; s.activeCount=2; s.maxCount=2;
    buffers[0].lastTime=8;
    buffers[1].records=slots;
    auto* data=reinterpret_cast<NiPSysData*>(&s);
    dispatch.Initialize(data,1);
    assert(buffers[1].records==slots && buffers[1].first==-1 && buffers[1].capacity==2);
    assert(buffers[1].lastTime==-FLT_MAX && buffers[0].lastTime==8);
    dispatch.Update(10,data);
    assert(!buffers[0].count && buffers[1].count==1 && buffers[1].next==1 && frames==1);
    assert(slots[0].position.y==5 && slots[0].Radius()==8 && buffers[1].lastTime==-FLT_MAX);
    particles[1].age=2; particles[1].lifetime=1;
    dispatch.Update(10,data);
    assert(frames==1 && buffers[1].count==1);
}
int main() {
    lifetime(); scales(); strips();
    assert(live==0);
}
''']
    check('particle_modifier', '\n'.join(code), headers=[
        'include/NiGlobalStringTable.h', 'include/NiFixedString.h',
        'include/NiRTTI.h', 'include/NiViewerStrings.h'])


if __name__ == '__main__':
    run()
