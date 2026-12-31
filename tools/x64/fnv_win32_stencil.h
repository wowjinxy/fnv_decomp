#pragma once
#include "NiStencilProperty.h"
#include <stddef.h>

// 49EC80, A6F410 and A6F450 construct the same concrete type.
static_assert(offsetof(NiStencilProperty, mode) == 0x18);
static_assert(offsetof(NiStencilProperty, reference) == 0x1c);
static_assert(offsetof(NiStencilProperty, mask) == 0x20);
static_assert(sizeof(NiStencilProperty) == 0x24);
static_assert(NiProperty::STENCIL == 4);
