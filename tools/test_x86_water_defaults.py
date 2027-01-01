"""Exercise the verified TESWaterSystem init/teardown slices without a renderer."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_water_defaults import OWNER, POINT, WATER


def run():
    obj = source(OWNER)
    water = source(WATER)
    assert water.count('::LinearInterpolate(-0.5f, 0.5f, -512.0f, 512.0f, ') == 6
    assert water.count('::LinearInterpolate(') == 8
    assert 'DAT_01200028 = ::LinearInterpolate(0.5f, -0.5f, ' in water
    assert 'DAT_01200024 = ::LinearInterpolate(-0.5f, 0.5f, ' in water
    assert 'NiPoint2 DAT_011f4980;' in source(POINT)
    shared = obj[obj.index('NiColorA DAT_011ff3b8,'):obj.index('int DAT_011c7a44;')]
    ctor = method(obj, 'TESWaterSystem::TESWaterSystem()')
    colours = ctor[ctor.index('    DAT_011ff3b8 ='):ctor.index('    m30 = 0;')]
    name = ctor[ctor.index('    kPoint28 ='):ctor.index('    m48 = 0;')]
    dtor = method(obj, 'TESWaterSystem::~TESWaterSystem()')
    release = dtor[dtor.index('    ::delete DAT_011c7a54;'):]
    check('water_defaults', '\n'.join([r'''
#include <cassert>
#include <intrin.h>
#include "NiFixedString.h"
#include "NiPoint2.h"
#include "fnv_native_string_table.inl"
NiPoint2 DAT_011f4980;
''', source('src/bsshader/imagespaceeffectparam.h'), shared,
        method(source('src/fallout_shared/globalfunc.cpp'), 'float LinearInterpolate('),
        'void ClearName() {', release, r'''
int main()
{
    assert(LinearInterpolate(-.5f,.5f,-512,512,-512) == -.5f);
    assert(LinearInterpolate(-.5f,.5f,-512,512,0) == 0);
    assert(LinearInterpolate(-.5f,.5f,-512,512,1024) == 1);
    assert(LinearInterpolate(.5f,-.5f,-16,16,16) == -.5f);
    NiGlobalStringTable__SDMInit();
    for (int j = 0; j < 2; ++j) {
        NiPoint2 kPoint28;
        kPoint28.x = kPoint28.y = 5;
        int m_uiPathPointIndex = 3;
        DAT_011c7a3c = 7;
        auto handle = NiGlobalStringTable::AddString("WATER");
''', colours, name, r'''
        assert(!m_uiPathPointIndex && !DAT_011c7a3c && !kPoint28.x && !kPoint28.y);
        auto& a = DAT_011ff3b8;
        auto& b = DAT_011ff3c8;
        auto& c = DAT_011ff3d8;
        assert(a.r == 0 && a.g == .5f && a.b == .5f && a.a == 1);
        assert(b.r == 0 && b.g == 0 && b.b == .1f && b.a == 1);
        assert(c.r == 1 && c.g == 1 && c.b == 1 && c.a == 1);
        a.r = b.g = c.b = 9;
        assert(DAT_011c7a54->m_kHandle == handle && StringRecord(handle)->refs == 2);
        ClearName();
        ClearName();
        assert(!DAT_011c7a54 && StringRecord(handle)->refs == 1);
        NiGlobalStringTable::DecRefCount(handle);
        NiGlobalStringTable_FreeUnusedStrings();
    }
    NiGlobalStringTable__SDMShutdown();
}
''']), ('include/NiFixedString.h', 'include/NiGlobalStringTable.h'), native_allocator=True)


if __name__ == '__main__':
    run()
