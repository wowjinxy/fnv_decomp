#pragma once
#include <cstddef>
#include "CachedValuesOwner.h"

// Win32 views of the shared portion of the process and its optional cache.
// A set bit means the value has been computed, not that it is dirty.
struct FnvCachedValues
{
    float radius;
    float width;
    unsigned char other08[4];
    float forwardLength;
    float weaponDps;
    float medicine;
    float survival;
    float paralysis;
    float healingRate;
    float endurance;
    float perceptionCondition;
    float eyeLevel;
    int aggression;
    int assistance;
    unsigned char other38[0x44 - 0x38];
    unsigned valid;

    bool IsDirty(unsigned mask) const;
    void MarkDirty(unsigned mask);
    void MarkValid(unsigned mask);
};

struct FnvProcessCache
{
    unsigned char prefix[0x2c];
    FnvCachedValues* values;

    bool HasCachedValues() const;
    bool HasCachedFlag(unsigned mask) const;
    void MarkDirty(unsigned mask);
    float GetRadius(CachedValuesOwner* owner) const;
    float GetWidth(CachedValuesOwner* owner) const;
    float GetParalysis(CachedValuesOwner* owner) const;
    float GetForwardLength(CachedValuesOwner* owner) const;
    float GetHealingRate(CachedValuesOwner* owner) const;
    float GetEndurance(CachedValuesOwner* owner) const;
    void SetHealingRate(float value);
    void SetEndurance(float value);
    void SetParalysis(float value);
    void SetPerceptionCondition(float value);
    void SetAggression(int value);
    void SetAssistance(int value);
    void SetMedicine(float value);
    void SetSurvival(float value);
    float GetWeaponDamagePerSecond(CachedValuesOwner* owner) const;
    float GetPerceptionCondition(CachedValuesOwner* owner) const;
    float GetEyeLevel(CachedValuesOwner* owner) const;
    int GetActorAggression(CachedValuesOwner* owner) const;
    int GetActorAssistance(CachedValuesOwner* owner) const;
    float GetMedicineEffectivenessMultiplier(CachedValuesOwner* owner) const;
    float GetSurvivalEffectivenessMultiplier(CachedValuesOwner* owner) const;
};

static_assert(offsetof(FnvProcessCache, values) == 0x2c);
static_assert(offsetof(FnvCachedValues, width) == 4);
static_assert(offsetof(FnvCachedValues, forwardLength) == 0xc);
static_assert(offsetof(FnvCachedValues, medicine) == 0x14);
static_assert(offsetof(FnvCachedValues, survival) == 0x18);
static_assert(offsetof(FnvCachedValues, assistance) == 0x34);
static_assert(offsetof(FnvCachedValues, paralysis) == 0x1c);
static_assert(offsetof(FnvCachedValues, healingRate) == 0x20);
static_assert(offsetof(FnvCachedValues, endurance) == 0x24);
static_assert(offsetof(FnvCachedValues, weaponDps) == 0x10);
static_assert(offsetof(FnvCachedValues, perceptionCondition) == 0x28);
static_assert(offsetof(FnvCachedValues, eyeLevel) == 0x2c);
static_assert(offsetof(FnvCachedValues, aggression) == 0x30);
static_assert(offsetof(FnvCachedValues, valid) == 0x44);
static_assert(sizeof(FnvCachedValues) == 0x48);
