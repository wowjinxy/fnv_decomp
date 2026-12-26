"""Route the 39 verified Win32 004B4DB0 calls to one four-lane assignment."""

import re

from x64_startup_tasks import replace_region


_CALLS = {
    'src/bshavok/bhklimitedhingeconstraint.h': 2,
    'src/fallout/ai/playercharacter.cpp': 1,
    'src/fallout/ai/playercharacter_o2_variant_od_oy_noo2_variant.cpp': 3,
    'src/fallout_shared/globalfunc_o2_variant.cpp': 2,
    'src/fallout_shared/speedtree/bstreenode_o2_nood_variant.cpp': 6,
    'src/fallout_shared/speedtree/bstreenode_o2_variant_od_oy_noo2_variant.cpp': 2,
    'src/fallout_shared/tesobjectrefr_o2_variant.cpp': 1,
    'src/fallout_shared/tesobjectrefr_o2_variant_od_oy_noo2_variant.cpp': 1,
    'src/staging/blk_00c80000_od_o2_nood_variant.cpp': 7,
    'src/staging/blk_00ca0000_o2.cpp': 1,
    'src/staging/blk_00cc0000_o2.cpp': 11,
    'src/staging/blk_00cc0000_od_o2_nood_variant.cpp': 2,
}
_HEADER = '#include "fnv_win32_havok_assign.h"\n'
_ZERO = '#include "fnv_win32_havok_zero.h"\n'


def port_havok_assign(source, path):
    if path == 'src/fallout_shared/globalfunc_o2_variant_od_oy_noo2_variant.cpp':
        # Single-function unit. Replace its private SIMD classes with the
        # same inline implementation the modular BSHavok build can use.
        if source.count('// @fnv ') != 1 or '// @fnv 0x004b4db0' not in source:
            raise ValueError('Review 004B4DB0 unit contents')
        return _HEADER
    if path not in _CALLS:
        return source
    if path.endswith('/bstreenode_o2_nood_variant.cpp'):
        source = _ZERO + source.replace('extern float DAT_01267e30[];', '')
        for field, last, src in [('10', '1c', '20'), ('20', '2c', '30')]:
            old = f'out.unk{field}.SetQuaternionComponentsFromVector(this && unk08 ? unk08->unk{src} : DAT_01267e30);'
            if source.count(old) != 1:
                raise ValueError('Review capsule shape output')
            source = source.replace(old, f'''static_assert(offsetof(Output, unk{field}) == 0x{field} && offsetof(Output, unk{last}) == 0x{last});
    FnvHavok::assignVector(reinterpret_cast<unsigned char*>(&out) + 0x{field}, nullptr,
                           this && unk08 ? unk08->unk{src} : DAT_01267e30.m128_f32);''')
    if path.endswith('/tesobjectrefr_o2_variant.cpp'):
        source = _ZERO + source.replace('extern char DAT_01267e30;', '')
        source = replace_region(source, 'struct Sub_ca0090\n', 'struct FUN_00ca0090_cls\n')
        source = source.replace('reinterpret_cast<Sub_ca0090*>((char*)raw + adj + 0x10)->SetQuaternionComponentsFromVector(q);',
                                'FnvHavok::assignVector(raw + adj + 0x10, nullptr, q);')
    if path.endswith('/blk_00cc0000_od_o2_nood_variant.cpp'):
        source = replace_region(source, 'struct VectorListCC3\n', 'struct PropertiesCC3\n',
                                'struct VectorListCC3 { float lanes[4]; };\n')
        source = source.replace('VectorListCC3 m_kVectors;\n    int unk14, unk18, unk1C, unk20,',
                                'VectorListCC3 m_kVectors;\n    int unk20,')
        source = source.replace('class WorldObjectCC3\n', '''static_assert(offsetof(PropertiesCC3, m_kVectors) == 0x10 &&
              offsetof(PropertiesCC3, m_f30) == 0x30 && offsetof(PropertiesCC3, m_f34) == 0x34);
class WorldObjectCC3
''')
    for receiver, arg, method in [('kTransform.m_kTranslation', 'kIntersectionOffset', 'Assign'),
                                  ('apArg->m_20', '&m_80', 'Attach')]:
        source = source.replace(f'{receiver}.{method}({arg});',
                                f'{receiver}.SetQuaternionComponentsFromVector({arg});')
    # Only reference arguments need address-of. Preserve raw pointer
    # destinations (notably the byte-offset constraint output records).
    def assign(match):
        obj, op, arg = match.groups()
        if op == '.':
            obj = '&' + obj
        if arg in ('kIntersectionOffset', 'v', 'v0', 'v1'):
            arg = '&' + arg
        return f'FnvHavok::assignVector({obj}, nullptr, {arg});'

    source = re.sub(r'(?m)^    +(\S.*?)(\.|->)SetQuaternionComponentsFromVector\((.*)\);$',
                    lambda m: m[0][:len(m[0]) - len(m[0].lstrip())] + assign(m), source)
    if source.count('FnvHavok::assignVector(') != _CALLS[path]:
        raise ValueError('Review vector assignment calls in ' + path)
    return _HEADER + source
