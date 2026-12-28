#include "hkpWorldViewerBase.h"
#include "hkpContactListener.h"
#include "hkpWorld.h"
#include "hkProcessFactory.h"
#include "fnv_win32_hk_context_view.h"
#include "fnv_contact_event.h"

int DAT_01269004 = 0;

class hkpToiContactPointViewer final : public hkpWorldViewerBase, public hkpContactListener {
public:
    // D682D0: construction only subscribes to the context. D68310
    // attaches to existing worlds when the process is initialized.
    explicit hkpToiContactPointViewer(const hkProcessFactory::Contexts& contexts)
        : hkpWorldViewerBase(&contexts) {}
    int GetOperationType() override { return DAT_01269004; }
    void init() override;
    ~hkpToiContactPointViewer() throw() override;
    void WorldAddedCallback(hkpWorld*) override;
    void WorldRemovedCallback(hkpWorld*) override;
    void contact0(void*) override;
private:
    FnvPhysics::ContextView* context() const {
        return reinterpret_cast<FnvPhysics::ContextView*>(m_iValueAtOffset0C);
    }
};
static_assert(sizeof(hkpToiContactPointViewer) == 0x2c);
static_assert(offsetof(hkpToiContactPointViewer, m_displayHandler) == 0x18);
static_assert(offsetof(hkpToiContactPointViewer, m_iValueAtOffset0C) == 0x24);
static_assert(offsetof(hkpWorld, m_contactListeners) == 0x1a0);

// D68270 -> C93A20 and D682A0 -> C91A20. Called at +20h,
// but the address stored in the world is the contact interface at +28h.
void hkpToiContactPointViewer::WorldAddedCallback(hkpWorld* world) {
    FnvContact::Append(world->m_contactListeners, static_cast<hkpContactListener*>(this),
                       hkMemoryRouter::getInstance().heap());
}

void hkpToiContactPointViewer::WorldRemovedCallback(hkpWorld* world) {
    auto& list = world->m_contactListeners;
    list[list.indexOf(static_cast<hkpContactListener*>(this))] = nullptr;
}

void hkpToiContactPointViewer::init() {
    for (int i = 0; context() && i < context()->worlds.getSize(); ++i)
        WorldAddedCallback(context()->worlds[i]);
}

// D68350 -> DDCC60. D68710/20/30 are the +20/+8/+28 deleting
// adjustors. The contact interface has its destructor in slot three.
hkpToiContactPointViewer::~hkpToiContactPointViewer() throw() {
    for (int i = 0; context() && i < context()->worlds.getSize(); ++i)
        WorldRemovedCallback(context()->worlds[i]);
}

// D686B0 and D686F0
hkProcess* hkpToiContactPointViewer_create(const hkProcessFactory::Contexts& contexts) {
    return new hkpToiContactPointViewer(contexts);
}
void hkpToiContactPointViewer_registerViewer() {
    DAT_01269004 = DAT_01269cd0->RegisterProcess("Contact Points (TOI)", hkpToiContactPointViewer_create);
}
