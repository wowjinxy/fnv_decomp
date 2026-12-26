#include "fnv_native_havok_base.h"
#include "HavokStreambufFactory.h"
#include "fnv_native_havok_memory.h"
#include "fnv_native_havok_ref.h"
#include "fnv_native_havok_services.h"
#include "hkError.h"
#include "hkFileSystem.h"
#include "hkMemoryRouter.h"
#include "hkMonitorStream.h"

#include <array>
#include <atomic>
#include <cstdio>
#include <mutex>
#include <stdexcept>
#include <thread>
#include <utility>

namespace {
using FnvHavok::Singleton;
constexpr std::size_t MaxSingletons = 128; // retail quit's inline array size

struct State {
    std::recursive_mutex guard;
    std::atomic<bool> running{false};
    bool changing = false;
    std::thread::id owner;
    hkMemoryRouter* router = nullptr;
    // Keep the actual initialization order; releases run in reverse.
    std::array<Singleton*, MaxSingletons> created{};
    std::size_t count = 0;
};

State& Base() { static State state; return state; }

struct Transition {
    explicit Transition(State& s) : flag(s.changing) { flag = true; }
    ~Transition() { flag = false; }
    bool& flag;
};

void PublishFiles(hkFileSystem* files) noexcept
{
    DAT_01268364 = files;
    hkSingleton<hkFileSystem>::s_instance = files;
}

void Publish(hkFileSystem* files, hkError* error) noexcept
{
    PublishFiles(files);
    DAT_01268360 = error;
    hkError::s_instance = error;
    hkSingleton<hkError>::s_instance = error;
}

void UnwindSingletons(State& state) noexcept
{
    while (state.count) {
        auto& node = *state.created[--state.count];
        auto* object = std::exchange(node.instance, nullptr);
        state.created[state.count] = nullptr;
        if (object)
            object->removeReference();
        if (node.publish)
            node.publish(nullptr);
    }
}

void UnwindServices(State& state) noexcept
{
    hkReferencedObject::setLockMode(hkReferencedObject::LOCK_MODE_NONE);
    UnwindSingletons(state);
    auto* error = DAT_01268360;
    auto* files = DAT_01268364;
    Publish(files, nullptr);
    if (error)
        error->removeReference();
    Publish(nullptr, nullptr);
    if (files)
        files->removeReference();
}

bool BuildSingleton(State& state, Singleton& node)
{
    auto* instance = node.create();
    if (!instance)
        return false;
    node.instance = instance;
    state.created[state.count++] = &node;
    if (node.publish)
        node.publish(instance);
    return true;
}

void InitializeSingletons(State& state, Singleton* nodes, std::size_t count)
{
    std::array<Singleton*, MaxSingletons> pending{};
    std::size_t countPending = 0;
    // The caller provides the order observed in the linked retail chain.
    for (std::size_t i = 0; i < count; ++i) {
        auto& node = nodes[i];
        // Names for hkError/hkFileSystem/hkStackTracer exist in the chain,
        // but their factories are null: hkError and hkFileSystem are installed
        // before this walk. Retail creates the tracer on the first assertion.
        // The tracer has no factory but its lazy slot participates in
        // reverse shutdown, including after a failed initialization.
        if (!node.create && node.publish)
            state.created[state.count++] = &node;
        if (node.create && !node.instance && !BuildSingleton(state, node))
            pending[countPending++] = &node;
    }
    while (countPending) {
        const auto before = countPending;
        for (auto i = countPending; i-- > 0;) {
            if (BuildSingleton(state, *pending[i]))
                pending[i] = pending[--countPending];
        }
        if (countPending == before) {
            char explanation[192]{};
            std::snprintf(explanation, sizeof(explanation), "Havok singleton dependency not resolved: %s",
                          pending[0]->name);
            throw std::runtime_error(explanation);
        }
    }
}

void ReportInitFailure(FnvHavok::ErrorReport report, void* context, const char* problem) noexcept
{
    try {
        (report ? report : FnvHavok::PrintHavokMessage)(problem, context);
    } catch (...) {
        FnvHavok::PrintHavokMessage(problem, nullptr);
    }
}
}

// @fnv 0x006263f0: the startup thread relinquishes the previous reference
// and adopts the new one. The PC has one slot, exposed here under two names.
void FnvHavok::ReplaceFileSystem(hkFileSystem* replacement)
{
    auto& state = Base();
    std::lock_guard<std::recursive_mutex> guard(state.guard);
    auto* previous = DAT_01268364;
    if (previous == replacement)
        return;
    if (previous)
        previous->removeReference();
    PublishFiles(replacement);
}

int FnvHavok::StartBaseSystem(hkMemoryRouter* router, ErrorReport report, void* context,
                             Singleton* nodes, std::size_t count, void (*finish)()) noexcept
{
    auto& state = Base();
    std::lock_guard<std::recursive_mutex> guard(state.guard);
    if (state.running)
        return state.owner == std::this_thread::get_id() && state.router == router ? 0 : 1;
    if (state.changing || !router || !router->m_heap || !router->m_debug || !router->m_temp ||
        (count && !nodes) || count > MaxSingletons || DAT_01268364 || DAT_01268360 ||
        hkMemoryRouter::getInstancePtr() || hkMonitorStream::getInstancePtr())
        return 1;
    for (std::size_t i = 0; i < count; ++i)
        if (!nodes[i].name || nodes[i].instance)
            return 1;
    const Transition transition(state);
    if (hkBaseSystem_initThread(router) != 0)
        return 1;
    try {
        Publish(CreateNativeFileSystem(), nullptr);
        Publish(DAT_01268364, CreateDefaultError(report, context));
        InitializeSingletons(state, nodes, count);
        if (finish)
            finish();
        state.router = router;
        state.owner = std::this_thread::get_id();
        state.running.store(true, std::memory_order_release);
        return 0;
    } catch (const std::exception& error) {
        ReportInitFailure(report, context, error.what());
    } catch (...) {
        ReportInitFailure(report, context, "Havok singleton initialization failed");
    }
    UnwindServices(state);
    if (hkBaseSystem_quitThread() != 0)
        std::terminate(); // Never publish a usable system with stale thread state.
    return 1;
}

int FnvHavok::StopBaseSystem() noexcept
{
    auto& state = Base();
    std::lock_guard<std::recursive_mutex> guard(state.guard);
    if (state.changing)
        return 1;
    if (!state.running)
        return 0;
    if (state.owner != std::this_thread::get_id() || state.router != hkMemoryRouter::getInstancePtr())
        return 1;
    const Transition transition(state);
    UnwindServices(state);
    if (hkBaseSystem_quitThread() != 0)
        return 1;
    state.router = nullptr;
    state.owner = {};
    state.running.store(false, std::memory_order_release);
    return 0;
}

void FnvHavok::QuitBaseSingletons() noexcept
{
    auto& state = Base();
    std::lock_guard<std::recursive_mutex> guard(state.guard);
    if (!state.changing && state.running && state.owner == std::this_thread::get_id()) {
        const Transition transition(state);
        UnwindSingletons(state);
    }
}

bool FnvHavok::BaseSystemRunning() noexcept { return Base().running.load(std::memory_order_acquire); }

// PC 0x00CBB950 and 0x00CBBCB0. Both consult the same native state.
void Hkbasesystem_CopyGlobalValueToOutput(unsigned char* result)
{
    *result = FnvHavok::BaseSystemRunning() ? 1 : 0;
}
int ShutdownIfInitialized() { return FnvHavok::StopBaseSystem(); }
extern "C" void hkBaseSystem_quitSingletons() { FnvHavok::QuitBaseSingletons(); }
