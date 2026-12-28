#pragma once
#include <cstddef>
#include "fnv_win32_form_secondary.h"

// Partial PC views. Do not use one shared flag offset: ingredients do not
// have the same mix of form components as ingestibles.
namespace FnvAutoCalc {
struct AlchemyMagic {
    bool isAutoCalc();
    void setAutoCalc(bool value);
};
struct Alchemy {
    char prefix[0x30];
    AlchemyMagic magic;
    char rest[0xbc - 0x30 - sizeof(AlchemyMagic)];
    unsigned char flags;
    bool isAutoCalc();
    void setAutoCalc(bool value);
    void setFlag(unsigned mask, bool set);
};
struct Ingredient {
    char prefix[0x30];
    IngredientMagicEntry magic;
    char rest[0xa0 - 0x30 - sizeof(IngredientMagicEntry)];
    unsigned char flags;
    void setAutoCalc(bool value);
    void setFlag(unsigned mask, bool set);
};
static_assert(offsetof(Alchemy, magic) == 0x30 && offsetof(Alchemy, flags) == 0xbc);
static_assert(offsetof(Ingredient, magic) == 0x30 && offsetof(Ingredient, flags) == 0xa0);
}
