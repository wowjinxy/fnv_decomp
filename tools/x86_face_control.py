"""Face-control matrix ownership and the AAAC10 -> AADDE0 -> AADF50 resize path."""
from x86_doors import edit
from x86_point_storage import OWNER, CONTEXT, POINTS, pinned

MODEL = 'src/fallout_shared/modelloader_ob1_variant.cpp'
HEADER = '#include "fnv_win32_face_control.h"\n'


def face_control(text, path):
    if path == MODEL:
        start = text.index('extern "C" int __cdecl memcpy_s(')
        return pinned(text, text[start:], 'eb7a61b07ad00b22406bc3adbc9db1ab68c69fa9e1923a57762d1a96aa31ca02',
                      '#include "fnv_win32_face_control.inl"\n')

    if path in (OWNER, CONTEXT):
        start = text.index('struct FaceGenMatrixStorage\n')
        end = text.index('};', text.index('struct FUN_006593e0_Class\n')) + 2
        if path == OWNER:
            end = text.index('namespace fnv_00659440 {', end)
        text = pinned(text, text[start:end], {
            OWNER: 'c70e7a07478a559e2fc6668ace140a6560e1db3fbaedb5fe0556541dcd14b5c7',
            CONTEXT: '96cd08ef614d91c75e8bd0c04d9d6a30ec7e15e4d74618b5c3556c1c390a55b0',
        }[path], '')
        text = edit(text, '    void __thiscall FUN_006593e0();\n', '')
        if path == OWNER:
            text = edit(text, '    FUN_006593e0();\n    if (flags & 1)',
                        '    reinterpret_cast<FUN_00aade20*>(this)->~FUN_00aade20();\n    if (flags & 1)')
        return HEADER + text

    if path != POINTS:
        return text

    def replace_region(text, begin, end, digest, replacement=''):
        first = text.index(begin)
        return pinned(text, text[first:text.index(end, first)], digest, replacement)

    text = replace_region(text, 'struct FUN_00aade20\n', 'struct Pad\n',
                          'a13e437f64dd1edd257f76c444d8650605b8b13cd8f7e669dd57f1419909de39')
    text = replace_region(text, 'struct FUN_00aadde0_cls\n', 'inline void Dead31()',
                          '627e11f0acb665d5eeaa0701f19b34ecb542454bed4c8edbf92d6fe7a9d72350')
    text = replace_region(text, 'struct FUN_006593e0\n', 'inline void DeadA()',
                          '080a6f6caa0bb871ce7a281de80fdca68da63bdf959bd3fad29e3d3f19c2c0d6')
    text = replace_region(text, 'struct AAStr\n', 'struct AAStream\n',
                          '2ba03769b33a5aec5683f151728d4a1bdab3b6589c9cb28bfe627a883617d9b9')
    return HEADER + edit(text, '    AAElem elems[2][2];', '    VecQ_aadf50 elems[2][2];')
