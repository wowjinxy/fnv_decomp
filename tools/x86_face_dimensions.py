"""Restore typed FaceGen dimensions without changing unrelated folded getters."""
from x86_doors import block, edit

MANAGER = 'src/fallout_shared/facegen/bsfacegenmanager.cpp'


def dimensions(s, path):
    if path == 'src/fallout_shared/facegen/bsfacegenanimationdata.cpp':
        s = edit(s, 'bool BSFaceGenManager_GetUseProceduralEyeBlinking();', '')
        s = edit(s, 'fnv_0064b630::BSFaceGenManager_GetUseProceduralEyeBlinking()',
                 '::BSFaceGenManager_GetUseProceduralEyeBlinking()')
        s = edit(s, 'extern unsigned char DAT_011d59e0;', '')
        s = edit(s, 'unsigned char BSFaceGenManager_GetUseProceduralEyeBlinking();', '')
        return '#include "fnv_win32_eye_blink.h"\n' + edit(s, 'return DAT_011d59e0;', 'return FnvFace::eyeBlink;')
    if path == 'src/fallout_shared/tesscriptfunctions.cpp':
        s = edit(s, 'extern unsigned char DAT_011d59e0;', '')
        s = edit(s, 'DAT_011d59e0 = value;', 'FnvFace::eyeBlink = value;')
        s = edit(s, 'void xSetFaceGenFlag(unsigned char c);', '')
        return '#include "fnv_win32_eye_blink.h"\n' + edit(s, 'xSetFaceGenFlag(',
            '::BSFaceGenManager_SetUseProceduralEyeBlinking(', 2)
    if path == 'include/FaceGenMatrix.h':
        s = edit(s, '    void resize(unsigned int, bool);\n', '')
        s = edit(s, 'unsigned int NiAVObject_GetParent();',
                 'unsigned int Rows() const { return m_uiRowCount; }')
        return edit(s, 'unsigned int FUN_00441110();',
                    'unsigned int Columns() const { return m_uiColumnCount; }')
    if path == 'include/BSFaceGenManager.h':
        s = block(s, 'struct OpaqueDataBlock;', 'struct FaceGenSam\n', '''struct FUN_00aade20;
struct FaceGenCoordArr
{
    void resize(unsigned height, unsigned width);
    unsigned header[3];
    float *first, *last, *limit;
    unsigned rows, columns;
};

''')
        return block(s, 'struct FaceGenCtlVec\n', 'struct FaceGenCtls\n', '''struct FaceGenCtlVec
{
    unsigned size() const;
    FUN_00aade20* GetElementPointerChecked(unsigned);
    void** proxy;
    unsigned allocatorTags[2];
    FUN_00aade20 *first, *last, *limit;
};

''')
    if path == MANAGER:
        s = edit(s, 'extern bool DAT_011d59e0;', '')
        s = edit(s, 'DAT_011d59e0 = true;', 'FnvFace::eyeBlink = 1;')
        s = '#include "fnv_win32_eye_blink.h"\nunsigned char FnvFace::eyeBlink;\n' + s
        s = edit(s, '#include "../../../include/BSFaceGenManager.h"',
                 '#include "../../../include/BSFaceGenManager.h"\n#include "fnv_win32_face_dimensions.inl"')
        s = block(s, 'struct _elem_60\n', '// @fnv 0x006591f0', '')
        s = block(s, 'struct OpaqueDataBlock\n{\n    void* __vecDelDtor', 'namespace lc1 {', '')
        s = edit(s, 'fnv_00650ea0::OpaqueDataBlock* pctl', 'FUN_00aade20* pctl')
        s = edit(s, 'm_kCtls.ctl[i][j].std_vector_FanLinCtlS_std_allocator_FanLinCtlS_size()',
                 'm_kCtls.ctl[i][j].size()')
        s = block(s, 'pctl = reinterpret_cast<fnv_00650ea0::OpaqueDataBlock*>', '\n            }\n            else',
                  '''pctl = m_kCtls.ctl[i][j].GetElementPointerChecked(0);
                if (pctl)
                    m_kSam.coords[i][j].resize(pctl->columns, pctl->rows);''')
        for cols, count in ((50, 2), (30, 1)):
            s = edit(s, f'].resize({cols}, true);', f'].SetDimensions({cols}, 1);', count)
        s = edit(s, 'int unk00, unk04, unk08, unk0c, unk10, unk14, unk18, unk1c;\n'
                 '    unsigned int NiAVObject_GetParent();\n    unsigned int FUN_00441110();',
                 'unsigned header[6], rows, columns;\n    unsigned Rows() const { return rows; }\n'
                 '    unsigned Columns() const { return columns; }')
        counts = (4, 4)
    elif path == 'src/fallout_shared/tesnpc.cpp':
        counts = (4, 3)
    elif path == 'src/fallout_shared/tesnpc_ctx_variant.cpp':
        counts = (1, 1)
    else:
        return s
    s = edit(s, '.NiAVObject_GetParent()', '.Rows()', counts[0])
    return edit(s, '.FUN_00441110()', '.Columns()', counts[1])
