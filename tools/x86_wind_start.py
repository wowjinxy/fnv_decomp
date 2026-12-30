"""Win32: distinct scene-particle and physics wind outputs."""
from x86_doors import block, edit


def wind_start(s, path):
    if path == 'src/fallout_shared/tes.cpp':
        # 00453599/004535A7 read the same Sky. The second getter at
        # 00453700 is also used for unrelated objects with a float at +D0.
        s = edit(s, 'struct Animation;\n', '')
        s = edit(s, '''// pdb: class Animation, size 0x13c (here 0x1), 33 members
struct Animation
{
    float FUN_00453700();
};
''', '''static_assert(offsetof(Sky, fWindSpeed) == 0xCC);
static_assert(offsetof(Sky, fWindAngle) == 0xD0);
''')
        return edit(s, '((Animation*)pWeatherSky)->FUN_00453700()', 'pWeatherSky->fWindAngle')
    if path == 'src/staging/blk_00c60000_o2.cpp':
        # 00C74550 and listener update 00C74570 share all three values.
        return edit(s, 'extern float DAT_011b02dc;\nextern float DAT_01267c14;\nextern float DAT_01267c18;',
                    '''float DAT_011b02dc = 250.0f;
float DAT_01267c14 = 0.0f;
float DAT_01267c18 = 0.0f;''')
    if path != 'src/staging/blk_00c40000_od.cpp':
        return s
    s = block(s, 'extern double DAT_01017a40;\n\nstruct FNVPad18', 'class C46D60Stream {', '''#include "NiMatrix3.h"
#include <cstddef>

// 00FBBB80 copies 011F426C (NiPoint3::ZERO) into this vector.
static NiPoint3 windVelocity = NiPoint3::ZERO;
static_assert(sizeof(NiMatrix3) == 0x24 && sizeof(NiPoint3) == 0xC);
NiPoint3* NiPoint3_TransformByMatrix3(NiPoint3*, const NiPoint3&, const float*);

// @fnv 0x00c468c0
void __cdecl BSWindModifier_SetWind(float speed, float angle)
{
    NiPoint3 direction, result;
    direction.x = 0.0f;
    direction.y = static_cast<float>(static_cast<double>(speed) * 100.0);
    direction.z = 0.0f;
    NiMatrix3 rotation;
    rotation.MakeZRotation(angle);
    windVelocity = *NiPoint3_TransformByMatrix3(&result, direction, &rotation.m_pEntry[0][0]);
}

''')
    s = block(s, 'struct P465 {', 'struct R465 {', '')
    s = edit(s, '    P465 point;', '    NiPoint3 point;')
    s = block(s, 'struct H465 {', 'struct C465 {', '')
    return block(s, '// For each of arg->unk50 entries at arg->unk70', '\n}\n', '''static_assert(offsetof(R465, time) == 0x14 && sizeof(R465) == 0x1C);
static_assert(offsetof(A465, unk50) == 0x50 && offsetof(A465, unk70) == 0x70);
static_assert(offsetof(C465, unk18) == 0x18);

// @fnv 0x00c465e0
void C465::BSWindModifier_Update(float afTime, A465* apData)
{
    const unsigned count = apData->unk50;
    if (!count)
        return;
    auto* particle = apData->unk70;
    for (unsigned i = 0; i < count; ++i, ++particle)
        particle->point += windVelocity * ((afTime - particle->time) * unk18);''')
