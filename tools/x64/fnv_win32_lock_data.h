#pragma once
#include <cstddef>
#include "LOCK_LEVEL.h"
class TESKey;
class TESObjectREFR;

// 00411B00 initializes the fields individually, leaving the padding untouched.
class LockExtraData
{
public:
    unsigned char m_uiLockState;
    TESKey* pKey;
    char cFlags;
    unsigned int m_uiLockDifficulty;
    unsigned int m_uiLockValue;

    LockExtraData();
    int GetLockLevel(TESObjectREFR*);
    bool IsLocked();
    void SetLocked(bool);
    int GetLevel(TESObjectREFR*);
    bool MeetsMinimumLockLevel();
    static int ConvertLockLevel(int);
    static int EnumToNumericValue(LOCK_LEVEL);
};
static_assert(sizeof(LockExtraData) == 20 && offsetof(LockExtraData, m_uiLockState) == 0 &&
              offsetof(LockExtraData, pKey) == 4 && offsetof(LockExtraData, cFlags) == 8 &&
              offsetof(LockExtraData, m_uiLockDifficulty) == 12 &&
              offsetof(LockExtraData, m_uiLockValue) == 16, "Win32 lock payload");
