#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

#include "INISettingCollection.h"
#include "INIPrefSettingCollection.h"
#include "SettingT.h"
#include "fnv_setting_globals.h"
#include "fnv_startup_settings.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>

// This probe does not load the Gamebryo memory manager. These are test-only
// adapters for the diagnostic viewer; no stub is added to the game link.
void* _NiMalloc_00aa1070(unsigned int size) { return std::malloc(size); }
void _NiFree_00aa10f0(void* data) { std::free(data); }

#include "fnv_game_setting_data.h"
#include "fnv_game_values.h"
#include "fnv_tes_metadata.h"
#include "fnv_calendar.h"

#ifdef FNV_TEST_START_CELL
#include "start_cell_smoke.inl"
#include "display_test.inl"
static bool CheckBlurSettings(bool defaults)
{
    using namespace TargetTest;
    const bool saved = DAT_011f941e;
    bool ok = true;
    for (bool hdr : {false, true, false}) {
        DAT_011f941e = hdr;
        shaderToneA = shaderToneB = DAT_011ff8ac = DAT_011ff8b0 = -77.f;
        setBlur();
        const float first = hdr ? 5.f : 1.f;
        if (DAT_011ff8ac != (defaults ? 0.f : first) ||
            DAT_011ff8b0 != (defaults ? .5f : first + 1) ||
            shaderToneA != (defaults ? 1.f : first + 2) ||
            shaderToneB != (defaults ? 1.f : first + 3))
            ok = false;
    }
    DAT_011f941e = saved;
    return ok;
}

static bool CheckOutputFlags()
{
    using namespace TargetTest;
    const bool hdr = *g_011c76c0.Bool(), blur = *g_011c7768.Bool(), tms = *g_011c7790.Bool();
    const int samples = *g_011c73f4.Int();
    bool ok = true;
    for (unsigned mask = 0; mask < 64; ++mask) {
        *g_011c76c0.Bool() = (mask & 1) != 0;
        DAT_011c70ea = (mask & 2) != 0;
        *g_011c7768.Bool() = (mask & 4) != 0;
        *g_011c7790.Bool() = (mask & 8) != 0;
        *g_011c73f4.Int() = (mask & 16) ? 2 : 1;
        output((mask & 32) ? 0 : -1);
        const bool active = (mask & 3) == 3;
        if (DAT_011f941e != active || DAT_011f9422 != (!active && (mask & 4)) ||
            DAT_011f9421 != ((mask & 56) == 56))
            ok = false;
    }
    *g_011c76c0.Bool() = hdr;
    *g_011c7768.Bool() = blur;
    *g_011c7790.Bool() = tms;
    *g_011c73f4.Int() = samples;
    return ok;
}

static bool CheckRenderTargets()
{
    using namespace TargetTest;
    if (sizeof(DAT_011ad830) != 2 || DAT_011ad830 != 1024 || DAT_011ad832 != 1 ||
        DAT_011ad834 != 1 || DAT_011ad838 != 1 || DAT_011ad83c != 1)
        return false;
    texture(-1);
    if (DAT_011ad830 != 256 || DAT_011ad832 || DAT_011ad838 != 15 || DAT_011f91b0 != 3)
        return false;
    *g_011c7520.Setting_Int() = 0x12345;
    *g_011c779c.Setting_Int() = 2;
    *g_011c7254.Setting_Int() = 4;
    for (int mode = -1; mode <= 4; ++mode) {
        *g_011c752c.Setting_Int() = mode;
        texture(0);
        if (DAT_011ad830 != 0x2345 || !DAT_011ad832 || DAT_0126efc4 != 2 || DAT_0126efc8 != 4 ||
            DAT_011f91b0 != (mode < 0 || mode > 3 ? 3u : unsigned(mode)))
            return false;
    }
    *g_011c7520.Setting_Int() = 256;
    *g_011c752c.Setting_Int() = 3;
    *g_011c779c.Setting_Int() = 0;
    *g_011c7254.Setting_Int() = 0;
    if (DAT_011ad810 != 1 || DAT_011ad814 != 256 || DAT_011ad818 != 256)
        return false;
    DAT_011f9489 = 1;
    setup(-1, 0x200);
    if (DAT_011f941f || DAT_011f9420 || DAT_011ad810 != 0 || DAT_011ad814 != 512 ||
        DAT_011ad818 != 512 || !DAT_011f94a8 || DAT_011f94a9 || !DAT_011f91a3 ||
        DAT_011f9488 || DAT_011f9489 || DAT_011f94b4 || DAT_011f9425 || DAT_011f9428 != 0)
        return false;
    *g_011c7284.Setting_Int() = 4;
    *g_011c7784.Setting_Int() = 768;
    *g_011c7680.Setting_Int() = 384;
    *g_011c7464.Float() = -0.375f;
    setup(0, 0x400);
    *g_011c7284.Setting_Int() = 0;
    *g_011c7784.Setting_Int() = 512;
    *g_011c7680.Setting_Int() = 512;
    *g_011c7464.Float() = 0;
    return DAT_011f941f && DAT_011f9420 && DAT_011ad810 == 4 &&
           DAT_011ad814 == 768 && DAT_011ad818 == 384 && DAT_011f9428 == -0.375f;
}

static bool CheckDimmers()
{
    using namespace DimmerTest;
    const bool hdr = *g_011c76c0.Bool();
    *g_011c76c0.Bool() = false;
    setup();
    bool ok = DAT_011f9190 == 1.0f && DAT_011f918c == 1.2f && DAT_011f9188 == 1.3f;
    *g_011c76c0.Bool() = true;
    *g_011c7488.Float() = 2.25f;
    setup();
    *g_011c76c0.Bool() = hdr;
    *g_011c7488.Float() = 1.3f;
    return ok && DAT_011f9190 == 2.25f && DAT_011f918c == 1.2f && DAT_011f9188 == 1.3f;
}

#if defined(_M_IX86)
static bool CheckSubtitleOptions()
{
    using namespace FadeTest;
    FadeTest::StartMenu::UserOption general{-1, -1, 2}, dialogue{-1, -1, 2};
    menu.saving = false;
    SettingsMenu_GeneralSubtitles(&general);
    SettingsMenu_ToggleDialogueSubtitles(&dialogue);
    if (general.iVal || general.iDefaultVal || dialogue.iVal != 1 || dialogue.iDefaultVal != 1)
        return false;
    for (int a : {0, 1, 2, -1}) {
        for (int b : {1, 0, -1, 2}) {
            menu.saving = true;
            const bool other = g_011d8934.GetBoolValue();
            general.iVal = a;
            dialogue.iVal = b;
            SettingsMenu_GeneralSubtitles(&general);
            if (g_011d8934.GetBoolValue() != other) return false;
            SettingsMenu_ToggleDialogueSubtitles(&dialogue);
            menu.saving = false;
            general.iVal = dialogue.iVal = -1;
            SettingsMenu_GeneralSubtitles(&general);
            SettingsMenu_ToggleDialogueSubtitles(&dialogue);
            if (general.iVal != (a == 1) || dialogue.iVal != (b == 1) ||
                general.iDefaultVal || dialogue.iDefaultVal != 1)
                return false;
        }
    }
    *g_011d8928.Bool() = false;
    *g_011d8934.Bool() = true;
    return true;
}
#endif

static bool CheckFadeControls()
{
    using namespace FadeTest;
    setup();
    if (DAT_011f946c != 1000 || DAT_011f9470 != 1500 || DAT_011f9474 != 500 || DAT_011f9478 != 800)
        return false;
    // Defaults coincide with light and specular distances. Distinguish every input.
    *g_011c72cc.Float() = 151;
    *g_011c7428.Float() = 351;
    *g_011c72fc.Float() = 91;
    *g_011c7344.Float() = 191;
    setup();
    *g_011c72cc.Float() = 1000;
    *g_011c7428.Float() = 1500;
    *g_011c72fc.Float() = 500;
    *g_011c7344.Float() = 800;
    if (DAT_011f946c != 151 || DAT_011f9470 != 351 || DAT_011f9474 != 91 || DAT_011f9478 != 191)
        return false;
    if (DAT_011f9444 != 1000 || DAT_011f9448 != 1500 || DAT_011f944c != 200 ||
        DAT_011f9450 != 400 || DAT_011f9454 != 500 || DAT_011f9458 != 800)
        return false;
    FadeTest::StartMenu::UserOption option{0, 0, 21};
    SettingsMenu_LightFade(&option);
    if (option.iVal != 16 || option.iDefaultVal != 16)
        return false;
    SettingsMenu_ShadowFade(&option);
    if (option.iVal != 10 || option.iDefaultVal != 10)
        return false;
    SettingsMenu_SpecularityFade(&option);
    if (option.iVal != 15 || option.iDefaultVal != 15)
        return false;
    menu.saving = true;
    option.iVal = 5;
    SettingsMenu_LightFade(&option);
    if (*g_011c7740.Float() != 450 || DAT_011f9444 != 450 || DAT_011f9448 != 950 ||
        DAT_011f944c != 200 || DAT_011f9450 != 400 || DAT_011f9454 != 500)
        return false;
    SettingsMenu_ShadowFade(&option);
    SettingsMenu_SpecularityFade(&option);
    if (DAT_011f9444 != 450 || DAT_011f9448 != 950 || DAT_011f944c != 150 ||
        DAT_011f9450 != 350 || DAT_011f9454 != 300 || DAT_011f9458 != 600)
        return false;
    menu.saving = false;
    SettingsMenu_LightFade(&option);
    if (option.iVal != 5 || option.iDefaultVal != 16)
        return false;
    *g_011c7740.Float() = *g_011c744c.Float();
    *g_011c7568.Float() = *g_011c7278.Float();
    *g_011c7598.Float() = *g_011c7494.Float();
    setup();
    return true;
}

static bool CheckDisplayPasses()
{
    Setting* flags[] = {&g_011c7154, &g_011c7544, &g_011c7180, &g_011c712c, &g_011c7368, &g_011c7380};
    for (unsigned mask = 0; mask < 64; ++mask) {
        for (unsigned i = 0; i < 6; ++i)
            *flags[i]->Bool() = (mask & (1u << i)) != 0;
        if (lights() != (mask & 15) || shadows() != ((mask & 16 ? 8 : 0) | (mask & 32 ? 2 : 0)))
            return false;
    }
    for (auto* flag : flags)
        *reinterpret_cast<unsigned char*>(flag->Bool()) = 2;
    if (lights() != 0 || shadows() != 10)
        return false;
    for (auto* flag : flags)
        *flag->Bool() = flag != &g_011c7380;
    Renderer_SetDoCanopyShadowPass(false);
    if (TESRenderer_GetDoCanopyShadowPass() || !TESRenderer_GetDoStaticMenuBackground())
        return false;
    Renderer_SetDoCanopyShadowPass(true);
    return TESRenderer_GetDoCanopyShadowPass() == 1;
}
#endif

namespace {
struct Override {
    const void* data;
    unsigned length;
    unsigned tag = 0x41544144;
    bool NextChunk() { return true; }
    unsigned GetChunkSize() const { return length; }
    unsigned GetChunkID() const { return tag; }
    bool GetChunkData(void* dst, unsigned = 0) {
        if (!data)
            return false;
        std::memcpy(dst, data, length);
        return true;
    }
};

// Read only the leading GMST group of the standard PC master. The probe
// supplies a bounded stream; the EDID and DATA readers are the game's.
struct MasterStream {
    FILE* file;
    unsigned remaining;
    unsigned tag = 0;
    unsigned size = 0;
    std::string raw;

    unsigned ReadRawData(void* dst, unsigned bytes) {
        if (bytes > remaining || std::fread(dst, 1, bytes, file) != bytes)
            return 0;
        remaining -= bytes;
        return bytes;
    }
    unsigned GetChunkID() const { return tag; }
    unsigned GetChunkSize() const { return size; }
    bool NextChunk() {
        return FnvTES::ReadChunk(*this, false, tag, size) && size <= remaining;
    }
    bool GetChunkData(void* dst, unsigned = 0) {
        if (ReadRawData(dst, size) != size)
            return false;
        raw.assign(static_cast<const char*>(dst), size);
        return true;
    }
};

// Exercise the actual clock with stand-alone value storage. File reads below
// are bounded to the GLOB group; they never write to the installed master.
struct ClockValue {
    float value;
    float GetValue() const { return value; }
    void SetValue(float next) { value = next; }
};

bool CheckClock(ClockValue (&values)[6])
{
    FnvTime::Clock<ClockValue> clock;
    const auto lookup = [&](unsigned id) -> ClockValue* {
        return id >= 0x35 && id <= 0x3a ? &values[id - 0x35] : nullptr;
    };
    if (clock.Year() != 77 || clock.Month() != 7 || clock.Day() != 17 || clock.Hour() != 12 ||
        clock.DaysPassed() != 1 || clock.HoursPassed() != 24 || clock.MinutesPassed() != 1440)
        return false;
    if (!clock.Bind(lookup) || clock.Scale() != 30 || clock.Elapsed() != 5.5f ||
        clock.Weekday() != 5 || clock.Season() != 2 || clock.HoursPassed() != 132 ||
        clock.MinutesPassed() != 7920 || std::strcmp(clock.Date().text, "10.18.81"))
        return false;
    float hour;
    unsigned year, month;
    signed char day;
    clock.Snapshot(hour, year, month, day);
    if (hour != 12 || year != 2281 || month != 9 || day != 18)
        return false;
    clock.Update(0);
    if (clock.refresh || clock.Elapsed() != 5.5f)
        return false;
    for (int i = 0; i < 12; ++i)
        clock.Update(120);
    if (clock.Hour() != 24 || clock.rollovers || clock.Day() != 18)
        return false;
    clock.Update(120);
    clock.Snapshot(hour, year, month, day);
    if (hour != 1 || day != 19 || clock.rollovers != 1 || clock.Weekday() != 6 ||
        std::fabs(clock.Elapsed() - (6.f + 1.f / 24.f)) > 0.00001f)
        return false;
    for (int i = 0; i < 12; ++i) {
        values[1].value = static_cast<float>(i);
        values[2].value = FnvTime::MonthLengths[i];
        values[3].value = 23.5f;
        clock.Update(120);
        if (clock.Hour() != .5f || clock.Day() != 1 || clock.Month() != (i + 1) % 12 ||
            clock.Year() != (i == 11 ? 2282u : 2281u))
            return false;
    }
    const float original = values[4].value;
    if (clock.Bind([&](unsigned id) { return id == 0x3a ? nullptr : lookup(id); }))
        return false;
    clock.Update(120);
    return clock.Year() == 77 && !clock.scale && !clock.elapsed && values[4].value == original;
}

bool CheckMasterClock(FILE* file)
{
    using namespace FnvTES;
    constexpr auto glob = Tag('G', 'L', 'O', 'B');
    MasterStream stream{file, 0};
    FormRecordHeader header{};
    unsigned budget = 16u << 20; // stock GLOB follows the GMST and texture groups
    do {
        stream.remaining = budget;
        if (!ReadRecord(stream, false, header) || header.form != GRUP ||
            header.length < RecordBytes || header.length > budget)
            return false;
        budget -= header.length;
        if (header.flags != glob && std::fseek(file, long(header.length - RecordBytes), SEEK_CUR))
            return false;
    } while (header.flags != glob);
    unsigned left = header.length - RecordBytes, seen = 0;
    ClockValue values[6]{};
    while (left) {
        stream.remaining = left;
        if (!ReadRecord(stream, false, header) || header.form != glob || header.length > stream.remaining)
            return false;
        left = stream.remaining - header.length;
        if (header.iFormID < 0x35 || header.iFormID > 0x3a) {
            if (std::fseek(file, long(header.length), SEEK_CUR))
                return false;
            continue;
        }
        const unsigned index = header.iFormID - 0x35;
        if ((header.flags & Compressed) || (seen & (1u << index)))
            return false;
        stream.remaining = header.length;
        while (stream.remaining) {
            if (!stream.NextChunk())
                return false;
            if (stream.tag == Tag('F', 'L', 'T', 'V')) {
                if (stream.size != sizeof(float) || (seen & (1u << index)) ||
                    !stream.GetChunkData(&values[index].value))
                    return false;
                seen |= 1u << index;
            } else {
                if (std::fseek(file, long(stream.size), SEEK_CUR))
                    return false;
                stream.remaining -= stream.size;
            }
        }
    }
    if (seen != 0x3f || !CheckClock(values))
        return false;
    std::puts("FalloutNV.esm GLOB: 6 clock values; 10.18.2281 12:00, scale 30, AI day 18 -> 19 verified.");
    return true;
}

bool CheckMaster(FILE* file)
{
    using namespace FnvTES;
    constexpr unsigned gmst = Tag('G', 'M', 'S', 'T');
    MasterStream stream{file, RecordBytes};
    FormRecordHeader header{};
    if (!ReadRecord(stream, false, header) || header.form != TES4 || header.length > 0x100000 ||
        std::fseek(file, static_cast<long>(header.length), SEEK_CUR))
        return false;
    stream.remaining = RecordBytes;
    if (!ReadRecord(stream, false, header) || header.form != GRUP || header.flags != gmst ||
        header.length < RecordBytes || header.length > 0x1000000)
        return false;
    unsigned left = header.length - RecordBytes;
    struct Counts { unsigned matched = 0, changed = 0, unknown = 0; } floats, integers, strings;
    while (left) {
        stream.remaining = left;
        if (!ReadRecord(stream, false, header) || header.form != gmst || (header.flags & Compressed) ||
            header.length > stream.remaining)
            return false;
        left = stream.remaining - header.length;
        stream.remaining = header.length;
        if (!stream.NextChunk() || !FnvGame::ReadRecord(stream, [&](MasterStream& input, const char* key) {
            auto* value = GameSettingCollection::Instance()->SettingCollectionMap_Setting_GetPtr(key);
            auto& total = *key == 'f' ? floats : *key == 'i' ? integers : strings;
            if (!value) {
                ++total.unknown;
                std::printf("Unregistered GMST: %s\n", key);
                return true;
            }
            const unsigned type = value->Setting_DataType();
            const unsigned expected = *key == 'f' ? 5 : *key == 'i' ? 3 : *key == 's' ? 6 : 99;
            if (type != expected)
                return false;
            const auto bytes = [&]() -> const char* {
                if (type == 6)
                    return value->String();
                return type == 5 ? reinterpret_cast<const char*>(value->Float()) :
                                   reinterpret_cast<const char*>(value->Int());
            };
            const auto length = [&]() { return type == 6 ? std::strlen(value->String()) + 1 : sizeof(int); };
            const std::string before(bytes(), length());
            if (!FnvGame::ReadValue(input, *value) || input.remaining || length() != input.raw.size() ||
                std::memcmp(bytes(), input.raw.data(), input.raw.size()) ||
                GameSettingCollection::Instance()->SettingCollectionMap_Setting_GetPtr(key) != value)
                return false;
            ++total.matched;
            total.changed += before != input.raw;
            return true;
        }))
            return false;
        if (stream.remaining && std::fseek(file, static_cast<long>(stream.remaining), SEEK_CUR))
            return false;
    }
    std::printf("FalloutNV.esm GMST: %u floats, %u integers, %u strings verified; %u/%u/%u changed defaults.\n",
                floats.matched, integers.matched, strings.matched, floats.changed, integers.changed, strings.changed);
    return floats.matched == 452 && floats.unknown == 6 && integers.matched == 60 && !integers.unknown &&
           strings.matched == 129 && strings.unknown == 1 && floats.changed && integers.changed && strings.changed;
}

bool CheckValues()
{
    struct Row { const char* key; Setting* value; int number; const char* text; };
    const Row entries[] = {
#define FNV_GAME_INT(id, key, initial) {key, &FnvGame::Value_##id, initial, nullptr},
#define FNV_GAME_STRING(id, key, initial) {key, &FnvGame::Value_##id, 0, initial},
#define FNV_GAME_EXISTING(id, key, initial) {key, &g_##id, 0, initial},
#define FNV_GAME_INDEXED(id, key, initial) {key, *FnvGame::LabelTable<0x##id>(), 0, initial},
#include "fnv_game_values.inl"
#undef FNV_GAME_INT
#undef FNV_GAME_STRING
#undef FNV_GAME_EXISTING
#undef FNV_GAME_INDEXED
    };
    static_assert(sizeof(entries) / sizeof(Row) == 1952);
    auto& game = *GameSettingCollection::Instance();
    for (const auto& item : entries) {
        Setting* value = nullptr;
        if (!game.GetSetting(item.key, &value) || value != item.value ||
            (item.text ? value->Setting_DataType() != 6 || !value->String() || std::strcmp(value->String(), item.text)
                       : value->Setting_DataType() != 3 || *value->Int() != item.number))
            return false;
    }
    auto** actions = FnvGame::LabelTable<0x011d51d0>();
    for (int i = 0; i < 28; ++i)
        if (!actions[i] || FnvGame::MatchAction(actions[i]->Name()) != i)
            return false;
    if (FnvGame::MatchAction("sUActnForward") != 0 || FnvGame::MatchAction("Forward") != 0 ||
        FnvGame::MatchAction("sUActnGrab") != 27 || FnvGame::MatchAction("NotAnAction") != 28 ||
        *FnvGame::LabelTable<0x011d52f0>() || FnvGame::LabelTable<0x011d52f0>()[84] ||
        game.SettingCollectionMap_Setting_GetPtr("iRadioUpdateInterval:Audio"))
        return false;
    auto& integer = FnvGame::Value_011c399c;
    int replacement = -42;
    Override valid{&replacement, 4}, invalid{&replacement, 2};
    if (!FnvGame::ReadValue(valid, integer) || FnvGame::ReadValue(invalid, integer) || *integer.Int() != -42)
        return false;
    *integer.Int() = 100;
    auto* forward = *FnvGame::LabelTable<0x011d51d0>();
    Override update{"Move ahead", 11}, restore{"Forward", 8};
    return FnvGame::ReadValue(update, *forward) && FnvGame::MatchAction("Move ahead") == 0 &&
           FnvGame::MatchAction("sUActnForward") == 0 && FnvGame::ReadValue(restore, *forward);
}

#if defined(_M_IX86)
bool CheckBoolValueAddress(Setting& setting)
{
    bool* const value = Setting::GetBoolValueAddress(&setting);
    if (value != &setting.uValue.b || value != setting.Bool() || *value || setting.GetBoolValue())
        return false;
    *value = true;
    if (!setting.GetBoolValue())
        return false;

    // A missing setting has its own writable byte, cleared on every null lookup.
    bool* const missing = Setting::GetBoolValueAddress(nullptr);
    if (!missing || missing == value || *missing)
        return false;
    *missing = true;
    if (Setting::GetBoolValueAddress(nullptr) != missing || *missing || !*value)
        return false;
    *setting.Bool() = false;
    return !*value && !setting.GetBoolValue();
}

#endif
bool CheckGameSettings()
{
    struct Item { const char* key; Setting* object; float expected; };
    const Item entries[] = {
#define FNV_GAME_FLOAT(id, address, key, initial) {key, &FnvGame::Float##id, initial},
#define FNV_SHARED_FLOAT FNV_GAME_FLOAT
#include "fnv_game_floats.inl"
#undef FNV_SHARED_FLOAT
#undef FNV_GAME_FLOAT
    };
    static_assert(sizeof(entries) / sizeof(Item) == 1786);
    auto& game = *GameSettingCollection::Instance();
    for (const auto& item : entries) {
        Setting* found = nullptr;
        if (!game.GetSetting(item.key, &found) || found != item.object || found->Setting_DataType() != 5 ||
            std::memcmp(found->Float(), &item.expected, sizeof(float)) || found->IsPrefSetting())
            return false;
    }
    if (&FnvGame::Float37 != &g_011ca094 || &FnvGame::Float721 != &g_011cfb38)
        return false;
    auto* first = game.SettingCollectionMap_Setting_GetPtr("fmagicballoptimaldistance");
    if (first != &FnvGame::Float1 || *first->Float() != 1000.f)
        return false;
    {
        SettingT<GameSettingCollection> duplicate("fMagicBallOptimalDistance", 13.f);
        if (game.SettingCollectionMap_Setting_GetPtr(duplicate.Name()) != first)
            return false;
    }
    float change = -42.5f;
    Override data{&change, 4}, malformed{&change, 3}, shortRead{nullptr, 4};
    if (game.SettingCollectionMap_Setting_GetPtr(first->Name()) != first ||
        !FnvGame::ReadValue(data, *first) || FnvGame::ReadValue(malformed, *first) ||
        FnvGame::ReadValue(shortRead, *first) || *FnvGame::Float1.Float() != change)
        return false;
    *first->Float() = 1000.f;
    {
        SettingT<GameSettingCollection> text("sTestOverride", "before");
        Override replacement{"after", 6}, truncated{"bad", 3};
        if (!FnvGame::ReadValue(replacement, text) || !FnvGame::ReadValue(replacement, text) ||
            FnvGame::ReadValue(truncated, text) || std::strcmp(text.String(), "after") ||
            game.SettingCollectionMap_Setting_GetPtr("sTestOverride") != &text)
            return false;
    }
    return !game.SettingCollectionMap_Setting_GetPtr("sTestOverride");
}
}

int wmain(int argc, wchar_t** argv)
{
    ClockValue clock[6] = {{2281}, {9}, {18}, {12}, {5}, {30}};
    if (!CheckClock(clock))
        return 13;
    std::puts("Calendar: AI cache, midnight, all 12 month boundaries and missing form checks passed.");
    if (!CheckGameSettings() || !CheckValues())
        return 10;
    std::puts("Game settings: 1786 floats, 350 integers, 1602 strings, shared identities, overrides, duplicate and lifetime checks passed.");
    if (argc == 2) {
        FILE* master = nullptr;
        if (_wfopen_s(&master, argv[1], L"rb"))
            return 11;
        const bool ok = CheckMaster(master) && CheckMasterClock(master);
        std::fclose(master);
        if (!ok)
            return 12;
    }
    static_assert(sizeof(Setting) == 3 * sizeof(void*), "vtable, setting value and key");
    char root[MAX_PATH], ini[MAX_PATH], prefs[MAX_PATH];
    const DWORD len = ::GetCurrentDirectoryA(sizeof(root), root);
    if (!len || len >= sizeof(root) ||
        sprintf_s(ini, "%s\\Fallout.ini", root) < 1 ||
        sprintf_s(prefs, "%s\\FalloutPrefs.ini", root) < 1)
        return 1;
    auto& main = *SettingT<INISettingCollection>::GetCollection();
    auto& pref = *SettingT<INIPrefSettingCollection>::GetCollection();
    auto& render = FnvStartup::RendererSettings();
#if defined(_M_IX86)
    if (render.GetPtr("bUseWaterDisplacements:Water") != &g_011c7ac4 ||
        render.GetPtr("bUseWaterDepth:Water") != &g_011c7bbc ||
        render.GetPtr("bUseWaterReflections:Water") != &g_011c7b6c ||
        render.GetPtr("bUseWaterRefractions:Water") != &g_011c7c60 ||
        pref.GetPtr("bUseWaterReflections:Water") ||
        !*g_011c7bbc.Bool() || !*g_011c7b6c.Bool() || !*g_011c7c60.Bool() ||
        main.GetPtr("uMaxExteriorWaterReflections:Water") != &g_011c7bec ||
        main.GetPtr("uMaxInteriorWaterReflections:Water") != &g_011c7afc ||
        *g_011c7bec.Int() != 2 || *g_011c7afc.Int() != 4 ||
        pref.GetPtr("bUseWaterDisplacements:Water") ||
        pref.GetPtr("bTrueIronSights:GamePlay") != &g_011d898c ||
        pref.GetPtr("bGeneralSubtitles:GamePlay") != &g_011d8928 ||
        pref.GetPtr("bDialogueSubtitles:GamePlay") != &g_011d8934 ||
        main.GetPtr("bGeneralSubtitles:GamePlay") || main.GetPtr("bDialogueSubtitles:GamePlay") ||
        pref.GetPtr("bDisableDynamicCrosshair:GamePlay") != &g_011d8a0c)
        return 28;
    if (main.GetPtr("bDismemberOneLimb:Combat") != &g_011df858 ||
        main.GetPtr("bDisableAllGore:General") != &g_011df7f8 ||
        pref.GetPtr("bDismemberOneLimb:Combat") || render.GetPtr("bDismemberOneLimb:Combat") ||
        g_011df858.GetBoolValue() || g_011df7f8.GetBoolValue() || !g_011d898c.GetBoolValue())
        return 29;
    if (main.GetPtr("sMasterMismatchWarning:GeneralWarnings") != &g_011c4024 ||
        main.GetPtr("sGeneralMasterMismatchWarning:GeneralWarnings") != &g_011c4048 ||
        pref.GetPtr("sMasterMismatchWarning:GeneralWarnings") ||
        render.GetPtr("sGeneralMasterMismatchWarning:GeneralWarnings") ||
        !g_011c4024.String() || !g_011c4048.String() ||
        !std::strstr(g_011c4024.String(), "\"%s\"") ||
        std::strchr(g_011c4048.String(), '%') ||
        !std::strstr(g_011c4048.String(), "information.\r\n"))
        return 93;
    if (main.GetPtr("sStartingCell:General") != &g_011ded5c ||
        main.GetPtr("sStartingWorld:General") != &g_011deb48 ||
        main.GetPtr("sStartingCellX:General") != &g_011dee8c ||
        main.GetPtr("sStartingCellY:General") != &g_011debc4 ||
        !g_011ded5c.GetString() || *g_011ded5c.GetString() ||
        !g_011deb48.GetString() || *g_011deb48.GetString() ||
        !g_011dee8c.GetString() || *g_011dee8c.GetString() ||
        !g_011debc4.GetString() || *g_011debc4.GetString() ||
        *g_011deed8.Bool())
        return 31;
    if (*g_011c5724.Float() != 1.f || *g_011c56fc.Float() != .2f ||
        *g_011c5740.Float() != 0.f || *g_011e0474.Float() != 3.f)
        return 33;
    constexpr auto dropKey = "fLODLandDropAmount:LOD";
    if (main.GetPtr(dropKey) != &g_011dedc8 || pref.GetPtr(dropKey) ||
        render.GetPtr(dropKey) || *g_011dedc8.Float() != 230.f)
        return 96;
#ifdef FNV_TEST_START_CELL
    if (!LandTest::check(128.f))
        return 97;
    LandTest::load();
    if (!LandTest::check(230.f))
        return 98;
#endif
    constexpr auto unloadKey = "bPreemptivelyUnloadCells:General";
    if (main.GetPtr("bUseHardDriveCache:General") != &g_011ded68 ||
        main.GetPtr("bChangeTimeMultSlowly:General") != &g_011dedbc || !*g_011dedbc.Bool() ||
        main.GetPtr("bDisplayLODLand:LOD") != &g_011deea8 ||
        main.GetPtr("fLocalTreeMipMapLODBias:SpeedTree") != &g_011dec18 ||
        main.GetPtr("fLODTreeMipMapLODBias:SpeedTree") != &g_011deb70 ||
        *g_011ded68.Bool() || !*g_011deea8.Bool() ||
        *g_011dec18.Float() != -.25f || *g_011deb70.Float() != -.75f)
        return 71;
    if (main.GetPtr("bDoCanopyShadowPass:Display") != &g_011c75a4 ||
        main.GetPtr("bDoAmbientPass:Display") != &g_011c7154 ||
        main.GetPtr("bDoDiffusePass:Display") != &g_011c7544 ||
        main.GetPtr("bDoSpecularPass:Display") != &g_011c712c ||
        main.GetPtr("bDoTexturePass:Display") != &g_011c7180 ||
        main.GetPtr("bDoActorShadows:Display") != &g_011c7368 ||
        main.GetPtr("bDoStaticAndArchShadows:Display") != &g_011c7380 ||
        main.GetPtr("bStaticMenuBackground:Display") != &g_011c7550 ||
        !*g_011c75a4.Bool() || !*g_011c7154.Bool() || !*g_011c7544.Bool() || !*g_011c712c.Bool() ||
        !*g_011c7180.Bool() || !*g_011c7368.Bool() || *g_011c7380.Bool() || !*g_011c7550.Bool())
        return 73;
    if (main.GetPtr("bCustomSplatterEnabled:ScreenSplatter") != &g_011c77f4 ||
        main.GetPtr("bBloodSplatterEnabled:ScreenSplatter") != &g_011c784c ||
        !*g_011c77f4.Bool() || !*g_011c784c.Bool())
        return 101;
    if (main.GetPtr("bDo30VFog:Display") != &g_011f94d4 ||
        main.GetPtr("bImageSpaceEffects:Display") != &g_011f94e0 ||
        !*g_011f94d4.Bool() || !*g_011f94e0.Bool())
        return 76;
#ifdef FNV_TEST_START_CELL
    if (!CheckDisplayPasses())
        return 75;
    if (!CheckOutputFlags())
        return 81;
#if defined(_M_IX86)
    if (*g_011ca394.Bool() || *g_011ca3ec.Bool() || *g_011d8afc.Bool() ||
        *g_011d8b78.Float() != 16.0f)
        return 103;
#endif
    if (!CheckBlurSettings(true))
        return 82;
    std::puts("Display: 64 HDR, blur and transparency combinations passed.");
    if (!CheckRenderTargets())
        return 80;
    std::puts("Display: water target, filter support and noise settings passed.");
    if (!CheckDimmers())
        return 79;
    std::puts("Display: HDR and non-HDR sunlight, tree and grass dimmers passed.");
    if (!CheckFadeControls())
        return 78;
    if (!CheckSubtitleOptions())
        return 94;
    std::puts("Subtitles: independent general and dialogue menu settings passed.");
    std::puts("Display: independent light, shadow, specular and decal distances passed.");
#endif
    constexpr auto baseKey = "sScreenShotBaseName:Display";
    constexpr auto indexKey = "iScreenShotIndex:Display";
    if (main.GetPtr(baseKey) != &g_011df0f8 || pref.GetPtr(baseKey) ||
        pref.GetPtr(indexKey) != &g_011df124 || main.GetPtr(indexKey) ||
        std::strcmp(g_011df0f8.GetString(), "ScreenShot") || *g_011df124.Int() != 0)
        return 34;
    if (main.GetPtr(unloadKey) != &g_011c3d40 || pref.GetPtr(unloadKey) || render.GetPtr(unloadKey) ||
        g_011c3d40.IsPrefSetting() || !CheckBoolValueAddress(g_011c3d40))
        return 25;
#endif
    if (!g_011cdd78.String() || std::strcmp(g_011cdd78.String(), "Characters\\_1stPerson\\Skeleton.NIF") ||
        main.GetPtr("sFirstPersonSkeleton") || pref.GetPtr("sFirstPersonSkeleton") ||
        render.GetPtr("sFirstPersonSkeleton") || g_011cdd78.IsPrefSetting())
        return 20;
    if (&main == &pref || &pref == &render || main.GetPtr("INUMHWTHREADS:general") != &g_011c3ea4 ||
        pref.GetPtr("bFull Screen:Display") != &g_011c77b4 || render.GetPtr("iSize W:Display") != &g_011c73dc)
        return 2;
    if (render.GetPtr("fLODFadeOutMultActors:LOD") != &g_011c3ec0 || *g_011c3ec0.Float() != 2.5f ||
        render.GetPtr("fLODFadeOutMultItems:LOD") != &g_011c3d0c || *g_011c3d0c.Float() != 3.0f ||
        render.GetPtr("fLODFadeOutMultObjects:LOD") != &g_011c3d78 || *g_011c3d78.Float() != 5.0f)
        return 21;
    if (main.GetPtr("iSimType:HAVOK") != &g_011cc2e8 || *g_011cc2e8.Int() != 1 ||
        !::WritePrivateProfileStringA("HAVOK", "iSimType", "4", ini))
        return 23;

    Setting unknown("bUnknown:General", 1);
    Setting empty("sEmpty:General", "default");
    Setting malformed("iBad:General", 42);
    Setting color("rTest:Colors", 0);
    main.Add(&unknown);
    main.Add(&empty);
    main.Add(&malformed);
    main.Add(&color);
    if (*g_01202da8.Int() != 5 || *g_01202db4.Int() != 20 ||
        g_011ca0a8.GetBoolValue() || main.GetPtr("bDefaultCOCPlacement:General") != &g_011ca0a8 ||
        main.GetPtr("iRadioUpdateInterval:Audio") != &g_011dd5cc || g_011dd5cc.GetUInt() != 75 ||
        main.GetPtr("fRadioStaticAtOuterRadiusPct:Audio") != &g_011dd580 || *g_011dd580.Float() != .1f ||
        !::WritePrivateProfileStringA("Audio", "fRadioStaticAtOuterRadiusPct", "0.25", ini) ||
        main.GetPtr("bBlockMessageBoxes:MESSAGES") != &g_011deb3c || g_011deb3c.GetBoolValue() ||
        !::WritePrivateProfileStringA("MESSAGES", "bBlockMessageBoxes", "1", ini) ||
        !::WritePrivateProfileStringA("Audio", "iRadioUpdateInterval", "120", ini) ||
        !::WritePrivateProfileStringA("General", "bDefaultCOCPlacement", "1", ini) ||
#if defined(_M_IX86)
        main.GetPtr("fCreatureRadioMin:Audio") != &g_011dd5b0 || *g_011dd5b0.Float() != 200.f ||
        main.GetPtr("fCreatureRadioMax:Audio") != &g_011dd62c || *g_011dd62c.Float() != 2000.f ||
        !::WritePrivateProfileStringA("Audio", "fCreatureRadioMin", "175.25", ini) ||
        !::WritePrivateProfileStringA("Audio", "fCreatureRadioMax", "2380", ini) ||
        !::WritePrivateProfileStringA("Audio", "fCreatureRadioMax", "50", prefs) ||
        !::WritePrivateProfileStringA("General", "bPreemptivelyUnloadCells", "1", ini) ||
        !::WritePrivateProfileStringA("Display", "sScreenShotBaseName", "Capture", ini) ||
        !::WritePrivateProfileStringA("Display", "sScreenShotBaseName", "Wrong", prefs) ||
        !::WritePrivateProfileStringA("Display", "iScreenShotIndex", "91", ini) ||
        !::WritePrivateProfileStringA("Display", "iScreenShotIndex", "12", prefs) ||
        !::WritePrivateProfileStringA("General", "bPreemptivelyUnloadCells", "0", prefs) ||
        !::WritePrivateProfileStringA("Combat", "bDismemberOneLimb", "1", ini) ||
        !::WritePrivateProfileStringA("General", "sStartingCell", "TestCell", ini) ||
        !::WritePrivateProfileStringA("General", "sStartingCell", "WrongCell", prefs) ||
        !::WritePrivateProfileStringA("General", "sStartingWorld", "TestWorld", ini) ||
        !::WritePrivateProfileStringA("General", "sStartingCellX", "-012", ini) ||
        !::WritePrivateProfileStringA("General", "sStartingCellY", "29", ini) ||
        !::WritePrivateProfileStringA("General", "bAlwaysActive", "1", ini) ||
        !::WritePrivateProfileStringA("General", "bUseHardDriveCache", "1", ini) ||
        !::WritePrivateProfileStringA("General", "bUseHardDriveCache", "0", prefs) ||
        !::WritePrivateProfileStringA("Display", "bDoTexturePass", "0", ini) ||
        !::WritePrivateProfileStringA("Display", "bDo30VFog", "0", prefs) ||
        !::WritePrivateProfileStringA("Display", "bImageSpaceEffects", "0", ini) ||
        !::WritePrivateProfileStringA("ScreenSplatter", "bCustomSplatterEnabled", "0", ini) ||
        !::WritePrivateProfileStringA("ScreenSplatter", "bBloodSplatterEnabled", "0", prefs) ||
        !::WritePrivateProfileStringA("Display", "fLightLODDefaultStartFade", "850", ini) ||
        !::WritePrivateProfileStringA("Display", "fShadowLODStartFade", "180", prefs) ||
        !::WritePrivateProfileStringA("Display", "fSpecularLODStartFade", "350", prefs) ||
        !::WritePrivateProfileStringA("Display", "bDoStaticAndArchShadows", "1", ini) ||
        !::WritePrivateProfileStringA("Display", "bDoAmbientPass", "0", prefs) ||
        !::WritePrivateProfileStringA("LOD", "bDisplayLODLand", "0", ini) ||
        !::WritePrivateProfileStringA("LOD", "fLODLandDropAmount", "172.25", ini) ||
        !::WritePrivateProfileStringA("LOD", "fLODLandDropAmount", "999", prefs) ||
        !::WritePrivateProfileStringA("SpeedTree", "fLocalTreeMipMapLODBias", "0.5", ini) ||
        !::WritePrivateProfileStringA("SpeedTree", "fLODTreeMipMapLODBias", "-1.5", prefs) ||
        !::WritePrivateProfileStringA("General", "fAnimationMult", "2.5", ini) ||
        !::WritePrivateProfileStringA("BlurShader", "fSunBrightness", "1", ini) ||
        !::WritePrivateProfileStringA("BlurShader", "fSkyBrightness", "2", ini) ||
        !::WritePrivateProfileStringA("BlurShader", "fSISpecularMult", "3", ini) ||
        !::WritePrivateProfileStringA("BlurShader", "fSIEmmisiveMult", "4", ini) ||
        !::WritePrivateProfileStringA("BlurShaderHDR", "fSunBrightness", "5", ini) ||
        !::WritePrivateProfileStringA("BlurShaderHDR", "fSkyBrightness", "6", ini) ||
        !::WritePrivateProfileStringA("BlurShaderHDR", "fSISpecularMult", "7", ini) ||
        !::WritePrivateProfileStringA("BlurShaderHDR", "fSIEmmisiveMult", "8", ini) ||
        !::WritePrivateProfileStringA("BlurShaderHDR", "fSkyBrightness", "9", prefs) ||
        !::WritePrivateProfileStringA("General", "fAnimationMult", "5.5", prefs) ||
        !::WritePrivateProfileStringA("General", "fAnimationDefaultBlend", "0.375", ini) ||
        !::WritePrivateProfileStringA("Interface", "fMenuModeAnimBlend", "0.625", ini) ||
        !::WritePrivateProfileStringA("Combat", "fAimChaseLookingMult", "1.25", ini) ||
        !::WritePrivateProfileStringA("General", "bDisableAllGore", "1", prefs) ||
        !::WritePrivateProfileStringA("GamePlay", "bTrueIronSights", "0", prefs) ||
        !::WritePrivateProfileStringA("GamePlay", "bGeneralSubtitles", "1", prefs) ||
        !::WritePrivateProfileStringA("GamePlay", "bDialogueSubtitles", "0", prefs) ||
#endif
        !::WritePrivateProfileStringA("BackgroundLoad", "iPostProcessMilliseconds", "2", ini) ||
        !::WritePrivateProfileStringA("BackgroundLoad", "iPostProcessMillisecondsLoadingQueuedPriority", "12", ini) ||
        !g_011d71a0.GetBoolValue() ||
        !::WritePrivateProfileStringA("Pathfinding", "bBackgroundNavmeshUpdate", "0", ini) ||
        !::WritePrivateProfileStringA("General", "iNumHWThreads", "8", ini) ||
        !::WritePrivateProfileStringA("General", "sIntroSequence", "main_intro.bik", ini) ||
        !::WritePrivateProfileStringA("General", "sEmpty", "", ini) ||
        !::WritePrivateProfileStringA("General", "iBad", "garbage", ini) ||
        !::WritePrivateProfileStringA("Colors", "rTest", "12,34,56", ini) ||
        !::WritePrivateProfileStringA("Display", "iSize W", "1400", prefs) ||
        !::WritePrivateProfileStringA("Display", "bFull Screen", "0", prefs) ||
        !::WritePrivateProfileStringA("Display", "fGamma", "0.875", prefs) ||
        !::WritePrivateProfileStringA("LOD", "fLODFadeOutMultActors", "7.25", prefs) ||
        !::WritePrivateProfileStringA("LOD", "fLODFadeOutMultItems", "4.5", prefs) ||
        !::WritePrivateProfileStringA("LOD", "fLODFadeOutMultObjects", "6.75", prefs) ||
        !::WritePrivateProfileStringA("Unrelated", "sKeep", "untouched", prefs))
        return 3;

#if defined(_M_IX86)
    if (!::WritePrivateProfileStringA("HAVOK", "bPreventHavokAddClutter", "1", ini) ||
        !::WritePrivateProfileStringA("HAVOK", "bPreventHavokAddAll", "1", ini) ||
        !::WritePrivateProfileStringA("Interface", "bActivatePickUseGamebryoPick", "1", ini) ||
        !::WritePrivateProfileStringA("Interface", "fActivatePickSphereRadius", "7.25", ini))
        return 104;
#endif
    main.j_ReadSettingsFromFile_SettingCollection_VSetting_QEAA_NPEBD_Z(ini);
#if defined(_M_IX86)
    if (!g_011c3d40.GetBoolValue())
        return 26;
#endif
    render.j_ReadSettingsFromFile_SettingCollection_VSetting_QEAA_NPEBD_Z(prefs);
    pref.j_ReadSettingsFromFile_SettingCollection_VSetting_QEAA_NPEBD_Z(prefs);
#if defined(_M_IX86)
    if (!*g_011ca394.Bool() || !*g_011ca3ec.Bool() || !*g_011d8afc.Bool() ||
        *g_011d8b78.Float() != 7.25f)
        return 105;
    if (!*Setting::GetBoolValueAddress(&g_011c3d40))
        return 27;
    if (*g_011dd5b0.Float() != 175.25f || *g_011dd62c.Float() != 2380.f)
        return 47;
    if (!g_011df858.GetBoolValue() || g_011df7f8.GetBoolValue() || g_011d898c.GetBoolValue())
        return 30;
    if (!g_011d8928.GetBoolValue() || g_011d8934.GetBoolValue())
        return 95;
    if (std::strcmp(g_011ded5c.GetString(), "TestCell") ||
        std::strcmp(g_011deb48.GetString(), "TestWorld") ||
        std::strcmp(g_011dee8c.GetString(), "-012") ||
        std::strcmp(g_011debc4.GetString(), "29") || !*g_011deed8.Bool())
        return 32;
    if (*g_011c5724.Float() != 2.5f || *g_011c56fc.Float() != .375f ||
        *g_011c5740.Float() != .625f || *g_011e0474.Float() != 1.25f)
        return 34;
    std::puts("Main: independent timer, blend, menu and aim settings passed.");
    if (*g_011dedc8.Float() != 172.25f)
        return 99;
#ifdef FNV_TEST_START_CELL
    // Reading the INI alone must not update the shader's snapshot.
    if (!LandTest::check(230.f))
        return 100;
    LandTest::load();
    if (!LandTest::check(172.25f))
        return 101;
    std::puts("Main: LOD land drop registration, startup snapshot and shader pass 254 passed.");
#endif
    if (!*g_011ded68.Bool() || *g_011deea8.Bool() ||
        *g_011dec18.Float() != .5f || *g_011deb70.Float() != -.75f)
        return 72;
    std::puts("Main: shader cache, landscape LOD and independent tree LOD biases passed.");
    if (*g_011c7180.Bool() || !*g_011c7380.Bool() || !*g_011c7154.Bool() || !*g_011c712c.Bool())
        return 74;
    if (*g_011c77f4.Bool() || !*g_011c784c.Bool())
        return 102;
    std::puts("Main: independent custom and blood screen splatter settings passed.");
    if (!*g_011f94d4.Bool() || *g_011f94e0.Bool())
        return 77;
    if (*g_011c744c.Float() != 850 || *g_011c7740.Float() != 1000 || *g_011c7568.Float() != 180 ||
        *g_011c7598.Float() != 350 || *g_011c7494.Float() != 500 || *g_011c7278.Float() != 200)
        return 79;
    std::puts("Main: shader passes, shadows, menu background and Display overrides passed.");
    std::puts("Main: independent starting cell, world, grid coordinates and bAlwaysActive passed.");
#ifdef FNV_TEST_START_CELL
    CheckStartCell();
    if (!CheckBlurSettings(false))
        return 83;
    std::puts("Main: distinct BlurShader and BlurShaderHDR brightness and multiplier outputs passed.");
#endif
    std::puts("Boolean settings: writable value, null reset and main-only bPreemptivelyUnloadCells passed.");
#endif
    if (*g_011c3ec0.Float() != 7.25f || *g_011c3d0c.Float() != 4.5f || *g_011c3d78.Float() != 6.75f)
        return 22;
    if (*g_011cc2e8.Int() != 4)
        return 24;
    if (!g_011deb3c.GetBoolValue() || g_011dd5cc.GetUInt() != 120 || *g_011dd580.Float() != .25f ||
        *g_01202da8.Int() != 2 || *g_01202db4.Int() != 12 ||
        !g_011ca0a8.GetBoolValue() ||
        *g_011c3ea4.Int() != 8 || std::strcmp(g_011de72c.String(), "main_intro.bik") != 0 ||
        g_011d71a0.GetBoolValue() || !unknown.GetBoolValue() || empty.String()[0] || *malformed.Int() != 42 ||
        color.GetUInt() != 0x0c2238ff || g_011c77b4.GetBoolValue() || *g_011c71ac.Float() != 0.875f ||
        *g_011c73dc.Int() != 1400 || g_011c3ea4.IsPrefSetting() || !g_011c73dc.IsPrefSetting())
        return 4;

    // Re-reading an owned string must not orphan/leak the old storage.
    if (!::WritePrivateProfileStringA("General", "sIntroSequence", "second.bik", ini))
        return 5;
    main.ReadAllSettings();
    if (std::strcmp(g_011de72c.String(), "second.bik") != 0 ||
        main.GetPtr("sIntroSequence:General") != &g_011de72c)
        return 6;
    main.Remove(&unknown);
    main.Remove(&empty);
    main.Remove(&malformed);
    main.Remove(&color);
    if (main.GetPtr("sEmpty:General"))
        return 7;

    *g_011c77b4.Bool() = true;
    *g_011c73dc.Int() = 1920;
#if defined(_M_IX86)
    if (std::strcmp(g_011df0f8.GetString(), "Capture") || *g_011df124.Int() != 12)
        return 35;
    ++*g_011df124.Int();
#endif
    if (!FnvStartup::WritePreferences() ||
#if defined(_M_IX86)
        ::GetPrivateProfileIntA("Display", "iScreenShotIndex", 0, prefs) != 13 ||
        ::GetPrivateProfileIntA("Display", "iScreenShotIndex", 0, ini) != 91 ||
        ::GetPrivateProfileIntA("General", "bPreemptivelyUnloadCells", 1, prefs) != 0 ||
#endif
        ::GetPrivateProfileIntA("Display", "bFull Screen", 0, prefs) != 1 ||
        ::GetPrivateProfileIntA("Display", "iSize W", 0, prefs) != 1400)
        return 8;
    char unrelated[32];
    ::GetPrivateProfileStringA("Unrelated", "sKeep", "", unrelated, sizeof(unrelated), prefs);
    if (std::strcmp(unrelated, "untouched") != 0)
        return 9;
    std::puts("Settings: main/renderer/prefs, typed values, defaults, string reload and scoped save passed.");
    return 0;
}
