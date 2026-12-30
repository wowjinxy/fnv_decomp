"""Check Win32 copy owners and morph assignment; real spline clones run in test_blend_stream."""
import argparse
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import unit
from test_vector_checks import release_image
from x64_frontier import Object, I386
from x86_curve_owners import definition
from x86_spline_copies import COLOR, COMP_COLOR, MORPH, MORPH_OWNER
from x86_spline_interpolators import INTERP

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
}
'''


def owners(response):
    expected = {
        '?NiBSplineInterpolator_CopyMembers@NiBSplineInterpolator@@QAEXPAV1@AAVCloningProcess@@@Z': INTERP,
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
            print('Win32', mode, 'morph references passed')


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--response', type=Path)
    args = parser.parse_args()
    if args.response:
        owners(args.response)
    run()
