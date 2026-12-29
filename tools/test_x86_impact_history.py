"""Exercise the actual impact map, expiry loop, and startup shutdown routine."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_impact_history import GLOBALS, MAIN, MIXER


def run():
    mixer = source(MIXER)
    start = mixer.index('    int iMaxAge = *DAT_011dd968.Setting_Int() * 4;')
    end = mixer.index('    s_kTimer.FUN_004538c0();', start)
    instance = next(l for l in source(GLOBALS).splitlines() if ' g_011dd948(37);' in l)
    code = r'''
#include <cassert>
#include "fnv_native_pointer_pool.inl"
#include "fnv_win32_impact_history.inl"

struct Setting { int age; int* Setting_Int() { return &age; } } DAT_011dd968{5};
struct Clock { unsigned now; unsigned FUN_00825c00() { return now; } } DAT_011f6394;
''' + instance + '\n' + method(source(MAIN), 'void ImpactMixer_DeInitialize()\n')
    code += '\nvoid expire() {\n' + mixer[start:end] + '}\n'
    check('impact_history', code + r'''
int main() {
    auto& m = g_011dd948;
    assert(m.m_uiHashSize==37 && !m.GetFirstPos());
    assert(m.KeyToHashIndex(-1)==0xffffffffu%37);
    m.SetAt(1,3); m.SetAt(38,4); m.SetAt(1,5);
    assert(m.m_kItemCount.m_uiCount==2);
    unsigned time=0;
    assert(m.GetAt(1,time) && time==5 && m.GetAt(38,time) && time==4);
    DAT_011f6394.now=25;
    expire();
    assert(!m.GetAt(38,time) && m.GetAt(1,time) && time==5);
    m.SetAt(-1,0xfffffff0u);
    DAT_011f6394.now=4;
    expire();
    assert(m.GetAt(-1,time) && m.GetAt(1,time));
    DAT_011f6394.now=5;
    expire();
    assert(!m.GetAt(-1,time) && m.GetAt(1,time));
    ImpactMixer_DeInitialize();
    ImpactMixer_DeInitialize();
    assert(!m.GetFirstPos() && !m.m_kItemCount.m_uiCount);
    for (int i=0; i<256; ++i) m.SetAt(i,5);
    expire();
    assert(m.m_kItemCount.m_uiCount==256);
    m.SetAt(256,5);
    expire();
    assert(!m.m_kItemCount.m_uiCount && !m.GetFirstPos());
    m.SetAt(99,33);
    ImpactMixer_DeInitialize();
}
''', native_allocator=True)


if __name__ == '__main__':
    run()
