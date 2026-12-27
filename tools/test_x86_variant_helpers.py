"""Exercise the surviving Win32 track and data helpers in isolation."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import find_msvc
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_variant_helpers import COPIES, SIMULATION, SOLVER, TRACK, definition


def run():
    track = source(TRACK + '.cpp')
    data = 'src/havok/common/serialize/data/hkdataobject'
    obj = source(data + '.cpp')
    code = '#include <cassert>\n'
    for text, names in ((track, ('StatsB0', 'StatisticsResult')),
                        (obj, ('ObjectValue', 'ValueHolder', 'FUN_00dba650_cls', 'DataClassResult'))):
        for name in names:
            code += definition(text, 'struct ' + name + (' :' if name == 'DataClassResult' else '\n{')) + ';\n'
    for text, path in ((track, TRACK), (obj, data)):
        for signature in COPIES[path + '_rtm_variant.cpp']:
            code += definition(text, signature) + '\n'
    code += r'''
struct Node {
    int m_usStorageIndex;
    bool fixed;
    bool isFixedOrKeyframed() { return fixed; }
};
struct Constraint {
    Node* a;
    Node* b;
    Node* getEntityA() { return a; }
    Node* getEntityB() { return b; }
};
struct SchemaRecord { Constraint* m_pHavokConstraint; };
template<class T> struct List {
    T data[4];
    int GetLogicalSize() { return 4; }
    T& operator[](int i) { assert(i >= 0 && i < 4); return data[i]; }
};
struct StateTable {
    int slots[3];
    int operator[](int i) { assert(i >= 0 && i < 3); return slots[i]; }
};
'''
    simulation = source(SIMULATION + '.cpp')
    for signature in SOLVER[:2]:
        code += definition(simulation, signature) + '\n'
    code += r'''
int main() {
    Node a{0, false}, b{1, true}, c{2, false};
    Constraint pairs[] = {{&a,&a}, {&a,&c}, {&a,&b}, {&b,&a}};
    List<SchemaRecord> records{};
    for (int i = 0; i < 4; ++i) records[i].m_pHavokConstraint = pairs + i;
    int cursor = 1;
    PartitionMotionPairs(records, cursor, 3);
    assert(cursor == 3 && records[0].m_pHavokConstraint == pairs);
    assert(records[1].m_pHavokConstraint == pairs + 2);
    assert(records[2].m_pHavokConstraint == pairs + 3);
    StateTable state{{16, 15, 16}};
    cursor = 1;
    hkLs_toiActivateConstraintsLinkingActivatedEntities(records, cursor, state);
    assert(cursor == 2 && records[1].m_pHavokConstraint == pairs + 1);
    state.slots[1] = 16;
    hkLs_toiActivateConstraintsLinkingActivatedEntities(records, cursor, state);
    assert(cursor == 4);
    StatsB0 counts{};
    counts.m_1c = 11;
    unsigned short maskT[] = {0xffff, 2}, maskF[] = {0xfffd, 0};
    CountTail(maskT, maskF, 2, 2, &counts);
    assert(counts.m_1c == 17);
    StatisticsResult stats{};
    stats.field6 = stats.field10 = 42;
    for (unsigned int i = 0; i < 16; ++i) {
        unsigned short mask = 1u << i;
        hkaTrackAnalysis_calcDynamicStatsQsTransform(&mask, 1, &stats);
        assert(stats.field7 == (i >= 6 && i <= 8));
        assert(stats.field8 == (i >= 9 && i <= 12));
        assert(stats.field9 == (i >= 13));
        assert(stats.field6 == 42 && stats.field10 == 42);
    }
    ObjectValue v(&stats);
    assert(v.object == &stats);
    ValueHolder holder{reinterpret_cast<void*>(3u)};
    holder.SetValue(reinterpret_cast<void*>(33u));
    assert(reinterpret_cast<unsigned>(holder.m_uiFilterValue) == 6);
    DataClassResult result(7);
    assert(result.m_00 == 7);
    assert(result.SetField00(17) == &result && result.m_00 == 17);
}
'''
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-helpers-') as tmp:
        cpp = Path(tmp) / 'helpers.cpp'
        cpp.write_text(code, encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            str(cpp), '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=tmp, env=env, check=True)
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: solver partition, activation, track and data helpers passed')


if __name__ == '__main__':
    run()
