// Keep the script callback and both record reads real; no script VM or output device.
#include <cassert>
#include <cstdarg>
#include <cstddef>
#include <cstring>
#include <vector>
#include "BGSMusicType.h"
#include "FalloutAudioMedia.h"
#include "Script.h"
#include "original_script.h"
#include "music_dispatch.inl"

static_assert(sizeof(BGSMusicType) == 0x34 && offsetof(BGSMusicType, fAttenuation) == 0x24);
static_assert(MEDIATYPE_MEDIA_SPECIAL == 6);

namespace {
enum Step { Extract, SelectTrack, OpenTrack, EndUpdate, UpdateMedia };
std::vector<Step> steps;
// These opaque arguments are only forwarded. Distinct addresses catch swaps.
unsigned tokens[5];
const auto parameters = reinterpret_cast<const ScriptParameter*>(&tokens[0]);
const auto reference = reinterpret_cast<TESObjectREFR*>(&tokens[1]);
const auto container = reinterpret_cast<TESObjectREFR*>(&tokens[2]);
const auto script = reinterpret_cast<Script*>(&tokens[3]);
const auto locals = reinterpret_cast<ScriptLocals*>(&tokens[4]);
const char compiled[] = "compiled arguments";
unsigned offset;
bool decoded, expectedLoop;
BGSMusicType* selected;
const char* selectedPath;
float expectedAttenuation;
}

bool __cdecl ExtractArgs(const ScriptParameter* params, const char* data, unsigned* cursor, TESObjectREFR* ref,
                         TESObjectREFR* parent, Script* owner, ScriptLocals* variables, ...)
{
    steps.push_back(Extract);
    assert(params == parameters && data == compiled && cursor == &offset && *cursor == 7);
    assert(ref == reference && parent == container && owner == script && variables == locals);
    va_list args;
    va_start(args, variables);
    auto** output = va_arg(args, BGSMusicType**);
    va_end(args);
    assert(output);
    *output = selected;
    *cursor = 11;
    return decoded;
}

const char* BGSMusicType::GetRandomEntry()
{
    steps.push_back(SelectTrack);
    assert(this == selected);
    // The PC snapshots attenuation and looping before selecting a track.
    fAttenuation = expectedLoop ? -99.f : 99.f;
    return selectedPath;
}

void FalloutAudioMedia::PlayMedia(MEDIATYPE type, const char* path, unsigned fade, bool loop,
                                  bool force, float attenuation, unsigned sync)
{
    steps.push_back(OpenTrack);
    assert(type == MEDIATYPE_MEDIA_SPECIAL && path == selectedPath && fade == 1000);
    assert(loop == expectedLoop && !force && sync == 0);
    assert(!std::memcmp(&attenuation, &expectedAttenuation, sizeof(float)));
}

void FalloutAudioMedia::EndMediaUpdate() { steps.push_back(EndUpdate); }
void FalloutAudioMedia::Update() { steps.push_back(UpdateMedia); }

static void Dispatch(bool success, BGSMusicType* record, std::initializer_list<Step> expected)
{
    steps.clear();
    offset = 7;
    decoded = success;
    selected = record;
    double result = -313.125;
    FNVScriptExecuteFunction execute = Script::EvaluateScriptCallback;
    assert(execute(parameters, compiled, reference, container, script, locals, result, offset));
    assert(result == -313.125 && offset == 11);
    assert(steps == std::vector<Step>(expected));
}

int main()
{
    // No virtual calls or track-list ownership are needed by these field readers.
    alignas(BGSMusicType) unsigned char storage[sizeof(BGSMusicType)]{};
    auto* music = reinterpret_cast<BGSMusicType*>(storage);
    FalloutAudioMedia::PlayMedia(nullptr);
    assert(steps.empty());
    Dispatch(false, music, {Extract});
    Dispatch(true, nullptr, {Extract, EndUpdate, UpdateMedia});

    constexpr struct { float input, attenuation; bool loop; } cases[] = {
        {3.25f, -3.25f, true}, {-7.5f, -7.5f, false}, {0.f, 0.f, false}, {-0.f, -0.f, false},
    };
    for (const auto& test : cases)
    {
        music->fAttenuation = test.input;
        expectedAttenuation = test.attenuation;
        expectedLoop = test.loop;
        selectedPath = "Music\\special.mp3";
        Dispatch(true, music, {Extract, SelectTrack, OpenTrack, EndUpdate, UpdateMedia});
    }
    // Only the record is gated; a null random entry still reaches MediaOpen.
    music->fAttenuation = expectedAttenuation = -2.f;
    selectedPath = nullptr;
    Dispatch(true, music, {Extract, SelectTrack, OpenTrack, EndUpdate, UpdateMedia});
}
