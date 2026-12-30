// The list head is an allocated sentinel. Its previous link is the tail,
// including when empty; the last real node's next link is null.
class InterfaceManager::Timer
{
public:
    void* key;
    float elapsed;
    float duration;
    Timer* previous;
    Timer* next;

    // @fnv 0x0070a8a0
    Timer() : key(nullptr), elapsed(0.0f), duration(0.001f), previous(nullptr), next(nullptr) {}

    void Remove()
    {
        previous->next = next;
        if (next)
            next->previous = previous;
        else
            InterfaceManager_GetSingleton()->pTimerList->previous = previous;
        delete this;
    }

    float Progress() const
    {
        return BSMAX_00404010(0.0f, BSMIN(1.0f, elapsed / duration));
    }
};

static_assert(sizeof(InterfaceManager::Timer) == 0x14);
static_assert(offsetof(InterfaceManager::Timer, elapsed) == 4);
static_assert(offsetof(InterfaceManager::Timer, duration) == 8);
static_assert(offsetof(InterfaceManager::Timer, previous) == 0x0c);
static_assert(offsetof(InterfaceManager::Timer, next) == 0x10);
static_assert(offsetof(InterfaceManager, pTimerList) == 0x164);
static_assert(offsetof(GameTimerRecord, fDelta) == 0x0c);

// @fnv 0x00716320
void InterfaceManager::UpdateAllTimers()
{
    Timer* next;
    for (Timer* timer = pTimerList->next; timer; timer = next)
    {
        next = timer->next;
        if (::DAT_011f2250.eMode == 4)
            timer->elapsed = static_cast<float>(timer->elapsed + static_cast<double>(::g_timeGlobal.fDelta)
                                                                  / GameTimerRecord::QGlobalTimeMultiplier());
        else
            timer->elapsed += ::g_timeGlobal.fDelta;
        // The PC update clamps the ratio even for zero duration. Only
        // the public query below substitutes -1 for that case.
        if (timer->Progress() == 1.0f)
            timer->Remove();
    }
}

// @fnv 0x00716440
extern float DAT_011ac3a0;
float GameTimerRecord::QGlobalTimeMultiplier()
{
    return DAT_011ac3a0;
}

// @fnv 0x00716450
void InterfaceManager::FreeTimerList()
{
    Timer* next;
    for (Timer* timer = pTimerList->next; timer; timer = next)
    {
        next = timer->next;
        delete timer;
    }
    delete pTimerList;
    pTimerList = nullptr;
}

// @fnv 0x007164c0
void InterfaceManager::NewTimer(void* key, float seconds)
{
    AutoMemHelper context(13, true,
                          "D:\\_Fallout3\\Platforms\\Common\\Code\\Fallout\\Interface\\InterfaceManager.cpp", 5210);
    ClearTimer(key);
    Timer* timer = new Timer;
    timer->key = key;
    timer->duration = BSMAX_00404010(seconds, 0.0f);
    timer->previous = InterfaceManager_GetSingleton()->pTimerList->previous;
    InterfaceManager_GetSingleton()->pTimerList->previous->next = timer;
    InterfaceManager_GetSingleton()->pTimerList->previous = timer;
}

// @fnv 0x007165d0
void InterfaceManager::ClearTimer(void* key)
{
    for (Timer* timer = InterfaceManager_GetSingleton()->pTimerList->next; timer; timer = timer->next)
    {
        if (timer->key == key)
        {
            timer->Remove();
            return;
        }
    }
}

// @fnv 0x00716660
float InterfaceManager::GetTimerPercent(void* key)
{
    for (Timer* timer = InterfaceManager_GetSingleton()->pTimerList->next; timer; timer = timer->next)
    {
        if (timer->key == key)
            return timer->duration > 0.0f ? timer->Progress() : -1.0f;
    }
    return 1.0f;
}
