"""Exercise Win32 float-controller slots with recording interpolators."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_float_slots import ANIM, FLIP, FLOAT, SINGLE, TEXTURE, TIME_READERS


def run():
    base, flip = source(FLOAT), source(FLIP)
    for path in TIME_READERS:
        assert 'extern const float NiInterpController_INVALID_TIME;' in source(path)
    for path in (ANIM + 'nilightcolorcontroller.cpp', ANIM + 'nimaterialcolorcontroller.cpp', TEXTURE):
        assert 'NiSingleInterpController::CopyMemberData(pkObject, kCloning)' in source(path)
        assert 'NiAlphaController*)' not in source(path)
    check('float_slots', '\n'.join([r'''
#include <cassert>
#include <new>
#include <cstdlib>
#include <cfloat>
struct NiMemObject {
    static void* operator new(size_t n) { return ::operator new(n); }
};
struct NiInterpolator {
    bool supported=false;
    virtual ~NiInterpolator()=default;
    virtual bool IsFloatValueSupported() const { return supported; }
    virtual NiInterpolator* DynamicCast(const int*) { std::abort(); }
};
struct NiFloatInterpolator : NiInterpolator {
    static inline int ms_RTTI;
    float pose;
    int casts=0;
    NiFloatInterpolator(float p) : pose(p) {}
    void SetFloatValue(float v) { pose=v; }
    NiInterpolator* DynamicCast(const int* expected) override {
        assert(expected==&ms_RTTI); ++casts; return this;
    }
};
struct NiBlendInterpolator {
    unsigned char m_uFlags;
    bool managed;
    float threshold;
    unsigned char count;
    virtual ~NiBlendInterpolator()=default;
};
struct NiBlendFloatInterpolator : NiBlendInterpolator {
    NiBlendFloatInterpolator(bool m,float f,unsigned char n) {
        m_uFlags=0x90; managed=m; threshold=f; count=n;
    }
};
struct NiSingleInterpController {
    int* m_pkTarget=nullptr;
    bool answer=false;
    virtual bool TargetIsRequiredType() const;
    virtual bool TargetIsRequired(int* t) const { assert(t==m_pkTarget); return answer; }
};
struct NiFloatInterpController : NiSingleInterpController {
    int samples=0;
    virtual void UpdateFloatValue(float* out) { *out=float(++samples); }
    NiInterpolator* GetInterpolatorAtIndex(unsigned short);
    void SetInterpolatorForTarget(NiInterpolator*,unsigned short);
    virtual NiBlendInterpolator* GetBlendInterpolator(unsigned short,bool,bool,float,unsigned char);
    bool ControlsTransform(NiInterpolator*,unsigned short) const;
};
struct NiFlipController : NiFloatInterpController {
    unsigned m_uiIndex;
    void UpdateFloatValue(float*) override;
    NiBlendInterpolator* GetBlendInterpolator(unsigned short,bool,bool,float,unsigned char) override;
};
''', method(source(SINGLE), 'bool NiSingleInterpController::TargetIsRequiredType('),
        method(base, 'NiInterpolator* NiFloatInterpController::GetInterpolatorAtIndex('),
        method(base, 'void NiFloatInterpController::SetInterpolatorForTarget('),
        method(base, 'NiBlendInterpolator* NiFloatInterpController::GetBlendInterpolator('),
        method(base, 'bool NiFloatInterpController::ControlsTransform('),
        method(flip, 'void NiFlipController::UpdateFloatValue('),
        method(flip, 'NiBlendInterpolator* NiFlipController::GetBlendInterpolator('),
        r'''
int main() {
    NiFloatInterpController base;
    NiFlipController flip;
    int target;
    assert(!base.TargetIsRequiredType());
    base.m_pkTarget=&target;
    base.answer=true;
    assert(base.TargetIsRequiredType());
    auto* pose=static_cast<NiFloatInterpolator*>(base.GetInterpolatorAtIndex(65535));
    assert(pose->pose==1 && !base.ControlsTransform(pose,0));
    pose->supported=true;
    assert(base.ControlsTransform(pose,93));
    base.SetInterpolatorForTarget(pose,8);
    assert(pose->pose==2 && pose->casts==1);
    flip.m_uiIndex=0x80001000u;
    flip.SetInterpolatorForTarget(pose,0);
    assert(pose->pose==2147487744.f && pose->casts==2);
    delete pose;
    for (int bits=0; bits<8; ++bits) {
        NiFloatInterpController* c=(bits&1) ? &flip : &base;
        auto* blend=c->GetBlendInterpolator(513,bits&2,bits&4,-0.125f,231);
        assert(blend->m_uFlags==((bits&1)?0x92:0x90));
        assert(blend->managed==bool(bits&2) && blend->threshold==-.125f && blend->count==231);
        delete blend;
    }
}
''']))


if __name__ == '__main__':
    run()
