#pragma once

namespace FnvCharacter {
// PC 005C0880: borrowed controller, not an hkpCharacterContext pointer.
int __fastcall controllerStateId(void* controller);
}
