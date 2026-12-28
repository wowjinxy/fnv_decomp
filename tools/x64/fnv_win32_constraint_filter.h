#pragma once

#include "fnv_win32_pair_filter.h"
#include "hkpConstraintListener.h"

struct Arg_b1297;

struct hkpConstraintCollisionFilter : hkpPairCollisionFilter, hkpConstraintListener
{
    explicit hkpConstraintCollisionFilter(hkpCollisionFilter*);
    ~hkpConstraintCollisionFilter() override;
    void ConstraintAddedCallback(hkpConstraintInstance*) override;
    void ConstraintRemovedCallback(hkpConstraintInstance*) override;
    void ConstraintBreakingCallback(const ConstraintFilterEvent*) override;
    void ConstraintRepairedCallback(const ConstraintFilterEvent*) override;
    void DispatchConstraintChange(hkpConstraintInstance*, bool broken);
    void UpdateFromWorld(Arg_b1297*);
};

static_assert(sizeof(hkpConstraintListener) == 4);
static_assert(sizeof(hkpConstraintCollisionFilter) == 0x44);
