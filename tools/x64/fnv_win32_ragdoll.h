#pragma once
#include <cstddef>
#include <cstring>
#include "hkpConstraintData.h"
#include "hkpConstraintInstance.h"
#include "fnv_win32_inverse.h"

namespace FnvRagdoll {
static_assert(offsetof(hkpConstraintInstance, m_data) == 0xc);
static_assert(offsetof(hkpConstraintInstance, m_entities) == 0x14);
struct Constraints {
    hkpConstraintInstance** items;
    int count;
};
static_assert(offsetof(Constraints, count) == 4);

bool supported(hkpConstraintInstance* constraint, bool warn);
void* pivotA(hkpConstraintInstance* constraint);
void* pivotB(hkpConstraintInstance* constraint);
int movePivot(const void* transform, hkpEntity* entity);

constexpr char path[] = ".\\Utils\\hkaRagdollUtils.cpp";
constexpr char unsupported[] = "Unsupported type of constraint in rag doll";
}
