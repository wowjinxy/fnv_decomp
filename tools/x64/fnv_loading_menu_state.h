#pragma once

class LoadingMenu;
class LoadingMenuThread;

extern LoadingMenu* DAT_011da0c0;
extern LoadingMenuThread* DAT_011da0c4;

namespace FnvStartup {
#if defined(_M_IX86)
// 00705EA0 tests menu existence, independent of its worker or fade state.
bool __cdecl IsLoadingMenuEnabled();
#endif
void ResumeLoadingWorker();
}
