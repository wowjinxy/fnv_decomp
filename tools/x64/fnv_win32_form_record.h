#pragma once
#include "TESForm.h"

// Folded record operations. The PC uses these on unrelated TESForm
// subclasses; they do not depend on TESChallenge or caravan-card fields.
struct FormRecordEntry {
    unsigned short size(unsigned flags);
    void save(unsigned flags);
    void load(unsigned flags, unsigned current);
};
struct ArmorAddonEntry {
    unsigned short size(unsigned flags);
    void save(unsigned flags);
    void load(unsigned flags, unsigned current);
};
