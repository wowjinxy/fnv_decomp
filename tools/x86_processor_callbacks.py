"""Win32 processor dispatch: one pair of typed callbacks for startup and geometry."""
from x86_doors import block, edit

BASE = 'src/staging/blk_00a60000_'
BASIC = BASE + 'od.cpp'
PENTIUM = BASE + 'od_o2_nood_variant.cpp'
SETTERS = BASE + 'o2.cpp'
ALTERNATE = BASE + 'o2_ehsc_noehsc_variant.cpp'
POINTS = 'src/staging/blk_004a0000_od.cpp'
COLLISION = 'src/gamebryo2.2/corelibs/nicollision/nicollisiondata.cpp'
HEADER = '#include "fnv_win32_processor.h"\n'


def processor_callbacks(text, path):
    if path in (BASIC, PENTIUM):
        # Use the project's x87 batches and legacy CPUID register sequence,
        # not the x64 helper which queries a different leaf/register.
        text = edit(text, '#include "fnv_asm_helpers.h"', '#include "fnv_win32_cpu_helpers.h"')
    if path == BASIC:
        text = block(text, 'extern unsigned char DAT_011f4a54;\nextern int DAT_011f4a50;\n\nint __cdecl NiTransformVectorsPentium',
                     '// @fnv 0x00a74da0', HEADER + '''
// The initial data image already points to A74BC0 and A74CB0.
PointTransformFn gPointTransform = NiProcessorSpecificCode_TransformPointsBasic;
VectorTransformFn gVectorTransform = NiProcessorSpecificCode_TransformVectorsBasic;
static int DAT_011f4a50;            // processor class
static unsigned char DAT_011f4a54;  // detection attempted
static int DAT_011f4a58;            // CPUID scratch

''')
        text = block(text, 'extern unsigned char DAT_011f4a54;', '// Detects the CPU feature level', '')
        text = edit(text, 'TransformFunction((int)Ni', 'TransformFunction(Ni', 4)
        text = block(text, 'struct XfRSLocal {', '// Transforms count points', '')
        text = block(text, 'struct A74CB0Matrix3 {', '// @fnv 0x00a74cb0', '')
        text = edit(text, 'NiPoint3* in, NiPoint3* out, XfRSLocal* xf',
                    'const NiPoint3* in, NiPoint3* out, const XfRSLocal* xf')
        return edit(text, '    XfRSLocal* pXf = xf;', '    const XfRSLocal* pXf = xf;')
    if path == PENTIUM:
        text = block(text, 'extern unsigned char DAT_011f4a54;', '// @fnv 0x00a74880', HEADER + '\n')
        return edit(text, 'const float* src, float* dst, const float* matrix',
                    'const NiPoint3* src, NiPoint3* dst, const A74CB0Matrix3* matrix')
    if path == SETTERS:
        text = edit(text, 'extern int DAT_011aa04c;', HEADER)
        text = edit(text, 'SetVectorTransformFunction(int param_1)', 'SetVectorTransformFunction(VectorTransformFn callback)')
        text = edit(text, 'DAT_011aa04c = param_1;', 'gVectorTransform = callback;')
        text = block(text, '// FUN_00a74d90 - installs', '// @fnv 0x00a74d90', '')
        text = edit(text, 'SetPointTransformFunction(void* callback)', 'SetPointTransformFunction(PointTransformFn callback)')
        return edit(text, 'DAT_011aa050 = callback;', 'gPointTransform = callback;')
    if path == ALTERNATE:
        return block(text, 'extern int DAT_011aa04c;', 'struct CallTarget_00a74e10', HEADER)
    if path == POINTS:
        text = edit(text, 'extern int DAT_011aa050;', HEADER)
        text = edit(text, 'int __cdecl NiProcessorSpecificCode_ms_pPointsTransform_(unsigned short a1, int a2, int a3, int a4)',
                    'void __cdecl NiProcessorSpecificCode_ms_pPointsTransform_(unsigned short count, const NiPoint3* src, '
                    'NiPoint3* dst, const XfRSLocal* xf)', 2)
        text = edit(text, 'return ((int(__cdecl*)(unsigned short, int, int, int)) * (&DAT_011aa050))(a1, a2, a3, a4);',
                    'gPointTransform(count, src, dst, xf);')
        return edit(text, 'source->FUN_0049ec60(), (int)elements, source->NiAVObject_GetWorldRotate());',
                    'reinterpret_cast<const NiPoint3*>(source->FUN_0049ec60()), elements,\n'
                    '        reinterpret_cast<const XfRSLocal*>(source->NiAVObject_GetWorldRotate()));')
    if path == COLLISION:
        text = edit(text, 'extern void(__cdecl* g_011aa050)(unsigned short, unsigned int, void*, void*);', HEADER)
        return edit(text, 'g_011aa050(value90, value20, m_pkWorldVertex, (void*)((char*)object + 0x68));',
                    'gPointTransform(value90, reinterpret_cast<const NiPoint3*>(value20),\n'
                    '                static_cast<NiPoint3*>(m_pkWorldVertex),\n'
                    '                reinterpret_cast<const XfRSLocal*>((char*)object + 0x68));')
    return text
