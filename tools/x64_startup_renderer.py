"""Port the Win32 renderer boundary without narrowing window handles."""

import re


WINDOWS = '#define WIN32_LEAN_AND_MEAN\n#define NOMINMAX\n#include <windows.h>\n'

# Only the renderer's own read-only text. These are not runtime data pointers.
RENDERER_TEXT = {
    '01021188': '\\tHW Thread Count    \\t\\t: %d\\n',
    '010211a4': '\\tShader Package     \\t\\t: %d\\n',
    '010211c0': '\\tTransparency MS    \\t\\t: %s\\n',
    '010211dc': '\\tMultisample Type   \\t\\t: %i\\n',
    '010211f8': '\\tWater high res     \\t\\t: %s\\n',
    '01021214': '\\tWater displacement \\t\\t: %s\\n',
    '01021230': '\\tWater reflections  \\t\\t: %s\\n',
    '0102124c': '\\tWater shader       \\t\\t: %s\\n',
    '01021268': '\\tSLI mode           \\t\\t: %s\\n',
    '01021284': '\\t2.0 hairw           \\t\\t: %s\\n',
    '010212a4': '\\tRefraction         \\t\\t: %s\\n',
    '010212c0': '\\tBloom lighting     \\t\\t: %s\\n',
    '010212dc': '\\tHigh dynamic range \\t\\t: %s\\n',
    '010212f8': '\\tFP16ARGB filtering \\t\\t: %s\\n',
    '01021314': '\\tFP16ARGB blending  \\t\\t: %s\\n',
    '01021330': '\\tNonpowerof2textures\\t\\t: %s\\n',
    '0102134c': '\\t3.0 Lighting       \\t\\t: %s\\n',
    '01021368': '\\t3.0 Support        \\t\\t: %s\\n',
    '01021384': 'no',
    '01021388': 'yes',
    '0102138c': '\\tmaxPS20inst        \\t\\t: %i\\n',
    '010213a8': '\\tPS2xtarget         \\t\\t: %s\\n',
    '010213c4': '\\tPStarget           \\t\\t: %s\\n',
    '010213e0': '\\tVStarget           \\t\\t: %s\\n',
    '010213fc': '\\tVSversion          \\t\\t: %X\\n',
    '01021418': '\\tPSversion          \\t\\t: %X\\n',
    '01021434': '\\tRenderPath         \\t\\t: %s\\n',
    '01021450': 'Renderer Device Information:\\n\\t%s\\n\\t%s\\n',
    '01021478': 'AtiQueryMgpuCount',
    '0102148c': 'ATIMGPUD.dll',
    '0102149c': 'NiXAdapaterDesc::GetDeviceCaps() failed.',
    '010214c8': 'GetAdapterDesc() failed.',
    '010214e4': 'Unknown error creating the Gamebryo Renderer.',
    '01021518': 'Multisample setting [%i] is not supported with the current device settings.\\n',
    '01021568': 'a',
    '0102156c': 'w',
}


def port_renderer_entry(prefix, body):
    for method in ('NiXenonRenderer_LockRenderer', 'NiXenonRenderer_UnlockRenderer'):
        prefix = prefix.replace(f'    void {method}();\n', '')
        prefix = prefix.replace(f'int __cdecl {method}(...);\n', '')
        body = body.replace(f'NiXenonRenderer_GetRenderer()->{method}();',
                            f'::Renderer_GetNIRenderer()->{method}();')
    prefix = prefix.replace('    Receiver86* Main_QDrawWorldAccum();\n', '')
    prefix = prefix.replace('    void BSShaderAccumulator_ClearSunQueries();\n', '')
    for method in ('Main_QDrawWorldAccum', 'BSShaderAccumulator_ClearSunQueries'):
        prefix = prefix.replace(f'int __cdecl {method}(...);\n', '')
    body = body.replace('((Receiver86*)_DAT_011dea0c)->Main_QDrawWorldAccum()->BSShaderAccumulator_ClearSunQueries();',
                        'FnvStartup::GetMainSceneAccumulators(_DAT_011dea0c)[0]->ClearSunQueries();')
    for legacy, native, arguments in (
        ('NiDX9Renderer_AddLostDeviceNotificationFunc', 'AddLostDeviceCallback',
         '&FnvStartup::TESMain_LostDeviceCallback, nullptr'),
        ('NiDX9Renderer_AddResetNotificationFunc', 'AddResetDeviceCallback',
         '&FnvStartup::TESMain_ResetDeviceCallback, nullptr'),
        ('RemoveEntryFromBothLists', 'RemoveResetDeviceCallback', '&FnvStartup::TESMain_ResetDeviceCallback'),
        ('RemoveMatchingParallelEntries', 'RemoveLostDeviceCallback', '&FnvStartup::TESMain_LostDeviceCallback'),
        ('NiXenonRenderer_BeginOffScreenFrame', 'BeginOffScreenFrame', ''),
        ('NiXenonRenderer_EndOffScreenFrame', 'EndOffScreenFrame', ''),
    ):
        prefix = re.sub(r'(?m)^(?:    void |int __cdecl )' + legacy + r'\([^;]*\);\n', '', prefix)
        body = re.sub(r'NiXenonRenderer_GetRenderer\(\)->' + legacy + r'\([^;]*\)',
                      f'::Renderer_GetNIRenderer()->{native}({arguments})', body)
    prefix = prefix.replace('int __cdecl SUB_005d4a40(...);\n', '')
    prefix = prefix.replace('extern unsigned char UNK_00872570;\n', '')
    return 'class NiDX9Renderer;\nNiDX9Renderer* Renderer_GetNIRenderer();\n' + prefix, body


def port_reset_callback(source):
    start = source.index('class HWND__;\nnamespace fnv_00872570 {')
    end = source.index('}  // namespace fnv_00872570', start) + len('}  // namespace fnv_00872570')
    return source[:start] + '''#include "LoadingMenuThread.h"

extern LoadingMenuThread* DAT_011da0c4;
void ImageSpaceEffectHDR_ClearAdaptedLight();
extern unsigned char DAT_011f941e;

char LoadingMenuThread_GetByte49()
{
    // PC 0x0086bdf0 -> 0x007cfd00. This is a loading-thread flag,
    // not TESGrass::GetMinimumSlopeDegrees on a different singleton.
    return DAT_011da0c4 && DAT_011da0c4->m_bSecondThreadFlag;
}

namespace FnvStartup {
// Keep the reset dependencies typed. These phases still need their native
// movie, occlusion, terrain, menu texture and water implementations.
void StopMoviesForDeviceReset();
void ClearAllDeviceOcclusionQueries();
void InvalidateCanopyShadowMasksForDeviceReset();
void ReleaseMenuBackgroundForDeviceReset();
void ReinitializeWaterForDeviceReset();

bool TESMain_ResetDeviceCallback(bool beforeReset, void*)
{
    // PC 0x00872570, invoked before and after the device reset.
    if (beforeReset)
    {
        while (DAT_011da0c4 && !::LoadingMenuThread_GetByte49())
            ::Sleep(5);
        StopMoviesForDeviceReset();
        ClearAllDeviceOcclusionQueries();
        InvalidateCanopyShadowMasksForDeviceReset();
        ReleaseMenuBackgroundForDeviceReset();
        if (::TESRenderer_GetFullScreen())
        {
            const auto window = static_cast<HWND>(MainWindow(MainInstance()));
            RECT bounds{0, 0, static_cast<LONG>(::Renderer_GetScreenWidth()), ::Renderer_GetScreenHeight()};
            const auto style = static_cast<DWORD>(::GetWindowLongA(window, GWL_STYLE));
            ::AdjustWindowRectEx(&bounds, style, FALSE, 0);
            ::SetWindowPos(window, HWND_TOP, bounds.left, bounds.top,
                           bounds.right - bounds.left, bounds.bottom - bounds.top, 0);
        }
    }
    else
    {
        if (::DAT_011f941e)
            ::ImageSpaceEffectHDR_ClearAdaptedLight();
        ReinitializeWaterForDeviceReset();
    }
    return true;
}
}
''' + source[end:]


def _bind_multisample_query(source, pc, expected, old):
    # Qualify only the original E8 site(s) in this one matched function.
    marker = '// @fnv 0x' + pc + '\n'
    if source.count(marker) != 1:
        raise ValueError('Unexpected scope for MSAA query: ' + pc)
    start = source.index(marker) + len(marker)
    end = source.find('\n// @fnv ', start)
    end = len(source) if end == -1 else end
    body = source[start:end]
    if body.count(expected) != 1:
        raise ValueError('MSAA query site changed: ' + pc)
    bound = expected.replace(old, '::TESRenderer_GetMultiSampleEnabled()')
    return source[:start] + body.replace(expected, bound, 1) + source[end:]


def port_renderer(source, path):
    # The matched x86 translations still describe a raw retail object. Give
    # that view a separate native symbol; it cannot share the manager's RTTI
    # or provide DeleteThis for an object with the AMD64 layout.
    if path in ('include/NiDX9IndexBufferManager.h', 'src/staging/blk_00e80000_o2.cpp',
                'src/staging/blk_00e80000_o2_rtm_variant.cpp'):
        return re.sub(r'\bNiDX9IndexBufferManager\b(?!\.)', 'LegacyDX9IndexBufferView', source)
    if path == 'include/BSShaderAccumulator.h':
        return source.replace('    void ClearActivePasses();', '    void ClearActivePasses();\n    void ClearSunQueries();')
    if path == 'src/bsshader/bsshaderaccumulator_types.h':
        return re.sub(r'^extern "C" __declspec\(dllimport\) long __stdcall Interlocked(?:Increment|Decrement)\([^;]*\);\n',
                      '', source, flags=re.M)
    if path == 'src/bsshader/bsshaderaccumulator.cpp':
        # PC 0x00b660d0: 200 was 50 x86 query pointers, not a byte capacity.
        query_table = '''    queries = (void**)g_memoryManager.Allocate(200);
    queryCount = 0;
    querySize = 50;
    for (int i = 0; i < 50; i++)'''
        if source.count(query_table) != 1:
            raise ValueError('BSShaderAccumulator query table initialization has changed')
        source = source.replace(query_table, '''    constexpr unsigned short queryCapacity = 50;
    queries = static_cast<void**>(g_memoryManager.Allocate(queryCapacity * sizeof(*queries)));
    queryCount = 0;
    querySize = queryCapacity;
    for (unsigned int i = 0; i < queryCapacity; i++)''', 1)
        return port_sun_queries(source)
    if path == 'include/NiRenderer.h':
        source = source.replace('    virtual ~NiRenderer();', '    NiRenderer();\n    virtual ~NiRenderer();')
        source = source.replace('    // NiObject supplies', '''    static const NiRTTI ms_RTTI;
    const NiRTTI* GetRTTI() const override;

    // NiObject supplies''')
        # In the PC base's vftable (0x0109bb94), slot 35 is the last
        # entry. Keep the derived methods callable through a native
        # NiRenderer* without inventing callable base implementations.
        start = source.index('    virtual bool SetDefaultProgramCache(')
        end = source.index('    void StartScene();', start)
        overrides = re.sub(r'\)(\s*const)?;', r')\1 = 0;', source[start:end])
        source = source[:start] + overrides + source[end:]
        source = source.replace('unsigned char m_spAccum[sizeof(void*)];', 'NiObject* m_spAccum;')
        source = source.replace('unsigned char m_spErrorShader[4];', 'NiObject* m_spErrorShader;')
        return re.sub(r'    unsigned char (m_k\w*(?:Lock|CriticalSection)\[0x80\];)',
                      r'    alignas(void*) unsigned char \1', source)
    if path == 'include/NiDX9Renderer.h':
        source = source.replace('struct IDirect3DDevice9;', '''struct IDirect3DDevice9;
class NiDX9IndexBufferManager;
class NiDX9Renderer;
class NiDX9TextureManager;
class NiDX9VertexBufferManager;
namespace FnvStartup {
using LostDeviceCallback = bool (*)(void*);
using ResetDeviceCallback = bool (*)(bool, void*);
struct DeviceRequest;
struct NativeRenderDevice;
struct RendererNotifications;
struct RendererDeviceState;
class DX9RenderState;
NiDX9Renderer* FinishRendererResources(const DeviceRequest&, const NativeRenderDevice&, NiRenderTargetGroup&);
}''')
        source = source.replace('NiDX9RenderState* pRenderState;', 'FnvStartup::DX9RenderState* pRenderState;')
        source = source.replace('virtual void CreateSourceTexture(', 'virtual bool CreateSourceTexture(')
        source = source.replace('    // Slots 36-74:', '''    ~NiDX9Renderer() override;
    static const NiRTTI ms_RTTI;
    const NiRTTI* GetRTTI() const override;
    NiDX9IndexBufferManager* GetIndexBufferManager() const { return m_indexBuffers; }

    // Slots 36-74:''')
        return source.replace('    bool bVerticalDisplay;', '''    unsigned AddResetDeviceCallback(FnvStartup::ResetDeviceCallback, void*);
    unsigned AddLostDeviceCallback(FnvStartup::LostDeviceCallback, void*);
    bool RemoveResetDeviceCallback(FnvStartup::ResetDeviceCallback);
    bool RemoveLostDeviceCallback(FnvStartup::LostDeviceCallback);
    bool BeginOffScreenFrame();
    bool EndOffScreenFrame();

    bool bVerticalDisplay;''').replace('    unsigned char _undescribed_AD1[175];', '''    unsigned char _undescribed_AD1[175];

private:
    friend NiDX9Renderer* FnvStartup::FinishRendererResources(const FnvStartup::DeviceRequest&,
        const FnvStartup::NativeRenderDevice&, NiRenderTargetGroup&);
    NiDX9Renderer(const FnvStartup::DeviceRequest&, const FnvStartup::NativeRenderDevice&, NiRenderTargetGroup&);
    NiDX9Renderer(const NiDX9Renderer&) = delete;
    NiDX9Renderer& operator=(const NiDX9Renderer&) = delete;
    bool CreateTextureFormatTablesAndErrorTexture();
    bool CreateRenderState();
    bool BindShaderProgramFactory();
    bool BindShaderMaterialLibraries();
    bool CreateVertexBufferManager();
    bool CreateTextureManager();
    bool CreateGeometryGroups();
    bool CreateLightManager();
    bool InitializeDefaultView();
    bool CreateErrorShader();
    bool RegisterPersistentTextureLoader();
    void ReleaseRendererServices();

    bool HandleDeviceLost();
    bool BeginScene();
    bool EndScene();
    bool RestoreLostDevice();
    bool RunResetDeviceCallbacks(bool beforeReset);
    void PerformPrecache();
    void FlushQueuedDraws();
    void DropPresentedTargets();
    void AdvanceDynamicVertexBuffers();
    void DestroyNotifications(); // called during native renderer teardown
    FnvStartup::RendererDeviceState* m_nativeDevice;
    NiDX9IndexBufferManager* m_indexBuffers = nullptr;
    NiDX9VertexBufferManager* m_vertexBuffers = nullptr;
    NiDX9TextureManager* m_textureManager = nullptr;
    FnvStartup::RendererNotifications* m_notifications = nullptr;
    bool m_deviceLost = false;
    bool m_useD3D9Ex = false;''')
    if path == 'src/fallout/misc/main.cpp':
        # PC 0x004dc310 is already defined above all five calls in this unit.
        query = 'TESRenderer_GetMultiSampleEnabled()'
        for pc, site, old in (
            ('00872940', 'const bool bmultiSampleEnabled = ' + query + ';', query),
            ('008707c0', 'bool flag_ = ' + query + ';', query),
            ('00870a00', 'bool flagVal = IsFlag870();', 'IsFlag870()'),
            ('0086ff70', 'TESMain_DrawWorld_CopyMenuBG(BSShaderManager_GetImageSpaceManager(core, '
                         + query + ', 0));', query),
            ('00870bd0', 'bool q = ' + query + ';', query),
        ):
            source = _bind_multisample_query(source, pc, site, old)
        source = source.replace('int __cdecl Renderer_Init(int, int);',
                                'namespace fnv_004da670 { bool Renderer_Init(HWND, HINSTANCE); }')
        source = source.replace('void __fastcall TESMain_InitRenderer(int* pThis)',
                                'void TESMain_InitRenderer(void* main)')
        source = source.replace('if (!Renderer_Init(pThis[2], pThis[3]))',
                                'if (!fnv_004da670::Renderer_Init(static_cast<HWND>(FnvStartup::MainWindow(main)),\n'
                                '                                   static_cast<HINSTANCE>(FnvStartup::MainModule(main))))')
        source = source.replace('namespace fnv_0086d580 {\nextern int DAT_011c6fc8;',
                                'extern char DAT_011c6fc8[260];\nnamespace fnv_0086d580 {')
        source = source.replace('const char* __cdecl Renderer_GetReason();',
                                'namespace fnv_0086d580 { const char* Renderer_GetReason(); }')
        source = source.replace('sprintf(buf, "Failed to initialize renderer.\\n%s", Renderer_GetReason());',
                                'sprintf_s(buf, sizeof(buf), "Failed to initialize renderer.\\n%s", fnv_0086d580::Renderer_GetReason());')
        source = source.replace('int* __cdecl Renderer_GetReason()\n{\n    return &DAT_011c6fc8;',
                                'const char* Renderer_GetReason()\n{\n    return ::DAT_011c6fc8;')
        # Move the old implementation out of the symbol used by WinMain,
        # so the native reset path and regular loop use the same real getter.
        start = source.index('char LoadingMenuThread_GetByte49()\n{')
        end = source.index('\n}', start) + len('\n}')
        source = source[:start] + 'char LoadingMenuThread_GetByte49();' + source[end:]
        return port_reset_callback(source)
    if path == 'src/fallout_shared/gridcell.cpp':
        # Native storage and the getter now share a definition in renderer.cpp.
        return re.sub(r'unsigned int Renderer_GetNIRenderer\(\)\n\{\n    return g_011c73b4.operator unsigned int\(\);\n\}',
                      '', source, count=1)
    if path == 'src/fallout/interface/interfacemanager.cpp':
        return '#include <cmath>\n' + source.replace('namespace std {\nfloat __cdecl abs(float);\n}\n', '')
    if path == 'src/gamebryo2.2/corelibs/nimain/nirenderer.cpp':
        source = source.replace('void __cdecl NiRenderer__SDMShutdown()',
                                'NiRenderer* NiRenderer::ms_pRenderer;\n\nvoid __cdecl NiRenderer__SDMShutdown()')
        start = source.index('// The shared base destructor')
        end = source.index('void __stdcall AppendCameraPathEntries', start)
        source = source[:start] + source[end:]
        start = source.index('extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection')
        end = source.index('#include <math.h>', start)
        return WINDOWS + source[:start] + '#include "fnv_native_renderer_lock.inl"\n\n' + source[end:]
    if path == 'src/fallout_shared/bgsdecalmanager_ob1_variant.cpp':
        return source.replace('*reinterpret_cast<NiAccumulator**>(m->m_spAccum)',
                              'static_cast<NiAccumulator*>(m->m_spAccum)')
    if path == 'src/bsshader/bsshaderutil.cpp':
        return source.replace('*reinterpret_cast<NiPointer<NiRefObject>*>(&DAT_011f4748->m_spAccum)',
                              'NiPointer<NiRefObject>(DAT_011f4748->m_spAccum)')
    if path == 'src/staging/blk_004c0000_od.cpp':
        source = source.replace('extern unsigned char DAT_011f4508;', 'unsigned char DAT_011f4508 = 1;')
        source = source.replace('extern bool DAT_011a9594;', 'bool DAT_011a9594 = false;')
        # The primary getter is native. Leave legacy recreate's independently
        # declared view unresolved until that whole path has native layouts.
        source = source.replace('extern int DAT_011c6fbc;', 'extern void* DAT_011c6fbc;', 1)
        source = source.replace('int __cdecl TESRenderer_GetHWND()', 'void* TESRenderer_GetHWND()')
        source = source.replace('extern int DAT_011c6fbc;', 'extern int rendererWindowForLegacyRecreate;')
        source = source.replace('DAT_00fdf2ec(DAT_011c6fbc, -8)', 'DAT_00fdf2ec(rendererWindowForLegacyRecreate, -8)')
        source = source.replace('void __cdecl TESRenderer_GetNPatchSegments()\n{\n    g_011c7100.m_cell.GetCellStandValue();',
                                'int TESRenderer_GetNPatchSegments()\n{\n    return *::g_011c7100.Int();')
        source = source.replace('return g_011c738c.GetCellStandValue();', 'return *::g_011c738c.Int();')
        source = source.replace('extern GlobalObject_004a4a40 g_011c738c;', '').replace(
            'extern GlobalObject_0045cfe0 g_011c7100;', '')
        source = re.sub(r'(?m)^extern (?:S0042fa20|GlobalObject_004a4a40) g_(?:011c75d4|011c7654|011c73dc|011c718c);\n', '', source)
        source = source.replace('G7d1 g_011c726c;', '')
        source = source.replace('void TESRenderer_GetUseShaders()\n{\n    g_011c726c.GetBoolValue();',
                                'bool TESRenderer_GetUseShaders()\n{\n    return g_011c726c.GetBoolValue();')
        for setting in ('g_011c73dc', 'g_011c718c'):
            source = source.replace(f'((GO45*)&{setting})->ProcessAndReturnValue_0045ce80(', f'{setting}.ProcessAndReturnValue_0045ce80(')
            source = source.replace(f'((GO45*)&{setting})->FUN_004503f0()', f'*{setting}.Int()')
        # The HWND and the remaining recreate path are still x86 views.
        # Keep their unresolved dependency explicit; do not invoke them on a native Setting.
        source = source.replace('((S45b*)&g_011c75d4)->FUN_004503f0(((S45a*)&g_011c7654)->FUN_004503f0(iDeltaX, iDeltaY, 64))',
                                'LegacyRecreateBounds(iDeltaX, iDeltaY)')
        source = source.replace('extern int(__stdcall* DAT_00fdf2a4)(unsigned int, int, int);',
                                'extern int(__stdcall* DAT_00fdf2a4)(unsigned int, int, int);\n'
                                'int LegacyRecreateBounds(int, int);')
        # Initial values from the PC executable's .data (0x01189464..80)
        # and zero-initialized renderer mode fields (0x011c6fb0..0x011c70d8).
        storage = (('int', '01189464', 1), ('int', '01189468', 0x103), ('int', '0118946c', 0x101),
                   ('int', '01189470', 3), ('int', '01189474', 75), ('unsigned int', '01189478', 41),
                   ('unsigned int', '0118947c', 640), ('int', '01189480', 480),
                   ('int', '011c70d4', 0), ('int', '011c70d8', 0), ('int', '011c70d0', 0),
                   ('int', '011c70cc', 0), ('int', '011c6fb0', 0))
        for kind, address, value in storage:
            source = source.replace(f'extern {kind} DAT_{address};', f'{kind} DAT_{address} = {value};', 1)
        source = source.replace('extern float DAT_0118948c;', 'float DAT_0118948c = 1280.0f;', 1)
        source = source.replace('extern float g_0118948c;', '').replace('return g_0118948c;', 'return DAT_0118948c;')
        source = source.replace('extern float DAT_01189490;', 'float DAT_01189490 = 720.0f;', 1)
        source = source.replace('extern "C" unsigned char __cdecl TESRenderer_GetFullScreen(void);',
                                'unsigned char TESRenderer_GetFullScreen();')
        return '#include <string.h>\n#include "fnv_setting_globals.h"\n' + source.replace('extern char DAT_011c6fc8;', 'char DAT_011c6fc8[260];').replace(
            'DAT_011c6fc8 = 0;\n    if (pcSource)\n        ___insecure_strcpy(&DAT_011c6fc8, pcSource);',
            'DAT_011c6fc8[0] = 0;\n    if (pcSource)\n        strncpy_s(DAT_011c6fc8, sizeof(DAT_011c6fc8), pcSource, _TRUNCATE);')
    if path == 'src/bsmenu/xuserinterface.cpp':
        return source.replace('int __cdecl TESRenderer_GetHWND();', 'void* TESRenderer_GetHWND();')
    if path != 'src/fallout_shared/renderer.cpp':
        return source

    # PC 0x004db4d1 and 0x004db4d8 discard AL. Keep both calls and branches.
    query = 'TESRenderer_GetMultiSampleEnabled()'
    vendor_branches = """    else if (BSRenderState_GetGPUVendor() == 3)
    {
        if (TESRenderer_GetMultiSampleEnabled())
        {
        }
    }
    else
    {
        if (TESRenderer_GetMultiSampleEnabled())
        {
        }
    }"""
    source = _bind_multisample_query(source, '004da670', vendor_branches, query)

    # File paths and HWND/HINSTANCEs must keep their native type all the way
    # to the device factory. Its member layout is a separate porting boundary.
    source = re.sub(r'(?m)^__declspec\(dllimport\) [^\n]+\bIMP_fdf[0-9a-f]+\([^\n]*\);\n', '', source)
    source = source.replace('GO g_011c73b4;', '''
namespace {
NiDX9Renderer* renderer;
void SetNativeRenderer(NiDX9Renderer* next)
{
    if (next == renderer)
        return;
#if defined(_M_IX86)
    // 004DAA55 -> 0066B0D0: release while the old owner is still visible.
    // NiRenderer owns the separate borrowed pointer at 011F4748.
    if (renderer)
        renderer->DecRefCount();
    renderer = next;
    if (renderer)
        renderer->IncRefCount();
#else
    if (next)
        next->IncRefCount();
    NiDX9Renderer* previous = renderer;
    renderer = next;
    NiRenderer::ms_pRenderer = next;
    if (previous)
        previous->DecRefCount();
#endif
}
}
NiDX9Renderer* Renderer_GetNIRenderer() { return renderer; }
bool FnvStartup::HasRenderer() noexcept { return renderer != nullptr; }
long FnvStartup::TestRendererDevice() noexcept
{
    IDirect3DDevice9* device = renderer ? renderer->pD3DDevice : nullptr;
    return device ? device->TestCooperativeLevel() : D3DERR_INVALIDCALL;
}
void* DAT_011c6fbc;
''', 1)
    source = source.replace('g_011c73b4.operator unsigned int()', 'Renderer_GetNIRenderer()')
    source = source.replace('reinterpret_cast<ShaderReference*>(Renderer_GetNIRenderer())->_ref_00726070()',
                            'Renderer_GetNIRenderer()->GetRefCount()')
    source = source.replace('g_011c73b4.operator=(0);', 'SetNativeRenderer(nullptr);\n    DAT_011c6fbc = nullptr;')
    source = source.replace('int __cdecl TESRenderer_GetFlags();', 'unsigned TESRenderer_GetFlags();')
    # Recreate the adapter comparison by reading the native SDK identifier
    # instead of dereferencing a retail-layout system descriptor.
    begin = source.index('bool __cdecl ProcessCustomINI()\n{')
    finish = source.index('\n}  // namespace fnv_004da570', begin)
    source = source[:begin] + '''bool ProcessCustomINI()
{
    D3DADAPTER_IDENTIFIER9 adapter{};
    if (SUCCEEDED(FnvStartup::ReadAdapterIdentity(D3DADAPTER_DEFAULT, adapter)))
    {
        const char* saved = ::g_011c72c0.String();
        // Keep the launcher path for real adapter changes, not missing values.
        return saved && saved[0] && _stricmp(saved, adapter.Description) != 0;
    }
    return false;
}
''' + source[finish:]
    source = source.replace('extern int DAT_01189478;', 'extern unsigned DAT_01189478;')
    source = source.replace('char* __cdecl BSUtilities_GetPersonalPath();', '')
    source = source.replace('    S4eb0 tracker10(', '    AutoMemContext tracker10(')
    source = source.replace('    _sprintf_s(buf21, 260,', '    sprintf_s(buf21, sizeof(buf21),')
    source = source.replace('int __cdecl TESRenderer_GetHWND();', '')
    source = source.replace('extern int DAT_011c6fc0;\nextern int DAT_011c6fc4;',
                            'HWND DAT_011c6fc0;\nHINSTANCE DAT_011c6fc4;')
    source = source.replace('extern int DAT_011c6fbc;', '').replace('extern int DAT_011a2fe8;', '')
    source = source.replace('extern GO DAT_011c73b4;', '')
    source = source.replace('int __cdecl FUN_00e76210(int, int, int, int, int, int, int, int, int, int, int, int, int, int, int);', '')
    source = source.replace('int __cdecl Renderer_Init(int ahWnd, int ahInstance)', 'bool Renderer_Init(HWND ahWnd, HINSTANCE ahInstance)')
    start = source.index('            DAT_011c6fbc = IMP_fdf2b8(')
    end = source.index('\n        }', start)
    source = source[:start] + '''            auto child = ::CreateWindowExA(0, FnvStartup::WindowClass, nullptr, WS_CHILD | WS_VISIBLE,
                                           0, 0, Renderer_GetScreenWidth(), Renderer_GetScreenHeight(),
                                           DAT_011c6fc0, nullptr, DAT_011c6fc4, nullptr);
            if (!child)
            {
                CopyStringToGlobal("Could not create the render window.");
                return false;
            }
            DAT_011c6fbc = child;
            RECT bounds{0, 0, Renderer_GetScreenWidth(), Renderer_GetScreenHeight()};
            ::AdjustWindowRect(&bounds, static_cast<DWORD>(::GetWindowLongA(DAT_011c6fc0, GWL_STYLE)),
                               ::GetClassLongPtrA(child, GCLP_MENUNAME) != 0);
            ::SetWindowPos(DAT_011c6fc0, nullptr, DAT_011c75d4.GetUInt(), DAT_011c7654.GetUInt(),
                           bounds.right - bounds.left, bounds.bottom - bounds.top, SWP_SHOWWINDOW);''' + source[end:]
    source = source.replace('IMP_fdf2b0(', '::GetSystemMetrics(')
    source = source.replace('    if (TESRenderer_ValidateSettings(1))\n',
                            '''    FnvStartup::NativeRenderDevice device;
    ::DAT_01189478 = (::DAT_01189478 & ~4u) | (DAT_011c77b4.GetBoolValue() ? 4u : 0u);
    FnvStartup::DeviceRequest request{
        ::DAT_0118947c, static_cast<UINT>(::DAT_01189480), ::TESRenderer_GetFlags(),
        nullptr, nullptr, static_cast<UINT>(::TESRenderer_GetAdapterIndex()),
        static_cast<unsigned>(::TESRenderer_GetDeviceType()), static_cast<unsigned>(::TESRenderer_GetFrameBufferFormat()),
        static_cast<D3DFORMAT>(::TESRenderer_GetDepthStencilFormat()), static_cast<unsigned>(::TESRenderer_GetPresentInterval()),
        static_cast<unsigned>(::TESRenderer_GetSwapEffect()), 0, static_cast<UINT>(::TESRenderer_GetBackBufferCount()),
        static_cast<UINT>(::TESRenderer_GetRefreshRate()), false
    };
    bool resized = false;
    const FnvStartup::DisplayRequirements requirements{
        ::g_011c726c.GetBoolValue(), ::g_011c732c.GetBoolValue(),
        static_cast<unsigned>(::DAT_01189468), static_cast<unsigned>(::DAT_0118946c)
    };
    const HRESULT validation = FnvStartup::ValidateDisplay(request, requirements, resized);
    if (SUCCEEDED(validation))
''')
    source = source.replace('    {\n        if (DAT_011c77b4.GetBoolValue())\n        {\n            DAT_01189478 |= 4;',
                            '''    {
        ::DAT_0118947c = request.width;
        ::DAT_01189480 = static_cast<int>(request.height);
        ::DAT_011c70ec = resized;
        if (DAT_011c77b4.GetBoolValue())
        {''', 1)
    start = source.index('        DAT_011c73b4.operator=(reinterpret_cast<void*>(FUN_00e76210(')
    end = source.index('flag2)));', start) + len('flag2)));')
    source = source[:start] + '''        request.focusWindow = request.deviceWindow = static_cast<HWND>(::TESRenderer_GetHWND());
        request.frameBufferMode = static_cast<unsigned>(::TESRenderer_GetFrameBufferMode());
        request.useEx = flag2;
        const HRESULT status = FnvStartup::CreateD3D9Device(request, device);
        if (FAILED(status))
        {
            sprintf_s(buf21, sizeof(buf21), "Direct3D device creation failed (HRESULT 0x%08lX).",
                      static_cast<unsigned long>(status));
            CopyStringToGlobal(buf21);
            return false;
        }
        FnvStartup::ImplicitRenderTargets targets;
        const HRESULT surfaceStatus = targets.Acquire(device);
        if (FAILED(surfaceStatus))
        {
            sprintf_s(buf21, sizeof(buf21), "Direct3D default target acquisition failed (HRESULT 0x%08lX).",
                      static_cast<unsigned long>(surfaceStatus));
            CopyStringToGlobal(buf21);
            return false;
        }
        // The default group owns both buffer references. Keep it private
        // until the remaining renderer managers have been initialized.
        auto* group = FnvStartup::CreateDefaultRenderTargetGroup(device, std::move(targets));
        if (!group)
            return false;
        group->IncRefCount();
        const auto releaseGroup = [](NiRenderTargetGroup* value) { value->DecRefCount(); };
        std::unique_ptr<NiRenderTargetGroup, decltype(releaseGroup)> defaultGroup(group, releaseGroup);
        auto* initialized = FnvStartup::FinishRendererResources(request, device, *defaultGroup);
        if (!initialized)
            return false;
#if defined(_M_IX86)
        SetNativeRenderer(initialized);
#endif
        ::DAT_01189468 = device.caps.PixelShaderVersion & 0xffff;
        ::DAT_0118946c = device.caps.VertexShaderVersion & 0xffff;
        ::DAT_011c6fba = (device.caps.DevCaps & D3DDEVCAPS_NPATCHES) && ::TESRenderer_GetNPatchSegments() > 1;
#if !defined(_M_IX86)
        SetNativeRenderer(initialized);
#endif''' + source[end:]
    source = source.replace('    else\n    {\n        return 0;\n    }\n    if (*DAT_011c73f4.Int()',
                            '''    else
    {
        sprintf_s(buf21, sizeof(buf21), "Display settings not supported (HRESULT 0x%08lX).",
                  static_cast<unsigned long>(validation));
        CopyStringToGlobal(buf21);
        return false;
    }
    if (*DAT_011c73f4.Int()''')
    marker = source.index('bool Renderer_Init(HWND')
    done = source.index('\n}  // namespace fnv_004da670', marker)
    body = re.sub(r'(?<![:\w])(DAT_011894(?:68|6c|78|7c|80)|DAT_011c70(?:cc|ec)|DAT_011c6f(?:b0|ba))\b',
                  r'::\1', source[marker:done])
    source = source[:marker] + body + source[done:]
    source = source.replace('DAT_011c73b4.operator unsigned int()', 'Renderer_GetNIRenderer()')
    source = source.replace('return (int)reinterpret_cast<RendObj*>(Renderer_GetNIRenderer());',
                            'return Renderer_GetNIRenderer() != nullptr;')
    source = port_renderer_diagnostics(source)
    source = port_renderer_device_queries(source)
    source = source.replace('void* hmod = IMP_fdf0b0(', 'HMODULE hmod = ::LoadLibraryA(')
    source = source.replace('void* proc = IMP_fdf0ac(', 'FARPROC proc = ::GetProcAddress(')
    source = source.replace('IMP_fdf0a8(hmod)', '::FreeLibrary(hmod)')
    return WINDOWS + '''#include "fnv_d3d9_device.h"
#include <stdio.h>
#include <memory>
#include <utility>
#include "NiRenderTargetGroup.h"
#include "fnv_startup_state.h"
#include "AutoMemContext.h"
#include "BSShaderManager.h"
#include "NiD3DGPUProgramCache.h"
class NiDX9Renderer;
#include "fnv_profile_paths.h"
#include "fnv_setting_globals.h"
extern unsigned DAT_0118947c, DAT_01189478;
extern int DAT_01189480, DAT_01189468, DAT_0118946c, DAT_011c70cc, DAT_011c6fb0;
void* TESRenderer_GetHWND();
bool is_bEyeFinity();
float Get_1280();
float Get_720();
void InitEyefinityDisplayInfo();
namespace fnv_004dc710 { unsigned char TESRenderer_ValidateSettings(); }
void NiSourceTexture_SetUsePreloading(bool);
void NiTexture_SetMipmapByDefault(unsigned char);
void Renderer_SetGamma(float);
void CopyStringToGlobal(const char*);
int TESRenderer_GetNPatchSegments();
void* BSShaderManager_kBackgroundColor_Get();
void DetectGpuVendor(unsigned, unsigned, bool, int, const char*, int);
int BSRenderState_GetGPUVendor();
unsigned Renderer_GetScreenWidth();
int Renderer_GetScreenHeight();
bool __cdecl TESRenderer_GetMultiSampleEnabled();
unsigned TESRenderer_GetFlags();
int TESRenderer_GetAdapterIndex();
int TESRenderer_GetDeviceType();
int TESRenderer_GetSwapEffect();
int TESRenderer_GetBackBufferCount();
int TESRenderer_GetRefreshRate();
int TESRenderer_GetFrameBufferFormat();
int TESRenderer_GetDepthStencilFormat();
int TESRenderer_GetFrameBufferMode();
int TESRenderer_GetPresentInterval();
namespace FnvStartup {
static const char* PresentText(const char* text) { return text ? text : ""; }
NiRenderTargetGroup* CreateDefaultRenderTargetGroup(const NativeRenderDevice&, ImplicitRenderTargets&&);
}
''' + source + ('\n#include "fnv_native_dx9_lifecycle.inl"\n#include "fnv_native_dx9_targets.inl"\n'
                '#include "fnv_native_dx9_index_buffers.inl"\n#include "fnv_native_dx9_vertex_buffers.inl"\n'
                '#include "fnv_native_dx9_renderer.inl"\n')


def port_sun_queries(source):
    start = source.index('namespace fnv_00b63620 {')
    end = source.index('}  // namespace fnv_00b63620', start) + len('}  // namespace fnv_00b63620')
    source = source[:start] + '''// PC 0x00b63620: poll once (flush), then release each queued sun query.
void BSShaderAccumulator::ClearSunQueries()
{
    for (auto& slot : pSunTests)
    {
        if (!slot.m_pRenderQuery)
            continue;
        unsigned int unused = 0;
        slot.m_pRenderQuery->GetResult(unused, true);
        delete slot.m_pRenderQuery;
        slot.m_pRenderQuery = nullptr;
        slot.m_bQueryPending = false;
    }
    bWaitingForSunQueury = false;
}
''' + source[end:]
    start = source.index('struct QueryLocal\n{')
    end = source.index('struct ShaderStageLocal', start)
    source = source[:start] + source[end:]
    start = source.index('class RenderQuery\n{')
    end = source.index('class SunQueryAccum', start)
    source = source[:start] + 'constexpr double DAT_010737c8 = 1500.0; // PC sun-query visibility scale\n' + source[end:]
    source = source.replace('        pSunTests[index].m_pRenderQuery = reinterpret_cast<RenderQuery*>(new FUN_00c4ecf0);', '''        auto* renderer = ::Renderer_GetNIRenderer();
        if (renderer)
        {
            auto* query = new RenderQuery(renderer->pD3DDevice);
            if (query->Valid())
                pSunTests[index].m_pRenderQuery = query;
            else
                delete query;
        }''')
    source = source.replace('        reinterpret_cast<QueryLocal*>(pSunTests[index].m_pRenderQuery)->BSOcclusionQuery_Begin();',
                            '        if (FAILED(pSunTests[index].m_pRenderQuery->Begin()))\n            return;')
    source = source.replace('        reinterpret_cast<QueryLocal*>(pSunTests[index].m_pRenderQuery)->BSOcclusionQuery_End();\n'
                            '        pSunTests[index].m_bQueryPending = true;',
                            '        pSunTests[index].m_bQueryPending = SUCCEEDED(pSunTests[index].m_pRenderQuery->End());')
    source = source.replace('    unsigned char status = pSunTests[uiSlot].m_pRenderQuery->BSOcclusionQuery_GetResultNoWait(&count, 1);\n'
                            '    if (status == 1)', '    if (pSunTests[uiSlot].m_pRenderQuery->GetResult(count, true))')
    start = source.index('    else if (status != 0)', source.index('void SunQueryAccum::PollQuery'))
    end = source.index('\n}', start)
    source = source[:start] + source[end:]
    source = re.sub(r'(?<!\w)Interlocked(Increment|Decrement)(?=\()', r'_Interlocked\1', source)
    # Keep the shared NiStream definition ahead of the renderer's object
    # declarations. MSVC encodes the first tag in the vtable references.
    return WINDOWS + source.replace('#include "../../include/NiStream.h"\n',
            '#include "../../include/NiStream.h"\n#include "fnv_d3d9_query.h"\n'
            '#include "NiDX9Renderer.h"\nNiDX9Renderer* Renderer_GetNIRenderer();\n', 1)


def port_renderer_diagnostics(source):
    entry = source.index('bool Renderer_Init(HWND')
    tail = source.index('\n}  // namespace fnv_004da670', entry)
    prefix, body = source[:entry], source[entry:tail]
    # 0x00ec9a47 and 0x00ec9907 are the retail CRT fopen/fclose.
    # 0x00ec9774 is the formatted stream writer; use the native FILE* ABI.
    for name in ('void* __cdecl FUN_00ec9a47', 'extern "C" int __cdecl _fclose',
                 'int __cdecl FUN_00ec9774', 'void __cdecl FUN_00ec9907'):
        prefix = re.sub(r'(?m)^' + re.escape(name) + r'\([^;]*\);\n', '', prefix)
    body = body.replace('void* file32', 'FILE* file32')
    for old, new in (('FUN_00ec9a47', '::fopen'), ('_fclose', '::fclose'),
                     ('FUN_00ec9907', '::fclose'), ('FUN_00ec9774', '::fprintf')):
        body = body.replace(old + '(', new + '(')
    for address, value in RENDERER_TEXT.items():
        prefix = prefix.replace('extern char DAT_' + address + ';',
                                'static constexpr char DAT_' + address + '[] = "' + value + '";')
        body = body.replace('(const char*)&DAT_' + address, 'DAT_' + address)
    for name in ('is_bEyeFinity', 'Get_1280', 'Get_720', 'InitEyefinityDisplayInfo',
                 'NiSourceTexture_SetUsePreloading', 'NiTexture_SetMipmapByDefault',
                 'Renderer_SetGamma', 'CopyStringToGlobal'):
        body = re.sub(r'(?<![:\w])' + name + r'\(', '::' + name + '(', body)
    body = body.replace('TESRenderer_ValidateSettings(1)', 'fnv_004dc710::TESRenderer_ValidateSettings()')
    body = body.replace('D3DPERF_SetOptions_009f9968(1)', '::D3DPERF_SetOptions(1)')
    body = body.replace('int t1404 = FUN_00b4f4a0()', 'const char* t1404 = BSShaderManager::GetRenderModeName()')
    body = body.replace('FUN_00b4f3e0()', 'FnvStartup::PresentText(NiD3DGPUProgramCache::GetVertexShaderProfile())')
    body = body.replace('FUN_00b4f380(0)', 'FnvStartup::PresentText(NiD3DGPUProgramCache::GetPixelShaderProfile(false))')
    body = body.replace('FUN_00b4f380(1)', 'FnvStartup::PresentText(NiD3DGPUProgramCache::GetPixelShaderProfile(true))')
    return prefix + body + source[tail:]


def port_renderer_device_queries(source):
    entry = source.index('bool Renderer_Init(HWND')
    tail = source.index('\n}  // namespace fnv_004da670', entry)
    body = source[entry:tail]
    start = body.index('    if (reinterpret_cast<RendObj*>(Renderer_GetNIRenderer()) != 0)')
    end = body.index('    AssignImageConverter', start)
    body = body[:start] + '''    Renderer_GetNIRenderer()->SetBackgroundColor(
        static_cast<NiVector4*>(::BSShaderManager_kBackgroundColor_Get()));
    if (DAT_011c6fba)
        device.device->SetNPatchMode(static_cast<float>(::TESRenderer_GetNPatchSegments()));
''' + body[end:]
    start = body.index('    DbcObj* dbc15 =')
    end = body.index('    if (DAT_011c77b4.GetBoolValue())', start)
    body = body[:start] + '''    ::D3DPERF_SetOptions(1);
    const D3DCAPS9& caps = device.caps;
    const D3DADAPTER_IDENTIFIER9& adapter = device.adapterIdentity;
    const char* vendor = adapter.VendorId == 0x1002 ? "ati" :
                         adapter.VendorId == 0x10de ? "nv" :
                         adapter.VendorId == 0x8086 ? "ig" : nullptr;
''' + body[end:]
    for old, new in (('f0c', 'Caps2'), ('f3c', 'TextureCaps'), ('f40', 'TextureFilterCaps'),
                     ('fc4', 'VertexShaderVersion'), ('fcc', 'PixelShaderVersion'),
                     ('f110', 'PS20Caps.NumTemps'), ('f118', 'PS20Caps.NumInstructionSlots')):
        body = body.replace('sub13013->' + old, 'caps.' + new)
    body = body.replace('unsigned short wval40 = caps.PS20Caps.NumInstructionSlots;',
                        'int wval40 = caps.PS20Caps.NumInstructionSlots;')
    body = re.sub(r'(?<![:\w])DetectGpuVendor\((?:::)?DAT_01189468, (?:::)?DAT_0118946c, \*DAT_011c74e0\.FUN_00408d60\(\), '
                  r'spells117, spells218, wval40\);',
                        '::DetectGpuVendor(caps.PixelShaderVersion & 0xffff, caps.VertexShaderVersion & 0xffff,\n'
                        '                      *DAT_011c74e0.FUN_00408d60(), 1, vendor, wval40);', body)
    body = body.replace('spells117, spells218', 'adapter.Description, adapter.Driver')
    body = body.replace('((RendObj*)NiXenonRenderer_GetRenderer())->NiDX9Renderer_GetDirect3D()', 'device.api')
    body = re.sub(r'(?m)^        (?:DevObj\* dev(?:413|53);| *dev(?:413|53) = .*NiDX9Renderer_GetDirect3D\(\);)\n', '', body)
    body = re.sub(r'(?:reinterpret_cast<RendObj\*>\(Renderer_GetNIRenderer\(\)\)->NiDX9Renderer_GetDirect3D\(\)|dev413|dev53)'
                  r'->vfn_28\(0, 1, 0x16, (\w+), ([13]), (\w+)\)',
                  lambda m: ('FnvStartup::CheckDeviceFormat(device, ' +
                             {'0x80000': 'D3DUSAGE_QUERY_POSTPIXELSHADER_BLENDING',
                              '0x20000': 'D3DUSAGE_QUERY_FILTER'}.get(m[1], m[1]) + ', ' +
                             ('D3DRTYPE_SURFACE' if m[2] == '1' else 'D3DRTYPE_TEXTURE') +
                             ', static_cast<D3DFORMAT>(' + m[3] + '))'), body)
    getters = r'(?:Renderer_GetScreen(?:Width|Height)|TESRenderer_Get(?:AdapterIndex|DeviceType|Flags|SwapEffect|BackBufferCount|RefreshRate|FrameBufferFormat|DepthStencilFormat|FrameBufferMode|PresentInterval)|BSRenderState_GetGPUVendor)'
    body = re.sub(r'(?<![:\w])(' + getters + r')\(', r'::\1(', body)
    return source[:entry] + body + source[tail:]
