#pragma once
#include "hkBool.h"
class hkStreamWriter;
class hkpWorld;
struct StructureLayoutRules;

// CC0D60: both C67430 and D63040 supply a hidden hkBool result,
// world, writer, byte-sized binary flag, layout pointer and contact flag.
hkBool __cdecl hkpHavokSnapshot_save_00cc0d60(hkpWorld* world, hkStreamWriter* writer,
    hkBool binary, const StructureLayoutRules* rules, int saveContactPoints);
