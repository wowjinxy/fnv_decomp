#pragma once

#include <stddef.h>
#include "BGSChangeFlags.h"

// PC 00845880: two zero-initialized words. Only the second word
// owns a buffer (008456C0 -> 00702220); copying it is not ownership.
class FormChangeRecord
{
public:
    BGSChangeFlags changes;
    char* buffer;
    FormChangeRecord();
    ~FormChangeRecord();
    FormChangeRecord(const FormChangeRecord&) = delete;
    FormChangeRecord& operator=(const FormChangeRecord&) = delete;
};

static_assert(sizeof(FormChangeRecord) == 8);
static_assert(offsetof(FormChangeRecord, changes) == 0);
static_assert(offsetof(FormChangeRecord, buffer) == 4);
