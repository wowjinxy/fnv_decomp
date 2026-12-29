"""Win32 scene basis data and the actual 004A0C10 point normalization calls."""
from x86_doors import block, edit
from x86_particle_loaders import PARTICLE

CORE = 'src/gamebryo2.2/corelibs/'
AIR = PARTICLE + 'nipsysairfieldmodifier.cpp'
GRAVITY = PARTICLE + 'nipsysgravityfieldmodifier.cpp'
SPHERE = PARTICLE + 'nipsyssphericalcollider.cpp'
PLANE = PARTICLE + 'nipsysplanarcollider.cpp'
STAGING = 'src/staging/blk_00c20000_o2.cpp'


def remove_axis(text, count=1):
    return edit(text, 'extern int DAT_011a946c;\nextern int DAT_011a9470;\nextern int DAT_011a9474;\n', '', count)


def scene_basis(text, path):
    if path in ('src/bscore/bssimplelist.cpp', STAGING):
        text = edit(text, 'extern float _DAT_01015f5c;', '#include <float.h>')
        text = edit(text, '_DAT_01015f5c', '(-FLT_MAX)', 2)
        if path != STAGING:
            return text

    if path == AIR:
        text = block(text, 'extern float DAT_011f426c;', '// Copies three ints from param', '')
        text = block(text, 'void AirTmp::NiPSysAirFieldModifier_SetDirection(void* kDirection)', '\n}', '''void AirTmp::NiPSysAirFieldModifier_SetDirection(void* kDirection)
{
    char* fields = reinterpret_cast<char*>(this);
    memcpy(fields + 0x40, kDirection, sizeof(NiPoint3));
    NiPoint3 unit;
    memcpy(&unit, kDirection, sizeof(unit));
    unit.Unitize();
    if (unit.x == 0.0f && unit.y == 0.0f && unit.z == 0.0f)
        unit = FnvBasis::UnitX();
    memcpy(fields + 0x4c, &unit, sizeof(unit));''')
    elif path == GRAVITY:
        text = block(text, 'extern "C" float DAT_011a9478;', 'extern "C" int DAT_010bf2ac;', '')
        text = edit(text, 'void __fastcall ConstructFieldModifierBase(NiPSysFieldModifier*);',
                    '''NiPSysFieldModifier* __fastcall ConstructFieldModifier(NiPSysFieldModifier*);
static_assert(offsetof(NiPSysGravityFieldModifier, originalDirection) == 0x30);
static_assert(offsetof(NiPSysGravityFieldModifier, normalizedDirection) == 0x3c);''')
        text = edit(text, 'ConstructFieldModifierBase(reinterpret_cast<NiPSysFieldModifier*>(this));',
                    'ConstructFieldModifier(this);')
        text = edit(text, '    NiPoint3 direction;\n    direction.x = -DAT_011a9478;\n'
                    '    direction.y = -DAT_011a947c;\n    direction.z = -DAT_011a9480;',
                    '''    NiPoint3 direction = FnvBasis::UnitY();
    direction.x = -direction.x;
    direction.y = -direction.y;
    direction.z = -direction.z;''')
        text = edit(text, 'normalizedDirection.ComputeMagnitude();', 'normalizedDirection.Unitize();', 2)
        text = edit(text, 'b->Unitize_004a0c10();', 'b->Unitize();')
    elif path == PLANE:
        for addr, axis in (('011a946c', 'X'), ('011a9478', 'Y')):
            text = edit(text, f'extern float DAT_{addr};\n', '')
            text = edit(text, f'*reinterpret_cast<NiPoint3*>(&DAT_{addr})', f'FnvBasis::Unit{axis}()', 2)
        text = block(text, 'struct Mat36\n{', 'extern int DAT_010beb0c;', '')
        text = edit(text, 'extern NiPoint3 _NiPoint3_ZERO;\nextern Mat36 DAT_011a9448;', '')
        text = edit(text, '_NiPoint3_ZERO', '::NiPoint3::ZERO', 2)
        text = edit(text, '*(Mat36*)((char*)this_ptr + 0x74) = DAT_011a9448;',
                    'memcpy(static_cast<char*>(this_ptr) + 0x74, FnvBasis::Identity, sizeof(NiMatrix3));')
    elif path == SPHERE:
        text = edit(text, 'extern const ColliderMatrix DAT_011a9448;', '')
        text = edit(text, 'rotation = DAT_011a9448;', 'FnvBasis::Copy(rotation, FnvBasis::Identity);')
        text = edit(text, 'extern const ColliderMatrix DAT_011f4248;', '')
        text = edit(text, '    reinterpret_cast<ColliderMatrix&>(p->cachedNode.m_Rotate.m_pEntry[0][0]) = '
                    'reinterpret_cast<ColliderMatrix&>(p->cachedOwner.m_Rotate.m_pEntry[0][0]) =\n        DAT_011f4248;',
                    '    FnvBasis::Copy(p->cachedOwner.m_Rotate, FnvBasis::ZeroMatrix);\n'
                    '    p->cachedNode.m_Rotate = p->cachedOwner.m_Rotate;')
        text = edit(text, 'reinterpret_cast<NiPoint3&>(normal).Unitize_004a0c10();',
                    'reinterpret_cast<NiPoint3&>(normal).Unitize();', 2)
    elif path == PARTICLE + 'niparticlesystem.cpp':
        text = block(text, 'extern "C" int DAT_011f426c;', 'struct ParticleWorldDataBase', '')
        text = block(text, '        *(int*)&m_kWorld.m_Translate.x = DAT_011f426c;', '\n    }',
                     '        m_kWorld.m_Translate = NiPoint3::ZERO;\n'
                     '        FnvBasis::Copy(m_kWorld.m_Rotate, FnvBasis::Identity);')
    elif path == CORE + 'nimain/nitextureeffect.cpp':
        text = edit(text, 'extern float DAT_011a9448[32];', '')
        text = edit(text, 'extern float DAT_011a946c;', '')
        for n in (1, 2):
            text = edit(text, f'm_mat{n} = *(NiMatrix3*)&DAT_011a9448[0];',
                        f'FnvBasis::Copy(m_mat{n}, FnvBasis::Identity);')
            text = edit(text, f'm_sub{n}.Initialize(&DAT_011a946c, 0.0f);',
                        f'static_cast<NiPlane&>(m_sub{n}) = NiPlane(FnvBasis::UnitX(), 0.0f);')
    elif path == CORE + 'nicollision/nicollisiontraversals.cpp':
        text = edit(text, 'extern char DAT_011f4248;', '')
        text = edit(text, 'memcpy(mat, &DAT_011f4248, 36);',
                    'memcpy(mat, FnvBasis::ZeroMatrix, sizeof(NiMatrix3));')
        for addr, expr in (('011a9490', 'FnvBasis::Point(FnvBasis::Ones)'), ('011f426c', '::NiPoint3::ZERO'),
                           ('011a946c', 'FnvBasis::UnitX()'), ('011a9478', 'FnvBasis::UnitY()'),
                           ('011a9484', 'FnvBasis::UnitZ()')):
            text = edit(text, f'extern int DAT_{addr};\n', '')
            text = edit(text, f'*(NiPoint3*)&DAT_{addr}', expr)
    elif path == PARTICLE + 'nipsysbombmodifier.cpp':
        text = remove_axis(text)
        text = edit(text, '*(int*)&clone->m_kBombAxis.x = DAT_011a946c;\n'
                    '        *(int*)&clone->m_kBombAxis.y = DAT_011a9470;\n'
                    '        *(int*)&clone->m_kBombAxis.z = DAT_011a9474;', 'clone->m_kBombAxis = FnvBasis::UnitX();')
    elif path == 'src/nipsysrotationmodifier.cpp':
        text = remove_axis(text)
        for obj, pad in (('pModifier->', '        '), ('', '    ')):
            text = edit(text, ('\n' + pad).join(
                f'*reinterpret_cast<int*>(&{obj}m_kInitialAxis.{axis}) = DAT_{addr};'
                for axis, addr in zip('xyz', ('011a946c', '011a9470', '011a9474'))),
                f'{obj}m_kInitialAxis = FnvBasis::UnitX();')
    elif path == STAGING:
        text = remove_axis(text, 2)
        text = edit(text, '\n        '.join(
            f'*reinterpret_cast<int*>(reinterpret_cast<char*>(p) + {offset}) = DAT_{addr};'
            for offset, addr in zip(('0x1c', '0x20', '0x24'), ('011a946c', '011a9470', '011a9474'))),
            'memcpy(reinterpret_cast<char*>(p) + 0x1c, FnvBasis::Identity[0], sizeof(NiPoint3));')
        text = edit(text, '    m_1c = DAT_011a946c;\n    m_20 = DAT_011a9470;\n    m_24 = DAT_011a9474;',
                    '    static_assert(offsetof(FUN_00c22a80_cls, m_1c) == 0x1c);\n'
                    '    memcpy(reinterpret_cast<char*>(this) + 0x1c, FnvBasis::Identity[0], sizeof(NiPoint3));')
    else:
        return text
    return '#include "fnv_win32_scene_basis.h"\n' + text
