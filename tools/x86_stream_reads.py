"""Win32 Gamebryo stream readers shared by the image and GPU cache code."""
import re

from x86_doors import block, edit
from x86_pixel_formats import pixel_formats

CORE = 'src/gamebryo2.2/corelibs/'
MAIN = CORE + 'nimain/'
READS = '#include "fnv_ni_stream_reads.h"\n'
ORIGIN = '#include "fnv_file_origin.h"\n'
CHECKER = '#include "fnv_checkerboard.h"\n'


def checkerboard(text, path):
    if path == MAIN + 'nitexture.cpp':
        text = block(text, '// Lazy-initialised dispatch', '    unsigned int mode = 1;', '''
// The PC initializes 011A9600 to 00A62690 and reinstalls it on a null slot.
FnvTexture::Handler FnvTexture::handler = FnvTexture::DefaultTexture;

// @fnv 0x00a62a10
NiPixelData* __cdecl FnvTexture::Dispatch(void* source, unsigned type, int)
{
    if (!(type & 0x80000000u))
        return nullptr;
    if (!handler)
        handler = DefaultTexture;
    return handler(source, type);
}

// @fnv 0x00a62690
NiPixelData* __cdecl FnvTexture::DefaultTexture(void*, unsigned type)
{
    unsigned index = type & 0x7fffffffu;
    if (index >= 10)
        return nullptr;
''')
        text = edit(text, 'if (!DAT_011f4514[index].value)', 'if (!Cached(index))')
        text = edit(text, 'case (int)0x8000000', 'case 0x8000000', 8)
        text = edit(text, 'TextureColor', 'CheckerColor', 19)
        text = edit(text, 'DAT_011f4514[index].FUN_00a5f860(CreateCheckerboardTexture(&firstColor, &secondColor, DAT_011f4600, mode));',
                    'Store(index, CreateCheckerboardTexture(firstColor, secondColor, activeFormat, mode));')
        return CHECKER + edit(text, 'return DAT_011f4514[index].value;', 'return Cached(index);')
    if path in (CORE + 'niconsolerenderer/niconsolepersistentsrctexturerendererdata.cpp',
                'src/staging/blk_00e80000_o2.cpp'):
        # 00E68EF0 and 00E8ABF0 use private views of the borrowed result.
        if path.startswith(CORE):
            view = 'FnvResource'
            decl = 'FnvResource* __cdecl DispatchIfHighBitSet(FnvSource*, unsigned, int);'
        else:
            view = 'TextureSurface'
            decl = 'extern TextureSurface* __cdecl DispatchIfHighBitSet(TextureInput*, unsigned int, int);'
        text = edit(text, decl, '')
        text, count = re.subn(r'DispatchIfHighBitSet\(((?:input|source), 0x8000000[4-9], 1)\)',
                              rf'reinterpret_cast<{view}*>(FnvTexture::Dispatch(\1))', text)
        if count != 9 or 'DispatchIfHighBitSet' in text:
            raise ValueError('Check default pixel data dispatch')
        return CHECKER + text
    if path == MAIN + 'console/nipoint3_console.cpp':
        text = block(text, '// Compiler-emitted startup initializer:', '// Normalizes each',
                     '#include "fnv_pixel_formats.inl"\n#include "fnv_checkerboard_storage.inl"\n\n')
        return ('#define FNV64_NIPOINTER_INLINE_BODIES\n#include "NiPointer.h"\n'
                '#undef FNV64_NIPOINTER_INLINE_BODIES\n' + text)
    if path == MAIN + 'nimainsdm.cpp':
        text = edit(text, 'void __cdecl FUN_00a62110();', '')
        return CHECKER + edit(text, 'FUN_00a62110();', 'FnvTexture::InitializeFormat();')
    if path == 'src/staging/blk_00a60000_o2.cpp':
        return CHECKER + block(text, '// ReleasePendingTable - release', 'struct FUN_00a66960_cls', '''
// @fnv 0x00a62280
void __cdecl ReleasePendingTable()
{
    for (unsigned i = 0; i != 10; ++i)
        FnvTexture::Store(i, nullptr);
}

// @fnv 0x00a622d0
void FnvTexture::ApplyFormat(const NiPixelFormat& format)
{
    activeFormat = format;
    ReleasePendingTable();
}

''')
    if path == 'src/staging/blk_00a60000_o2_ehsc_noehsc_variant.cpp':
        text = block(text, '// ReleasePendingTable - release', 'extern MemoryManager _g_memory', '')
        return CHECKER + block(text, 'struct CheckerColor\n', '// Creates a 32x32 NiPixelData', '')
    if path == CORE + 'niconsolerenderer/niconsolerenderer.cpp':
        text = edit(text, 'struct FmtObj { int unk00; int unk04; int unk08; int unk0c; int unk10; };', '')
        text = edit(text, 'void ApplySettings(FmtObj*);', '')
        text = edit(text, 'FmtObj* m_apk', 'NiPixelFormat* m_apk', 2)
        text = edit(text, '*(const NiPixelFormat*)m_apkFormat[i]', '*m_apkFormat[i]')
        text = edit(text, 'ApplySettings(m_apkFormat[0]);', 'FnvTexture::ApplyFormat(*m_apkFormat[0]);')
        return CHECKER + edit(text, 'm_apkFormat[0]->unk10;', 'm_apkFormat[0]->m_uiExtraData;')
    return text


def archive_transfers(text):
    text = edit(text, 'extern int DAT_010a2480;\n', '', 2)
    text = edit(text, 'extern int DAT_010a2484;\n', '', 2)
    text = edit(text, 'DAT_010a2480', 'FnvFileOrigin::Begin', 2)
    text = edit(text, 'DAT_010a2484', 'FnvFileOrigin::Current', 2)
    text = block(text, '// 0x00afb7a0: the three low-level NiFile calls', '    int GetCurrentPos()',
                 '''static_assert(offsetof(NiFile, m_uiFilePos) == 0x1c && offsetof(NiFile, m_pBuffer) == 0x20);
static_assert(offsetof(NiFile, m_pFile) == 0x24 && offsetof(BSFile, m_uiBufferSize) == 0x150);
struct ArchiveRead : Archive
{
''')
    # The two directory seeks remain virtual. AFB9B8 explicitly calls
    # NiFile::Seek after clearing the archive's read size and position.
    view = 'reinterpret_cast<ArchiveRead*>(GetArchive())->'
    text = edit(text, view + 'NiFile_Seek(end, FnvFileOrigin::Current);',
                'GetArchive()->NiFile::Seek(end, FnvFileOrigin::Current);')
    text = edit(text, view + 'NiFile_GetBuffer()', 'GetArchive()->m_pBuffer', 3)
    text = edit(text, view + 'FUN_00aa1570(', 'GetArchive()->NiFile::FileRead(', 2)
    return ORIGIN + edit(text, '    FUN_00ec44d0(dest, source, size);',
                         '    ::memmove(dest, source, size);')


def tga_palette(text):
    # 00A8E120 calls 00A8DA50 on the same reader. Keep the conversion
    # loops in their original unit; pass the real fields, not a second
    # object layout padded out to resemble the reader.
    text = block(text, 'struct S_00a8d8b0;\n', '    if (outputCapacity < pixelCount)', READS + '''
#include "fnv_native_allocator.h"
#include "fnv_tga_palette.h"
// @fnv 0x00a8da50
void FnvTga::ReadPalette(NiBinaryStream* stream, unsigned short pixelCount,
                         unsigned char bitsPerPixel, unsigned& inputCapacity,
                         unsigned char*& inputBuffer, unsigned& outputCapacity,
                         unsigned char*& outputBuffer)
{
''')
    # 00AA3E40/00AA4060, not the Gamebryo allocator for input storage.
    # The count is a 16-bit field, so multiplying it by four fits.
    text = edit(text, 'outputBuffer = new PixelRow4[outputCapacity];',
                'outputBuffer = static_cast<unsigned char*>(g_memoryManager.Game_DoHeapAlloc(outputCapacity * 4));')
    return edit(text, 'NiFree(inputBuffer);', '_NiFree_00aa10f0(inputBuffer);')


def tga_reader(text):
    text = edit(text, 'struct ClsReader : NiImageReader', '''#include "fnv_tga_palette.h"
struct ClsReader : NiImageReader''')
    text = edit(text, '    int d168;\n    int d16c;', '''    unsigned paletteCapacity;
    unsigned char* palette;''')
    text = edit(text, 'w106, d16c);', 'w106, reinterpret_cast<int>(palette));')
    text = edit(text, 'm_pRayCursor', 'inputCapacity', 5)
    # 0109F4B0 slots 2 and 3 are ReadImage and ReadHeader. The constructor
    # at 00A8D750 also zeros five trailing bytes beyond the row decoder.
    text = edit(text, '    int d174;\n', '    int d174;\n    unsigned char b178, b179, b17a, b17b, b17c;\n')
    text = edit(text, '    unsigned char b178, b179, b17a, b17b;\n',
                '    unsigned char b178, b179, b17a, b17b, b17c;\n')
    return edit(text, '// Reads pixel data from the stream into an image,', '''static_assert(offsetof(ClsReader, w106) == 0x106 && offsetof(ClsReader, b108) == 0x108);
static_assert(offsetof(ClsReader, inputCapacity) == 0x160 && offsetof(ClsReader, m_buffer) == 0x164);
static_assert(offsetof(ClsReader, paletteCapacity) == 0x168 && offsetof(ClsReader, palette) == 0x16c);
static_assert(offsetof(ClsReader, m_fn170) == 0x170 && offsetof(ClsReader, b17c) == 0x17c);
static_assert(sizeof(ClsReader) == sizeof(FUN_00a8d750) && sizeof(ClsReader) == 0x180);
static_assert(offsetof(NiImageReader, m_kReadCriticalSection) == 0x80);

void ClsReader::ReadPixels(NiBinaryStream* stream)
{
    FnvTga::ReadPalette(stream, w106, b108, inputCapacity, m_buffer, paletteCapacity, palette);
}

// Reads pixel data from the stream into an image,''')


def reader_locks(text, bitmap=False):
    slots = [('05c', 'Enter', 1 if bitmap else 4), ('100', 'Leave', 4 if bitmap else 11)]
    if bitmap:
        text = edit(text, '// @fnv 0x00a8e4b0',
                    'static_assert(offsetof(BitmapReader, unk080) == 0x80);\n// @fnv 0x00a8e4b0')
    else:
        slots += [('054', 'Initialize', 1), ('058', 'Delete', 1)]
        text = edit(text, '__declspec(dllimport) void __stdcall DeleteCriticalSection(void*);\n', '')
        text = edit(text, 'DeleteCriticalSection((char*)this + 0x80);',
                    '::DeleteCriticalSection(reinterpret_cast<FnvImageLock*>(m_kReadCriticalSection));')
        text = edit(text, 'extern MemoryManager DAT_011f6238;', 'extern MemoryManager g_memoryManager;')
        text = edit(text, 'DAT_011f6238.Deallocate(', 'g_memoryManager.Deallocate(', 2)
    for suffix, name, calls in slots:
        symbol = 'DAT_00fdf' + suffix
        space = ' ' if bitmap else ''
        text = edit(text, f'extern void{space}(__stdcall* {symbol})(void*);\n', '',
                    1 if bitmap or calls == 1 else 4)
        text, count = re.subn(symbol + r'\(([^()\n]+)\);',
                              rf'::{name}CriticalSection(reinterpret_cast<FnvImageLock*>(\1));', text)
        if count != calls or symbol in text:
            raise ValueError(f'Unexpected {name}CriticalSection calls in image reader')
    return '#include "fnv_image_reader_lock.h"\n' + text


def port_stream_reads(text, path):
    text = pixel_formats(text, path)
    text = checkerboard(text, path)
    if path == 'src/bssystem/archive.cpp':
        return archive_transfers(text)
    if path == 'src/bssystem/bsfile_ob1_variant.cpp':
        text = edit(text, '    unsigned int FUN_00aa1570(void* pBuffer, unsigned int uiBytes);\n', '')
        return edit(text, 'uiRead = FUN_00aa1570(m_pBuffer, m_uiBufferAllocSize);',
                    '''static_assert(offsetof(FileObject, unk1c) == offsetof(NiFile, m_uiFilePos));
                static_assert(offsetof(FileObject, m_pFile) == offsetof(NiFile, m_pFile));
                uiRead = reinterpret_cast<NiFile*>(this)->FileRead(m_pBuffer, m_uiBufferAllocSize);''')
    if path == 'src/fallout/misc/saveload/bgssaveloadfile.cpp':
        text = edit(text, 'extern int DAT_010a2484;\n', '')
        return ORIGIN + edit(text, 'file->Seek(aiPosition, DAT_010a2484);',
                             'file->Seek(aiPosition, FnvFileOrigin::Current);')
    if path == 'src/staging/blk_00ae0000_od.cpp':
        text = edit(text, 'extern int DAT_010a2484;\n', '')
        return edit(text, 'originX = DAT_010a2484;', 'originX = FnvFileOrigin::Current;')
    if path == 'src/staging/blk_00a40000_o2.cpp':
        return block(text, 'struct FUN_00a57580_cls\n', 'struct FUN_00a59c60_target\n', READS + '''
// @fnv 0x00a57580
void __cdecl ReadStreamBool(NiBinaryStream& stream, bool& value)
{
    FnvStream::Read(stream, &value, 1, 1);
}

// @fnv 0x00a575b0
void __cdecl NiStreamLoadBinary_00a575b0(NiBinaryStream& stream, unsigned int& value)
{
    FnvStream::Read(stream, &value, 4, 4);
}

''')
    if path == MAIN + 'nigpuprogramcache.cpp':
        text = edit(text, '// @fnv 0x00a8d8b0', READS + '// @fnv 0x00a8d8b0')
        text = block(text, '    unsigned int tmp = 1;\n    *(int*)((char*)apState + 4)',
                     '\n}', '    FnvStream::Read(*apState, b, c, 1);')
        text = edit(text, 'void __cdecl AdvancePosition(NiFile* pkFile, char* pcBuffer, unsigned int uiLen);\n', '')
        text = edit(text, 'void __cdecl InvokeAndAccumulate(NiFile* pkFile, bool* pbValue);\n', '')
        text = edit(text, 'void __cdecl NiStreamLoadBinary_00a575b0(NiFile* pkFile, unsigned int* puiValue);\n', '')
        text = edit(text, 'InvokeAndAccumulate(pkFile, &bLittleEndian);',
                    'ReadStreamBool(*pkFile, bLittleEndian);')
        return edit(text, 'NiStreamLoadBinary_00a575b0(pkFile, &uiVersion);',
                    'NiStreamLoadBinary_00a575b0(*pkFile, uiVersion);')
    if path == 'src/staging/blk_00a80000_o2.cpp':
        return reader_locks(tga_palette(text), bitmap=True)
    if path == MAIN + 'niddsreader.cpp':
        text = reader_locks(tga_reader(text))
        text = edit(text, 'void __cdecl NiStreamLoadBinary_00a575b0(NiBinaryStream& kStream, unsigned int& uiValue);',
                    READS)
        text = edit(text, 'extern int DAT_010a2484;\n', '', 2)
        return ORIGIN + edit(text, ', DAT_010a2484);', ', FnvFileOrigin::Current);', 4)
    if path in (CORE + 'nisystem/nifile_iso_variant.cpp', 'src/staging/blk_00a80000_o2_noehsc_variant.cpp'):
        text = edit(text, 'extern int DAT_010a2484;\n', '')
        count = 1 if path.startswith(CORE) else 2
        return ORIGIN + edit(text, ', DAT_010a2484);', ', FnvFileOrigin::Current);', count)
    return text
