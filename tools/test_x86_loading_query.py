"""Exercise loading menu existence and its script result, independent of the worker."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_loading_query import UI, SCRIPT, QUERY


def run():
    query = method(source(UI), 'bool __cdecl ' + QUERY)
    command = method(source(SCRIPT), 'bool Cmd_IsLoadingMenuEnabled_Execute(')
    check('loading_query', r'''
#include <cassert>
#include <cstring>
#include "fnv_loading_menu_state.h"
class LoadingMenu {};
class LoadingMenuThread {};
class ScriptParameter;
class TESObjectREFR;
class Script;
class ScriptLocals;
LoadingMenu* DAT_011da0c0;
LoadingMenuThread* DAT_011da0c4;
static bool tls_bEchoConsole;
static unsigned echoes;
static double last;
void DebugLog(const char* format, double value) {
    assert(!std::strcmp(format, "IsLoadingMenuEnabled >> %0.f"));
    ++echoes;
    last = value;
}
''' + query + '\n' + command + r'''
int main() {
    LoadingMenu menu;
    LoadingMenuThread worker;
    for (unsigned flags=0; flags<8; ++flags) {
        auto* visible = DAT_011da0c0 = flags & 1 ? &menu : nullptr;
        auto* thread = DAT_011da0c4 = flags & 2 ? &worker : nullptr;
        tls_bEchoConsole = (flags & 4) != 0;
        echoes = 0;
        unsigned offset = 43;
        double result = -1;
        last = -1;
        assert(FnvStartup::IsLoadingMenuEnabled() == !!visible);
        assert(Cmd_IsLoadingMenuEnabled_Execute(nullptr,nullptr,nullptr,nullptr,
                                               nullptr,nullptr,result,offset));
        assert(result == (visible ? 1.0 : 0.0) && offset == 43);
        assert(echoes == tls_bEchoConsole && last == (tls_bEchoConsole ? result : -1));
        assert(DAT_011da0c0 == visible && DAT_011da0c4 == thread);
    }
}
''')


if __name__ == '__main__':
    run()
