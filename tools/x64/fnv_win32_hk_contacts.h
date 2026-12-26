#pragma once
#include "hkpPhysicsSystem.h"

struct hkpSerializedAgentNnEntry;
class hkpEntity;
class hkpWorld;

class hkpPhysicsSystemWithContacts : public hkpPhysicsSystem {
public:
    hkpPhysicsSystemWithContacts() = default;
    explicit hkpPhysicsSystemWithContacts(FinishingFlag);
    ~hkpPhysicsSystemWithContacts() throw() override;
    hkpPhysicsSystem* clone() const throw() override { return nullptr; } // DCEB80
    hkBool hasContacts() const throw() override { return hkBool(true); } // E3B490
    hkArray<hkpSerializedAgentNnEntry*> m_contacts;
    void addContact(hkpSerializedAgentNnEntry*);
};
static_assert(sizeof(hkpPhysicsSystemWithContacts) == 0x50);
static_assert(offsetof(hkpPhysicsSystemWithContacts, m_contacts) == 0x44);

struct ContactSaveInput {
    unsigned char flag;
    unsigned long (__cdecl* bodyId)(hkpEntity*);
};
static_assert(offsetof(ContactSaveInput, bodyId) == 4 && sizeof(ContactSaveInput) == 8);
void __cdecl ProcessCollisionRecords(ContactSaveInput*, hkpWorld*, hkpPhysicsSystemWithContacts*);
