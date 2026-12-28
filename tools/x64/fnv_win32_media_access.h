#pragma once

// PC 011DD3D8, constructed by 00F9E0C0 and destroyed by 00FD89D0.
// Generated units cannot include windows.h. The Win32 smoke test checks
// both the size and alignment against the SDK's CRITICAL_SECTION.
namespace FnvMedia {
void __cdecl Close();
struct Access {
    unsigned long storage[6];
    Access();
    ~Access();
    Access(const Access&) = delete;
    Access& operator=(const Access&) = delete;
};
static_assert(sizeof(Access) == 0x18 && alignof(Access) == 4);
}
extern FnvMedia::Access g_011dd3d8;
void __cdecl FalloutAudioMedia_MediaAccessEnter();
void __cdecl FalloutAudioMedia_MediaAccessLeave();
