"""Win32 NiCollisionSDM: share the PC's loader array and four heap table pointers."""
import re
from x86_doors import block, edit

COLLISION = 'src/gamebryo2.2/corelibs/nicollision/'
OWNER = COLLISION + 'nipick.cpp'
READER = COLLISION + 'niboundingvolume.cpp'
STAGING = 'src/staging/blk_00e80000_o2'
HEADER = '#include "fnv_win32_collision_tables.h"\n'
TABLES = (
    ('DAT_0126fa94', 'test', 'FNV_CondFn_e9c8c0'),
    ('NiBoundingVolume_ms_pfnFindFuncTable', 'find', 'FUN_00e9c950_handler'),
    ('NiBoundingVolume_ms_pfnTriTestFuncTable', 'triangleTest', 'DispatchFn_b4010'),
    ('NiBoundingVolume_ms_pfnTriFindFuncTable', 'triangleFind', 'FUN_00e9ca50_Entry'),
)

SPHERE_FIELDS = '''extern int DAT_0126fa68;
extern int DAT_0126fa6c;
extern int DAT_0126fa70;
extern int DAT_0126fa74;
extern float DAT_0126fa78;'''


def collision_tables(text, path):
    if path == COLLISION + 'nicollisiontraversals_od_variant_ob1_variant.cpp':
        return edit(text, SPHERE_FIELDS, '')
    if path == COLLISION + 'nicollisiontraversals.cpp':
        text = edit(text, SPHERE_FIELDS, '#include "fnv_win32_fast_sphere.inl"')
        text = edit(text, "// Stores f and the three components of p into globals and returns a pointer to DAT_0126fa68.",
                    "// Returns a borrowed record; each conversion overwrites the previous result.")
        return edit(text, '''    DAT_0126fa78 = fRadius;
    DAT_0126fa6c = kCenter[0];
    DAT_0126fa70 = kCenter[1];
    DAT_0126fa74 = kCenter[2];
    return &DAT_0126fa68;''', '''    int* words = FnvCollision::fastSphere.words;
    memcpy(words + 4, &fRadius, sizeof(fRadius));
    words[1] = kCenter[0];
    words[2] = kCenter[1];
    words[3] = kCenter[2];
    return words;''')
    if path == OWNER:
        text = edit(text, 'extern const char g_0126fab4_arg0[];',
                    '#include "fnv_win32_collision_tables.inl"')
        text = block(text, 'extern bool DAT_0126fa5c;', '// @fnv 0x00e98ff0', '')
        text = block(text, 'struct NiStreamUnreg\n', '// @fnv 0x00e99260', '')
        text = edit(text, 'NiStreamUnreg::UnregisterObjectLoader', 'NiStream::UnregisterObjectLoader')
        text = edit(text, 'DAT_0126fa5c', 'FnvCollision::initialized', 4)
        for index in range(6):
            text = edit(text, f'DAT_{0x126fa7c + 4 * index:08x}',
                        f'FnvCollision::tables.loaders[{index}]', 2)
        for name, field, _ in TABLES:
            text = edit(text, name, 'FnvCollision::tables.' + field, 3)
        for suffix, field in zip(('a4', 'a8', 'ac'), ('toSphereFast', 'toSphereSafe', 'toBox')):
            text = edit(text, 'DAT_0126fa' + suffix, 'FnvCollision::tables.' + field, 2)
        return text

    if path == READER:
        text = edit(text, 'extern void(__cdecl* DAT_0126fa7c)(void);\n', '')
        return HEADER + edit(text, '((e9Dispatch*)&DAT_0126fa7c)[iType]',
                             'reinterpret_cast<e9Dispatch>(FnvCollision::tables.loaders[iType])')

    if path in (STAGING + suffix + '.cpp' for suffix in (
            '', '_rtm_variant', '_noehsc_variant', '_ehsc_noehsc_variant')):
        # Only the primary unit dispatches. Its companion recipes carry
        # some of the same externs but no calls.
        for name, field, signature in TABLES:
            text = re.sub(r'(?m)^extern [^;\n]*\b' + name + r';[^\n]*\n', '', text)
            if path != STAGING + '.cpp':
                continue
            if field == 'triangleFind':
                text = edit(text, f'((volatile {signature} *){name})[index]',
                            'reinterpret_cast<FUN_00e9ca50_Entry>('
                            'static_cast<volatile FnvCollision::Callback*>('
                            'FnvCollision::tables.triangleFind)[index])')
            else:
                pattern = r' = ' + name + r'\[([^\]]+)\];'
                text, count = re.subn(pattern, rf' = reinterpret_cast<{signature}>('
                                      rf'FnvCollision::tables.{field}[\1]);', text)
                if count != (2 if field in ('test', 'find') else 1):
                    raise ValueError(f'Unexpected collision dispatch count for {name}: {count}')
        return HEADER + text
    return text
