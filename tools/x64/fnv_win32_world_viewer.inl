#include "hkpWorldViewerBase.h"
#include "fnv_win32_hk_context_view.h"
#include "hkMemoryRouter.h"
#include "hkpWorldPostSimulationListener.h"

int __cdecl hkString_strCmp(const char*, const char*);

static_assert(sizeof(hkpWorldViewerBase) == 0x28);
static_assert(offsetof(hkpWorldViewerBase, m_iValueAtOffset0C) == 0x24);
static_assert(offsetof(hkpWorldViewerBase, m_displayHandler) == 0x18);

// DDCC40. The abstract context listener has two pure callbacks.
// DDCCB0 installs A89AF0 for both slots on the world viewer base.
hkpPhysicsContextWorldListener::~hkpPhysicsContextWorldListener() throw() {}
void hkpWorldViewerBase::WorldAddedCallback(hkpWorld*) {}
void hkpWorldViewerBase::WorldRemovedCallback(hkpWorld*) {}

void* hkpWorldViewerBase::operator new(std::size_t n) {
    return hkReferencedObject::operator new(n);
}
void hkpWorldViewerBase::operator delete(void* p) {
    auto& heap = hkMemoryRouter::getInstance().heap();
    const auto* bytes = static_cast<const unsigned char*>(p);
    heap.blockFree(p, bytes[4] | (bytes[5] << 8));
}

// DDCCB0: contexts are process subobjects, not reference-counted roots.
hkpWorldViewerBase::hkpWorldViewerBase(const void* raw) throw()
    : hkProcess(true), m_iValueAtOffset0C(nullptr) {
    const auto& contexts = *static_cast<const hkArray<hkProcessContext*>*>(raw);
    const int count = contexts.getSize();
    for (int i = 0; i < count; ++i) {
        using Type = const char* (__thiscall*)(hkProcessContext*);
        auto* process = contexts[i];
        auto getType = (*reinterpret_cast<Type**>(process))[1];
        if (hkString_strCmp("Physics", getType(process))) continue;
        process = contexts[i];
        if (process) {
            auto* root = reinterpret_cast<char*>(process) - offsetof(FnvPhysics::ContextView, process);
            m_iValueAtOffset0C = reinterpret_cast<hkpPhysicsContext*>(root);
            reinterpret_cast<FnvPhysics::ContextView*>(root)->addWorldAddedListener(this);
            reinterpret_cast<hkReferencedObject*>(m_iValueAtOffset0C)->addReference();
        }
        break;
    }
}

// DDCC60
hkpWorldViewerBase::~hkpWorldViewerBase() throw() {
    if (m_iValueAtOffset0C) {
        reinterpret_cast<FnvPhysics::ContextView*>(m_iValueAtOffset0C)->removeWorldAddedListener(this);
        reinterpret_cast<hkReferencedObject*>(m_iValueAtOffset0C)->removeReference();
        m_iValueAtOffset0C = nullptr;
    }
}

// Base hkProcess table: D60B90, A89AF0, D611E0, A29680, A89AF0.
void hkProcess::CollectProcessCommands(hkUint8*& commands, int& count) {
    commands = nullptr;
    count = 0;
}
void hkProcess::ExecuteCommand(hkUint8) {}
void hkProcess::init() {}
void hkProcess::step(float) {}
void hkpWorldPostSimulationListener::EntityRemovalCallback(hkpEntity*) {}
bool hkProcess::isActive() {
    if (!m_outStream) return false;
    // D607E0: the writer returns hkBool via the caller's result byte.
    using Check = hkBool* (__thiscall*)(void*, hkBool*);
    void* writer = reinterpret_cast<void**>(m_outStream)[2];
    hkBool result;
    (*reinterpret_cast<Check**>(writer))[3](writer, &result);
    return result;
}
