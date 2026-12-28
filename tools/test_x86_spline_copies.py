"""Win32 clone and morph copies. Only observe unresolved parent calls in this test."""
import argparse
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import unit
from test_vector_checks import release_image
from x64_frontier import Object, I386
from x86_curve_owners import definition
from x86_spline_copies import COLOR, COMP_COLOR, TRANSFORM, MORPH, MORPH_OWNER

PREFIX = r'''
#include <cassert>
#include <cstring>
#include "fnv_x64.h"
struct NiRefObject {
    unsigned m_uiRefCount = 0;
    virtual ~NiRefObject() {}
    virtual void DeleteThis() = 0;
    void IncRefCount();
    void DecRefCount();
};
struct NiInterpolator : NiRefObject {
    NiInterpolator** observed;
    unsigned deleted = 0;
    void DeleteThis() override {
        assert(!m_uiRefCount && *observed == this);
        ++deleted;
    }
};
struct NiMorphData {
    struct MorphTarget {
        unsigned guards[3];
        struct { NiInterpolator* m_pObject; } m_spLegacyInterpolator;
        void SetTargetInterpolator(NiInterpolator*);
    };
};
static_assert(sizeof(NiMorphData::MorphTarget)==16);
struct CloningProcess { unsigned parents, bases; };
struct NiBSplineData : NiRefObject {
    unsigned deleted = 0;
    void DeleteThis() override { ++deleted; }
};
struct NiBSplineBasisData : NiBSplineData {};
struct BSplineBasisCalls : NiBSplineBasisData {
    NiBSplineBasisData* result;
    NiBSplineBasisData* CloneBasis(CloningProcess& p) {
        assert(p.parents>0);
        ++p.bases;
        return result;
    }
};
struct NiBSplineInterpolator;
struct InterpolatorCalls {
    unsigned reserved[3];
    void CopyInterpolatorFields(NiBSplineInterpolator*, CloningProcess& p) { ++p.parents; }
};
struct NiBSplineInterpolator : InterpolatorCalls {
    float m_fStartTime, m_fEndTime;
    struct { NiBSplineData* m_pObject; } m_spData;
    struct { NiBSplineBasisData* m_pObject; } m_spBasisData;
    void NiBSplineInterpolator_CopyMembers(NiBSplineInterpolator*, CloningProcess&);
};
struct NiBSplineColorInterpolator : NiBSplineInterpolator {
    struct { float r,g,b,a; } m_kColorAValue;
    unsigned m_kColorACPHandle, m_kBasisHandle;
    void CopyTo(NiBSplineColorInterpolator*, CloningProcess&);
};
static_assert(sizeof(NiBSplineColorInterpolator)==0x34);
'''
TEST = r'''
int main() {
    struct { NiMorphData::MorphTarget target; unsigned guard; } m = {{{1,2,3},{nullptr}},4};
    auto& t=m.target;
    NiInterpolator old, replacement;
    old.observed=replacement.observed=&t.m_spLegacyInterpolator.m_pObject;
    t.SetTargetInterpolator(&old);
    t.SetTargetInterpolator(&old);
    assert(old.m_uiRefCount==1 && !old.deleted);
    t.SetTargetInterpolator(&replacement);
    assert(old.deleted==1 && replacement.m_uiRefCount==1);
    replacement.IncRefCount();
    t.SetTargetInterpolator(nullptr);
    t.SetTargetInterpolator(nullptr);
    assert(!t.m_spLegacyInterpolator.m_pObject && !replacement.deleted && replacement.m_uiRefCount==1);
    assert(t.guards[0]==1 && t.guards[1]==2 && t.guards[2]==3 && m.guard==4);

    CloningProcess proc{};
    NiBSplineColorInterpolator src{};
    struct { NiBSplineColorInterpolator target; unsigned coefficients[2]; } frame{};
    auto& dst=frame.target;
    NiBSplineData original, shared;
    BSplineBasisCalls basis, clone, previous;
    basis.result=&clone;
    original.IncRefCount(); shared.IncRefCount(); previous.IncRefCount();
    dst.m_spData.m_pObject=&original;
    dst.m_spBasisData.m_pObject=&previous;
    src.m_spData.m_pObject=&shared;
    src.m_fStartTime=-2; src.m_fEndTime=17;
    const unsigned rgba[]={0x7f812345,0x80000000,0x7fc01234,0xff800000};
    memcpy(&src.m_kColorAValue,rgba,16);
    src.m_kColorACPHandle=0xdeadbeef;
    dst.m_kBasisHandle=17;
    frame.coefficients[0]=7; frame.coefficients[1]=8;
    src.CopyTo(&dst,proc);
    assert(proc.parents==1 && proc.bases==0 && original.deleted==1 && shared.m_uiRefCount==2);
    assert(dst.m_fStartTime==-2 && dst.m_fEndTime==17 && dst.m_spData.m_pObject==&shared);
    assert(dst.m_spBasisData.m_pObject==&previous && previous.m_uiRefCount==1);
    src.m_spBasisData.m_pObject=&basis;
    src.CopyTo(&dst,proc);
    src.CopyTo(&dst,proc);
    assert(proc.parents==3 && proc.bases==2 && original.deleted==1 && shared.m_uiRefCount==2);
    assert(previous.deleted==1 && clone.m_uiRefCount==1 && dst.m_spBasisData.m_pObject==&clone);
    assert(!memcmp(&dst.m_kColorAValue,rgba,16) && dst.m_kColorACPHandle==0xdeadbeef);
    assert(dst.m_kBasisHandle==17 && frame.coefficients[0]==7 && frame.coefficients[1]==8);
    src.m_spData.m_pObject=nullptr;
    src.CopyTo(&dst,proc);
    assert(shared.m_uiRefCount==1 && !dst.m_spData.m_pObject);
}
'''


def owners(response):
    expected = {
        '?NiBSplineInterpolator_CopyMembers@NiBSplineInterpolator@@QAEXPAV1@AAVCloningProcess@@@Z': TRANSFORM,
        '?CopyTo@NiBSplineColorInterpolator@@QAEXPAV1@AAVCloningProcess@@@Z': COMP_COLOR,
        '?SetTargetInterpolator@MorphTarget@NiMorphData@@QAEXPAVNiInterpolator@@@Z': MORPH_OWNER,
    }
    found = {key: [] for key in expected}
    for line in response.read_text().splitlines():
        path = Path(line.strip().strip('"'))
        if path.suffix.lower() != '.obj':
            continue
        if not path.is_absolute():
            path = response.parent / path
        raw = path.read_bytes()
        if not any(key.encode() in raw for key in expected):
            continue
        obj = Object(path)
        assert obj.machine == I386
        for sym in obj.symbols:
            if sym and sym.storage == 2 and sym.section > 0 and sym.name in found:
                found[sym.name].append(path.stem.partition('-')[2])
    for key, path in expected.items():
        assert found[key] == [Path(path).stem], (key, found[key])
    print('Win32: all three mapped copy owners verified')


def run():
    assert '::CopyTo(' not in unit(COLOR)
    assert '::SetTargetInterpolator(' not in unit(MORPH)
    refs = (ROOT / 'tools/x64/fnv_native_nirefobject.inl').read_text()
    code = PREFIX + '\n'.join([
        definition(refs, 'void NiRefObject::IncRefCount('),
        definition(refs, 'void NiRefObject::DecRefCount('),
        definition(unit(MORPH_OWNER), 'void NiMorphData::MorphTarget::SetTargetInterpolator('),
        definition(unit(TRANSFORM), 'void NiBSplineInterpolator::NiBSplineInterpolator_CopyMembers('),
        definition(unit(COMP_COLOR), '__declspec(noinline) void NiBSplineColorInterpolator::CopyTo('),
    ])
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='spline-copy-') as folder:
        work = Path(folder)
        (work / 'copies.cpp').write_text(code + TEST, encoding='ascii')
        for mode in ('Od', 'O2'):
            exe = work / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + mode,
                            '/I' + str(ROOT / 'tools/x64'), 'copies.cpp', '/Fe:' + str(exe)],
                           cwd=work, env=env, check=True)
            subprocess.run([exe], cwd=work, env=env, timeout=10, check=True)
            release_image(exe)
            print('Win32', mode, 'morph references, spline data/basis and color bit copies passed')


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--response', type=Path)
    args = parser.parse_args()
    if args.response:
        owners(args.response)
    run()
