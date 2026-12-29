#pragma once
#include "BSExtraData.h"

// ExtraDataCell.obj, 0040F410. The native vtable comes from the C++ class.
struct ExtraProcessMiddleLow : BSExtraData
{
    ExtraProcessMiddleLow();
    unsigned references;
};
static_assert(sizeof(ExtraProcessMiddleLow) == 0x10);
static_assert(offsetof(ExtraProcessMiddleLow, references) == 0x0c);
