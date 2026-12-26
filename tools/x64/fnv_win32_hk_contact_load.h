#pragma once
#include "fnv_win32_hk_contacts.h"

// D4C0C0 initializes +0,+1,+4,+8,+9,+A only. +4 resolves saved IDs,
// unlike the inverse callback on ContactSaveInput.
struct ContactLoadInput {
    unsigned char removeFailed;
    unsigned char clearUserData;
    unsigned char reserved[2];
    hkpEntity* (__cdecl* resolve)(unsigned long);
    unsigned char fireAdded;
    unsigned char fireCallback;
    unsigned char includeCollidables;
};
static_assert(sizeof(ContactLoadInput) == 12 && offsetof(ContactLoadInput, resolve) == 4);
static_assert(offsetof(ContactLoadInput, includeCollidables) == 10);

void __cdecl hkpSaveContactPointsUtil_loadContactPoints(
    ContactLoadInput*, hkpPhysicsSystemWithContacts*, hkpWorld*);
void __cdecl hkpSaveContactPointsUtil_loadContactPoints(
    ContactLoadInput*, hkpPhysicsSystemWithContacts*, hkpEntity* const*, int);
