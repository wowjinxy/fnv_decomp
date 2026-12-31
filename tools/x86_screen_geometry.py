"""Win32 startup screen geometry and its shared model-space bound."""
from x86_doors import edit, block
from x86_media_access import GLOBALS, GLOBAL_HEADER

MAIN = 'src/gamebryo2.2/corelibs/nimain/'
BOUND = MAIN + 'console/nibound_console.cpp'
GEOMETRY = MAIN + 'nigeometrydata.cpp'
SCREEN = MAIN + 'niscreenelementsdata.cpp'
STARTUP = 'src/fallout/misc/main.cpp'
STAGING = 'src/staging/blk_00a80000_o2.cpp'


def screen_geometry(text, path):
    if path == GLOBAL_HEADER:
        return edit(text, 'extern GlobalObject_00633c90 g_011dec94;',
                    'class NiScreenElements;\nextern NiPointer<NiScreenElements> g_011dec94;')
    if path == GLOBALS:
        return edit(text, 'GlobalObject_00633c90 g_011dec94(0);', 'NiPointer<NiScreenElements> g_011dec94(0);')
    if path == 'src/staging/blk_00860000_od.cpp':
        return text + '\ntemplate NiPointer<NiScreenElements>::NiPointer(NiScreenElements*);\n'
    if path == 'include/NiScreenElementsData.h':
        text = block(text, '    bool Insert(int, int, int);', '    bool SetRectangle(',
                     '    int Insert(unsigned short, unsigned short, const unsigned short*);\n\n')
        return edit(text, '    bool SetRectangleBounds(int, float, float, float, float);\n', '')
    if path.startswith('src/bsshader/'):
        return shader_calls(text, path)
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
        return insertion(text) + DATA_BODY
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
    # 00FA24A0 and 00FD8EA0 own the smart pointer. 0086C952 clears
    # the same reference after releasing the background render target.
    text = edit(text, 'extern Resource DAT_011dec94;\n', '')
    text = block(text, 'struct FUN_00a87810 : NiMemObject', 'struct FUN_00a75650 : NiMemObject', '')
    text = edit(text, '#include "../../../include/NiGeometry.h"',
                '#include "../../../include/NiGeometry.h"\n#include "NiScreenElements.h"\n'
                'extern NiPointer<NiScreenElements> g_011dec94;\n'
                'static_assert(sizeof(NiScreenElements) == 0xc4);\n'
                'static_assert(sizeof(NiScreenElementsData) == 0x70);')
    text = edit(text, 'DAT_011dec94.FUN_0066b0d0((InputObject*)new FUN_00a87810('
                'new FUN_00a881e0(0, 0, 1, 1, 1, 4, 1, 2, 1)));',
                'g_011dec94 = new ::NiScreenElements(new ::NiScreenElementsData(false, false, 1, 1, 1, 4, 1, 2, 1));')
    text = block(text, 'struct FUN_0086e3f0_shell : public NiGeometry', '}  // namespace fnv_0086e4b0', WRAPPERS)
    text = edit(text, '}  // namespace fnv_0086e4b0', '')
    receiver = 'g_011dec94.m_pObject'
    text = edit(text, 'DAT_011dec94.Modelloader_GetReferencedThis()', receiver, 9)
    text = edit(text, f'{receiver}->NiAVObject_AttachProperty(',
                f'{receiver}->NiAVObject::NiAVObject_AttachProperty(', 2)
    text = edit(text, f'{receiver}->UpdateProperties();', f'{receiver}->NiAVObject::UpdateProperties();')
    text = edit(text, f'reinterpret_cast<::NiAVObject*>({receiver})->Update(i);',
                f'{receiver}->NiAVObject::Update(i);')
    for name, args in (('Insert', '4, 0, 0'),
                       ('SetRectangle', '0, 0.0f, 0.0f, 1.0f, 1.0f'),
                       ('UpdateBound', ''), ('SetTextures', '0, 0, 0.0f, 0.0f, 1.0f, 1.0f')):
        text = edit(text, f'{receiver}->NiScreenElements_{name}({args});',
                    f'::FnvScreen::{name}({receiver}'
                    + (', ' + args if args else '') + ');')
    return text


WRAPPERS = r'''
namespace FnvScreen {
// The PC wrappers all borrow model data via 005495F0.
static_assert(offsetof(NiGeometry, m_spModelData) == 0xb8);

// @fnv 0x0086e3f0
int Insert(NiGeometry* screen, unsigned short vertices, unsigned short triangles, const unsigned short* indices)
{
    return static_cast<NiScreenElementsData*>(screen->GetModelData())->Insert(vertices, triangles, indices);
}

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


def shader_calls(text, path):
    file = path.rsplit('/', 1)[1]
    if file == 'debugshader.cpp':
        text = edit(text, 'inline bool InsertScreenElement(NiScreenElements* geometry, int a, int b, int c)',
                    'inline int InsertScreenElement(NiScreenElements* geometry, unsigned short a, '
                    'unsigned short b, const unsigned short* c)')
    elif file == 'imagespacemanager.cpp':
        text = edit(text, '->SetRectangleBounds(', '->SetRectangle(', 2)
    elif file == 'imagespaceshadermenuunpack.cpp':
        text = edit(text, '->FUN_00a67050(0);', '->SetDataConsistency(NiGeometryData::MUTABLE);')
    elif file != 'imagespaceeffectwaterdisplacement.cpp':
        return text
    return edit(text, '->FUN_00a88130(', '->SetRectangleBounds(', 2 if file == 'imagespacemanager.cpp' else 1)


def insertion(text):
    text = block(text, 'extern void* __cdecl FUN_00ec44d0(', '// @fnv 0x00a87ae0', '''
#include "MemoryManagerGlobals.h"
#include "MemoryManager.h"
#include "fnv_win32_scene_basis.h"

inline void* NiPoint2::operator new[](size_t uiSize)
{
    return g_memoryManager.Allocate(uiSize);
}

static_assert(offsetof(NiScreenElementsData, m_usTriangles) == 0x40);
static_assert(offsetof(NiScreenElementsData, m_uiTriListLength) == 0x44);
static_assert(offsetof(NiScreenElementsData, m_pusTriList) == 0x48);
static_assert(offsetof(NiScreenElementsData, m_akPolygon) == 0x58);
static_assert(offsetof(NiScreenElementsData, m_ausPIndexer) == 0x5c);

''')
    text = edit(text, 'unsigned int ScreenPolygonInsertion::NiScreenElementsData_Insert(',
                'int NiScreenElementsData::Insert(')
    text = edit(text, 'return 0xffffffff;', 'return -1;', 2)
    text = edit(text, 'FUN_00ec61c0(', '::memset(', 2)
    text = edit(text, 'reinterpret_cast<NiPoint3*>(new PointStorage[usNewMaxVertices])',
                'new NiPoint3[usNewMaxVertices]', 2)
    text = block(text, '                PointStorage a;', '\n            }',
                 '                m_pkNormal[i] = NegatePoint(FnvBasis::UnitZ());')
    text = edit(text, 'NegatePoint(DAT_011a9484)', 'NegatePoint(FnvBasis::UnitZ())')
    return edit(text, '// @fnv 0x00a87ae0',
                'static inline NiPoint3 NegatePoint(const NiPoint3&);\n\n// @fnv 0x00a87ae0')
