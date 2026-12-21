// Included once in the native renderer translation unit, after its headers.
#include "BSAudio.h"
#include "BSAudioManager.h"
#include "NiPoint3.h"
#include "fnv_file_finder.h"
#include "fnv_native_movie.h"
#include "fnv_setting_globals.h"
#include "fnv_startup_state.h"

void FalloutAudioMedia_MediaPause();
void ResetThreadFlags();

namespace FnvStartup {
namespace {
struct GameMovie {
    // This context outlives the player and the worker it joins.
    NiDX9Renderer* renderer = nullptr;
    HWND window = nullptr;
    BSAudio* audio = nullptr;
    bool changedAudioThreads = false;
    bool skipDown = false;
    FnvMovie::Player player;
};
std::unique_ptr<GameMovie> gameMovie;

std::vector<std::wstring> ResolveMovies(const char* names)
{
    std::vector<std::wstring> paths;
    for (const auto& name : FnvMovie::SplitSequence(names)) {
        if (name.size() < 5 || _stricmp(name.c_str() + name.size() - 4, ".bik") != 0 ||
            name.find_first_of("\\/:") != std::string::npos)
            continue;
        const auto requested = "Data\\Video\\" + name;
        char resolved[260];
        if (!ResolveLooseFile(requested.c_str(), resolved, 0)) {
            OutputDebugStringA(("Movie not found: " + requested + "\n").c_str());
            continue;
        }
        wchar_t wide[260];
        if (MultiByteToWideChar(CP_ACP, 0, resolved, -1, wide, 260))
            paths.emplace_back(wide);
    }
    return paths;
}

bool TryMovieRenderLock(void* context) noexcept
{
    const auto& movie = *static_cast<GameMovie*>(context);
    return TryEnterCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(movie.renderer->m_kRendererLock)) != FALSE;
}

void UnlockMovieRenderer(void* context) noexcept
{
    const auto& movie = *static_cast<GameMovie*>(context);
    movie.renderer->NiXenonRenderer_UnlockRenderer();
}

bool MovieSkipKey(void* context) noexcept
{
    auto& movie = *static_cast<GameMovie*>(context);
    const bool down = GetForegroundWindow() == movie.window &&
        ((GetAsyncKeyState(VK_RETURN) | GetAsyncKeyState(VK_SPACE) | GetAsyncKeyState(VK_ESCAPE)) & 0x8000);
    const bool pressed = down && !movie.skipDown;
    movie.skipDown = down;
    return pressed;
}

bool PumpMovieWindow(void* context) noexcept
{
    const auto& movie = *static_cast<GameMovie*>(context);
    MSG message{};
    while (PeekMessageW(&message, movie.window, 0, 0, PM_REMOVE)) {
        if (message.message == WM_QUIT) {
            PostQuitMessage(static_cast<int>(message.wParam));
            return false;
        }
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    return IsWindow(movie.window) != FALSE;
}

void StartMovieAudio(void* context, bool muteWorld, bool pauseMusic)
{
    auto& movie = *static_cast<GameMovie*>(context);
    movie.audio = muteWorld ? BSAudio::QInstance() : nullptr;
    movie.changedAudioThreads = false;
    if (movie.audio && movie.audio->bAudioEnabled) {
        const bool wasMultiThreaded = movie.audio->bMultiThread;
        if (!wasMultiThreaded)
            movie.audio->SetUseMultipleThreads(true);
        movie.changedAudioThreads = !wasMultiThreaded && movie.audio->bMultiThread;
        // PC 0x008671a0 -> 0x007e0020 -> manager message 0x1a.
        BSAudioManager::GetRandomGenerator().BSAudioManager_ComposeMessage(0x1a, 0, 0x3002, 0, nullptr, NiPoint3::ZERO);
        if (!movie.audio->bMultiThread) {
            movie.audio->Update(true);
            movie.audio->Update(true);
        }
    }
    if (pauseMusic)
        FalloutAudioMedia_MediaPause();
}

void RestoreMovieAudio(void* context, bool, bool pauseMusic)
{
    auto& movie = *static_cast<GameMovie*>(context);
    if (pauseMusic)
        ResetThreadFlags();
    if (movie.audio && movie.audio->bAudioEnabled) {
        if (movie.changedAudioThreads && movie.audio->bMultiThread)
            movie.audio->SetUseMultipleThreads(false);
        BSAudioManager::GetRandomGenerator().BSAudioManager_ComposeMessage(0x1b, 0, 0x3002, 0, nullptr, NiPoint3::ZERO);
    }
    movie.audio = nullptr;
    movie.changedAudioThreads = false;
}

void ReportMovie(const FnvMovie::Statistics& result)
{
    if (result.outcome == FnvMovie::Outcome::Failed)
        OutputDebugStringA(("Movie playback failed: " + result.error + "\n").c_str());
}

bool QueueGameMovie(const char* names, const FnvMovie::Options& options, bool worker)
{
    if (!gameMovie)
        return false;
    auto paths = ResolveMovies(names);
    auto* renderer = Renderer_GetNIRenderer();
    if (paths.empty() || !renderer || !renderer->pD3DDevice)
        return false;
    auto& movie = *gameMovie;
    if (movie.player.IsPlaying())
        return false;
    movie.player.Stop();
    movie.renderer = renderer;
    movie.window = static_cast<HWND>(MainWindow(MainInstance()));
    movie.skipDown = true; // A held key that triggered playback does not skip it.
    FnvMovie::Environment environment{};
    environment.device = renderer->pD3DDevice;
    environment.context = &movie;
    environment.tryRenderLock = TryMovieRenderLock;
    environment.unlockRender = UnlockMovieRenderer;
    environment.beginAudio = StartMovieAudio;
    environment.endAudio = RestoreMovieAudio;
    environment.skipRequested = MovieSkipKey;
    environment.pumpWindow = PumpMovieWindow;
    if (movie.player.Start(std::move(paths), environment, options, worker))
        return true;
    ReportMovie(movie.player.Wait());
    return false;
}

int IntroThreadPriority()
{
    // MoviePlayer::SetThreadPriorityLevel (0x00ec2c10).
    const auto setting = *g_0126fae0.Int();
    switch (setting) {
    case 0: return THREAD_PRIORITY_LOWEST;
    case 1: return THREAD_PRIORITY_BELOW_NORMAL;
    case 3: return THREAD_PRIORITY_ABOVE_NORMAL;
    case 4: return THREAD_PRIORITY_HIGHEST;
    case 5: return THREAD_PRIORITY_HIGHEST; // Do not give the decoder realtime priority.
    default: return THREAD_PRIORITY_NORMAL;
    }
}
}

void StartIntroMovie()
{
    FnvMovie::Options options{};
    options.muteWorld = options.pauseMusic = true;
    options.priority = IntroThreadPriority();
    QueueGameMovie(g_011de72c.String(), options, true);
}

void WaitForIntroMovie()
{
    if (gameMovie)
        ReportMovie(gameMovie->player.Wait());
}

bool IsGameMoviePlaying() noexcept { return gameMovie && gameMovie->player.IsPlaying(); }

void InterruptGameMovie() noexcept
{
    if (gameMovie)
        gameMovie->player.RequestInterruption();
}

void StopMoviesForDeviceReset()
{
    if (gameMovie)
        gameMovie->player.Stop();
}

bool StartLoadingMovie(const char* names)
{
    FnvMovie::Options options{};
    options.allowOwnerThread = false;
    options.priority = IntroThreadPriority();
    return QueueGameMovie(names, options, true);
}
}

void BGSMoviePlayer_Create()
{
    if (!FnvStartup::gameMovie)
        FnvStartup::gameMovie = std::make_unique<FnvStartup::GameMovie>();
}

void BGSMoviePlayer_Destroy() { FnvStartup::gameMovie.reset(); }
