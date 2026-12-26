#pragma once

namespace FnvHavok {
// Return borrowed vector storage, not a copy. Only the bhk wrappers
// accept null; the hkp methods require a live native body.
const void* __fastcall linearVelocity(const void* wrapper);
const void* __fastcall angularVelocity(const void* wrapper);
const void* __fastcall nativeLinearVelocity(const void* body);
const void* __fastcall nativeAngularVelocity(const void* body);
int __fastcall equalLanes(const void* value, int, const void* current, float epsilon);
int __fastcall equalXYZ(const void* value, int, const void* current, float epsilon);
}
