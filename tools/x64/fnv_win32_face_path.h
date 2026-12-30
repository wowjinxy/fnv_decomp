#pragma once
#include "fnv_win32_face_control.h"

// 0044A4C0 / 0044A540. The FaceGen file readers take these by reference.
// Their path temporaries own their storage; the raw AAStr control fields
// continue to be managed by their containing FanLinCtlS.
namespace FnvFace {
class NarrowString : public AAStr {
public:
    NarrowString(const char* text);
    ~NarrowString();
    NarrowString(const NarrowString&) = delete;
    NarrowString& operator=(const NarrowString&) = delete;
};
static_assert(sizeof(NarrowString) == 28 && offsetof(NarrowString, buffer) == 4);
static_assert(offsetof(NarrowString, size) == 20 && offsetof(NarrowString, res) == 24);
} // namespace FnvFace
