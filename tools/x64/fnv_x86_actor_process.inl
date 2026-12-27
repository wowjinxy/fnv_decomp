// 008D8520, actor family only. The PC returns a borrowed process (including
// null) without dispatch. Other classes also have unrelated fields at +68.
static_assert(offsetof(MobileObject, pCurrentProcess) == 0x68);
static_assert(offsetof(Actor, pCurrentProcess) == 0x68);

BaseProcess* MobileObject::GetCurrentAIProcess() const { return pCurrentProcess; }
BaseProcess* MobileObject::GetCurrentProcess() { return pCurrentProcess; }
BaseProcess* MobileObject::FUN_008d8520() { return pCurrentProcess; }
BaseProcess* MobileObject::FUN_008d8520() const { return pCurrentProcess; }

BaseProcess* Actor::GetProcess() { return pCurrentProcess; }
BaseProcess* Actor::GetCurrentProcess() { return pCurrentProcess; }
BaseProcess* Actor::GetCurrentProcess() const { return pCurrentProcess; }
BaseProcess* Actor::FUN_008d8520() { return pCurrentProcess; }
