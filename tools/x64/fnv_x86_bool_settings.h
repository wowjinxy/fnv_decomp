#pragma once
#include "Setting.h"

#define FNV_SETTING(address, collection, key, value) extern Setting g_##address;
#include "fnv_x86_bool_settings.inl"
#undef FNV_SETTING
