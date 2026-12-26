#include "fnv_win32_hk_modifier.h"
#include "fnv_win32_hk_runtime_storage.h"
#include "fnv_win32_hk_constraint_array.h"
#include "hkMemoryRouter.h"
#include "hkpConstraintInfo.h"
#include "hkpConstraintInstance.h"
#include "hkpConstraintOwner.h"
#include "hkpEntity.h"
#include "hkpModifierConstraintAtom.h"

static_assert(offsetof(hkpModifierConstraintAtom, m_usModifierAtomSize) == 0x10);
static_assert(offsetof(hkpModifierConstraintAtom, m_iChildSize) == 0x12);
static_assert(offsetof(hkpModifierConstraintAtom, m_pChildAtom) == 0x14);
static_assert(offsetof(hkpEntity, m_responseModifierFlags) == 0xd2);
static_assert(offsetof(hkpConstraintInstance, m_constraintModifiers) == 0x10);
static_assert(offsetof(hkpConstraintInstance, m_entities) == 0x14);
static_assert(offsetof(fnv_00d27ac0::ConstraintInternal, atoms) == 0xc);
static_assert(offsetof(fnv_00d27ac0::ConstraintInternal, atomSize) == 0x10);

// @fnv 0x00d277f0
hkpModifierConstraintAtom* __cdecl hkpWorldConstraintUtil_findLastModifier(hkpConstraintInstance* instance)
{
    auto* current = instance->m_constraintModifiers;
    if (!current)
        return nullptr;
    while (current->m_pChildAtom->m_type >= 0x17)
        current = current->m_pChildAtom;
    return current;
}

// @fnv 0x00d27690
void __cdecl hkpWorldConstraintUtil_removeAndDeleteModifier(hkpConstraintInstance* instance,
    hkpConstraintOwner* owner, unsigned int type)
{
    owner->checkAccessRw();
    auto* current = instance->m_constraintModifiers;
    if (!current)
        return;
    auto* record = reinterpret_cast<fnv_00d27ac0::ConstraintInternal*>(instance->m_internal);
    hkpModifierConstraintAtom* previous = nullptr;
    while (current->m_type != type) {
        previous = current;
        current = current->m_pChildAtom;
        if (current->m_type < 0x17)
            return;
    }
    auto* child = current->m_pChildAtom;
    if (previous) {
        previous->m_pChildAtom = child;
        previous->m_iChildSize = current->m_iChildSize;
    } else {
        if (record) {
            record->atoms = reinterpret_cast<hkpConstraintAtom*>(child);
            record->atomSize = current->m_iChildSize;
        }
        instance->m_constraintModifiers = child->m_type >= 0x17 ? child : nullptr;
    }

    if (record) {
        hkpConstraintInfo info{};
        unsigned char flags = 0;
        current->addModifierDataToConstraintInfo(info, flags);
        flags &= instance->m_entities[0]->m_responseModifierFlags | instance->m_entities[1]->m_responseModifierFlags;
        const unsigned short extra = FnvConstraint::extraBytes[flags & 7];
        owner->m_iSchemaByteSize += extra;
        record->unk14 += extra;
        owner->subConstraintInfo(record->constraint, info);
    }
    hkMemoryRouter::getInstance().heap().blockFree(current, current->m_usModifierAtomSize);
}
