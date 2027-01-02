// Main::Main (0086c160), Main::~Main (0086c880) and the single deleting
// caller at 0086b8f7. The owning type must be complete at both new and delete.
#include "fnv_startup_world.h"
#include "fnv_native_tasks.h"
#include "NiCamera.h"
#include "fnv_native_controls.h"
#ifdef _M_IX86
#include "BSFogProperty.h"
#include "fnv_win32_sky_roots.h"
#include "NiScreenElements.h"
extern NiPointer<NiScreenElements> g_011dec94;
extern NiPointer<BSFogProperty> g_011deb00;
#endif

void ClearArchiveTables();
#include "fnv_render_cleanup.h"

struct FUN_0086c160 {
    bool paused = false, quitGame = false, exitToMainMenu = false, active = false;
    bool b4 = false, b5 = false, b6 = false, b7 = false;
    void* arg1;
    void* arg2;
    unsigned int thread;
    int state = 0;
    FnvTasks::MainQueues queues;
    NiPointer<BSShaderAccumulator> acc88, acc8c, acc90, acc94, acc98;
    bool flag9c = false;
    NiPointer<NiCamera> camera;

    FUN_0086c160(void* window, void* instance);
    ~FUN_0086c160();
};
static_assert(sizeof(FUN_0086c160) == (sizeof(void*) == 4 ? 0xa4 : 312), "Main layout");

FUN_0086c160::FUN_0086c160(void* window, void* instance)
    : arg1(window), arg2(instance), thread(GetCurrentThreadId()) {
    FnvStartup::SetMainTarget(FnvStartup::MainTarget::RenderedMenu, nullptr);
    // All five Win32 allocations call B660D0, including the no-groups pass.
#ifdef _M_IX86
    static constexpr auto normal = BSShaderManager::BRCM_NORMAL;
    static constexpr auto noGroups = BSShaderManager::BRCM_NO_GROUPS;
    static_assert(normal == 99 && noGroups == 100);
    static_assert(sizeof(BSShaderAccumulator) == 0x280);
    static_assert(offsetof(BSShaderAccumulator, eRenderMode) == 0x19c);
    static_assert(offsetof(BSShaderAccumulator, b1stPerson) == 0x85);
    static_assert(offsetof(FUN_0086c160, acc94) == 0x94);
#else
    static constexpr int normal = 99, noGroups = 100;
#endif
    acc88 = new BSShaderAccumulator(normal, 1, 759);
    acc8c = new BSShaderAccumulator(normal, 1, 759);
    acc8c.m_pObject->eRenderMode = 12;
    acc8c.m_pObject->b1stPerson = true;
    acc90 = new BSShaderAccumulator(normal, 1, 759);
    acc90.m_pObject->eRenderMode = 12;
    acc90.m_pObject->b1stPerson = true;
    acc94 = new BSShaderAccumulator(noGroups, 1, 4);
    acc94.m_pObject->eRenderMode = 13;
    acc98 = new BSShaderAccumulator(normal, 1, 759);
    camera = new NiCamera();
    if (*::g_011c3ea4.Int() > 1)
        queues.Start();

    using DescribeThread = HRESULT (WINAPI*)(HANDLE, PCWSTR);
    const auto describe = reinterpret_cast<DescribeThread>(reinterpret_cast<void*>(
        GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "SetThreadDescription")));
    if (describe)
        describe(GetCurrentThread(), L"Main");
    {
        AutoMemContext context(13, true, __FILE__, 3526);
        FnvInput::Create(instance, window);
        FnvInput::Load();
    }
    {
        AutoMemContext context(11, true, __FILE__, 3541);
        InitializeMainAudio(window);
    }
}

namespace fnv_0086c880 {
// Keep unresolved renderer resources explicit until their native owners exist.
// These are not 32-bit payloads and must not be released via the queue layout.
struct List86 {
    void FUN_0066b0d0(int);
};
extern List86 DAT_011d6e5c;
#ifndef _M_IX86
extern List86 DAT_011ded58;
extern List86 DAT_011dec94;
extern List86 DAT_011deb34, DAT_011deda4, DAT_011deb00;
#endif

struct Delete86 {
    virtual ~Delete86();
};
extern Delete86* DAT_011d5730[4];
extern Delete86* DAT_011d52f0[238];
extern Delete86* DAT_011d5240[9];
extern Delete86* DAT_011d51b0[8];
extern Delete86* DAT_011d51d0[28];
extern Delete86* DAT_011d5128[14];
extern Delete86* DAT_011d5160[20];
extern Delete86* DAT_011d5268[34];
extern Delete86* DAT_011d56a8[34];

template<size_t N>
void DeleteLabels(Delete86* (&labels)[N]) {
    for (auto& label : labels) {
        delete label;
        label = nullptr;
    }
}

void ReleaseLabels() {
    DeleteLabels(DAT_011d5730);
    DeleteLabels(DAT_011d52f0);
    DeleteLabels(DAT_011d5240);
    DeleteLabels(DAT_011d51b0);
    DeleteLabels(DAT_011d51d0);
    DeleteLabels(DAT_011d5128);
    DeleteLabels(DAT_011d5160);
    DeleteLabels(DAT_011d5268);
    DeleteLabels(DAT_011d56a8);
}
}

FUN_0086c160::~FUN_0086c160() {
    ::ClearArchiveTables();
    FnvInput::Save();
    FnvStartup::ResetMainLodRoots();
    FnvInput::Destroy();
    FnvStartup::SetWorldScene(nullptr);
    fnv_0086c880::DAT_011d6e5c.FUN_0066b0d0(0);
#ifdef _M_IX86
    g_011deb34 = nullptr;
    g_011deda4 = nullptr;
#else
    fnv_0086c880::DAT_011deb34.FUN_0066b0d0(0);
    fnv_0086c880::DAT_011deda4.FUN_0066b0d0(0);
#endif
#ifdef _M_IX86
    g_011ded58 = nullptr;
    g_011deb00 = nullptr;
#else
    fnv_0086c880::DAT_011ded58.FUN_0066b0d0(0);
    fnv_0086c880::DAT_011deb00.FUN_0066b0d0(0);
#endif
    FnvStartup::SetMainTarget(FnvStartup::MainTarget::MenuBackground, nullptr);
#ifdef _M_IX86
    g_011dec94 = nullptr;
#else
    fnv_0086c880::DAT_011dec94.FUN_0066b0d0(0);
#endif
    ::DestroyMessageHandler();
    fnv_0086c880::ReleaseLabels();
    queues.Stop();
    // acc90 remains alive until member destruction, after the explicit releases.
    acc88 = nullptr;
    acc8c = nullptr;
    acc94 = nullptr;
    acc98 = nullptr;
    camera = nullptr;
}

namespace FnvStartup { static FUN_0086c160* nativeMain; }

void* FnvCreateNativeMain(void* window, void* instance)
{
    auto* main = new FUN_0086c160(window, instance);
    FnvStartup::nativeMain = main;
    return main;
}

namespace FnvStartup {
MainSceneAccumulators GetMainSceneAccumulators(void* opaque)
{
    auto& main = *static_cast<FUN_0086c160*>(opaque);
    return {{main.acc88.m_pObject, main.acc8c.m_pObject,
             main.acc90.m_pObject, main.acc94.m_pObject,
             main.acc98.m_pObject}};
}
void* MainInstance() noexcept { return nativeMain; }
#ifdef _M_IX86
// 004E2190: borrow only the first accumulator, without taking a reference.
BSShaderAccumulator* DrawWorldAccumulator() noexcept
{
    static_assert(offsetof(FUN_0086c160, acc88) == 0x88);
    return nativeMain->acc88.m_pObject;
}
#endif
void DestroyMain() noexcept {
    delete nativeMain;
    nativeMain = nullptr;
}
void* MainWindow(const void* main) noexcept { return static_cast<const FUN_0086c160*>(main)->arg1; }
void* MainModule(const void* main) noexcept { return static_cast<const FUN_0086c160*>(main)->arg2; }
unsigned int MainThread(const void* main) noexcept { return static_cast<const FUN_0086c160*>(main)->thread; }
bool MainIsActive(const void* main) noexcept { return static_cast<const FUN_0086c160*>(main)->active; }
bool MainActivationFlag(const void* main) noexcept { return static_cast<const FUN_0086c160*>(main)->b4; }
void SetMainActivationFlag(void* main, bool enabled) noexcept { static_cast<FUN_0086c160*>(main)->b4 = enabled; }
bool MainIsPaused(const void* main) noexcept { return static_cast<const FUN_0086c160*>(main)->paused; }
void SetMainPaused(void* main, bool paused) noexcept { static_cast<FUN_0086c160*>(main)->paused = paused; }
bool MainWillQuit(const void* main) noexcept { return static_cast<const FUN_0086c160*>(main)->quitGame; }
bool MainWillReset(const void* main) noexcept { return static_cast<const FUN_0086c160*>(main)->exitToMainMenu; }
#ifdef _M_IX86
// 007d0b90 sets just the flag consumed by 00678ce0, not the quit flag.
static_assert(offsetof(FUN_0086c160, exitToMainMenu) == 2);
static_assert(offsetof(FUN_0086c160, b4) == 4 && offsetof(FUN_0086c160, b5) == 5);
static_assert(offsetof(FUN_0086c160, arg1) == 8);
static_assert(offsetof(FUN_0086c160, thread) == 0x10);
void RequestMainMenu(void* main) noexcept { static_cast<FUN_0086c160*>(main)->exitToMainMenu = true; }
// 008776e0 clears these in order; 008774a0 separately restores b4.
void ClearMainResetFlags(void* main) noexcept {
    auto* state = static_cast<FUN_0086c160*>(main);
    state->exitToMainMenu = false;
    state->b5 = false;
}
#endif
void SetMainActive(void* main, bool active) noexcept { static_cast<FUN_0086c160*>(main)->active = active; }
void RequestQuit(void* main) noexcept { static_cast<FUN_0086c160*>(main)->quitGame = true; }
}
