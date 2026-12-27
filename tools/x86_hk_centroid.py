"""PC D752D0 returns the address of D7A180's cached centroid."""
from x86_doors import block, edit
from x86_hk_edge_reserve import HULL
from x86_hk_hull_owners import OWNER

STAGING = 'src/staging/'
CALLER = STAGING + 'blk_00e00000_o2_gs_nogs_variant_rtm_variant.cpp'
CONTINUOUS = 'src/havok/physics/dynamics/world/simulation/continuous/hkpcontinuoussimulation'
SENTINEL_USERS = {
    CONTINUOUS + '.cpp', CONTINUOUS + '_ehsc_noehsc_variant.cpp',
    'src/havok/physics/dynamics/constraint/bilateral/ballandsocket/hkpballandsocketconstraintdata.cpp',
}
INCLUDE = '#include "fnv_win32_hk_centroid.h"\n'


def port_centroid(s, path):
    if path in SENTINEL_USERS:
        return edit(s, 'extern double DAT_0104e138;', 'extern const double DAT_0104e138;')
    if path == STAGING + 'blk_00d60000_o2_rtm_variant.cpp':
        return edit(s, 'extern double DAT_010c9300, DAT_0104e138;',
                    'extern double DAT_010c9300;\nextern const double DAT_0104e138;')
    if path == OWNER:
        return block(s, 'struct FUN_00d7a180_target {', 'extern hkError* g_diagLogger;', INCLUDE + '''
// @fnv 0x00d752d0
const void* FnvHavok::HullView::centroid() const {
    return &reinterpret_cast<CentroidCache*>(state)->get();
}

''')
    if path == CALLER:
        s = block(s, 'class FUN_00d752d0_obj\n', 'struct FUN_00e11670_Node',
                  'class FUN_00d752d0_obj;\n\n')
        s = edit(s, '*p->ForwardCall_00d752d0()', '*static_cast<const __m128*>(FnvHavok::hullView(p)->centroid())')
        return '#include "fnv_win32_hk_hull_view.h"\n' + s
    if path != HULL:
        return s

    s = edit(s, '    OffsetVector* ForwardCall_00d752d0();\n', '')
    s = edit(s, 'owner->ForwardCall_00d752d0()',
             'static_cast<const OffsetVector*>(FnvHavok::hullView(owner)->centroid())')
    s = edit(s, '    const ExpandVector& ForwardCall_00d752d0() const;\n', '')
    s = edit(s, 'ExpandVector seed=ForwardCall_00d752d0();',
             'ExpandVector seed; seed.q=*static_cast<const LocalM128*>(FnvHavok::hullView(this)->centroid());')
    s = block(s, 'extern double DAT_0104e138;\nstruct Node352 {', '// @fnv 0x00d7a180',
              'extern const double DAT_0104e138 = 0x1.ffffdcp+127;\n')
    s = edit(s, 'extern double DAT_0104e138;\n', '')
    s = edit(s, 'const HullVectorCallLocal_00d75cb0& Centroid352::ProcessEntries_00d7a180()',
             'const __m128& FnvHavok::CentroidCache::get()')
    s = edit(s, 'HullVectorCallLocal_00d75cb0& output = centroid;', '__m128& output = value;')
    s = edit(s, 'Node352* node=head;', 'CentroidNode* node=head;')
    start = s.index('// @fnv 0x00d7a180')
    end = s.index('\n}', start)
    impl = edit(s[start:end], 'output.q', 'output', 7)
    return INCLUDE + s[:start] + edit(impl, 'node->point.q', 'node->point') + s[end:]
