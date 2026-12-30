"""Exercise the float loader, key range dispatch and emitter selection under /Od and /O2."""
from build_x64 import ROOT
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_float_interp import ANIM, FACTORY, FLOAT, HEADER, KEY, SDM, RATE
from x86_interpolator import KEYED
from x86_key_ranges import KEY as RANGES, FLOAT_DATA
from x86_blend_weights import BLEND, EMITTER


def run():
    sdm = source(SDM)
    assert 'NiStream::RegisterObjectLoader(s_sz30, CreateNiFloatInterpolator);' in sdm
    assert 'NiStream_UnregisterLoader(s_sz30);' in sdm
    assert '#include "fnv_win32_birth_rate.inl"' in source(RATE)
    unit, factory, keys, base, ranges, data, header = map(source, (FLOAT, FACTORY, KEY, KEYED, RANGES, FLOAT_DATA, HEADER))
    interp = source('include/NiInterpolator.h')
    keyed = source('include/NiKeyBasedInterpolator.h')
    reader = source(ANIM + 'nifloatinterpolator.h')
    replace = source(ANIM + 'nifloatinterpolator.inl')
    native = ROOT/'tools/x64'
    methods = (native/'fnv_win32_float_interp.inl').read_text()
    shared = (native/'fnv_win32_interpolator.inl').read_text()
    tracks = (native/'fnv_native_animation_tracks.inl').read_text()
    code = r'''
#include <cassert>
#include <cstring>
#include <cfloat>
#include <cmath>
#include <memory>
#include <new>
#include <stdexcept>
#include "fnv_native_allocator.h"
#include "fnv_animation_keys.h"
#include "fnv_win32_float_key.h"
#include "fnv_win32_key_ranges.h"
#include "NiAnimationKey.h"
#include "NiRTTI.h"
#include "fnv_native_nirtti.inl"
#define FNV_FORCEINLINE __forceinline
struct NiObject;
struct CloningProcess { unsigned copies=0; };
struct NiViewerStringsArray { unsigned n=0; };
const char* NiViewerStrings_NiGetViewerString_Title(const char* s) { return s; }
const char* NiGetViewerString_00a7d550(const char* s,float) { return s; }
const char* NiGetViewerString_00a7d5a0(const char* s,void*) { return s; }
void AppendViewerString(NiViewerStringsArray& a,const char*) { ++a.n; }
struct NiBinaryStream {
    unsigned m_uiAbsoluteCurrentPos=0;
    unsigned char bytes[6]{0,0,0,0,0xaa,0xbb};
    unsigned m_pfnWrite(NiBinaryStream* s,const void* src,unsigned n,unsigned* width,unsigned count) {
        assert(s==this && !m_uiAbsoluteCurrentPos && n==4 && *width==4 && count==1);
        memcpy(bytes,src,4);
        return 4;
    }
    unsigned BinaryRead(void* dest,unsigned n,unsigned* width,unsigned count) {
        assert(!m_uiAbsoluteCurrentPos && n==4 && *width==4 && count==1);
        memcpy(dest,bytes,4); m_uiAbsoluteCurrentPos+=4;
        return 4;
    }
};
struct NiStream {
    NiBinaryStream io;
    NiBinaryStream *m_pkIstr=&io,*m_pkOstr=&io;
    const NiObject *saved=nullptr;
    NiObject* next=nullptr;
    void SaveLinkID(const NiObject* o) { assert(io.m_uiAbsoluteCurrentPos==4); saved=o; }
    NiObject* DeserializeObject() { assert(io.m_uiAbsoluteCurrentPos==4); return next; }
};
#include "NiMemObject.h"
template<class T> struct NiPointer {
    T* m_pObject;
    NiPointer(T* p=nullptr):m_pObject(p) { if(p) p->IncRefCount(); }
    ~NiPointer() { if(m_pObject) m_pObject->DecRefCount(); }
};
struct NiObject : NiMemObject {
    unsigned m_uiRefCount=0;
    static const NiRTTI ms_RTTI;
    virtual ~NiObject()=default;
    virtual const NiRTTI* GetRTTI() const { return &ms_RTTI; }
    virtual void LoadBinary(NiStream&) {}
    virtual void SaveBinary(NiStream&) {}
    virtual void ProcessClone(CloningProcess&) {}
    virtual bool RegisterStreamables(NiStream&) { return true; }
    virtual void GetViewerStrings(NiViewerStringsArray* a) { ++a->n; }
    virtual bool IsEqual(NiObject* obj) const { return GetRTTI()==obj->GetRTTI(); }
    virtual NiObject* MakeClone(CloningProcess&) { assert(false); return nullptr; }
    NiObject* Clone() { CloningProcess c; return MakeClone(c); }
    NiObject* DynamicCast(const NiRTTI* type) { return GetRTTI()==type?this:nullptr; }
    void IncRefCount() { ++m_uiRefCount; }
    void DecRefCount() { assert(m_uiRefCount); if(!--m_uiRefCount) delete this; }
    void CopyMemberData(NiObject*,CloningProcess& c) { ++c.copies; }
};
const NiRTTI NiObject::ms_RTTI("NiObject",nullptr);
class TimedAnimationKey;
struct NiFloatData : NiObject {
    unsigned m_uiNumKeys=0;
    TimedAnimationKey* m_pkKeys=nullptr;
    NiAnimationKey::KeyType m_eType=NiAnimationKey::NOINTERP;
    unsigned char m_ucKeySize=0;
    void GuaranteeKeysAtStartAndEnd(float,float);
    void GetSequenceData(float,float,NiPointer<NiFloatData>&);
    void ReplaceAnim(TimedAnimationKey*,unsigned,NiAnimationKey::KeyType);
    void AcquireReference() { IncRefCount(); }
    void DecRef() { DecRefCount(); }
    void ResolveObjectPointer(NiPointer<NiObject>& copy) {
        // The separate stream round trip is not part of this scalar test.
        copy.m_pObject=new NiFloatData;
        copy.m_pObject->IncRefCount();
    }
    ~NiFloatData();
};
namespace FnvNif { unsigned RemainingBlockBytes(NiStream&) { assert(false); return 0; } }
namespace FnvStartup {
    void ReadStreamBytes(NiStream&,void*,size_t,size_t) { assert(false); }
    void WriteStreamBytes(NiStream&,const void*,size_t,size_t) { assert(false); }
}
#include "MemoryManager.h"
extern MemoryManager g_memoryManager;
#define _g_memoryManager g_memoryManager
'''
    code += '\n'.join([
        interp[interp.index('class NiObjectNET;'):], keyed[keyed.index('class NiAnimationKey;'):],
        shared[shared.index('static_assert'):],
        'void NiInterpolator::IncRefCount() { NiObject::IncRefCount(); }',
        'void NiInterpolator::DecRefCount() { NiObject::DecRefCount(); }',
        method(base, 'NiKeyBasedInterpolator::NiKeyBasedInterpolator()'),
        base[base.index('static_assert(sizeof(NiKeyBasedInterpolator)'):base.index('// The shared class')],
        base[base.index('static NiAnimationKey* KeyAt('):],
        header[header.index('class NiFloatInterpolator :'):],
        'namespace FnvKeys { Registry registry{}; namespace {',
        tracks[tracks.index('constexpr unsigned MaxKeys'):tracks.index('template<class Fn> Fn FloatOp')],
        '} }',
        next(l for l in tracks.splitlines() if l.startswith('NiFloatData::~NiFloatData()')),
        method(tracks, 'void NiFloatData::ReplaceAnim('),
        ranges[ranges.index('static auto* const DAT_011f3758'):],
        'void Inner_00a6db50::Set(float,float,float,float) { assert(false); }',
        'void DerivedSlotState::SetChannelValues(void*,int,int,void*,int,int,void*,int,int) { assert(false); }',
        method(data, 'void NiFloatData::GuaranteeKeysAtStartAndEnd('),
        method(data, 'void NiFloatData::GetSequenceData('),
        keys[keys.index('typedef void(__cdecl* FloatKeyInterpolation'):keys.index('// Selects a key interval')],
        method(keys, 'float NiFloatKey::InterpolatePosition('),
        reader[reader.index('#define NIASSERT'):reader.rindex('#endif')],
        factory[factory.index('NiFloatInterpolator::NiFloatInterpolator()'):factory.index('inline void* __cdecl operator new(size_t, void* memory)', factory.index('NiFloatInterpolator::NiFloatInterpolator()'))],
        method(factory, 'NiObject* __cdecl CreateNiFloatInterpolator()'),
        method(replace, 'void NiFloatInterpolator::SetAnimationKeys('),
        unit[unit.index('NiFloatInterpolator::NiFloatInterpolator(NiFloatData*'):].replace(
            '#include "fnv_win32_float_interp.inl"', methods[methods.index('static_assert'):]),
    ])
    blend, emitter = source(BLEND), source(EMITTER)
    code += r'''
struct NiBlendFloatInterpolator { static const NiRTTI ms_RTTI; };
struct NiBlendBoolInterpolator { static const NiRTTI ms_RTTI; };
const NiRTTI NiBlendFloatInterpolator::ms_RTTI("NiBlendFloatInterpolator",&NiInterpolator::ms_RTTI);
const NiRTTI NiBlendBoolInterpolator::ms_RTTI("NiBlendBoolInterpolator",&NiInterpolator::ms_RTTI);
class NiBoolInterpolator : public NiInterpolator {
public:
    NiBoolInterpolator* IsNiBoolInterpolator() const override {
        return const_cast<NiBoolInterpolator*>(this);
    }
};
struct NiBlendInterpolator__InterpArrayItem {
    NiPointer<NiInterpolator> m_spControllerInterpolator;
    float m_fWeight=0, m_fNormalizedWeight=0;
    char m_cPriority=0;
    float m_fEaseSpinner=1, m_fLastEvaluationTime=0;
};
struct NiBlendInterpolator : NiInterpolator {
    unsigned char m_uFlags=0,m_ucArraySize=0,m_ucInterpCount=0,m_ucSingleIdx=0;
    char m_cHighPriority=0,m_cNextHighPriority=-128;
    NiBlendInterpolator__InterpArrayItem* m_pkInterpArray=nullptr;
    NiInterpolator* m_pkSingleInterpolator=nullptr;
    float m_fWeightThreshold=0,m_fSingleTime=0;
    float m_fHighSumOfWeights=-FLT_MAX,m_fNextHighSumOfWeights=-FLT_MAX,m_fHighEaseSpinner=-FLT_MAX;
    static const float INVALID_TIME;
    const NiRTTI* GetRTTI() const override { return &NiBlendFloatInterpolator::ms_RTTI; }
    void NormalizeWeights();
    void UpdatePriorityData();
    unsigned char FindHighestWeightIndex() const;
    NiInterpolator* GetInterpolatorAt(unsigned char) const;
    float GetEvaluationTime(unsigned char) const;
};
struct BoolBlend : NiBlendInterpolator {
    const NiRTTI* GetRTTI() const override { return &NiBlendBoolInterpolator::ms_RTTI; }
};
#include "fnv_win32_birth_rate.inl"
'''
    code += '\n'.join([
        next(l for l in blend.splitlines() if l.startswith('const float NiBlendInterpolator::INVALID_TIME')),
        method(blend, 'void NiBlendInterpolator::UpdatePriorityData()'),
        method(blend, 'void NiBlendInterpolator::NormalizeWeights()'),
        method(emitter, 'static NiBoolInterpolator* EmitterActiveInterpolator('),
    ])
    check('float_interp', code + r'''
int main()
{
    using namespace FnvKeys;
    RegisterFloat<Linear>(1);
    registry.registered[1]=true;
    RegisterFloat<Linear,true>(5);
    registry.registered[5]=true;
    auto* scalar=static_cast<NiFloatInterpolator*>(CreateNiFloatInterpolator());
    NiKeyBasedInterpolator* track=scalar;
    float f=42;
    assert(!track->UpdateFloat(3,nullptr,f) && f==42 && track->m_fLastTime==-FLT_MAX);
    assert(!track->UpdateFloat(-FLT_MAX,nullptr,f) && f==-FLT_MAX);
    assert(track->IsFloatValueSupported() && !track->ChannelPosed(0));
    NiFloatInterpolator zero(0.f);
    assert(zero.ChannelPosed(0));
    {
        NiFloatInterpolator target(nullptr);
        auto* one=AllocateKeys<Linear>(1);
        *one={2,11};
        target.m_uiLastIdx=7;
        target.SetAnimationKeys(reinterpret_cast<TimedAnimationKey*>(one),1,NiAnimationKey::LINKEY);
        auto* owned=target.m_spFloatData.m_pObject;
        assert(owned && owned->m_uiRefCount==1 && !target.m_uiLastIdx);
        assert(target.UpdateFloat(2,nullptr,f) && f==11);
        target.m_uiLastIdx=9;
        target.SetAnimationKeys(nullptr,0,NiAnimationKey::NOINTERP);
        assert(target.m_spFloatData.m_pObject==owned && !owned->m_uiNumKeys && !owned->m_pkKeys);
        assert(target.m_uiLastIdx==9);
    }
    NiFloatData data;
    data.IncRefCount();
    auto* keys=AllocateKeys<Linear>(3);
    keys[0]={0,2}; keys[1]={2,6}; keys[2]={4,10};
    data.ReplaceAnim(reinterpret_cast<TimedAnimationKey*>(keys),3,NiAnimationKey::LINKEY);
    scalar->SetFloatData(&data);
    scalar->SetFloatData(&data);
    assert(data.m_uiRefCount==2 && !track->ChannelPosed(0));
    assert(track->ChannelType(0)==1 && track->ChannelContent(0)==0);
    assert(track->GetColorKeyCount(0)==3 && track->GetColorKeySize(0)==8);
    assert(track->UpdateFloat(3,nullptr,f) && f==8 && scalar->m_uiLastIdx==1);
    assert(track->UpdateFloat(3,nullptr,f) && f==8);
    NiStream s;
    track->SaveBinary(s);
    assert(s.saved==&data && s.io.bytes[4]==0xaa && s.io.bytes[5]==0xbb);
    assert(!memcmp(s.io.bytes,&f,4));
    s.io.m_uiAbsoluteCurrentPos=0; s.next=&data;
    zero.LoadBinary(s);
    assert(zero.IsEqual(scalar) && data.m_uiRefCount==3);
    zero.SetFloatValue(0);
    assert(data.m_uiRefCount==2);
    CloningProcess c;
    auto* clone=static_cast<NiFloatInterpolator*>(scalar->MakeClone(c));
    assert(c.copies==1 && clone->m_uiLastIdx==1 && clone->m_fLastTime==-FLT_MAX);
    assert(clone->IsEqual(scalar) && data.m_uiRefCount==3);
    clone->SetFloatData(nullptr);
    assert(clone->m_uiLastIdx==1 && data.m_uiRefCount==2);
    delete clone;
    track->SetActiveTimeRange(1,3);
    assert(data.m_uiNumKeys==5);
    auto* part=static_cast<NiFloatInterpolator*>(track->CloneForTimeRange(1,3));
    auto* sub=part->m_spFloatData.m_pObject;
    assert(part->m_uiLastIdx==0 && sub!=&data && sub->m_uiRefCount==1);
    auto* cut=reinterpret_cast<Linear*>(sub->m_pkKeys);
    assert(sub->m_uiNumKeys==3 && cut[0].time==0 && cut[0].value==4);
    assert(cut[1].time==1 && cut[1].value==6 && cut[2].time==2 && cut[2].value==8);
    assert(reinterpret_cast<Linear*>(data.m_pkKeys)[1].time==1);
    delete part;
    part=static_cast<NiFloatInterpolator*>(track->CloneForTimeRange(6,7));
    assert(!part->GetColorKeyCount(0) && !part->GetChannelKeys(0));
    part->Collapse();
    assert(!part->ChannelPosed(0));
    delete part;
    auto* single=AllocateKeys<Linear>(1);
    *single={2,9};
    data.ReplaceAnim(reinterpret_cast<TimedAnimationKey*>(single),1,NiAnimationKey::STEPKEY);
    track->SetActiveTimeRange(2,5);
    assert(data.m_uiNumKeys==1);
    track->Collapse();
    assert(data.m_uiRefCount==1 && track->ChannelPosed(0) && scalar->m_fFloatValue==9);
    NiViewerStringsArray viewer;
    track->GetViewerStrings(&viewer);
    assert(viewer.n==6);
    NiBlendInterpolator blend;
    NiBlendInterpolator__InterpArrayItem items[3];
    assert(!FnvBirthRate(nullptr) && FnvBirthRate(scalar)==scalar && !FnvBirthRate(&blend));
    blend.m_ucInterpCount=2; blend.m_ucArraySize=3; blend.m_pkInterpArray=items;
    items[2].m_fWeight=.9f;
    assert(!FnvBirthRate(&blend));
    items[1].m_spControllerInterpolator.m_pObject=scalar;
    items[2].m_spControllerInterpolator.m_pObject=&zero;
    items[1].m_fNormalizedWeight=items[2].m_fNormalizedWeight=.5f;
    assert(FnvBirthRate(&blend)==scalar);
    items[1].m_fLastEvaluationTime=11;
    items[2].m_fLastEvaluationTime=22;
    items[1].m_fWeight=1; items[2].m_fWeight=3;
    blend.NormalizeWeights(); // no dirty flag
    assert(blend.FindHighestWeightIndex()==1 && blend.GetEvaluationTime(1)==11);
    blend.m_uFlags=4;
    blend.NormalizeWeights();
    assert(blend.m_uFlags==0 && items[1].m_fNormalizedWeight==.25f);
    assert(FnvBirthRate(&blend)==&zero && blend.GetEvaluationTime(2)==22);
    items[0].m_spControllerInterpolator.m_pObject=scalar;
    items[0].m_fWeight=4;
    blend.m_ucInterpCount=3; blend.m_uFlags=4;
    blend.NormalizeWeights();
    assert(items[0].m_fNormalizedWeight==.5f && items[1].m_fNormalizedWeight==.125f);
    assert(items[2].m_fNormalizedWeight==.375f && blend.FindHighestWeightIndex()==0);
    items[0].m_spControllerInterpolator.m_pObject=nullptr;
    blend.m_ucInterpCount=1; blend.m_ucSingleIdx=2; blend.m_pkSingleInterpolator=scalar;
    blend.m_fSingleTime=31;
    assert(FnvBirthRate(&blend)==scalar && blend.GetEvaluationTime(2)==31);
    assert(blend.GetInterpolatorAt(1)==scalar && blend.GetEvaluationTime(1)==11);
    blend.m_pkSingleInterpolator=&zero;
    assert(FnvBirthRate(&blend)==&zero && !zero.m_uiRefCount && !scalar->m_uiRefCount);
    items[1].m_spControllerInterpolator.m_pObject=items[2].m_spControllerInterpolator.m_pObject=nullptr;
    BoolBlend visibility;
    NiBoolInterpolator active;
    assert(EmitterActiveInterpolator(&active)==&active);
    assert(!EmitterActiveInterpolator(scalar) && !EmitterActiveInterpolator(&visibility));
    visibility.m_ucInterpCount=1; visibility.m_ucSingleIdx=3;
    visibility.m_pkSingleInterpolator=&active;
    assert(EmitterActiveInterpolator(&visibility)==&active && !active.m_uiRefCount);
    delete scalar;
}
''', native_allocator=True)


if __name__ == '__main__':
    run()
