#include "fnv_win32_shape_viewer.h"

int __cdecl hkString_strCmp(const char*, const char*);
static void removeShapeWorld(void*, int);

// D657D0. FBF380 and FBF350 pack opaque gray through CABB00 before
// startup. The color slots have no other writers or users in the PC image.
hkpShapeDisplayViewer::hkpShapeDisplayViewer(const hkProcessFactory::Contexts& contexts)
    : hkpWorldViewerBase(&contexts) {
    for (auto* map : {&geometry, &users, &seen}) {
        *map = {0, 0, -1};
        map->reservePairs(hkMemoryRouter::getInstance().heap(), 0);
    }
    enabled = build = show = color = 1;
    instanceGeometry = rememberShapes = overrideColor = 0;
    time = -1.0f;
    fixedColor = 0xff787878;
    movingColor = 0xfff0f0f0;
    const int count = contexts.getSize();
    for (int i = 0; i < count; ++i) {
        using Query = const char* (__thiscall*)(hkProcessContext*);
        auto* process = contexts[i];
        auto query = (*reinterpret_cast<Query**>(process))[1];
        if (!hkString_strCmp("ShapeDisplayViewerOptions", query(process))) {
            // Context entries are +8 process views; read owner byte +58.
            enabled = reinterpret_cast<unsigned char*>(contexts[i])[0x50];
            break;
        }
    }
}

// D66080. MSVC supplies D661E0/F0 and D66200/10 adjusting entries and
// D66220 via the virtual destructor and hkpWorldViewerBase::operator delete.
hkpShapeDisplayViewer::~hkpShapeDisplayViewer() throw() {
    for (int i = worlds.getSize() - 1; i >= 0; --i)
        removeShapeWorld(this, i);
    seen.release(hkMemoryRouter::getInstance().heap());
    users.release(hkMemoryRouter::getInstance().heap());
    geometry.release(hkMemoryRouter::getInstance().heap());
    auto& heap = hkMemoryRouter::getInstance().heap();
    worlds.m_iElementCount = 0;
    if (worlds.m_iCapacityState >= 0)
        heap.bufFree(worlds.m_data, (worlds.m_iCapacityState & 0x3fffffff) * sizeof(void*));
    worlds.m_data = nullptr;
    worlds.m_iCapacityState = int(0x80000000);
}

// D65910 / D65950
hkProcess* CreateNativehkpShapeDisplayViewer(const hkProcessFactory::Contexts& contexts) {
    return new hkpShapeDisplayViewer(contexts);
}
void hkpShapeDisplayViewer_registerViewer() {
    DAT_01268fe0 = FnvHavok::ProcessFactory().RegisterProcess("Shapes", CreateNativehkpShapeDisplayViewer);
}
