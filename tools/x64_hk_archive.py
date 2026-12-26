"""Win32 Havok input archives. Retain the original size-specific byte swapping."""
import re

from x64_hk_free_lists import LARGE

COMMON = 'src/havok/common/'
ARCHIVE = COMMON + 'base/system/io/iarchive/hkiarchive.cpp'
MEMORY_READER = COMMON + 'base/system/io/reader/memory/hkmemorystreamreader.cpp'
STAGED_IO = 'src/staging/blk_00dc0000_o2.cpp'
ISTREAM = COMMON + 'base/system/io/istream/hkistream.cpp'
SERIALIZE = COMMON + 'serialize/util/hkserializeutil.cpp'
HEAP_LOAD = 'src/staging/blk_00d40000_o2.cpp'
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
    elif path == MEMORY_READER:
        if set(re.findall(r'// @fnv 0x00([a-f0-9]{6})', s)) != {
                'e059a0', 'e059c0', 'e059d0', 'e059e0', 'e05a00', 'e05a10',
                'e05a70', 'e05a80', 'e05af0', 'e05b40', 'e05bb0'}:
            raise ValueError('unexpected memory reader methods')
        return '#include "fnv_win32_hk_memory_reader.inl"\n'
    elif path == ISTREAM:
        if re.findall(r'// @fnv 0x(\w+)', s) != ['00dcca30']:
            raise ValueError('unexpected input stream methods')
        return '#include "fnv_win32_hk_istream.inl"\n'
    elif path == STAGED_IO:
        s = cut(s, 'namespace fnv_00dd9160 {', 'namespace fnv_00ddc160 {')
        s = cut(s, 'struct FUN_00dcc180_Interface', 'struct Target\n')
        s = cut(s, 'struct FUN_00dcc670_Manager', 'namespace fnv_00dcc6f0 {')
        s = cut(s, 'void __cdecl FUN_00c90510();\n\nstruct FUN_00dcc130_Class', 'struct S_00dcc740_Cls')
    elif path == SERIALIZE:
        s = '#include "fnv_win32_hk_istream.h"\n' + s
        s = cut(s, 'extern int DAT_0102e388;\nextern int DAT_010d7540;', 'struct FUN_00dbc670_storage')
        s = cut(s, 'extern void* hkSerializeUtil_load(void* streamIn', '// @fnv 0x00d48ec0')
        s = s.replace('// @fnv 0x00d48ec0', '''struct S00d48d30_Stream;
struct S00d48d30_Result;
int __cdecl hkSerializeUtil_load(S00d48d30_Stream*, S00d48d30_Result*, int) throw();

// @fnv 0x00d48ec0''')
        s = s.replace('int __cdecl hkSerializeUtil_load(void* streamIn, int errorOut, int classReg);', '')
        s = cut(s, 'struct Object180\n', '// @fnv 0x00d48f00')
        s = cut(s, '    CtorBox obj;', '\n}\n')
        s = s.replace('void* __cdecl hkSerializeUtil_load_00d48ec0(void* filename, int resultOut, int classReg)\n{',
                      '''void* __cdecl hkSerializeUtil_load_00d48ec0(void* filename, int resultOut, int classReg)
{
    hkIstream input(static_cast<const char*>(filename));
    return reinterpret_cast<void*>(::hkSerializeUtil_load(reinterpret_cast<S00d48d30_Stream*>(input.m_reader),
        reinterpret_cast<S00d48d30_Result*>(resultOut), classReg));''')
        s = cut(s, '    Object180 wrapper;', '\n}\n')
        s = s.replace('        return hkNativePackfileUtils_load(buf, buflen, 0);',
                      '''        return hkNativePackfileUtils_load(buf, buflen, 0);
    hkIstream input(buf, buflen);
    return ::hkSerializeUtil_load(reinterpret_cast<S00d48d30_Stream*>(input.m_reader),
        reinterpret_cast<S00d48d30_Result*>(resultOut), classReg);''')
        s = s.replace('streamIn->IsStreamValid().m_cBooleanValue', 'reinterpret_cast<hkStreamReader*>(streamIn)->isOk()')
    elif path == HEAP_LOAD:
        s = '#include "fnv_win32_hk_istream.h"\n' + s
        s = cut(s, 'struct KeyTemp\n', 'void* __cdecl hkSerializeUtil_loadOnHeap(')
        s = cut(s, '// Initialises a KeyTemp', '// @fnv 0x00d491f0')
        s = cut(s, '    KeyTemp keyTemp;', '    void* result = hkSerializeUtil_loadOnHeap(p,')
        s = s.replace('    void* result = hkSerializeUtil_loadOnHeap(p,', '''    hkIstream input(buf, reinterpret_cast<int>(buflen));
    void* result = hkSerializeUtil_loadOnHeap(input.m_reader,''').replace('    keyTemp.Dispose();\n', '')
        s = cut(s, 'class FUN_00dcc160_cls\n', '// @fnv 0x00d491b0')
        s = cut(s, '    FUN_00dcc160_cls kData;', '    void* pvResult = hkSerializeUtil_loadOnHeap(pvData,')
        s = s.replace('    void* pvResult = hkSerializeUtil_loadOnHeap(pvData,', '''    hkIstream input(static_cast<const char*>(filename));
    void* pvResult = hkSerializeUtil_loadOnHeap(input.m_reader,''').replace('    kData.SetVirtualTable_00dcc160();\n', '')
        s = s.replace('reinterpret_cast<Hk48fc0_Stream*>(streamIn)->IsStreamValid()', 'static_cast<hkStreamReader*>(streamIn)->isOk()')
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
