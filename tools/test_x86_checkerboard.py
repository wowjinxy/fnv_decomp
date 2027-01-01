"""Test Win32 fallback textures without a renderer, using native pixel storage."""
from pathlib import Path
import re
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import compile_allocator, compile_global_new, is_native_image
from test_vector_checks import release_image
from test_x86_actor_stop import method, source
from x64_sources import prepare_selected_tree
from x86_stream_reads import MAIN


def format_cases():
    # Independent of the renderer switch: test the whole PC enum plus gaps.
    enum = (ROOT / 'include/_D3DFORMAT.h').read_text(encoding='ascii')
    entries = {int(k, 0): name for name, k in
               re.findall(r'(D3DFMT_\w+)\s*=\s*(0x[0-9a-fA-F]+|\d+)', enum)
               if name not in ('D3DFMT_UNKNOWN', 'D3DFMT_FORCE_DWORD')}
    if len(entries) != 59:
        raise ValueError('Unexpected D3D9 enum for PC 00E7A9A0')
    ids = set(range(119)) | set(entries) | {-1, 0x7fffffff, 0x36545844}
    return 'static const struct { int id; const char* name; } formatCases[] = {\n' + ''.join(
        f'    {{{i}, "{entries.get(i, "UNKNOWN")}"}},\n' for i in sorted(ids)) + '};'


def operations():
    storage = source(MAIN + 'console/nipoint3_console.cpp')
    texture = source(MAIN + 'nitexture.cpp')
    settings = source('src/staging/blk_00a60000_o2.cpp')
    convert = source(MAIN + 'nidevimageconverter.cpp')
    renderer = 'src/gamebryo2.2/corelibs/niconsolerenderer/'
    dds = source(MAIN + 'niddsreader.cpp')
    bmp = source('src/staging/blk_00a80000_o2_noehsc_variant.cpp')
    blocks = source('src/staging/blk_00a80000_o2.cpp')
    codec = source(MAIN + 'nitexturecodec.cpp')
    system = source('src/gamebryo2.2/corelibs/nisystem/console/nisystem.cpp')
    nif = source(MAIN + 'ninifimagereader.cpp')
    creator = source('src/staging/blk_00a60000_o2_ehsc_noehsc_variant.cpp')
    return '\n'.join([
        format_cases(),
        storage[storage.index('#include "fnv_pixel_formats.inl"'):storage.index('// Normalizes each')],
        method(blocks, 'PixelDataExpander::PixelDataExpander()'),
        *(method(blocks, 'void PixelDataExpander::' + name + '(')
          for name in ('DecodeToOutput', 'DecodeAlphaBlock', 'DecodeBlockColors',
                       'DecodePaletteBlock', 'CopyGeneratedRows')),
        method(codec, 'NiPixelData* PixelDataExpander::ExpandPixelData('),
        method(system, 'int NiStricmp('),
        method(nif, 'char __stdcall IsNifExtension('),
        *(method(dds, 'bool ' + cls + '::CanReadFile(')
          for cls in ('NiDDSReader', 'NiBMPReader', 'ClsReader')),
        method(dds, 'inline NiImageReader::NiImageReader()'),
        method(dds, 'NiImageReader::~NiImageReader()'),
        method(dds, 'void NiImageReader::operator delete('),
        method(dds, 'NiDDSReader::NiDDSReader()'),
        method(dds, 'NiBMPReader::NiBMPReader()'),
        method(dds, 'ClsReader::ClsReader()'),
        method(dds, 'ClsReader::~ClsReader()'),
        dds[dds.index('namespace FnvReaders {'):],
        method(dds, 'static __forceinline void ReadStreamBytes('),
        method(dds, 'bool ClsReader::ReadHeader('),
        *(method(dds, 'void ClsReader::' + name + '(')
          for name in ('ByteIndices', 'Gray', 'PackedRgb', 'PaletteRgb', 'PaletteRgba', 'Bgr', 'Bgra')),
        method(blocks, 'void ClsReader::PackedIndices('),
        method(blocks, 'void ClsReader::Decode('),
        method(settings, 'unsigned int NiPixelFormat::GetMask(int eComp) const'),
        '#include "fnv_win32_component_width.h"',
        source(renderer + 'niconsolepixelformat_pc_types.h').replace('../../../../include/', ''),
        method(source(renderer + 'niconsolepixelformat.cpp'),
               'D3DFORMAT __cdecl NiD3DTextureData::ConvertPixelFormatToD3DFormat('),
        method(convert, 'static inline unsigned char FindComponentBits('),
        method(convert, 'int __fastcall IsPalettizedFormat(const NiPixelFormat* format,'),
        method(convert, 'static inline bool IsPowerOf2('),
        method(convert, 'NiDevImageConverter::PixelFormatBitLayout::PixelFormatBitLayout('),
        method(convert, 'void __cdecl Convert4BitPalettedTo24Bit('),
        method(convert, 'void __cdecl Object_ProcessEntries_00a79e20('),
        method(convert, 'void __cdecl Object_ConvertBGRPixels('),
        method(convert, 'void __cdecl NiDevImageConverter_ProcessEntries_00a7a1f0('),
        *(method(convert, 'void __cdecl ' + name + '(')
          for name in ('ExpandPalettedImage', 'NiPalette_ExpandFourBitPaletteIndices',
                       'NiDevImageConverter_ConvertPAL8To32', 'ConvertPalettizedToFormat')),
        method(convert, 'static __forceinline void DestroyImageReader('),
        method(convert, 'static __forceinline bool IsExtensionSupported('),
        method(convert, 'static __forceinline NiPixelData* ReadImageFile('),
        method(convert, 'static __forceinline bool ReadImageHeader('),
        '#include "fnv_image_reader_list.inl"',
        '#include "fnv_dds_formats.h"',
        method(source(MAIN + 'nipixelformat.cpp'), 'NiPixelFormatMasks NiPixelFormatMasks::CreateFromMasks('),
        method(dds, 'NiPixelFormat NiDDSReader::NormalizePixelFormat('),
        method(dds, 'static inline void ReadPixelBytes('),
        dds[dds.index('namespace fnv_00a8cc40 {'):dds.index('// Reads one mip level from a stream')],
        'using namespace fnv_00a8cc40;',
        method(dds, 'void __cdecl FnvDds::Read16('),
        method(source(MAIN + 'niddsreader_decl_variant.cpp'), 'void __cdecl FnvDds::Read24('),
        method(dds, 'void __cdecl FnvDds::Read32('),
        method(source('src/staging/blk_00a40000_o2.cpp'), 'void __cdecl NiStreamLoadBinary_00a575b0('),
        method(source(MAIN + 'nigpuprogramcache.cpp'), 'void __cdecl AdvancePosition(NiBinaryStream* apState,'),
        method(blocks, 'void FnvTga::ReadPalette('),
        method(dds, 'void ClsReader::ReadPixels('),
        method(dds, 'NiPixelData* ClsReader::ReadImage('),
        dds[dds.index('template <class T> inline unsigned int NiBinaryStreamLoad'):dds.index('namespace fnv_00a8cc40 {')],
        method(dds, 'NiPixelData* NiDDSReader::ReadImage('),
        *(line for line in blocks.splitlines() if line.startswith(('static inline unsigned int& StreamPosition(',
                                                                  'static inline NiBinaryStream::ReadFunction& StreamReadFunction('))),
        method(blocks, 'template<class T> inline void ReadValue('),
        method(blocks, 'bool NiBMPReader::ReadHeader('),
        method(bmp, 'inline void NiPixelData::SetPalette('),
        method(bmp, 'NiPixelData* NiBMPReader::ReadImage('),
        method(settings, 'void __cdecl ReleasePendingTable()'),
        method(settings, 'void FnvTexture::ApplyFormat('),
        method(creator, 'NiPixelData* __cdecl CreateCheckerboardTexture('),
        texture[texture.index('FnvTexture::Handler FnvTexture::handler'):texture.index('extern "C" void __cdecl FUN_00a5c0e0')],
    ])


def run():
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='checkerboard-') as tmp:
        out = Path(tmp)
        generated = out / 'generated'
        prepare_selected_tree(ROOT, generated, [], 'x86')
        allocator = compile_allocator(cl, env, out, generated)
        operators = compile_global_new(cl, env, out, generated)
        (out / 'checkerboard_bodies.inl').write_text(operations(), encoding='ascii')
        inc = generated / 'include'
        for opt in ('Od', 'O2'):
            image = out / (opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(out), '/I' + str(inc), '/Zc:sizedDealloc-', '/Gy',
                            '/FI' + str(inc / 'fnv_x64.h'), allocator, operators,
                            '/MP4', ROOT / 'tools/x64/checkerboard_smoke.cpp',
                            *(ROOT / 'tools/x64' / (name + '.cpp') for name in (
                                'fnv_native_nistream', 'fnv_native_nistream_load', 'fnv_native_nistream_strings')),
                            '/Fe:' + str(image),
                            '/link', '/OPT:REF', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=tmp, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise RuntimeError('Expected a Win32 checkerboard test')
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: NIF pixel roundtrip, header and ownership, BMP/DDS/TGA decode and reuse, indexed BMP/TGA, palettes, RGB(A) conversion, DXT1/3/5, packed pixels, checkerboard, dispatch and release passed')


if __name__ == '__main__':
    run()
