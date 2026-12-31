#pragma once

class TESDataHandler;

namespace FnvStartup
{
constexpr char WindowClass[] = "Fallout: New Vegas";
constexpr char MainIniName[] = "FALLOUT.INI";
constexpr char PrefsIniName[] = "FalloutPrefs.ini";
constexpr char LegacyRegistryPath[] = "Software\\Bethesda Softworks\\Fallout";
void* MainInstance() noexcept;
void DestroyMain() noexcept;
void* MainWindow(const void* main) noexcept;
void* MainModule(const void* main) noexcept;
unsigned int MainThread(const void* main) noexcept;
bool MainIsActive(const void* main) noexcept;
bool MainActivationFlag(const void* main) noexcept;
bool MainWillQuit(const void* main) noexcept;
bool MainWillReset(const void* main) noexcept;
#ifdef _M_IX86
void RequestMainMenu(void* main) noexcept;
void ClearMainResetFlags(void* main) noexcept;
#endif
bool MainHasBackgroundSceneReference() noexcept;
void SetMainActive(void* main, bool active) noexcept;
void RequestQuit(void* main) noexcept;
bool MainIsPaused(const void* main) noexcept;
void SetMainPaused(void* main, bool paused) noexcept;
void SetMainActivationFlag(void* main, bool enabled) noexcept;
bool HasRenderer() noexcept;
long TestRendererDevice() noexcept;
bool TESMain_LostDeviceCallback(void*);
bool TESMain_ResetDeviceCallback(bool beforeReset, void*);
bool CellTestRunning(const void* world);
void CreateFaderManager();
void DestroyFaderManager();
void SetLocalAllowChanges(bool enabled);
void SetGlobalAllowChanges(bool enabled);
bool LoadPluginList(TESDataHandler*, const char* directory, const char* name);
}
