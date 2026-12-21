#pragma once

class NiAVObject;

// PC 00C6A270: force bypasses the BSX collision flag check.
bool __cdecl bhkWorld_Activate(NiAVObject* object, bool activate, bool recurse, bool force);
