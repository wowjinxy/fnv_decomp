#pragma once
#include "NiRefObject.h"

// PC 633C90, 45CEC0 and 66B0D0. This is one owning word. Padding and
// adjacent fields belong to the containing type, not the smart pointer.
struct FnvContactRef
{
    NiRefObject* value;
    explicit FnvContactRef(NiRefObject* p) : value(p)
    {
        if (value)
            value->IncRefCount();
    }
    ~FnvContactRef()
    {
        if (value)
            value->DecRefCount();
    }
    void Set(NiRefObject* p)
    {
        if (value != p)
        {
            if (value)
                value->DecRefCount();
            value = p;
            if (value)
                value->IncRefCount();
        }
    }
    FnvContactRef(const FnvContactRef&) = delete;
    FnvContactRef& operator=(const FnvContactRef&) = delete;
};
static_assert(sizeof(FnvContactRef) == 4);
