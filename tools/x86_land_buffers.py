"""Win32: 00533120/533260 share the terrain tables filled by 00533420."""
import hashlib

from x86_curve_owners import definition
from x86_doors import edit

OWNER = 'src/fallout_shared/tesland_od_variant.cpp'
CONTEXT = OWNER.replace('_variant.cpp', '_variant_ctx_variant.cpp')
STATE = '''namespace TESLandInit {
void __cdecl TESObjectLAND_InitializeStatics();
static_assert(sizeof(NiPoint2) == 8 && sizeof(NiPoint3) == 12 && sizeof(NiColorA) == 16);
static_assert(sizeof(bool) == 1 && sizeof(int) == 4);
static float yOffsets[4];           // 011C9EB4
static float xOffsets[4];           // 011C9EC4
static NiPoint3* quadrants[4];      // 011C9ED4
static unsigned short* indices;     // 011C9EE8
static NiColorA* colors;            // 011C9EEC
static NiPoint3* normals;           // 011C9EF0
static NiPoint2* texcoords;         // 011C9EF4
static unsigned char* flags;        // 011C9EF8
static bool ready;                  // 011C9EFC
static int references;              // 011C9F00
}'''


def land_buffers(text, path):
    if path == CONTEXT:
        # 00539500 is the variant's mapping, not 00533420. Only retire
        # the reviewed duplicate, which used a private LandPoint3 type.
        block = definition(text, 'namespace TESLandInit')
        if hashlib.sha256(' '.join(block.split()).encode()).hexdigest() != (
                'ce7c0ad0ac681d0de18721d6ad8f7e8bed26d3bf6af6ad0dd78145f77b27e993'):
            raise ValueError('Recheck the context variant of LAND initialization')
        return edit(text, block, '')
    if path != OWNER:
        return text

    text = edit(text, '''extern unsigned char DAT_011c9efc;
extern int DAT_011c9f00;
void __cdecl TESObjectLAND_InitializeStatics();''', STATE)
    text = edit(text, '''    if (DAT_011c9efc == 0) {
        TESObjectLAND_InitializeStatics();''', '''    if (!TESLandInit::ready) {
        TESLandInit::TESObjectLAND_InitializeStatics();''')
    text = edit(text, 'DAT_011c9f00++;', 'TESLandInit::references++;')

    start = text.index('// LandBuffer_tesland_od_variant: local type')
    end = text.index('extern LandNiPointer_tesland_od_variant g_landNiPointer;', start)
    text = text[:start] + text[end:]
    text = edit(text, '--g_landRefCount', '--TESLandInit::references')
    for i, field in enumerate(('indices', 'colors', 'normals', 'texcoords', 'flags')):
        text = edit(text, f'delete g_landBuf{i};', f'delete[] TESLandInit::{field};')
    text = edit(text, 'delete g_landBufArray[i];', 'delete[] TESLandInit::quadrants[i];')
    text = edit(text, 'g_landBuffersReady = false;', 'TESLandInit::ready = false;')

    # The normal invalidation and strip routines borrow the same arrays.
    text = edit(text, 'extern unsigned short* DAT_011c9ee8;', '', 2)
    text = edit(text, 'unsigned short* indices5 = DAT_011c9ee8;',
                'unsigned short* indices5 = TESLandInit::indices;')
    text = edit(text, 'extern NiP2* DAT_011c9ef4;', '')
    text = edit(text, 'memcpy(a, DAT_011c9ef4, 2312);',
                'memcpy(a, TESLandInit::texcoords, 2312);')

    text = edit(text, '''struct LandPoint2 {
    float x, y;
    LandPoint2();
    LandPoint2(float afX, float afY);
};''', '')
    text = edit(text, '''extern NiColorA* DAT_011c9eec;
extern NiPoint3* DAT_011c9ef0;
extern unsigned char* DAT_011c9ef8;
extern LandPoint2* DAT_011c9ef4;
extern float DAT_011c9ec4[4];
extern float DAT_011c9eb4[4];
extern NiPoint3* DAT_011c9ed4[4];
extern unsigned char DAT_011c9efc;''', '')
    text = edit(text, 'LandPoint2', 'NiPoint2', 2)  # 00533CD3 -> 00452DC0
    # 00533B5F calls 00401000, not the class-specific array allocator.
    text = edit(text, 'new NiPoint2[0x121]', '::new NiPoint2[0x121]')
    for suffix, field, count in (
            ('eb4', 'yOffsets', 2), ('ec4', 'xOffsets', 2), ('ed4', 'quadrants', 2),
            ('ee8', 'indices', 13), ('eec', 'colors', 2), ('ef0', 'normals', 2),
            ('ef4', 'texcoords', 2), ('ef8', 'flags', 2)):
        text = edit(text, 'DAT_011c9' + suffix, field, count)
    return edit(text, 'DAT_011c9efc = 1;', 'ready = true;')
