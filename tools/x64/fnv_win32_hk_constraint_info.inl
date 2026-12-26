#include "hkpConstraintOwner.h"
#include "hkpConstraintInstance.h"
#include "hkpConstraintInfo.h"
#include "fnv_win32_hk_constraint_array.h"

static_assert(sizeof(hkpConstraintInfo) == 0x10 && sizeof(hkpConstraintOwner) == 0x18);
static_assert(offsetof(hkpConstraintOwner, m_iMaxSchemaSize) == 8);
static_assert(offsetof(hkpConstraintOwner, m_iSolverElementTemporaryCount) == 0x14);
static_assert(offsetof(hkpConstraintInstance, m_internal) == 0x30);
static_assert(offsetof(fnv_00d27ac0::ConstraintInternal, unk14) == 0x14);
static_assert(offsetof(fnv_00d27ac0::ConstraintInternal, unk16) == 0x16);
static_assert(offsetof(fnv_00d27ac0::ConstraintInternal, unk18) == 0x18);

// @fnv 0x00cb74d0
void hkpConstraintOwner::addConstraintInfo(hkpConstraintInstance* constraint, const hkpConstraintInfo& delta)
{
    auto* record = reinterpret_cast<fnv_00d27ac0::ConstraintInternal*>(constraint->m_internal);
    if (!record)
        return;

    if (m_iMaxSchemaSize < delta.m_iMaxSchemaSize)
        m_iMaxSchemaSize = delta.m_iMaxSchemaSize;
    if (m_iMaxSchemaSize < delta.m_iSchemaByteSize)
        m_iMaxSchemaSize = delta.m_iSchemaByteSize;
    m_iSchemaByteSize += delta.m_iSchemaByteSize;
    m_iSolverResultCount += delta.m_iSolverResultCount;
    m_iSolverElementTemporaryCount += delta.m_iSolverElementTemporaryCount;

    // The final maximum uses the *stored* 16-bit schema count, not the wider sum.
    record->unk16 += static_cast<unsigned short>(delta.m_iSolverResultCount);
    record->unk18 += static_cast<unsigned short>(delta.m_iSolverElementTemporaryCount);
    record->unk14 += static_cast<unsigned short>(delta.m_iSchemaByteSize);
    if (m_iMaxSchemaSize < record->unk14)
        m_iMaxSchemaSize = record->unk14;
}

// @fnv 0x00cb7480
void hkpConstraintOwner::subConstraintInfo(hkpConstraintInstance* constraint, hkpConstraintInfo& delta)
{
    auto* record = reinterpret_cast<fnv_00d27ac0::ConstraintInternal*>(constraint->m_internal);
    if (!record)
        return;
    m_iSchemaByteSize -= delta.m_iSchemaByteSize;
    m_iSolverResultCount -= delta.m_iSolverResultCount;
    m_iSolverElementTemporaryCount -= delta.m_iSolverElementTemporaryCount;
    record->unk16 -= static_cast<unsigned short>(delta.m_iSolverResultCount);
    record->unk14 -= static_cast<unsigned short>(delta.m_iSchemaByteSize);
    record->unk18 -= static_cast<unsigned short>(delta.m_iSolverElementTemporaryCount);
}
