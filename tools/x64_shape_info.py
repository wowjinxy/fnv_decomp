"""Native Win32 bhkShape and bhkConvexShape construction-info prefixes."""

import re

from x64_startup_tasks import replace_region

# Verified calls to 00C84E20 and 00C9FB70, then reads at 010C72BC.
# The base call and radius read inside 00C9FB70 move with its body.
_INPUTS = {
    'src/bshavok/bhklimitedhingeconstraint.h': (0, 1, 0),
    'src/fallout_shared/speedtree/bstreenode_o2_nood_variant.cpp': (2, 1, 1),
    'src/fallout_shared/speedtree/bstreenode_o2_variant.cpp': (0, 0, 1),
    'src/fallout_shared/tesobjectrefr.cpp': (0, 0, 1),
    'src/fallout_shared/tesobjectrefr_o2_variant.cpp': (0, 2, 4),
    'src/staging/blk_00c60000_o2.cpp': (0, 0, 3),
    'src/staging/blk_00c60000_od_o2_nood_variant.cpp': (0, 0, 1),
    'src/staging/blk_00c80000_o2.cpp': (1, 0, 0),
    'src/staging/blk_00ca0000_o2.cpp': (2, 0, 0),
    'src/staging/blk_00ca0000_od_o2_nood_variant.cpp': (1, 0, 0),
    'src/staging/blk_00cc0000_o2.cpp': (1, 4, 9),
    'src/staging/blk_00cc0000_od_o2_nood_variant.cpp': (1, 1, 2),
    'src/unmapped/bhkboxshape_o2_nood_variant.cpp': (0, 0, 1),
}

_RADIUS = r'\b(?:DAT_010c72bc|g_f(?:CCADB0|CCFFD0|CCE1C0)DefaultScale|g_fConvexRadiusCCD)\b'


def port_shape_info(source, path):
    if path == 'src/bshavok/bhklimitedhingeconstraint_decls.h':
        return source.replace('void bhkConvexShape_CopyCinfo();', '')
    if path not in _INPUTS:
        return source
    header = '#include "fnv_win32_shape_info.h"\n'
    if path.endswith('/bhklimitedhingeconstraint.h'):
        header = '#include "fnv_win32_shape_info.inl"\n'
        source = source.replace('reinterpret_cast<void (__thiscall*)(bhkLimitedHingeConstraint*, '
                                'bhkLimitedHingeOutput*)>(bhkConvexShape_CopyCinfo)(this, output);',
                                'FnvHavok::copyConvexInfo(this, 0, output);')
    if path.endswith('/bstreenode_o2_variant.cpp'):
        source = replace_region(source, 'struct Middle\n', 'struct LegacyLinker : NiCollisionObject\n')
    if path.endswith('/tesobjectrefr_o2_variant.cpp'):
        source = replace_region(source, 'struct InnerS\n', 'struct ArgB\n')
        source = source.replace('SetOutput(m_pkOutput);', 'FnvHavok::copyConvexInfo(this, 0, m_pkOutput);')
    source = source.replace('bhkConvexShape_CopyCinfo(self, edx, out);',
                            'FnvHavok::copyConvexInfo(self, edx, out);')
    for old, new in [('bhkShape_CopyCinfo', 'copyShapeInfo'), ('bhkConvexShape_CopyCinfo', 'copyConvexInfo')]:
        source = re.sub(r'(?m)^([ \t]+)(?:this->|Base_ca5360::|\(\((?:MyObj|ccd1_stage_t)\*\)this\)->)?'
                        + old + r'\((arInfo|&out|m0C|data)\);$', rf'\1FnvHavok::{new}(this, 0, \2);', source)
    source = source.replace('extern float DAT_010c72bc, DAT_011b0194;', 'extern float DAT_011b0194;')
    source = re.sub(r'extern (?:\"C\" )?(?:const )?float ' + _RADIUS + r'(?:\[\])?;', '', source)
    source = re.sub(_RADIUS + r'(?:\[0\])?', 'FnvHavok::defaultRadius', source)
    code = re.sub(r'//[^\n]*', '', source)
    counts = tuple(code.count('FnvHavok::' + n) for n in ('copyShapeInfo(', 'copyConvexInfo(', 'defaultRadius'))
    if counts != _INPUTS[path]:
        raise ValueError(f'Review shape calls in {path}: {counts}')
    return header + source
