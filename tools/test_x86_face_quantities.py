"""Win32 5DD4A0/5DD4E0: the modifier limit and storage size are independent."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check


def run():
    prefix = 'src/fallout_shared/facegen/'
    quantity = method(source(prefix + 'bsfacegenkeyframe.cpp'),
                      'float BSFaceGenKeyframeMultiple::BSFaceGenKeyframeMultiple_GetQuantity(')
    modifier = method(source(prefix + 'bsfacegenanimationdata.cpp'),
                      'float BSFaceGenAnimationData::BSFaceGenAnimationData_GetModifierValue(')
    check('face_quantities', r'''
#include <cassert>
#include <climits>
struct BSFaceGenKeyframeMultiple {
    float* pQuantities;
    unsigned iNumQuantities;
    float BSFaceGenKeyframeMultiple_GetQuantity(unsigned);
};
struct BSFaceGenAnimationData {
    BSFaceGenKeyframeMultiple kfa8;
    float BSFaceGenAnimationData_GetModifierValue(int);
};
''' + quantity + '\n' + modifier + r'''
int main() {
    BSFaceGenAnimationData a{};
    auto get = [&](int i) { return a.BSFaceGenAnimationData_GetModifierValue(i); };
    assert(!get(0) && !get(-1) && !get(16));
    float values[18]{};
    values[0] = -4.25f;
    values[16] = 2.5f;
    values[17] = 12.f;
    a.kfa8 = {values, 18};
    assert(get(0) == -4.25f && get(16) == 2.5f && !get(17));
    assert(!get(-1) && !get(INT_MIN) && !get(INT_MAX));
    assert(a.kfa8.BSFaceGenKeyframeMultiple_GetQuantity(17) == 12.f);
    assert(!a.kfa8.BSFaceGenKeyframeMultiple_GetQuantity(18));
    assert(!a.kfa8.BSFaceGenKeyframeMultiple_GetQuantity(UINT_MAX));
    a.kfa8.iNumQuantities = 16;
    assert(!get(16) && values[16] == 2.5f);
}
''')


if __name__ == '__main__':
    run()
