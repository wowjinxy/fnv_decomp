"""Execute the Win32 camera clone and member copy with an observed AV base."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_camera_stream import CAMERA


def run():
    camera = source(CAMERA)
    check('camera_clone', r'''
#include <cassert>
#include <cstddef>
#include <cstring>
#include "NiFrustum.h"
#include "NiRect.h"
class CloningProcess;
class NiObject {
public:
    virtual ~NiObject() {}
    virtual NiObject* MakeClone(CloningProcess&) = 0;
};
struct Transform { float rot[9], m_Translate[3], scale; };
class NiAVObject : public NiObject {
public:
    unsigned char parent[0x30]{};
    Transform m_kLocal{}, m_kWorld{};
    void CopyMembers_00a5ac90(NiAVObject*, CloningProcess&);
};
class NiCamera : public NiAVObject {
public:
    NiObject* MakeClone(CloningProcess&) override;
    void CopyCameraMembers(NiCamera*, CloningProcess&);
    float m_aafWorldToCam[4][4]{};
    NiFrustum m_kViewFrustum{};
    float m_fMinNearPlaneDist = 0, m_fMaxFarNearRatio = 0;
    NiRect<float> m_kPort{};
    float m_fLODAdjust = 0;
};
static_assert(sizeof(NiCamera) == 0x114);
class CloningProcess {
public:
    NiAVObject* source;
    NiAVObject* copy;
};
void NiAVObject::CopyMembers_00a5ac90(NiAVObject* dest, CloningProcess& process)
{
    assert(process.source == this && !process.copy && dest != this);
    auto* view = static_cast<NiCamera*>(dest);
    assert(view->m_fLODAdjust == 0 && !view->m_kViewFrustum.m_bOrthographic);
    assert(view->m_aafWorldToCam[0][0] == 0 && !view->m_kWorld.m_Translate[0]);
    process.copy = dest;
    dest->m_kLocal = m_kLocal;
    dest->m_kWorld.rot[1] = 77;
    dest->m_kWorld.scale = -2;
}
''' + method(camera, 'NiObject* NiCamera::MakeClone(') + '\n' +
          method(camera, 'void NiCamera::CopyCameraMembers(') + r'''
int main()
{
    NiCamera src;
    src.parent[1] = 12;
    src.m_kLocal.scale = 3;
    src.m_kWorld.rot[1] = 9;
    src.m_kWorld.scale = 6;
    for (int i = 0; i < 3; ++i) src.m_kWorld.m_Translate[i] = 100 + i;
    for (int i = 0; i < 16; ++i) src.m_aafWorldToCam[i/4][i%4] = i + 1;
    src.m_kViewFrustum = {1, 2, 3, 4, 5, 6, true, 0xAD, 0xBEEF};
    src.m_kPort = {7, 8, 9, 10};
    src.m_fLODAdjust = -4;
    src.m_fMinNearPlaneDist = 0.25f;
    src.m_fMaxFarNearRatio = 1001;
    CloningProcess process{&src};
    NiObject* origin = &src;
    auto* dest = static_cast<NiCamera*>(origin->MakeClone(process));
    assert(dest == process.copy && dest->parent[1] == 0);
    assert(dest->m_kLocal.scale == 3 && dest->m_kWorld.rot[1] == 77 && dest->m_kWorld.scale == -2);
    assert(!memcmp(&src.m_kWorld.m_Translate, &dest->m_kWorld.m_Translate, 12));
    assert(!memcmp(&src.m_aafWorldToCam, &dest->m_aafWorldToCam, 0x114 - 0x9C));
    delete dest;
}
''', headers=('include/NiFrustum.h', 'include/NiRect.h'))


if __name__ == '__main__':
    run()
