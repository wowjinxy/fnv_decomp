#pragma once
#include <string.h>

// C9DC40/C9DCD0: one aligned hkVector4, with vertex ID bits in W.
class Vector4WithInt24W : public hkVector4 {};
static_assert(sizeof(Vector4WithInt24W) == 16 && alignof(Vector4WithInt24W) == 16);
