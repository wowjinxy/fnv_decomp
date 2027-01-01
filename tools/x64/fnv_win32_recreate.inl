#include "fnv_win32_accumulator.h"
#include "fnv_win32_renderer_accumulator.h"
#include "fnv_win32_menu_roots.h"
#include "fnv_win32_renderer_diagnostics.h"
#include "fnv_startup_scene.h"
#include "SceneGraph.h"

namespace fnv_00702330 { void Interface_Free(); }
namespace fnv_007053f0 { void Interface_CreateMainMenu(); }
class InterfaceInterfaceView {
public:
    static void Init(bool);
    static void RefreshInterfaceState();
};
void BSTexturePalette_RemoveAll();
void BSShaderManager_Reinitialize();

// 011C70E0/4 are zero-initialized requests, not the active display settings.
int DAT_011c70e0, DAT_011c70e4;

namespace FnvResize {
D3DPRESENT_PARAMETERS& Presentation(NiDX9Renderer* renderer)
{
    static_assert(offsetof(Ni2DBuffer, m_spRendererData) == 0x10);
    static_assert(offsetof(NiDX9OnscreenBufferData, m_kD3DPresentParams) == 0x20);
    static_assert(sizeof(D3DPRESENT_PARAMETERS) == 0x38);
    auto* target = renderer->pDefaultRenderTargetGroup->GetBuffer_00ee84f0(0);
    auto* data = static_cast<NiDX92DBufferData*>(target->m_spRendererData);
    const auto* type = data ? data->GetRTTI() : nullptr;
    while (type && type != &onscreenType)
        type = type->m_pkBaseRTTI;
    // Both PC reset paths require a valid on-screen primary target.
    auto* onscreen = type ? static_cast<NiDX9OnscreenBufferData*>(data) : nullptr;
    return onscreen->m_kD3DPresentParams;
}

// 004DC439..4DC4CE: the class menu belongs to the render window;
// style, position and the final size belong to the outer main window.
void ResizeWindow()
{
    HWND window = static_cast<HWND>(FnvStartup::MainWindow(FnvStartup::MainInstance()));
    RECT bounds{};
    const int width = *g_011c73dc.Int();
    const int height = *g_011c718c.Int();
    const BOOL menu = GetClassLongA(static_cast<HWND>(DAT_011c6fbc), GCL_MENUNAME);
    const DWORD style = GetWindowLongA(window, GWL_STYLE);
    AdjustWindowRect(&bounds, style, menu);
    const int y = *g_011c7654.Int();
    const int x = *g_011c75d4.Int();
    SetWindowPos(window, HWND_TOP, x, y, width - bounds.left, height - bounds.top, SWP_SHOWWINDOW);
}
}

// E73EB0: 2 requested size, 1 recovered original, 0 neither.
int NiDX9Renderer::Recreate(unsigned width, unsigned height)
{
    auto& params = FnvResize::Presentation(this);
    const auto saved = params;
    params.BackBufferWidth = width;
    params.BackBufferHeight = height;
    if (RestoreLostDevice())
        return 2;
    FnvDX9::Diagnostic("NiDX9Renderer::Recreate> Could not reset device to desired parameters - trying to recover original values\n");
    params = saved;
    if (RestoreLostDevice())
        return 1;
    FnvDX9::Diagnostic("NiDX9Renderer::Recreate> Could not recover original presentation parameters\n");
    return 0;
}

// 004DC360. The menu/accumulator rebuild runs even if both resets failed.
void __cdecl RecreateRenderDevice()
{
    if (!Renderer_GetNIRenderer() || !DAT_011c70e0 || !DAT_011c70e4)
        return;
    FnvAccumulator::ClearQueries(FnvAccumulator::Get());
    g_011c73dc.ProcessAndReturnValue_0045ce80(DAT_011c70e0);
    g_011c718c.ProcessAndReturnValue_0045ce80(DAT_011c70e4);
    DAT_011c70eb = DAT_011c70e4 / static_cast<double>(DAT_011c70e0) != 0.75;
    FnvStartup::StopMoviesForDeviceReset();
    fnv_00702330::Interface_Free();
    InterfaceSceneGraph_Destroy();
    Interface3DSceneGraph_Destroy();
    FnvAccumulator::SetRendererAccumulator(nullptr, Renderer_GetNIRenderer());
    if (Renderer_GetNIRenderer()->Recreate(DAT_011c70e0, DAT_011c70e4))
        FnvResize::ResizeWindow();
    else
        CopyStringToGlobal("Failed to Recreate Gamebryo Render in desired dimensions.");
    BSTexturePalette_RemoveAll();
    BSShaderManager_Reinitialize();
    FnvAccumulator::SetRendererAccumulator(reinterpret_cast<NiObject*>(FnvAccumulator::Get()),
                                           Renderer_GetNIRenderer());
    FnvStartup::WorldScene()->UpdateCameraFOV();
    TESMain_CreateMenuRootNode();
    CreateMenuRootNode3D();
    InterfaceInterfaceView::Init(false);
    InterfaceInterfaceView::RefreshInterfaceState();
    fnv_007053f0::Interface_CreateMainMenu();
}
