"""Win32 phantom viewer: world notifications, complete receiver and listener lifetime."""
from x86_doors import block, edit

PHANTOM = 'src/havok/physics/utilities/visualdebugger/viewer/dynamics/hkpphantomdisplayviewer.cpp'

WORLD = '''
static_assert(sizeof(hkpPhantomDisplayViewer) == 0x3c);
static_assert(sizeof(hkpWorldViewerBase) == 0x28);
static_assert(offsetof(hkpPhantomDisplayViewer, m_iValueAtOffset0C) == 0x24);
static_assert(offsetof(hkpPhantomDisplayViewer, m_kIds) == 0x30);
static_assert(offsetof(hkpWorld, m_phantoms) == 0x110);
static_assert(offsetof(FnvPhysics::ContextView, worlds) == 0x6c);

// @fnv 0x00d662c0
void hkpPhantomDisplayViewer::addWorld(hkpWorld* world)
{
    auto* listener = static_cast<hkpPhantomListener*>(this);
    FnvWorld::addPhantomListener(world, listener);
    FnvPhysics::attach(world, this);
    for (int i = 0; i < world->m_phantoms.m_iElementCount; ++i)
        listener->PhantomAddedCallback(world->m_phantoms.m_data[i]);
}

// @fnv 0x00d66250
void hkpPhantomDisplayViewer::removeWorld(hkpWorld* world) throw()
{
    auto* listener = static_cast<hkpPhantomListener*>(this);
    FnvWorld::removePhantomListener(world, listener);
    FnvPhysics::detach(world, this);
    for (int i = 0; i < world->m_phantoms.m_iElementCount; ++i)
        listener->PhantomRemovedCallback(world->m_phantoms.m_data[i]);
}

// PC table 010D1BAC receives the world listener at +20h.
// @fnv 0x00d66380
void hkpPhantomDisplayViewer::WorldAddedCallback(hkpWorld* world) { addWorld(world); }
// @fnv 0x00d66370
void hkpPhantomDisplayViewer::WorldRemovedCallback(hkpWorld* world) { removeWorld(world); }
// @fnv 0x00d66b10
int hkpPhantomDisplayViewer::GetOperationType() { return DAT_01268ff0; }

// @fnv 0x00d66330
void hkpPhantomDisplayViewer::init()
{
    auto* context = reinterpret_cast<FnvPhysics::ContextView*>(m_iValueAtOffset0C);
    if (context)
        for (int i = 0; i < context->worlds.m_iElementCount; ++i)
            addWorld(context->worlds.m_data[i]);
}

// @fnv 0x00d66490
hkpPhantomDisplayViewer::~hkpPhantomDisplayViewer()
{
    auto* context = reinterpret_cast<FnvPhysics::ContextView*>(m_iValueAtOffset0C);
    if (context)
        for (int i = 0; i < context->worlds.m_iElementCount; ++i)
            removeWorld(context->worlds.m_data[i]);
}
'''

DISPATCH = '''
namespace FUN_00d66490 {
// The two phantom callbacks arrive at +28h. The old post-simulation
// body uses a view starting at +0Ch: handler +0Ch, tracked array +24h.
static_assert(offsetof(ViewerList, entries) == 8);
static_assert(offsetof(fnv_00d66530::Vw66530Self, m_args) == 8);
static_assert(offsetof(S00d667b0_Viewer, displayHandler) == 0x0c);
static_assert(offsetof(S00d667b0_Viewer, tracked) == 0x24);
static_assert(offsetof(hkpPhantomDisplayViewer, m_displayHandler) == 0x18);
void hkpPhantomDisplayViewer::PhantomAddedCallback(hkpPhantom* phantom)
{
    using namespace fnv_00d66530;
    auto* part = static_cast<hkpPhantomListener*>(this);
    reinterpret_cast<Vw66530Self*>(part)->hkpPhantomDisplayViewer_phantomAddedCallback(
        reinterpret_cast<Vw66530Arg*>(phantom));
}
void hkpPhantomDisplayViewer::PhantomRemovedCallback(hkpPhantom* phantom)
{
    auto* part = static_cast<hkpPhantomListener*>(this);
    reinterpret_cast<ViewerList*>(part)->RemoveViewer(reinterpret_cast<Viewer*>(phantom));
}
void hkpPhantomDisplayViewer::postSimulationCallback(hkpWorld* world)
{
    auto* view = reinterpret_cast<unsigned char*>(this) + 0x0c;
    reinterpret_cast<S00d667b0_Viewer*>(view)->S00d667b0_Viewer::postSimulationCallback(world);
}
}

// @fnv 0x00d66770
hkProcess* CreateNativehkpPhantomDisplayViewer(const hkProcessFactory::Contexts& contexts)
{
    return new FUN_00d66490::hkpPhantomDisplayViewer(&contexts);
}
'''


def phantom_world(text, path):
    if path != PHANTOM:
        return text
    # fnv_native_havok_process owns 01268FF0. D66B06 writes the registration
    # result, and D66699/D666AC read the same slot from the add callback.
    text = edit(text, 'extern int DAT_01268ff0;\nvoid* __cdecl hkpPhantomDisplayViewer_create();',
                'extern int DAT_01268ff0;')
    text = edit(text, 'namespace fnv_00d66530 {\nextern int DAT_01268ff0;',
                'namespace fnv_00d66530 {')
    text = block(text, 'struct Container\n', 'struct FUN_00d663f0_Class', '''#include "fnv_win32_hk_world_listeners.h"
#include "fnv_win32_hk_context_view.h"
namespace FnvPhysics {
void attach(hkpWorld*, hkpWorldPostSimulationListener*);
void detach(hkpWorld*, hkpWorldPostSimulationListener*);
}

''')
    text = block(text, 'namespace fnv_00d66b60 {', 'struct Viewer\n', '')
    text = block(text, 'struct FnvCpu_FUN_00d66770_CpuBlock', 'namespace fnv_00e015d0 {', '')
    text = block(text, 'class FUN_00d66430 : public hkpWorldViewerBase,', 'namespace phantomViewerMemory {', '')
    text = block(text, 'namespace fnv_00d66b20 {', 'namespace fnv_00d66530 {', '')
    text = edit(text, '    virtual ~hkpPhantomDisplayViewer();', '''    explicit hkpPhantomDisplayViewer(const void* contexts);
    virtual ~hkpPhantomDisplayViewer();
    void init() override;
    void WorldAddedCallback(hkpWorld* world) override;
    void PhantomRemovedCallback(hkpPhantom* phantom) override;
    void addWorld(hkpWorld* world);''')
    text = block(text, '// Destructor that detaches from each world', 'extern "C" void _ReadWriteBarrier',
                 '''// @fnv 0x00d66430
hkpPhantomDisplayViewer::hkpPhantomDisplayViewer(const void* contexts)
    : hkpWorldViewerBase(contexts) {}
''' + WORLD + '}\n\n')
    return text + '\n' + DISPATCH
