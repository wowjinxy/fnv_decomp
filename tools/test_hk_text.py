"""Test Win32 Havok text from the generated units against a recording writer."""
import argparse
import hashlib
import re
import struct
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_hk_relocation_support import native_support, relocations
from x64_hk_buffered import ALLOC, ATTRIBUTES, ERROR, ROUTER, OSTREAM, SIMULATION, TRACK, WRITER
from test_aabb_index import function, unit as native_unit
from x64_hk_binding import SKELETON
from test_vector_checks import release_image
from x64_hk_text import MESH, PRINTF, REFLECTION, STREAM, STRINGS
from x64_hk_writers import HULL, POINTER, SCALARS
from x64_hk_resources import OBJECT, PRIMARY, RESOURCE
from x64_hk_classes import INIT, STATS, ADDRESS, SIMPLE
from x64_hk_plain import RECORDS, SYMBOLS, default_words, enum_tables
from x64_hk_attributes import GROUP, VARIANT, HOLDER, QUAT, VECTOR, ENUM, SEARCH, NODE
from x64_hk_attributes import HOLDER_DTOR, GROUP_DTOR, ENTRY
from x64_hk_pack import BINARY, PACK, POINTER_MAP
from x64_hk_layout import NATIVE, VERSION, PLATFORM
from x64_hk_offset import OFFSET
from x64_hk_ptr_lookup import TREE
from x64_hk_snapshot import ROOT_CONTAINER
import x64_hk_tracer as trace_units
from x64_hk_writers import MONITOR, MONITORS


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--build', type=Path, required=True)
    sources = parser.parse_args().build.resolve() / 'sources'
    cl, env = find_msvc('x86')
    methods = {
        STRINGS: ('cb10d0', 'cb0f50', 'cb0f60', 'cb1260', 'cb1280', 'cb1140',
                  'cb1090', 'cb1410', 'cb13c0'),
        REFLECTION: ('cb0fa0', 'd46d40', 'd46d50', 'd46f70', 'd470d0', 'd470f0', 'd472a0',
                     'd46f00', 'd46f20', 'd46f80', 'd47130', 'd471a0', 'd471c0', 'd47210'),
        'src/staging/blk_00d40000_o2.cpp': ('d47180',),
        'src/staging/blk_00d60000_o2.cpp': ('d6aee0',),
        STATS: ('cf6170',),
        ADDRESS: ('cf6990',),
        'src/havok/physics/dynamics/collide/hkpsimpleconstraintcontactmgr.cpp': ('cfdad0',),
        'src/havok/physics/dynamics/world/hkpsimulationisland.cpp': ('d078d0',),
        ('src/havok/physics/internal/dynamics/world/simulation/continuous/'
         'toiresourcemgr/default/hkpdefaulttoiresourcemgr.cpp'): ('d9fc60',),
        'src/staging/blk_00de0000_o2.cpp': ('dfb4f0', 'dfbc10', 'de8750'),
        OBJECT: ('d46d80',),
        ALLOC: ('c85620',),
        ROUTER: ('c85660', 'c85690', 'c856c0'),
        STREAM: ('cc0080', 'cc01c0', 'cb1160', 'cb1190', 'cb11b0'),
        MESH: ('cc0280',),
        PRINTF: ('cc0410',),
        POINTER: ('cc0120',),
        HULL: ('cc02d0',),
        SCALARS: ('cc0170', 'cc01e0', 'cc0230', 'cc0320', 'cc0370', 'cc03c0'),
    }
    init = (sources / INIT).read_text(encoding='latin1')
    assert '#include "fnv_win32_hk_classes.inl"' in init
    code = '#include <fnv_win32_hk_classes.inl>\n'
    tables = enum_tables()
    assert init.count(tables) == 1
    code += tables
    records = [line for line in init.splitlines()
               if re.match(r'(static char g_0126\w+_name\[\]|hkClass \w+ = make\w+Descriptor\()', line)
               and not any(line.startswith(f'static char g_{addr:08x}_name') for addr in RECORDS)
               and 'makePlainDescriptor(' not in line]
    assert len(records) == 2 + 2 * len(SIMPLE) and 'g_01268748' in records[0]
    code += '\n'.join(records) + '\n'
    code += 'static const hkClass* const simpleTypes[] = {\n'
    code += ''.join('    &' + row.split()[1] + ',\n' for row in records if 'makeSimpleDescriptor(' in row)
    code += '};\n'
    code += ''.join(f'extern hkClass {s};\n' for s in SYMBOLS.values())
    for addr, symbol in SYMBOLS.items():
        start = init.index(f'static char g_{addr:08x}_name[]')
        end = init.index(');', init.index(f'hkClass {symbol} = makePlainDescriptor(', start))
        code += init[start:end + 2] + '\n'
    code += 'static const hkClass* const fieldTypes[] = {\n'
    code += ''.join('    &' + s + ',\n' for s in SYMBOLS.values())
    code += '};\n'
    # PC 010D2CB8: 54 offsets plus packed data, not the constructor defaults.
    defaults = struct.pack('<87i', *default_words(0x01269104))
    assert hashlib.sha256(defaults).hexdigest() == 'f3aafdd4276ad2da636529c5050bfbb57001e381d67974a7cad11a777d02e1a8'
    code += 'int __fastcall GetMemberSize(const hkClassMember*);\n'
    code += function((sources / REFLECTION).read_text(encoding='latin1'), 'inline bool GetDeclaredDefaultAddress(')
    for unit, addresses in methods.items():
        text = (sources / unit).read_text(encoding='latin1')
        if unit == SCALARS:
            code += text[text.index('struct CcScratch8 {'):text.index('// @fnv 0x00cc0230')]
        code += ''.join(function(text, '// @fnv 0x00' + addr) for addr in addresses)
    update = (sources / 'src/havok/common/base/reflection/hkclassupdate.cpp').read_text(encoding='latin1')
    code += function(update, 'static void updateConstraintSubtype(')
    stream = (sources / STREAM).read_text(encoding='latin1')
    code += function(stream, '__declspec(nothrow) hkOstream& hkOstream::operator<<(')
    code += function(stream, 'hkErrStream& hkErrStream::operator<<(')
    hull = (sources / HULL).read_text(encoding='latin1')
    report = function(hull, 'static void reportHullState(')
    from x86_hk_mass import OWNER, HULL as PLANE_HULL, LIMITS_OWNER, MESH as HULL_MESH, WRAPPER
    owner = (sources / OWNER).read_text(encoding='latin1')
    mass = function(owner, 'static void reportHullState(')
    assert mass == report
    for addr in ('d74f10', 'd74fb0', 'd75560'):
        mass += function(owner, '// @fnv 0x00' + addr)
    mass += function(owner, 'static inline hkVector4* ExpandHullVectors(')
    mass += function(owner, '// @fnv 0x00d76250')
    limits = (sources / LIMITS_OWNER).read_text(encoding='latin1')
    minimum, = (line for line in limits.splitlines() if line.startswith('extern const float DAT_0104e148 ='))
    maximum, = (line for line in limits.splitlines() if line.startswith('extern const float DAT_0104da48 ='))
    mass += maximum + '\n'
    scan = (sources / 'src/staging/blk_00e40000_o2.cpp').read_text(encoding='latin1')
    mass += function(scan, '// @fnv 0x00e405c0')
    planes = (sources / PLANE_HULL).read_text(encoding='latin1')
    mass += minimum + '\n' + planes[planes.index('class PlaneScalar {'):planes.index('// @fnv 0x00d75880')]
    mass += function(planes, '// @fnv 0x00d75880')
    mass += function(owner, '// @fnv 0x00d752e0')
    mass += function(owner, '// @fnv 0x00d75390')
    mass += function(owner, '// @fnv 0x00d75600')
    mass += function(owner, 'extern const double DAT_010d35e8 =')
    for path, addr in ((HULL_MESH, 'e114a0'), (WRAPPER, 'e114b0')):
        mass += function((sources / path).read_text(encoding='latin1'), '// @fnv 0x00' + addr)
    assert '#include "fnv_win32_hk_error.inl"' in (sources / ERROR).read_text(encoding='latin1')
    track = (sources / TRACK).read_text(encoding='latin1')
    code += track[track.index('struct TrackStatistics\n'):track.index('#include "fnv_win32_hk_track_report.inl"')]
    code += '#include <fnv_win32_hk_track_report.inl>\n'
    attributes = (sources / ATTRIBUTES).read_text(encoding='latin1')
    code += function(attributes, '// @fnv 0x00cc05a0')
    code += function(attributes, 'hkOstream& hkOstream::operator<<(const hkStringPtr&')
    staged = (sources / GROUP).read_text(encoding='latin1')
    compare = (sources / 'src/staging/blk_00ca0000_o2.cpp').read_text(encoding='latin1')
    lookup = '#include <hkVtableClassRegistry.h>\nextern hkVtableClassRegistry* DAT_01269b10;\n'
    lookup += compare[compare.index('namespace fnv_00cb0fe0 {'):
                      compare.index('}  // namespace fnv_00cb0fe0')] + '}\n'
    for unit, part in ((GROUP_DTOR, 'cleanup'), (HOLDER, 'lookup'), (GROUP, 'types'), (GROUP, 'values')):
        include = f'#include "fnv_win32_hk_attribute_{part}.inl"\n'
        assert include in (staged if unit == GROUP else (sources / unit).read_text(encoding='latin1'))
        lookup += include
    for unit, addr in ((GROUP_DTOR, 'dfd840'), (HOLDER_DTOR, 'e3eaa0'),
                       (HOLDER_DTOR, 'e3e950'), (ENTRY, 'e3f8e0'), (GROUP, 'e5cec0'),
                       (VARIANT, 'd47770'), (VARIANT, 'd477a0'), (ENUM, 'e63e80'), (VECTOR, 'e5ca80'), (QUAT, 'e5cb40')):
        lookup += function((sources / unit).read_text(encoding='latin1'), '// @fnv 0x00' + addr)
    assert '#include "fnv_win32_hk_attribute_copy.inl"' in attributes
    assert 'fnv_win32_hk_snapshot_root.inl' in (sources / ROOT_CONTAINER).read_text(encoding='latin1')
    lookup += '#include "fnv_win32_hk_snapshot_root.inl"\n'
    lookup += '#include "fnv_win32_hk_attribute_copy.inl"\n'
    lookup += function(attributes, 'void hkxAttributeGroup::reportMissing(')
    lookup += function(attributes, '// @fnv 0x00e5cc00')
    node = (sources / NODE).read_text(encoding='latin1')
    lookup += '#include "fnv_win32_hkx_node.inl"\n'
    lookup += function((sources / GROUP_DTOR).read_text(encoding='latin1'),
                       'void hkxAttributeHolder::operator delete(')
    lookup += node[node.index('inline hkxAttributeHolder::hkxAttributeHolder('):
                   node.index('// @fnv 0x00dfd800')]
    lookup += function(node, '// @fnv 0x00dfd800')
    search = (sources / SEARCH).read_text(encoding='latin1')
    assert '#include "fnv_win32_hkx_node.inl"' in search
    lookup += function(search, '// @fnv 0x00e3e7e0')
    lookup += function(search, '// @fnv 0x00e3e8e0')
    simulation = (sources / SIMULATION).read_text(encoding='latin1')
    event = function(simulation, '// @fnv 0x00d02e70')
    full = simulation[simulation.index('struct ObjectLink\n'):simulation.index('// @fnv 0x00d02e70')] + event
    skeleton = (sources / SKELETON).read_text(encoding='latin1')
    binding = skeleton[skeleton.index('struct Src\n'):skeleton.index('// @fnv 0x00cdd880')]
    binding += function(skeleton, '// @fnv 0x00cdd880')
    original = (sources / PRIMARY).read_text(encoding='latin1')
    obj = (sources / OBJECT).read_text(encoding='latin1')
    code += obj[obj.index('namespace fnv_00e05030 {'):obj.index('}  // namespace fnv_00e05030')] + '}\n'
    variant = (sources / RESOURCE).read_text(encoding='latin1')
    assert 'S00e2e3f0_Obj' not in variant
    resources = original[original.index('struct S00e2e3f0_Pair'):original.index(
        'extern "C" void* __cdecl memcpy', original.index('struct S00e2e3f0_Pair'))]
    resources += variant[variant.index('template <class T> struct hkRefPtrE2E'):variant.index(
        'static_assert(sizeof(S00e2e0b0_Output)')]
    from x64_hk_array_writer import ARRAY
    for unit, header in ((OSTREAM, 'fnv_win32_hk_byte_array.inl'),
                         (OSTREAM, 'fnv_win32_hk_ostream.inl'),
                         (OSTREAM, 'fnv_win32_hk_array_ostream.inl'),
                         (WRITER, 'fnv_win32_hk_buffered.inl')):
        include = f'#include "{header}"\n'
        assert include in (sources / unit).read_text(encoding='latin1')
        code += f'#include <{header}>\n'
    array = (sources / ARRAY).read_text(encoding='latin1')
    code += function(array, 'template <class T>\n__forceinline void hkArrayBase<T>::_setSize')
    code += '#include <hkStringBuf.h>\n'
    buf = (sources / 'src/staging/blk_00d60000_o2.cpp').read_text(encoding='latin1')
    code += function(buf, 'template <typename T> __forceinline void hkArrayBase<T>::_setSize(')
    code += function(buf, '__forceinline hkMemoryAllocator& hkContainerTempAllocator::get(').replace(
        'static_cast<hkMemoryRouter*>(hkMemoryRouter_getInstance())->temp()', 'hkMemoryRouter::getInstance().temp()')
    ctor = original[original.index('__forceinline hkStringBuf::hkStringBuf()'):original.index('namespace fnv_00e2f090 {')]
    code += ctor.replace('ResourceTempAllocator(hkMemoryRouter_getInstance())', 'hkMemoryRouter::getInstance().temp()')
    code += 'namespace CompareBuf {\n' + function(buf, '// @fnv 0x00d61680')
    code += buf[buf.index('struct R\n'):buf.index('// @fnv 0x00d616c0')]
    code += function(buf, '// @fnv 0x00d616c0') + '}\n'
    for addr in ('d46770', 'd468c0', 'd46b30', 'd46920'):
        code += function(array, '// @fnv 0x00' + addr)
    binary = (sources / BINARY).read_text(encoding='latin1')
    code += relocations(sources, binary)
    assert '#include "fnv_win32_hk_offset_writer.inl"' in (sources / OFFSET).read_text(encoding='latin1')
    code += '#include <fnv_win32_hk_offset_writer.inl>\n'
    platform = (sources / PLATFORM).read_text(encoding='latin1')
    assert '#include "fnv_win32_hk_platform.inl"' in platform
    # Exercise the generated DBCEA0 set and DBC6F0 writer verbatim with
    # a recording stream and deterministic signature input, not the CRC graph.
    code += 'namespace BinaryNamesTest {\n'
    code += binary[binary.index('struct FUN_00dbc6f0_cls_key'):binary.index('struct Target\n')]
    code += binary[binary.index('struct ClockObj\n'):binary.index('struct FUN_00d874b0_class\n')]
    code += 'struct Src { ClockObj* clock1c; FnvHkStringMap names; unsigned char flag4c; };\n'
    code += 'unsigned __fastcall ComputeSignature(const hkClass*, void*, int);\n'
    code += binary[binary.index('// @fnv 0x00dbc6f0'):binary.index('struct ThisSub\n')]
    code += ('struct Entries {ThisEntry* m_data; int m_iElementCount;};\n'
             'struct Origin {int start;};\nvoid exercise(Src* context, Entries entries, Origin* stats) {\n'
             'int j;\n')
    start = binary.index('        FnvHkStringMap seen;')
    code += binary[start:binary.index('        padUp(context->clock1c, 16);', start)]
    code += 'seen.release();\n}\n}\n'
    assert '#include "fnv_win32_hk_sections.inl"' in (sources / PACK).read_text(encoding='latin1')
    code += '#include <fnv_win32_hk_sections.inl>\n'
    code += function((sources / POINTER_MAP).read_text(encoding='latin1'), '// @fnv 0x00cb1930')
    pointers = (sources / POINTER_MAP).read_text(encoding='latin1')
    code += '#include <fnv_win32_hk_ptr_lookup.h>\n'
    code += function(pointers, '// @fnv 0x00cb18f0')
    code += function(pointers, '// @fnv 0x00cb1980')
    assert '#include "fnv_win32_hk_ptr_insert.inl"' in pointers
    code += '#include <fnv_win32_hk_ptr_insert.inl>\n'
    code += function(pointers, '// @fnv 0x00cb1fb0')
    from x64_hk_indent import ARRAY as INDENT_PROVIDER, VARIANTS
    from x64_hk_by_type import COMPARE, BORDER
    code += '#include <fnv_win32_hk_by_type.inl>\n'
    code += function(native_unit(COMPARE), '// @fnv 0x00e10740')
    border = native_unit(BORDER)
    assert 'fnvHkSortPointers(m_deferred,' in border
    code += function(border, '// @fnv 0x00d0b5d0')
    code += '#include <fnv_win32_hk_monitor_indent.h>\n'
    code += function(native_unit(INDENT_PROVIDER), '// @fnv 0x00e108b0')
    for path in VARIANTS:
        writer = native_unit(path)
        assert 'reportCaller()' not in writer
        assert writer.count('FnvHkStats::printByType(') == (2 if path == VARIANTS[0] else 0)
        assert ('fnv_win32_hk_by_type.inl' in writer) == (path == VARIANTS[0])
        assert ('fnv_win32_hk_frames.inl' in writer) == (path == VARIANTS[0])
        assert writer.count('makeStatisticsTreeForMultipleFrames(this, i, false)') == (2 if path == VARIANTS[0] else 0)
        assert 'S00e0ee00_Root' not in writer and 'AccumNode' not in writer
        body = function(writer, '// @fnv 0x00e0eef0')
        assert body.count('::hkOstream_printf(static_cast<hkOstream*>(os),') == 10
        assert body.count('indent.clearAndFree();') == 1
        if path == VARIANTS[0]:
            assert '#include "fnv_win32_hk_summary.inl"' in writer
            code += '#include <fnv_win32_hk_summary.inl>\n'
            code += writer[writer.index('struct S_Flag\n'):writer.index('#include "fnv_win32_hk_frames.inl"')]
            code += '#include <fnv_win32_hk_frames.inl>\n'
            code += writer[writer.index('struct Array_e10630\n'):writer.index('// @fnv 0x00e10630')]
            code += function(writer, '// @fnv 0x00e10630')
            i = writer.index('namespace fnv_00e0fec0 {', writer.index('// @fnv 0x00e10630'))
            j = writer.index('}  // namespace fnv_00e0fec0', i)
            assert writer[i:j].count('::hkOstream_printf(stream,') == 28
            code += writer[i:j] + '}\n'
            code += writer[writer.index('struct DumpFrame\n'):writer.index('// @fnv 0x00e0eef0')] + body
        else:
            assert 'fnv_win32_hk_summary.inl' not in writer
        assert 'struct PrintStream' not in writer
        assert writer.count('FnvHkStats::showFrame(') == int(path == VARIANTS[0])
    for path in MONITORS:
        monitor = (sources / path).read_text(encoding='latin1')
        if path == MONITOR + '.cpp':
            code += function(monitor, '// @fnv 0x00e0cd20')
        else:
            assert 'void __cdecl ProcessRecords(' not in monitor
    tree = (sources / TREE).read_text(encoding='latin1')
    code += 'namespace TreeActivation {\n'
    code += tree[tree.index('struct FUN_00d08940_shell {'):tree.index('// @fnv 0x00d08940')]
    code += function(tree, '// @fnv 0x00d08940') + '}\n'
    code += function((sources / STRINGS).read_text(encoding='latin1'), '// @fnv 0x00cb10b0')
    stage = (sources / 'src/staging/blk_00ca0000_o2.cpp').read_text(encoding='latin1')
    assert '#include "fnv_win32_hk_tagged.inl"' in stage
    code += 'namespace fnv_00cb0ad0 {\n' + function(stage, '// @fnv 0x00cb0ad0') + '}\n'
    code += function(stage, '// @fnv 0x00cb0aa0') + '#include <fnv_win32_hk_tagged.inl>\n'
    code += stage[stage.index('struct CB0StringPtr\n'):stage.index('// @fnv 0x00cb0bd0')]
    code += function(stage, '// @fnv 0x00cb0bd0')
    from x64_hk_stats import COLLECTOR, NEW_NODE, TREE as STATS_TREE, MONITOR as ANALYZER
    for unit, name in ((ANALYZER + '.cpp', 'node'), (NEW_NODE, 'newnode'),
                       (STATS_TREE, 'tree'), (COLLECTOR + '.cpp', 'statistics')):
        header = f'fnv_win32_hk_{name}.inl'
        assert f'#include "{header}"' in (sources / unit).read_text(encoding='latin1')
        code += f'#include <{header}>\n'
    stats = (sources / (COLLECTOR + '.cpp')).read_text(encoding='latin1')
    code += stats[stats.index('union Swap16\n'):stats.index('using Obj = FnvHkStats::Collector;')]
    code += function(stats, '// @fnv 0x00ddf2a0')
    from x64_hk_stats import STATS as STATS_DIR
    stats_base = (sources / (STATS_DIR + 'hkstatisticscollector.cpp')).read_text(encoding='latin1')
    code += '#include <fnv_win32_hk_seen.h>\n#include <fnv_win32_hk_stat_size.h>\n'
    for addr in ('d06f80', 'd06e60'):
        code += function(stats_base, '// @fnv 0x00' + addr)
    assert '#include "fnv_win32_hk_stat_base.inl"' in stats_base
    assert '#include "fnv_win32_hk_stat_stream.inl"' in stats
    code += '#include <fnv_win32_hk_stat_base.inl>\nusing hkArrayCharLocalForm = FnvHkStats::Commands;\n'
    code += function(stats, '// @fnv 0x00ddf370') + '#include <fnv_win32_hk_stat_stream.inl>\n'
    code += '#include <fnv_win32_hk_stat_reset.inl>\n'
    game_errors = (sources / 'src/havok/unplaced/havokstream.cpp').read_text(encoding='latin1')
    code += '#include <fnv_win32_hk_error_keys.inl>\n'
    key_dtor = game_errors.split('// @fnv 0x00625bd0\n')[1].splitlines()[0]
    assert key_dtor == 'FnvHkErrorKeys::~FnvHkErrorKeys() = default;'
    code += key_dtor + '\n'
    code += '#include <fnv_win32_hk_error_filter.inl>\n'
    for path, name in ((trace_units.LEAK, 'trace_slot'), (trace_units.LEAK, 'leak'), (trace_units.ARRAY, 'calltree'),
                       (trace_units.MODULE, 'symbols')):
        assert f'#include "fnv_win32_hk_{name}.inl"' in (sources / path).read_text(encoding='latin1')
    tracer = '#define WIN32_LEAN_AND_MEAN\n#define NOMINMAX\n#include <windows.h>\n#include <cstdio>\n'
    tracer += '#include <fnv_win32_hk_symbols.inl>\n#include <fnv_win32_hk_trace_slot.inl>\n'
    tracer += '#include <fnv_win32_hk_calltree.inl>\n'
    snapshot = (sources / trace_units.SNAPSHOT).read_text(encoding='latin1')
    tracer += '#include <fnv_win32_hk_snapshot.h>\n'
    comparators = (sources / 'src/staging/blk_00dc0000_o2.cpp').read_text(encoding='latin1')
    for address in ('dd6ea0', 'dd70f0'):
        tracer += function(comparators, '// @fnv 0x00' + address)
    tracer += snapshot[snapshot.index('// @fnv 0x00dd7090'):] + '\n'
    for unit, calls in ((trace_units.FREELIST, 5), (trace_units.FREE_ALLOC, 1)):
        assert (sources / unit).read_text(encoding='latin1').count('FnvHkSort::sort<FnvHkSort::Address>') == calls
    tracer += '#include <fnv_win32_hk_leak.inl>\n#include "hk_leak_smoke.inl"\n'
    tracer += (sources / trace_units.CAPTURE).read_text(encoding='latin1')
    dump = (sources / trace_units.DUMP).read_text(encoding='latin1')
    tracer += '\n' + dump[dump.index('static char DAT_01269a88;'):dump.index('struct dad340_quad')]
    code += function(binary, '// @fnv 0x00dbd720')
    code += binary[binary.index('namespace SectionTagsPrivate {'):binary.index('struct Dbc860Src;')]
    code += binary[binary.index('struct FUN_00dbd820_pair'):binary.index('extern void* hkMemoryRouter_getInstance();')]
    code += function(binary, '// @fnv 0x00dbd820')
    code += binary[binary.index('struct S00dbcdd0_Obj'):binary.index('void S00dbcdd0_Entry(')]
    native = (sources / NATIVE).read_text(encoding='latin1')
    version = (sources / VERSION).read_text(encoding='latin1')
    code += '#include <fnv_win32_hk_layout.h>\n'
    code += version[version.index('const StructureLayoutRules fnvHkHostLayout ='):version.index('// @fnv 0x00dc0fb0')]
    code += function(version, '// @fnv 0x00dc0fb0')
    code += function((sources / STRINGS).read_text(encoding='latin1'), '// @fnv 0x00cb1290')
    code += native[native.index('struct hkPackfileHeader\n'):native.index('struct hkPackfileSectionHeaderN')]
    from x64_hk_deep import ARCHIVE, COPIER, DEEP
    archive = (sources / ARCHIVE).read_text(encoding='latin1')
    copier = (sources / COPIER).read_text(encoding='latin1')
    deep = (sources / DEEP).read_text(encoding='latin1')
    assert '#include "fnv_win32_hk_oarchive.inl"' in archive
    assert '#include "fnv_win32_hk_copier.inl"' in copier
    code += '#include <hkOArchive.h>\n#include <fnv_win32_hk_oarchive.inl>\n'
    code += function(copier, '// @fnv 0x00e032d0')
    code += '#include <fnv_win32_hk_copier.inl>\n'
    code += function(copier, '// @fnv 0x00e04920')
    code += deep[deep.index('template <class T> __forceinline void hkConstructWithCopy'):] + '\n'
    from x64_hk_platform import LAYOUT
    code += '#include <fnv_win32_hk_platform.inl>\n'
    pack = (sources / PACK).read_text(encoding='latin1')
    code += function(pack, '// @fnv 0x00dbdb10')
    code += pack[pack.index('struct PackPointerMap :'):pack.index('struct MapB8E150\n')]
    from x64_hk_members import MEMBERS, STAT_UTIL, DATA_OBJECT, DATA_UTIL
    member = (sources / MEMBERS).read_text(encoding='latin1')
    code += '#define FNV_DEFINE_HK_MEMBER_TYPES\n#include <fnv_win32_hk_type_info.h>\n'
    code += '#include <fnv_native_havok_base.h>\n#include <hkError.h>\n#include <intrin.h>\n'
    for addr in ('d868a0', 'd86910', 'd86940', 'd86a90', 'd86980'):
        code += function(member, '// @fnv 0x00' + addr)
    code += '#include <fnv_win32_hk_native_copier.h>\n'
    data = (sources / DATA_OBJECT).read_text(encoding='latin1')
    code += '#include <fnv_win32_hk_value.inl>\n'
    util = (sources / DATA_UTIL).read_text(encoding='latin1')
    code += '#define FNV_VEC4_SIMD\n#include <Vec4.h>\n#include <hkMatrix4.h>\ntypedef __m128 LocalM128;\n'
    code += function(native_unit('src/staging/blk_00c60000_od_o2_nood_variant.cpp'), '// @fnv 0x00c6cd60')
    code += util[util.index('class FUN_00c6cd00_cls\n'):util.index('struct DKlass\n')]
    for addr in ('dba990', 'dbaa00', 'dbaa30'):
        code += function(data, '// @fnv 0x00' + addr)
    for addr in ('d86bc0', 'dc1bf0'):
        code += function(member, '// @fnv 0x00' + addr)
    code += function((sources / STAT_UTIL).read_text(encoding='latin1'), '// @fnv 0x00cf61c0')
    reflection = (sources / REFLECTION).read_text(encoding='latin1')
    code += reflection[reflection.index('struct ReflectionTypeTag\n'):reflection.index('// @fnv 0x00d86b30')]
    structure = (sources / LAYOUT).read_text(encoding='latin1')
    for addr in ('dc1850', 'dc1690', 'dc1960', 'dc1bb0'):
        code += function(structure, '// @fnv 0x00' + addr)
    # Only the three arrays are needed; the full debugger would also start
    # the network server and process registry. Keep production array cleanup.
    from x64_hk_debugger import CONTEXT, DEBUGGER
    context = (sources / CONTEXT).read_text(encoding='latin1')
    code += context[context.index('extern const char DAT_010cb2c0[] ='):context.index('struct EmptyArray')]
    code += '#include <InplaceArray6.h>\n'
    code += function(context, 'static inline void clearMonitorArray(')
    code += 'struct MonitorPair { InplaceArray6 m_monitorStreamBegins, m_monitorStreamEnds; ~MonitorPair() throw(); };\n'
    code += function(context, '// @fnv 0x00cd27f0').replace('hkProcessContext', 'MonitorPair')
    debugger = (sources / DEBUGGER).read_text(encoding='latin1')
    code += '#include <hkVisualDebugger.h>\n'
    for marker in ('template <class T> inline T& routerHeap(',
                   'template <typename T> __forceinline void destructVdb(',
                   'template <typename T> __forceinline hkVisualDebugger::Array<T>::~Array('):
        code += function(debugger, marker)
    code += debugger[debugger.index('namespace fnv_00cd1330 {'):debugger.index('// @fnv 0x00cd1330')]
    code += debugger[debugger.index('template <int SIZE> __forceinline void memCpyOneAlignedXcd13c0'):
                     debugger.index('// @fnv 0x00cd13c0')]
    code += debugger[debugger.index('inline void memCpy4_836('):debugger.index('// @fnv 0x00cd10a0')]
    code += '''struct TrackingTest {
    char prefix[0x28];
    hkVisualDebugger::Array<hkVisualDebuggerTrackedObject> m_trackedObjects;
    hkVisualDebugger::Array<hkVisualDebuggerTrackedObjectCallback> m_trackCallbacks;
    hkVisualDebugger::Array<void*> m_trackCallbackHandles;
    void addTrackedObject(void*, const hkClass*, const char*, unsigned long);
    void addTrackedObjectCallback(hkVisualDebuggerTrackedObjectCallback, void*);
    void removeTrackedObject(void*);
};\n'''
    for addr in ('cd1330', 'cd13c0', 'cd10a0'):
        body = function(debugger, '// @fnv 0x00' + addr)
        code += body.replace('void hkVisualDebugger::', 'void TrackingTest::').replace(
            'offsetof(hkVisualDebugger,', 'offsetof(TrackingTest,')
    with TemporaryDirectory(prefix='hk-text-') as tmp:
        work = Path(tmp)
        (work / 'hk_text_methods.inl').write_text(code, encoding='latin1')
        (work / 'hk_report.inl').write_text(report, encoding='latin1')
        (work / 'hk_mass.inl').write_text(mass, encoding='latin1')
        (work / 'hk_attribute_test.inl').write_text(lookup, encoding='latin1')
        (work / 'hk_queue_full.inl').write_text(full, encoding='latin1')
        (work / 'hk_binding.inl').write_text(binding, encoding='latin1')
        (work / 'hk_resource.inl').write_text(resources, encoding='latin1')
        (work / 'tracer.cpp').write_text(tracer, encoding='latin1')
        support = native_support(cl, env, work, sources, reflection=True, diagnostics=True)
        for opt in ('Od', 'O2'):
            exe = work / (opt + '.exe')
            subprocess.run([cl, '/nologo', '/std:c++17', '/EHsc', '/MT', '/' + opt,
                            '/I' + tmp, '/I' + str(sources / 'include'), '/I' + str(ROOT / 'tools/x64'),
                            str(ROOT / 'tools/x64/hk_text_smoke.cpp'), 'tracer.cpp', '/Fe:' + str(exe),
                            '/Zc:sizedDealloc-', *support, '/link', '/OPT:REF'],
                           cwd=work, env=env, check=True)
            subprocess.run([exe], cwd=work, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', opt, 'formatting, diagnostics, track sections, buffered I/O and ownership passed')


if __name__ == '__main__':
    main()
