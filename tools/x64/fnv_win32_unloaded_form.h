#pragma once

#include "FormChangeMask.h"

// An unloaded record owns its allocation. Returning a copy of this
// one-word view must neither transfer ownership nor copy the payload.
namespace FnvSave {
struct Unloaded
{
    char* data;
    explicit Unloaded(char* bytes) : data(bytes) {}
    int Type() const;       // requires a populated record
    char* Payload() const;  // null for a missing record
};
static_assert(sizeof(Unloaded) == 4);
}

int __fastcall BGSSaveLoadFormInfo_GetFormType(unsigned char* bytes);
unsigned __fastcall BGSSaveLoadFormInfo_GetSizeType(void* bytes);

namespace fnv_0084e730 {
int __cdecl BGSSaveLoadInitialData_GetInitialDataType(unsigned formID, int type, FormChangeMask flags);
}
