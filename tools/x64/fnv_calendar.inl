// Game-owned clock and AI cache. This is compiled in calendar.cpp only.
#include "fnv_calendar.h"
#include "fnv_game_values.h"
#include "TESGlobal.h"

float g_f5920GameTime; // 0x011e0358
unsigned DAT_011e035c, DAT_011a39c4;
signed char DAT_011e0360;

namespace FnvTime {
static Clock<TESGlobal> calendar;

bool Initialize()
{
    return calendar.Bind([](unsigned id) -> TESGlobal* {
        auto* form = TESForm::GetFormByID(id);
        return form && form->cFormType == 6 ? static_cast<TESGlobal*>(form) : nullptr;
    });
}

void Reset() { calendar.Reset(); }
void Invalidate() { calendar.refresh = true; }
void Update(float seconds) { calendar.Update(seconds); }
void Snapshot()
{
    calendar.Snapshot(g_f5920GameTime, DAT_011e035c, DAT_011a39c4, DAT_011e0360);
}

unsigned Year() { return calendar.Year(); }
int Month() { return calendar.Month(); }
int Day() { return calendar.Day(); }
float Hour() { return calendar.Hour(); }
float Scale() { return calendar.Scale(); }
unsigned DaysPassed() { return calendar.DaysPassed(); }
unsigned Rollovers() { return calendar.rollovers; }
unsigned HoursPassed() { return calendar.HoursPassed(); }
float MinutesPassed() { return calendar.MinutesPassed(); }
int Weekday() { return calendar.Weekday(); }
int Season() { return calendar.Season(); }
DateText Date() { return calendar.Date(); }

// 0x011895b8 holds setting addresses, not cached English strings.
const char* WeekdayText()
{
    static SettingT<GameSettingCollection>* const names[] = {
        &FnvGame::Value_011c7874, &FnvGame::Value_011c79dc, &FnvGame::Value_011c79c4,
        &FnvGame::Value_011c7880, &FnvGame::Value_011c78a4, &FnvGame::Value_011c79ac,
        &FnvGame::Value_011c7910
    };
    return names[Weekday()]->String();
}
}
