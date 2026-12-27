#pragma once
#include "fnv_combat_group.h"

static_assert(sizeof(CombatTarget) == 0x68);
static_assert(offsetof(FnvCombat::GroupPrefix, targets) == 8);
static_assert(offsetof(BSSimpleArray<CombatTarget>, pBuffer) == 4);

template<> CombatTarget* BSSimpleArray<CombatTarget>::GetAtPointer(int index);
template<> CombatTarget& BSSimpleArray<CombatTarget>::GetAt(int index);

struct P029Actor;
struct P029Input;
struct P029Manager
{
    bool TryStartDialogue(P029Actor*, void*, int, int, bool, P029Input*);
};
