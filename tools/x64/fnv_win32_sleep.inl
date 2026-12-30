// PC 0094DF80 and 00969C30. The menu supplies one game hour; calendar
// and healing use scaled seconds, but all four AI passes take 3600.
#include "GameTimerRecordGlobals.h"
extern PlayerCharacter* _g_thePlayer;
extern TES* g_TES;
extern ProcessLists g_processLists;
BSAudio* BSAudio_QInstance();
bool __fastcall PlayerCharacter_GetInChargen(const char*);

static_assert(offsetof(PlayerCharacter, sleepWaitHours) == 0x654);
static_assert(offsetof(PlayerCharacter, sleeping) == 0x658);
static_assert(offsetof(PlayerCharacter, m_ucValueAt680) == 0x680);
static_assert(offsetof(PlayerCharacter, hardcoreMode) == 0x7BC);
static_assert(offsetof(PlayerCharacter, resetHardcoreTimer) == 0xE39);
static_assert(offsetof(ProcessLists, kUpdateLock) == 0x10320);
static_assert(offsetof(ProcessLists, m_bFirstOfThreeFlags) == 0x103A0);

namespace FnvRest {
    static unsigned char updateActors = 1; // 011A3B30
    static float lastSleep, lastWater, lastFood; // 011E0D74..7C
    static float nowFood, nowWater, nowSleep;   // 011E0D80..88

    // Slot EC (0093B3A0 on PlayerCharacter) has an integer second
    // argument. Do not dispatch through DamageActorValue at +3AC.
    static void ApplyNeed(PlayerCharacter* player, int av, int amount)
    {
        using Modify = void (__thiscall*)(PlayerCharacter*, int, int, Actor*);
        auto table = *reinterpret_cast<Modify**>(player);
        table[0x3B0 / sizeof(void*)](player, av, amount, nullptr);
    }
}

// @fnv 0x0094df80
void PlayerCharacter::PlayerSleep()
{
    ::BSAudio_QInstance()->SetAudioState(4);
    InterruptCast();
    const float passed = static_cast<float>(3600.0 / FnvTime::Scale());
    g_processLists.AdvanceProcessLists(g_processLists.ProcessLists_GetSystemTimeClock() + passed);
    FnvTime::Update(passed);
    if (FnvRest::updateActors)
    {
        if (!::PlayerCharacter_GetInChargen(reinterpret_cast<const char*>(this)))
        {
            if (g_processLists.m_bFirstOfThreeFlags)
            {
                g_processLists.kUpdateLock.Lock(nullptr);
                g_processLists.MiddleHighProcess_CalculateLightValue(3600.0f, true);
                g_processLists.ProcessLists_UpdateMiddleHighList(3600.0f, true);
                g_processLists.UpdateLowListProcessLists(3600.0f, true);
                g_processLists.UpdateLowProcesses(3600.0f, true);
                g_processLists.kUpdateLock.Unlock();
            }
        }
        else
            UpdateActiveEffects(passed);
        ::_g_thePlayer->RestoreHealth(passed);
        if (hardcoreMode == 1 && ::_g_thePlayer->sleeping)
        {
            const auto sleep = static_cast<ActorValue::Index>(0x4B);
            const float current = GetCurrentActorValue(sleep);
            const float amount = *FnvGame::Float815.Float();
            ForceActorValue(sleep, -(amount > current ? current : amount), 0);
        }
    }
    const float delta = ::g_timeGlobal.fDelta;
    ::g_TES->GetSky()->Update(delta);
    g_processLists.UpdateTheCrimeList();
    ConfigureActorState(true, false);
    if (--sleepWaitHours <= 0)
    {
        FnvRest::updateActors = 1;
        if (sleeping && hardcoreMode != 1)
            RestoreFullHealthAndConditions();
        sleeping = false;
    }
}

// @fnv 0x00969c30
void PlayerCharacter::UpdateHardcoreMode()
{
    using namespace FnvRest;
    if (::_g_thePlayer->m_ucValueAt680 & 4)
        return;
    const double scale = FnvTime::Scale();
    const float food = static_cast<float>(*FnvGame::Float812.Float() * scale / 60.0);
    const float sleep = static_cast<float>(*FnvGame::Float813.Float() * scale / 60.0);
    const float water = static_cast<float>(*FnvGame::Float814.Float() * scale / 60.0);
    nowFood = nowWater = nowSleep = FnvTime::MinutesPassed();
    if (lastFood == 0.0f || resetHardcoreTimer)
    {
        lastFood = nowFood;
        lastWater = nowWater;
        lastSleep = nowSleep;
        resetHardcoreTimer = false;
    }
    const float df = nowFood - lastFood;
    const float dw = nowWater - lastWater;
    const float ds = nowSleep - lastSleep;
    if (df >= food)
    {
        ApplyNeed(this, 0x49, static_cast<int>(double(df) / food));
        lastFood = nowFood = FnvTime::MinutesPassed();
    }
    if (ds >= sleep)
    {
        const int ticks = static_cast<int>(double(ds) / sleep);
        if (!::_g_thePlayer->sleeping)
            ApplyNeed(this, 0x4B, ticks);
        lastSleep = nowSleep = FnvTime::MinutesPassed();
    }
    if (dw >= water)
    {
        ApplyNeed(this, 0x4A, static_cast<int>(double(dw) / water));
        lastWater = nowWater = FnvTime::MinutesPassed();
    }
}
