"""Win32 startup screen geometry and its shared model-space bound."""
from x86_doors import edit, block

MAIN = 'src/gamebryo2.2/corelibs/nimain/'
BOUND = MAIN + 'console/nibound_console.cpp'
GEOMETRY = MAIN + 'nigeometrydata.cpp'
SCREEN = MAIN + 'niscreenelementsdata.cpp'
STARTUP = 'src/fallout/misc/main.cpp'
STAGING = 'src/staging/blk_00a80000_o2.cpp'


def screen_geometry(text, path):
    if path == BOUND:
        return block(text, 'struct Vec88\n', '#include <math.h>', BOUND_BODY)
    if path == GEOMETRY:
        text = block(text, 'struct NiBoundProxy\n', 'struct NiGeometryDataRecovered', '')
        return edit(text, 'reinterpret_cast<NiBoundProxy*>(&m_kBound)->ComputeBoundingSphere(',
                    'm_kBound.ComputeBoundingSphere(')
    if path == STAGING:
        # 00A87900 now lives with the other screen geometry methods.
        return block(text, 'struct FUN_00a87900_class {', 'extern int DAT_011f5b84;', '')
    if path == SCREEN:
        return text + DATA_BODY
    if path == STARTUP:
        return startup(text)
    return text


BOUND_BODY = r'''
#include "NiBound.h"
#include <math.h>

// @fnv 0x00a7ee30: center of the axis-aligned box, then farthest point.
void NiBound::ComputeFromPoints(int count, const NiPoint3* points)
{
    if (count <= 0) {
        m_kCenter = NiPoint3::ZERO;
        m_fRadius = 0;
        return;
    }
    NiPoint3 lo = points[0], hi = lo;
    for (int i = 1; i < count; ++i) {
        const NiPoint3& p = points[i];
        if (p.x < lo.x) lo.x = p.x;
        if (p.y < lo.y) lo.y = p.y;
        if (p.z < lo.z) lo.z = p.z;
        if (p.x > hi.x) hi.x = p.x;
        if (p.y > hi.y) hi.y = p.y;
        if (p.z > hi.z) hi.z = p.z;
    }
    m_kCenter.x = (lo.x + hi.x) * 0.5f;
    m_kCenter.y = (lo.y + hi.y) * 0.5f;
    m_kCenter.z = (lo.z + hi.z) * 0.5f;
    float farthest = 0;
    for (int i = 0; i < count; ++i) {
        float dx = points[i].x - m_kCenter.x;
        float dy = points[i].y - m_kCenter.y;
        float dz = points[i].z - m_kCenter.z;
        float squared = dx*dx + dy*dy + dz*dz;
        if (squared > farthest)
            farthest = squared;
    }
    m_fRadius = static_cast<float>(sqrt(static_cast<double>(farthest)));
}

void NiBound::ComputeBoundingSphere(unsigned count, const NiPoint3* points)
{
    ComputeFromPoints(static_cast<int>(count), points);
}
'''

DATA_BODY = r'''
static_assert(offsetof(NiScreenElementsData, m_usVertices) == 8);
static_assert(offsetof(NiScreenElementsData, m_kBound) == 0x10);
static_assert(offsetof(NiScreenElementsData, m_pkVertex) == 0x20);
static_assert(offsetof(NiScreenElementsData, m_pkTexture) == 0x2c);
static_assert(offsetof(NiScreenElementsData, m_bBoundNeedsUpdate) == 0x6e);

// @fnv 0x00a87900
void NiScreenElementsData::NiScreenElementsData_UpdateBound()
{
    m_bBoundNeedsUpdate = false;
    if (m_usVertices)
        m_kBound.ComputeFromPoints(m_usVertices, m_pkVertex);
}

// @fnv 0x00a66960: the PC accessor does not apply a set stride.
NiPoint2* NiGeometryData::NiGeometryData_GetTextureSet(unsigned short)
{
    return m_pkTexture;
}
'''


def startup(text):
    text = block(text, 'namespace fnv_0086e420 {', '}  // namespace fnv_0086e4b0', WRAPPERS)
    text = edit(text, '}  // namespace fnv_0086e4b0', '')
    receiver = 'DAT_011dec94.Modelloader_GetReferencedThis()'
    for name, args in (('SetRectangle', '0, 0.0f, 0.0f, 1.0f, 1.0f'),
                       ('UpdateBound', ''), ('SetTextures', '0, 0, 0.0f, 0.0f, 1.0f, 1.0f')):
        text = edit(text, f'{receiver}->NiScreenElements_{name}({args});',
                    f'::FnvScreen::{name}(reinterpret_cast<::NiGeometry*>({receiver})'
                    + (', ' + args if args else '') + ');')
    return text


WRAPPERS = r'''
namespace FnvScreen {
// The PC wrappers all borrow model data via 005495F0.
static_assert(offsetof(NiGeometry, m_spModelData) == 0xb8);

// @fnv 0x0086e420
bool SetRectangle(NiGeometry* screen, int polygon, float left, float top, float width, float height)
{
    return static_cast<NiScreenElementsData*>(screen->GetModelData())->SetRectangle(
        polygon, left, top, width, height);
}

// @fnv 0x0086e460
bool SetTextures(NiGeometry* screen, int polygon, unsigned short set, float left, float top, float right, float bottom)
{
    return static_cast<NiScreenElementsData*>(screen->GetModelData())->SetRectangleBounds(
        polygon, set, left, top, right, bottom);
}

// @fnv 0x0086e4b0
void UpdateBound(NiGeometry* screen)
{
    static_cast<NiScreenElementsData*>(screen->GetModelData())->NiScreenElementsData_UpdateBound();
}
}
'''
