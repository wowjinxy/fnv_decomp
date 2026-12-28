#include "fnv_win32_media_access.h"
#include "fnv_image_reader_lock.h" // Win32 declarations only

FnvMedia::Access::Access()
{
    InitializeCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(storage));
}
FnvMedia::Access::~Access()
{
    DeleteCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(storage));
}

// @fnv 0x00830470
void __cdecl FalloutAudioMedia_MediaAccessEnter()
{
    EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(g_011dd3d8.storage));
}

// @fnv 0x00830490
void __cdecl FalloutAudioMedia_MediaAccessLeave()
{
    LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(g_011dd3d8.storage));
}
