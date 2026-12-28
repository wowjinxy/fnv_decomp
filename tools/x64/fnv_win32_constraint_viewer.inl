#include "hkpWorldViewerBase.h"
#include "hkpWorldPostSimulationListener.h"
#include "hkProcessFactory.h"
#include "hkMemoryRouter.h"
#include "fnv_win32_hk_context_view.h"

struct Entity;
namespace FnvPhysics {
void attach(hkpWorld*, hkpWorldPostSimulationListener*);
void detach(hkpWorld*, hkpWorldPostSimulationListener*);
}
extern int DAT_0126901c;

class hkpConstraintViewer final : public hkpWorldViewerBase, public hkpWorldPostSimulationListener {
public:
    explicit hkpConstraintViewer(const hkProcessFactory::Contexts&);
    ~hkpConstraintViewer() throw() override;
    int GetOperationType() override { return DAT_0126901c; }
    void WorldAddedCallback(hkpWorld* world) override { FnvPhysics::attach(world, this); }
    void WorldRemovedCallback(hkpWorld* world) override { FnvPhysics::detach(world, this); }
    void postSimulationCallback(hkpWorld*) override;
    void hkpConstraintViewer_draw(int constraint, Entity* masterEntity, int displayHandler);
    hkArrayBase<void*> m_constraints;
};
static_assert(offsetof(hkpConstraintViewer, m_constraints) == 0x2c);
static_assert(offsetof(hkpConstraintViewer, m_displayHandler) == 0x18);
static_assert(sizeof(hkpConstraintViewer) == 0x38);

// D698B0 subscribes immediately. D69200/D69230 also handle later
// worlds via the physics context listener, adjusting +20h to +28h.
hkpConstraintViewer::hkpConstraintViewer(const hkProcessFactory::Contexts& contexts)
    : hkpWorldViewerBase(&contexts) {
    auto* context = reinterpret_cast<FnvPhysics::ContextView*>(m_iValueAtOffset0C);
    if (context)
        for (int i=0; i<context->worlds.getSize(); ++i)
            WorldAddedCallback(context->worlds[i]);
}

// D69920 removes each post-simulation listener before releasing the
// optional array and entering DDCC60. D69AC0/D0/E0 adjust to D69AF0.
hkpConstraintViewer::~hkpConstraintViewer() throw() {
    auto* context = reinterpret_cast<FnvPhysics::ContextView*>(m_iValueAtOffset0C);
    if (context)
        for (int i=0; i<context->worlds.getSize(); ++i)
            WorldRemovedCallback(context->worlds[i]);

    auto& heap = hkMemoryRouter::getInstance().heap();
    const unsigned flags = m_constraints.m_iCapacityState;
    m_constraints.m_iElementCount = 0;
    if (!(flags & 0x80000000u))
        heap.bufFree(m_constraints.m_data, (flags & 0x3fffffffu) * sizeof(void*));
    m_constraints.m_data = nullptr;
    m_constraints.m_iCapacityState = 0x80000000u;
}

// D699C0 / D69A00 / D69AB0 share the registered process tag.
hkProcess* CreateNativehkpConstraintViewer(const hkProcessFactory::Contexts& contexts) {
    return new hkpConstraintViewer(contexts);
}
void hkpConstraintViewer_registerViewer() {
    DAT_0126901c = FnvHavok::ProcessFactory().RegisterProcess("Constraints", CreateNativehkpConstraintViewer);
}
