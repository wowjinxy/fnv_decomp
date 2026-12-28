#include "fnv_win32_island_viewer.h"
#include "fnv_win32_hk_context_view.h"
#include "fnv_win32_post_listener.h"
#include "hkProcessFactory.h"

int DAT_01268fdc = 0;

// D649F0 / D64A20
void hkpSimulationIslandViewer::WorldAddedCallback(hkpWorld* world) {
    FnvPhysics::attach(world, this);
}
void hkpSimulationIslandViewer::WorldRemovedCallback(hkpWorld* world) {
    FnvPhysics::detach(world, this);
}

// D64A50
hkpSimulationIslandViewer::hkpSimulationIslandViewer(const hkProcessFactory::Contexts& contexts)
    : hkpWorldViewerBase(&contexts) {
    auto* context = reinterpret_cast<FnvPhysics::ContextView*>(m_iValueAtOffset0C);
    if (context)
        for (int i = 0; i < context->worlds.getSize(); ++i)
            WorldAddedCallback(context->worlds[i]);
}

void IslandBounds::release() {
    auto& heap = hkMemoryRouter::getInstance().heap();
    for (int i = 0; i < m_iArrayLength; ++i)
        m_pData[i].~Elem();
    m_iArrayLength = 0;
    if (m_iCapacity >= 0) {
        heap.bufFree(m_pData, (m_iCapacity & 0x3fffffff) * sizeof(Elem));
        m_pData = nullptr;
        m_iCapacity = int(0x80000000);
    }
}

// D64AE0: detach before destroying the display arrays. D651F0,
// D65200 and D65210 are the compiler's secondary deleting entries.
hkpSimulationIslandViewer::~hkpSimulationIslandViewer() throw() {
    auto* context = reinterpret_cast<FnvPhysics::ContextView*>(m_iValueAtOffset0C);
    if (context)
        for (int i = 0; i < context->worlds.getSize(); ++i)
            WorldRemovedCallback(context->worlds[i]);
    m_contA.release();
    m_contB.release();
}

// D65180 / D651C0 / D651E0
hkProcess* hkpSimulationIslandViewer_create(const hkProcessFactory::Contexts& contexts) {
    return new hkpSimulationIslandViewer(contexts);
}
void hkpSimulationIslandViewer_registerViewer() {
    DAT_01268fdc = DAT_01269cd0->RegisterProcess("Simulation Islands", hkpSimulationIslandViewer_create);
}
int hkpSimulationIslandViewer::GetOperationType() { return DAT_01268fdc; }
