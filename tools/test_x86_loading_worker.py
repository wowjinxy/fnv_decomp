"""Suspend/resume order for the Win32 loading worker, without starting a thread."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x64_startup_lifecycle import SYSTEM_LOADING


def run():
    menu = source('src/fallout/interface/menus/loadingmenu.cpp')
    suspend = method(menu, 'void LoadingMenu::UpdateLoadingScreenThread()')
    resume = method(source(SYSTEM_LOADING), 'void FnvStartup::ResumeLoadingWorker()')
    check('loading_worker', r'''
#include <cassert>
#include "fnv_loading_menu_state.h"

struct Semaphore {
    void Wait();
    void Signal();
};
class LoadingMenuThread {
public:
    bool m_bThreadStarted, m_bFirstThreadFlag, m_bSecondThreadFlag, m_bThirdThreadFlag;
    Semaphore m_kFirstSemaphore, m_kSecondSemaphore;
    void SetThreadPriority(int);
};
class LoadingMenu { public: static void UpdateLoadingScreenThread(); };

LoadingMenu* DAT_011da0c0;
LoadingMenuThread* DAT_011da0c4;
static unsigned events;
void LoadingMenuThread::SetThreadPriority(int p) {
    assert(this == DAT_011da0c4 && p == 1 && !m_bFirstThreadFlag);
    assert(events++ == 0);
}
void Semaphore::Wait() {
    assert(this == &DAT_011da0c4->m_kSecondSemaphore && DAT_011da0c4->m_bFirstThreadFlag);
    assert(events++ == 1);
}
void Semaphore::Signal() {
    assert(this == &DAT_011da0c4->m_kFirstSemaphore && !DAT_011da0c4->m_bFirstThreadFlag);
    assert(events++ == 2);
}
''' + suspend + '\n' + resume + r'''
int main() {
    LoadingMenu menu;
    LoadingMenuThread worker{};
    for (unsigned mask = 0; mask < 16; ++mask) {
        events = 0;
        DAT_011da0c0 = mask & 1 ? &menu : nullptr;
        DAT_011da0c4 = mask & 2 ? &worker : nullptr;
        worker.m_bThreadStarted = (mask & 4) != 0;
        worker.m_bFirstThreadFlag = (mask & 8) != 0;
        LoadingMenu::UpdateLoadingScreenThread();
        LoadingMenu::UpdateLoadingScreenThread();
        assert(events == (mask == 7 ? 2u : 0u));
        assert(worker.m_bFirstThreadFlag == ((mask & 8) || mask == 7));
        assert(!worker.m_bSecondThreadFlag && !worker.m_bThirdThreadFlag);
    }
    events = 2;
    FnvStartup::ResumeLoadingWorker();
    assert(events == 2 && worker.m_bFirstThreadFlag);
    worker.m_bSecondThreadFlag = true;
    FnvStartup::ResumeLoadingWorker();
    assert(events == 3 && !worker.m_bFirstThreadFlag && worker.m_bSecondThreadFlag);
}
''')


if __name__ == '__main__':
    run()
