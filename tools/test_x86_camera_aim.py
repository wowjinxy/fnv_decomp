"""Use the generated Win32 camera, real point math and matrix multiplication."""
from test_scene_bounds import excerpt
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x64_startup_crt import numeric_storage
from x86_camera_aim import CAMERA, MAIN
from x86_scene_basis import PARTICLE


def run():
    crt = numeric_storage()
    matrix = MAIN + 'console/nimatrix3.cpp'
    point = source(MAIN + 'console/nipoint3.inl')
    camera = source(CAMERA)
    check('camera_aim', '\n'.join([
        r'''
#include <cassert>
#include <cmath>
#include <cstring>
#include "NiMatrix3.h"
#include "NiUpdateData.h"
struct Frame { NiMatrix3 m_Rotate; NiPoint3 m_Translate; float scale; };
struct Node { Frame m_kWorld; };
struct NiCamera : Node {
    Node* m_pkParent = nullptr;
    Frame m_kLocal;
    int calls = 0;
    bool SetLookAt(const NiPoint3&, const NiPoint3&);
    void UpdateWorldData(NiUpdateData& d) {
        assert(!d.fTime && !d.pad1 && !d.pad2 && !d.pad3 && !d.pad4 && !d.pad5);
        assert(calls++ == 0);
    }
    void UpdateWorldBound() { assert(calls++ == 1); }
};
''',
        crt[crt.index('double FUN_00ec6054('):crt.index('\n', crt.index('float sqrt_004019b0('))],
        excerpt('src/staging/blk_00440000_od.cpp', 'float __cdecl NiSqrt_004579e0(float value)', '\n}'),
        excerpt(matrix, '__forceinline NiPoint3::NiPoint3(float', '\n{}'),
        excerpt(matrix, '#define NIM3_COLCOL', '#undef NIM3_COLCOL'),
        method(point, 'float NiPoint3::ComputeMagnitude() const'),
        method(point, 'NiPoint3 NiPoint3::CrossProduct('),
        excerpt('src/fallout_shared/tesland.cpp', 'NiPoint3 NiPoint3::ProcessAndReturnValue_0053d280(', '\n}'),
        excerpt(PARTICLE + 'nipsysgravityfieldmodifier_od_variant.cpp', 'void NiPoint3::Unitize()', '\n}'),
        excerpt(CAMERA, 'inline NiUpdateData::NiUpdateData()', '\n{}'),
        method(camera, 'static inline float CameraLengthSquared('),
        method(camera, 'bool NiCamera::SetLookAt('),
        r'''
int main() {
    NiCamera c;
    memset(&c.m_kLocal, 0x35, sizeof(Frame));
    Frame saved = c.m_kLocal;
    const NiPoint3 origin(0,0,0), y(0,1,0), z(0,0,1);
    c.m_kWorld.m_Translate = origin;
    assert(!c.SetLookAt(origin, y));
    c.m_kWorld.m_Translate.z = .000009f;
    assert(!c.SetLookAt(origin, y));
    c.m_kWorld.m_Translate.z = 5.f;
    assert(!c.SetLookAt(origin, z));
    assert(!c.SetLookAt(origin, NiPoint3(0, 1.e-6f, 0)));
    assert(!c.calls && !memcmp(&c.m_kLocal, &saved, sizeof(Frame)));
    // Tiny, but above the unit cross threshold. Raw cross would fail .5.
    assert(c.SetLookAt(origin, NiPoint3(0, 2.e-6f, 0)));
    const float axes[3][3] = {{0,0,1},{0,1,0},{-1,0,0}};
    for (unsigned i=0;i<3;i++) for (unsigned j=0;j<3;j++)
        assert(c.m_kLocal.m_Rotate.m_pEntry[i][j] == axes[i][j]);
    assert(c.calls == 2);
    c.calls = 0;
    Node parent;
    const float rot[3][3] = {{0,-1,0},{1,0,0},{0,0,1}};
    memcpy(&parent.m_kWorld.m_Rotate, rot, sizeof(rot));
    c.m_pkParent = &parent;
    c.m_kWorld.m_Translate = NiPoint3(2,3,5);
    assert(c.SetLookAt(NiPoint3(2,3,4), y));
    const float local[3][3] = {{0,1,0},{0,0,-1},{-1,0,0}};
    for (unsigned i=0;i<3;i++) for (unsigned j=0;j<3;j++)
        assert(c.m_kLocal.m_Rotate.m_pEntry[i][j] == local[i][j]);
    assert(c.calls == 2 && c.m_kLocal.scale == saved.scale);
    assert(!memcmp(&c.m_kLocal.m_Translate, &saved.m_Translate, sizeof(NiPoint3)));
}
''']), headers=('include/NiPoint3.h', 'include/NiMatrix3.h', 'include/NiUpdateData.h'))


if __name__ == '__main__':
    run()
