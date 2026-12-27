
#include "ingredientitem.h"

// @fnv 0x005f6e60
bool TESClass::IsGuard()
{
    return bool(data.m_ucClassFlags & 2);
}
