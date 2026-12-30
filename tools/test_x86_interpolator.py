"""Base interpolator dispatch, clone recipient and keyed time bounds."""
from build_x64 import ROOT
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_interpolator import INTERP, KEYED, LOOK


def run():
    assert '#include "fnv_win32_interpolator.inl"' in source(INTERP)
    look = source(LOOK)
    assert 'bool NiLookAtInterpolator::PrepareForSequence()' in look
    assert 'bool NiLookAtInterpolator::ResolveTargetObject(NiAVObjectPalette*' in look
    keyed = source(KEYED)
    base_header = source('include/NiInterpolator.h')
    keyed_header = source('include/NiKeyBasedInterpolator.h')
    base = (ROOT/'tools/x64/fnv_win32_interpolator.inl').read_text()
    code = r'''
#include <cassert>
#include <cfloat>
#include <cstddef>
#include <cstring>
#include "NiRTTI.h"
#include "fnv_native_nirtti.inl"
#include "NiAnimationKey.h"
struct NiStream {};
struct CloningProcess {};
struct NiViewerStringsArray { const char* titles[3]{}; unsigned size=0; };
const char* NiViewerStrings_NiGetViewerString_Title(const char* name) { return name; }
void AppendViewerString(NiViewerStringsArray& s,const char* name) { s.titles[s.size++]=name; }
struct NiObject {
    static const NiRTTI ms_RTTI;
    unsigned refs=0;
    virtual ~NiObject()=default;
    virtual const NiRTTI* GetRTTI() const { return &ms_RTTI; }
    virtual void GetViewerStrings(NiViewerStringsArray* a) { AppendViewerString(*a,"NiObject"); }
    virtual void LoadBinary(NiStream&) { ++loads; }
    virtual void ProcessClone(CloningProcess&) { ++processes; }
    NiObject* Clone() { assert(this==expected); return clone; }
    static inline NiObject *expected=nullptr, *clone=nullptr;
    static inline unsigned loads=0,processes=0;
};
const NiRTTI NiObject::ms_RTTI("NiObject",nullptr);
'''
    code += '\n'.join([
        base_header[base_header.index('class NiObjectNET;'):],
        keyed_header[keyed_header.index('class NiAnimationKey;'):],
        base[base.index('static_assert'):],
        method(keyed, 'NiKeyBasedInterpolator::NiKeyBasedInterpolator()'),
        keyed[keyed.index('static_assert(sizeof(NiKeyBasedInterpolator)'):keyed.index('// The shared class')],
        keyed[keyed.index('static NiAnimationKey* KeyAt('):],
    ])
    check('interpolator', code + r'''
struct Trial : NiKeyBasedInterpolator {
    unsigned preparations=0;
    bool PrepareForSequence() override { ++preparations; return false; }
    struct Key { NiAnimationKey time; float pad; } data[2][2];
    bool empty=true;
    unsigned short GetKeyChannelCount() const override { return 2; }
    unsigned GetColorKeyCount(unsigned short) const override { return empty?0:2; }
    unsigned ChannelType(unsigned short) const override { return 5; }
    unsigned ChannelContent(unsigned short) const override { return 1; }
    NiAnimationKey* GetChannelKeys(unsigned short n) const override {
        return empty?nullptr:const_cast<NiAnimationKey*>(&data[n][0].time);
    }
    unsigned char GetColorKeySize(unsigned short) const override { return empty?0:sizeof(Key); }
    bool ChannelPosed(unsigned short) const override { return false; }
};
int main() {
    NiInterpolator base;
    float x=42,y=-1;
    bool b=true;
    assert(base.m_fLastTime==-FLT_MAX && base.ResolveTargetObject(nullptr));
    assert(base.PrepareForSequence() && !base.AlwaysUpdate() && !base.IsNiBoolInterpolator());
    assert(!base.UpdateFloat(1,nullptr,x) && x==42 && !base.UpdateBool(1,nullptr,b) && b);
    assert(!base.IsBoolValueSupported() && !base.IsFloatValueSupported() &&
           !base.IsTransformValueSupported() && !base.IsPoint3ValueSupported() &&
           !base.IsQuaternionValueSupported() && !base.IsColorAValueSupported());
    base.GetInterpolatorTimeRange(x,y);
    assert(x==0 && y==0);
    Trial a,c;
    NiObject::expected=&a;
    NiObject::clone=&c;
    assert(a.CloneForTimeRange(4,9)==&c && !a.preparations && c.preparations==1);
    NiStream stream;
    CloningProcess cloning;
    a.LoadBinary(stream);
    a.ProcessClone(cloning);
    assert(a.loads==1 && a.processes==1);
    NiViewerStringsArray lines;
    a.GetViewerStrings(&lines);
    assert(lines.size==3 && !strcmp(lines.titles[1],"NiInterpolator"));
    assert(!strcmp(lines.titles[2],"NiKeyBasedInterpolator"));
    assert(a.GetRTTI()->m_pkBaseRTTI==base.GetRTTI());
    a.GetInterpolatorTimeRange(x,y);
    assert(!x && !y);
    a.empty=false;
    a.data[0][0].time.m_fTime=2; a.data[0][1].time.m_fTime=11;
    a.data[1][0].time.m_fTime=-5; a.data[1][1].time.m_fTime=7;
    a.GetInterpolatorTimeRange(x,y);
    assert(x==-5 && y==11);
}
''')


if __name__ == '__main__':
    run()
