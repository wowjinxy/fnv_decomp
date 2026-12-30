#pragma once

// PC 00A2A600. The pointer is to element zero, after the array count.
// Slot consumers erase the pointer only after binding the real cdecl type.
void __cdecl NiStepPosKey_DeleteArray(void* pkKeyArray);
