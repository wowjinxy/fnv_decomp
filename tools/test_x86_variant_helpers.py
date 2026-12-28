"""Check variant ownership and exercise retained Win32 helpers in isolation."""
import ast
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import find_msvc
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_variant_helpers import (BOX_AGENT, BOX_CLOSEST, BV_AGENT, BV_CLOSEST,
                                 COPIES, FORMAT_BLOCK, FORMAT_HELPERS, FOUR_WORDS,
                                 PAIR_SORT, PAIR_SORT_BODY, SIMULATION,
                                 SOLVER, TRACK, VIEWER, definition)


def check_owners():
    # A second expression resolving to an existing path silently drops
    # the earlier rules. Compare the literal entry count to the live keys.
    tree = ast.parse(Path(__file__).with_name('x86_variant_helpers.py').read_text(encoding='utf8'))
    mapping, = (n.value for n in tree.body if isinstance(n, ast.Assign)
                and any(isinstance(t, ast.Name) and t.id == 'COPIES' for t in n.targets))
    assert len(mapping.keys) == len(COPIES), 'duplicate path in COPIES'
    vehicle = VIEWER + 'vehicle/hkpvehicleviewer'
    primary = source(vehicle + '.cpp')
    variant, = (path for path in COPIES if path.startswith(vehicle + '_'))
    secondary = source(variant)
    for address in ('00d63dd0', '00d63de0', '00d63df0', '00d63e00'):
        signature = f'void* Secondary_{address}::Destroy(unsigned flags)'
        definition(primary, signature)
        assert signature not in secondary
    for name, variant, owner in (
            ('hkpsimulationislandviewer', 'gs_ehsc_nogs_noehsc', 'island_viewer'),
            ('hkpworldviewerbase', 'rtm', 'world_viewer')):
        base = VIEWER + 'dynamics/' + name
        include = f'#include "fnv_win32_{owner}.inl"'
        assert source(base + '.cpp').count(include) == 1
        assert include not in source(base + '_' + variant + '_variant.cpp')
    variants = [p for p in COPIES if p.startswith(FORMAT_BLOCK + '_')]
    assert len(variants) == 3
    for path in variants:
        secondary = source(path)
        assert not any(signature in secondary for signature in FORMAT_HELPERS)


def run():
    check_owners()
    formats = source(FORMAT_BLOCK + '.cpp')
    track = source(TRACK + '.cpp')
    data = 'src/havok/common/serialize/data/hkdataobject'
    obj = source(data + '.cpp')
    code = '#include <cassert>\n#include <cstddef>\n'
    code += 'namespace fnv_00e7acb0 { namespace texture_format_entry {\n'
    code += definition(formats, 'int __cdecl NiDX9SystemDesc_GetBPPFromFormat(int aiFormat)') + '\n} }\n'
    code += 'namespace format_test {\n'
    code += formats[formats.index('struct Item\n{'):formats.index('struct PixelTemplate\n{')]
    code += r'''
int __cdecl MapCodeToIndex(int key) { return key; }
void check() {
    using fnv_00e7acb0::texture_format_entry::NiDX9SystemDesc_GetBPPFromFormat;
    // Table selections at 00E7AD64, grouped by result in 00E7AD44.
    const int expected[] = {
        0,-1,-1,-1,-1,-1,-1,-1,-1,-1, -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
        24,32,32,16,16,16,16,8,8,16, 16,32,32,32,16,32,64,-1,-1,-1,
        16,8,-1,-1,-1,-1,-1,-1,-1,-1, 8,16,8,-1,-1,-1,-1,-1,-1,-1,
        16,16,32,32,32,-1,-1,32,-1,-1, 16,32,-1,16,-1,32,-1,32,-1,32,
        16,16,32,32,-1,-1,-1,-1,-1,-1, -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
        0,16,32,-1,-1,-1,-1,-1,-1,-1, 64,16,32,64,32,64,128,16
    };
    static_assert(sizeof(expected)/sizeof(int)==118);
    for (int i=0;i<118;++i) assert(NiDX9SystemDesc_GetBPPFromFormat(i)==expected[i]);
    assert(NiDX9SystemDesc_GetBPPFromFormat(-1)==-1);
    assert(NiDX9SystemDesc_GetBPPFromFormat(118)==-1);
    Item first{0x31545844,1,0}, second{21,0,1};
    Node tail{nullptr,0,&second}, head{&tail,0,&first};
    TexFormatList list{};
    list.m_pFirstNode=&head;
    assert(list.FindFormatValue(1,0)==first.m_key);
    assert(list.FindFormatValue(1,32)==0);
    assert(list.FindFormatValue(0,32)==21);
}
}
'''
    start = formats.index('namespace se695c0 {')
    thunk = definition(formats, FORMAT_HELPERS[1])
    code += formats[start:formats.index(thunk)] + thunk
    code += r'''
static_assert(offsetof(Owner, m_kBlock)==0x700);
Block* received;
int SelectFormatTileValue(int arg, Block* block) { received = block; return arg + 1; }
}
'''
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
    sort = source(PAIR_SORT + '.cpp')
    code += definition(sort, 'struct SortPair\n') + ';\n'
    code += definition(sort, PAIR_SORT_BODY) + '\n'
    reset = source(FOUR_WORDS + '.cpp')
    for cls in ('struct FUN_00d73400_cls\n', 'class FUN_00d73410 '):
        code += definition(reset, cls) + ';\n'
    code += definition(reset, 'void FUN_00d73400_cls::UpdateFields_00d73400()') + '\n'
    start = reset.index('FUN_00d73410::FUN_00d73410()')
    code += reset[start:reset.index('\n}', start) + 2] + '\n'
    code += r'''
int args[4], calls;
void record(int tag, void* a, void* b, void* c, void* d) {
    assert(a==args && b==args+1 && c==args+2 && d==args+3);
    calls = calls*10 + tag;
}
extern "C" void __cdecl hkpBvTreeAgent_staticGetClosestPoints(void* a, void* b, void* c, void* d) {
    record(1,a,b,c,d);
}
extern "C" void __cdecl hkpBoxBoxAgent_staticGetClosestPoints(void* a, void* b, void* c, void* d) {
    record(2,a,b,c,d);
}
'''
    for base, (signature,) in ((BV_AGENT, BV_CLOSEST), (BOX_AGENT, BOX_CLOSEST)):
        code += definition(source(base + '.cpp'), signature) + '\n'
    code += r'''
int main() {
    using Wrapper = void (__stdcall *)(void*, void*, void*, void*);
    Wrapper volatile targets[] = {hkpBvTreeAgent_getClosestPoints, hkpBoxBoxAgent_getClosestPoints};
    for (auto fn : targets) fn(args,args+1,args+2,args+3);
    assert(calls==12);
    SortPair entries[] = {{7,8},{2,1},{0xffffffffu,5},{2,0},{2,0},{0,2},{3,4}};
    Object_ProcessEntries_00d36520(entries,1,5,0);
    SortPair expected[] = {{7,8},{0,2},{2,0},{2,0},{2,1},{0xffffffffu,5},{3,4}};
    for(int i=0;i<7;++i)
        assert(entries[i].key==expected[i].key && entries[i].val==expected[i].val);
    FUN_00d73410 initialized;
    assert(!(initialized.fields.unk00 | initialized.fields.unk04 |
             initialized.fields.unk08 | initialized.fields.unk0C));
    struct Guard { int a; FUN_00d73400_cls fields; int b; } g{7,{1,2,3,4},9};
    g.fields.UpdateFields_00d73400();
    assert(g.a==7 && g.b==9 && !(g.fields.unk00|g.fields.unk04|g.fields.unk08|g.fields.unk0C));
    format_test::check();
    se695c0::Owner owner{};
    assert(owner.SelectFormatTileValue_Thunk(73)==74 && se695c0::received==&owner.m_kBlock);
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
            try:
                subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            finally:
                release_image(image)
            print(f'Win32 /{opt}: closest-point dispatch, sort, reset, format, tile, solver, track and data passed')


if __name__ == '__main__':
    run()
