"""Win32 Havok input archives. Retain the original size-specific byte swapping."""
import re

from x64_hk_free_lists import LARGE

COMMON = 'src/havok/common/'
ARCHIVE = COMMON + 'base/system/io/iarchive/hkiarchive.cpp'
VISUALIZE = COMMON + 'visualize/'
DISPLAY = VISUALIZE + 'serialize/hkdisplayserializeistream.cpp'
VARIANT = DISPLAY[:-4] + '_ehsc_noehsc_variant.cpp'


def cut(s, start, stop):
    a = s.index(start)
    return s[:a] + s[s.index(stop, a):]


def port_archive(s, path):
    if path == 'include/hkIArchive.h':
        return '#include "fnv_win32_hk_archive.h"\n'
    if path == 'include/hkDisplaySerializeIStream.h':
        s = cut(s, '    virtual ~hkDisplay', '    void readTransform(')
        s = s.replace('    void readTransform(hkTransform& t);',
                      '    explicit hkDisplaySerializeIStream(hkStreamReader*);')
        s = s.replace(' (here 0xc)', '') + '\nstatic_assert(sizeof(hkDisplaySerializeIStream) == 16);\n'
    elif path == ARCHIVE:
        if set(re.findall(r'// @fnv 0x00([a-f0-9]{6})', s)) != {
                'dd9110', 'dd9130', 'dd90d0', 'dd90e0', 'dd9100', 'dd8fe0'}:
            raise ValueError('unexpected archive methods')
        s = '#include "fnv_win32_hk_archive.inl"\n' + s[s.index('static __forceinline void swapByte'):]
        s = s.replace('DD8FE0_Stream::', 'hkIArchive::').replace('m_pStreamWriter->Write(', 'm_streamReader->read(')
        s = s.replace('Writes itemSize*itemCount bytes to the stream writer', 'Reads itemSize*itemCount bytes')
    elif path == LARGE:
        s = cut(s, 'extern int DAT_0102e388;', '// @fnv 0x00dd8a90')
    elif path == COMMON + 'scenedata/mesh/hkxmesh.cpp':
        s = cut(s, 'struct Array_CCE530\n', '#ifdef __clang__')
    elif path == DISPLAY:
        if set(re.findall(r'// @fnv 0x00([a-f0-9]{6})', s)) != {
                'ddabe0', 'ddac60', 'ddacd0', 'dd9210', 'ddac80', 'ddac00'}:
            raise ValueError('unexpected display input methods')
        transform = s[s.index('// Reads the translation'):s.index('// Reads three 4-byte integers')]
        s = ('#define FNV_VEC4_SIMD\n#include "Vec4.h"\n#include "hkTransform.h"\n'
             '#include "hkRotation.h"\n#include "fnv_win32_hk_display_read.inl"\n' + transform)
    elif path == VARIANT:
        s = s.replace('    readTransform(t);', '    readTransform(&t);')
    elif path == VISUALIZE + 'hkcommandrouter.cpp':
        s = '#include "hkDisplaySerializeIStream.h"\n#include "hkVector4.h"\n' + s
        s = cut(s, 'struct S_00dd9660_StreamReader;', 'struct S_00dd9660_Process\n')
        s = s.replace('S_00dd9660_IArchive*', 'hkDisplaySerializeIStream*')
        s = s.replace('S_00dd9660_Vector4 v;', 'hkVector4 v;')
        s = s.replace('stream->read8u()', 'stream->readValue<hkUint8>()')
        s = s.replace('stream->read64u()', 'stream->readValue<hkUint64>()')
        s = s.replace('stream->GetStreamResult()', 'stream->isOk()')
    elif path == VISUALIZE + 'hkserverprocesshandler.cpp':
        s = '#include "hkDisplaySerializeIStream.h"\n' + s
        s = cut(s, 'struct FUN_00ddac60_Obj', 'struct FUN_00d60c10_VirtualBase')
        s = cut(s, 'struct FUN_00ddabe0 :', 'struct FUN_00dda6e0 :')
        s = s.replace('FUN_00ddacd0_shell* m_pArchive', 'hkDisplaySerializeIStream* m_pArchive')
        s = s.replace('        unsigned char ucStatus;\n', '')
        for name in ('command', 'ucStatus'):
            s = s.replace('*m_pArchive->GetStreamResult(&' + name + ')', 'm_pArchive->isOk()')
        s = s.replace('FUN_00ddabe0* m_pHeadNode', 'hkDisplaySerializeIStream* m_pHeadNode')
        s = s.replace('new FUN_00ddabe0(inStream)',
                      'new hkDisplaySerializeIStream(static_cast<hkStreamReader*>(inStream))')
    elif path == VISUALIZE + 'process/hkinspectprocess_ehsc_noehsc_variant.cpp':
        s = '#include "hkIArchive.h"\n' + cut(s, 'struct InputArchive', '// FUN_00c85750 returns')
        s = s.replace('InputArchive*', 'hkIArchive*')
        for old, scalar in (('readWide', 'Wide'), ('readWord', 'unsigned short'),
                            ('ReadTag', 'unsigned int'), ('readByte', 'unsigned char')):
            s = s.replace('inputArchive()->' + old + '()', 'inputArchive()->readValue<' + scalar + '>()')
        s = s.replace('inputArchive()->ForwardCall_00dd90d0(', 'inputArchive()->read(')
    elif path == 'src/havok/physics/utilities/visualdebugger/viewer/utilities/hkpmousepickingviewer.cpp':
        s = '#include "hkDisplaySerializeIStream.h"\n' + cut(s, 'struct Stream\n', 'struct Base2\n')
        s = s.replace('    Stream* stream;', '    hkDisplaySerializeIStream* stream;')
        s = cut(s, '    union\n    {\n        VectorStorage b1_vec;', '    switch (command)')
        s = s.replace('    Buf4 buf;', '    Buf4 buf;\n    hkVector4 position;\n    int pair[2];')
        for field in ('u.b1_vec', 'u.b0.vec'):
            s = s.replace('&' + field, '&position')
        s = s.replace('readQuadVector4(&position)', 'readQuadVector4(position)')
        s = s.replace('&u.b0.pair0, 8', 'pair, 8').replace('u.b0.pair0, u.b0.pair1', 'pair[0], pair[1]')
        for flag in ('b1', 'b2'):
            s = s.replace('stream->GetStreamResult(&buf.' + flag + ')[0]', 'stream->isOk()')
    return s
