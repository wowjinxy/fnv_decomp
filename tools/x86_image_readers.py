"""Restore PC NiImageReader virtual dispatch and common ownership on Win32."""
from x86_doors import block, edit

MAIN = 'src/gamebryo2.2/corelibs/nimain/'
OVERRIDES = '''    bool CanReadFile(const char*) const override;
    NiPixelData* ReadImage(NiBinaryStream*, NiPixelData*) override;
    bool ReadHeader(NiBinaryStream&, unsigned&, unsigned&, NiPixelFormat&, bool&, unsigned&) override;'''


def image_readers(text, path):
    if path == 'include/NiNIFImageReader.h':
        text = edit(text, '#include "NiImageReader.h"', '#include "NiImageReader.h"\n#include "NiStream.h"')
        return block(text, '    void* m_0x0;', '    NiNIFImageReader* InitFromInputs',
                     '''    NiNIFImageReader();
    ~NiNIFImageReader() override;
''' + OVERRIDES + '''
    NiStream m_stream;
    unsigned char reserved[0x600 - sizeof(NiStream)];

''')
    if path == MAIN + 'ninifimagereader.cpp':
        # Keep the mapped .nif comparison. The remaining five functions
        # used private receiver layouts and hardcoded vtable addresses.
        start = text.index('__declspec(dllimport) void __stdcall InitializeCriticalSection(')
        return text[:start] + '#include "fnv_win32_nif_reader.inl"\n'
    if path == 'include/NiImageReader.h':
        text = edit(text, '// pdb: class NiImageReader', '''class NiPixelData;
class NiPixelFormat;
class NiBinaryStream;

// pdb: class NiImageReader''')
        return block(text, '    virtual void vfn_0();', '    unsigned char pad', '''    // PC 0109F3D0: a deleting destructor followed by three pure slots.
    virtual ~NiImageReader();
    virtual bool CanReadFile(const char*) const = 0;
    virtual NiPixelData* ReadImage(NiBinaryStream*, NiPixelData*) = 0;
    virtual bool ReadHeader(NiBinaryStream&, unsigned&, unsigned&, NiPixelFormat&, bool&, unsigned&) = 0;
    static void operator delete(void*) noexcept;

''')
    if path == 'include/NiBMPReader.h':
        return block(text, '    unsigned int height;', '    __declspec(nothrow)', '''    unsigned width, height;
    NiPixelFormat format;
    unsigned short bpp;
    unsigned colorCount, dataOffset;
    bool flip, b2;
    unsigned char reserved[0x180 - 0x15a];

''' + OVERRIDES + '\n')
    if path == 'include/NiDDSReader.h':
        text = edit(text, '    void Lock();', '''    unsigned char reserved[0x180 - 0x154];
    NiDDSReader();
    bool CanReadFile(const char*) const override;
    NiPixelData* ReadImage(NiBinaryStream*, NiPixelData*) override;
    void Lock();''')
        text = edit(text, 'ReadHeader_00a8c1e0(', 'ReadHeader(')
        return edit(text, 'unsigned int& uiFaces);', 'unsigned int& uiFaces) override;')
    if path == MAIN + 'niddsreader.cpp':
        return readers(text)
    if path == MAIN + 'nidevimageconverter.cpp':
        return converter(text)
    if path == 'include/NiDevImageConverter.h':
        return edit(text, 'ReadFileWithReader(const char*, int&, int&, int&, int&, int&);',
                    'ReadFileWithReader(const char*, NiPixelFormat&, bool&, unsigned&, unsigned&, unsigned&);')
    if path == 'src/staging/blk_00a80000_o2.cpp':
        return bmp_header(text)
    if path == 'src/staging/blk_00a80000_o2_noehsc_variant.cpp':
        return bmp_image(text)
    return text


def bmp_header(text):
    text = block(text, 'struct BitmapStreamVtable {', 'template<class T> inline void ReadValue(',
                 '#include "NiBMPReader.h"\n')
    text = edit(text, 'static_assert(offsetof(BitmapReader, unk080) == 0x80);', '''static_assert(offsetof(NiImageReader, m_kReadCriticalSection) == 0x80);
static_assert(offsetof(NiBMPReader, width) == 0x100 && offsetof(NiBMPReader, height) == 0x104);
static_assert(offsetof(NiBMPReader, format) == 0x108 && offsetof(NiBMPReader, bpp) == 0x14c);
static_assert(offsetof(NiBMPReader, colorCount) == 0x150 && offsetof(NiBMPReader, dataOffset) == 0x154);
static_assert(offsetof(NiBMPReader, flip) == 0x158 && offsetof(NiBMPReader, b2) == 0x159);''')
    start = text.index('bool BitmapReader::ReadBitmapHeader(')
    end = text.index('\n}', start)
    body = text[start:end].replace('BitmapReader::ReadBitmapHeader', 'NiBMPReader::ReadHeader')
    body = edit(body, '((BitmapStreamVtable*)*(void**)&stream)->seek(&stream, 0);', 'stream.SetEndianSwap(false);')
    for old, new in (('&unk080', 'm_kReadCriticalSection'), ('bitsPerPixel', 'bpp'),
                     ('pixelOffset', 'dataOffset'), ('bottomUp', 'flip'), ('colorsUsed', 'colorCount')):
        body = body.replace(old, new)
    return text[:start] + body + text[end:]


def bmp_image(text):
    text = block(text, 'extern void(__stdcall* DAT_00fdf05c)', 'typedef NiPalette::PaletteColorEntry', '''#include "NiBMPReader.h"
#include "NiBinaryStream.h"
#include "fnv_image_reader_lock.h"
''')
    text = block(text, 'struct BmpStream\n', '// @fnv 0x00a8e810', '')
    text = edit(text, 'BmpReader::AllocateStorage_00a8e810(BmpStream& stream, NiPixelData* optional)\n{',
                '''NiBMPReader::ReadImage(NiBinaryStream* input, NiPixelData* optional)
{
    NiBinaryStream& stream = *input;''')
    text = edit(text, 'if (!Header(stream, w, h, headerFormat, mipmap, faces))',
                'if (!ReadHeader(stream, w, h, headerFormat, mipmap, faces))')
    for addr, fn, n in [('05c', 'Enter', 1), ('100', 'Leave', 2)]:
        text = edit(text, 'DAT_00fdf' + addr + '(&unk080);',
                    '::' + fn + 'CriticalSection(reinterpret_cast<FnvImageLock*>(m_kReadCriticalSection));', n)
    return text


def readers(text):
    text = block(text, '    unknown = 0;', '    b2 = false;', '''    bpp = 0;
    colorCount = 0;
    dataOffset = 0;
    flip = false;
''')
    for name, reader in [('IsNotBmpExtension', 'NiBMPReader'), ('IsTgaExtension', 'ClsReader'),
                         ('NiDDSReader_CanReadFile', 'NiDDSReader')]:
        start = text.index('bool __stdcall ' + name + '(')
        end = text.index('\n', start)
        text = text[:start] + 'bool ' + reader + '::CanReadFile' + text[text.index('(', start):end] + ' const' + text[end:]
    text = block(text, 'struct FUN_00a8c190 :', '// For each of the count at self+0x10e', '''// @fnv 0x00a8c190
NiDDSReader::NiDDSReader()
{
    m_uiImageHeight = 0;
    m_uiImageWidth = 0;
    m_eFormat = FnvPixel::Dxt1;
}

''')
    text = block(text, 'struct FUN_00a8d750 :', '    b100 = 0;', '''// @fnv 0x00a8d750
ClsReader::ClsReader()
{
''')
    text = block(text, '    d160 = 0;', '\n}', '''    inputCapacity = paletteCapacity = 0;
    m_buffer = palette = nullptr;
    m_fn170 = nullptr;
    run = repeat = 0;
    value[0] = value[1] = value[2] = value[3] = 0;''')
    text = block(text, 'extern int DAT_0109f4b0;', 'static_assert(offsetof(ClsReader, w106)', '''#include "fnv_native_allocator.h"
#include "fnv_tga_palette.h"
extern MemoryManager g_memoryManager;

// @fnv 0x00a8d850
ClsReader::~ClsReader()
{
    _NiFree_00aa10f0(m_buffer);
    g_memoryManager.Deallocate(palette);
}

// @fnv 0x00a8e480
NiImageReader::~NiImageReader()
{
    ::DeleteCriticalSection(reinterpret_cast<FnvImageLock*>(m_kReadCriticalSection));
}
void NiImageReader::operator delete(void* storage) noexcept
{
    g_memoryManager.Deallocate(storage);
}

static_assert(offsetof(NiDDSReader, m_uiImageHeight) == 0x100 && offsetof(NiDDSReader, m_uiImageWidth) == 0x104);
static_assert(offsetof(NiDDSReader, m_uiMipMapLevels) == 0x108 && offsetof(NiDDSReader, m_bCubeMap) == 0x10c);
static_assert(offsetof(NiDDSReader, m_eFormat) == 0x110);
''')
    text = edit(text, 'sizeof(ClsReader) == sizeof(FUN_00a8d750) && ', '')
    text = block(text, 'struct FUN_00a8e480 : NiImageReader', '// Reads packed pixel data from stream', '')
    text = block(text, '    int out1;', '    {\n        ::LeaveCriticalSection', '''    unsigned width, height, faces;
    bool mipmaps;
    if (!ReadHeader(*stream, width, height, fmt, mipmaps, faces))
''')
    text = block(text, '    NiPixelData* result;\n    if (image != 0', '    if (inputCapacity <', '''    if (!image || *image->m_puiWidth != w10e || *image->m_puiHeight != w110 || image->m_kPixelFormat != m_eFormat)
        image = new NiPixelData(w10e, w110, m_eFormat);
    if (b116)
        image->SetPalette(new NiPalette(b115 != 0, w106, reinterpret_cast<NiPalette::PaletteColorEntry*>(palette)));
''')
    text = edit(text, '    return result;\n}\n\n\ntemplate <class T> inline unsigned int NiBinaryStreamLoad',
                '    return image;\n}\n\n\ntemplate <class T> inline unsigned int NiBinaryStreamLoad')
    text = block(text, 'bool ClsReader::NiTGAReader_ReadHeader(', '    kReadStream.SetEndianSwap(false);',
                 '''bool ClsReader::ReadHeader(NiBinaryStream& kReadStream, unsigned& width, unsigned& height,
                           NiPixelFormat& format, bool& mipmaps, unsigned& faces)
{
''')
    text = edit(text, '*pFlag = 1;', 'faces = 1;')
    text = block(text, '    *apWidth = w10e;', '    ::LeaveCriticalSection', '''    width = w10e;
    height = w110;
    format = m_eFormat;
    mipmaps = false;
''')
    text = edit(text, 'NiDDSReader::ReadHeader_00a8c1e0(', 'NiDDSReader::ReadHeader(')
    text = block(text, 'inline bool ReadDDSHeader(', '// Reads DDS pixel data', '')
    text = block(text, 'NiPixelData* __fastcall ReadDDSPixelData(', '    unsigned int uiWidth, uiHeight, faceCount;',
                 '''NiPixelData* NiDDSReader::ReadImage(NiBinaryStream* stream, NiPixelData* apPixelData)
{
    NiDDSReader* reader = this;
''')
    text = edit(text, 'ReadDDSHeader(reader, stream, &uiWidth, &uiHeight, &requested, &headerFlag, &faceCount)',
                'ReadHeader(*stream, uiWidth, uiHeight, requested, headerFlag, faceCount)')
    text = edit(text, 'Create<FUN_00a8d750>', 'Create<ClsReader>')
    text = edit(text, 'Create<FUN_00a8c190>', 'Create<NiDDSReader>')
    return edit(text, 'static_assert(sizeof(T) <= 0x180);', 'static_assert(sizeof(T) == 0x180);')


def converter(text):
    text = edit(text, 'int& kFmt, int& bMipmap, int& uiWidth, int& uiHeight, int& uiNumFaces)',
                'NiPixelFormat& kFmt, bool& bMipmap, unsigned& uiWidth, unsigned& uiHeight, unsigned& uiNumFaces)')
    return block(text, '// Typed dispatch for the image-reader', '// @fnv 0x00a7a4f0', '''static __forceinline void DestroyImageReader(NiImageReader* reader)
{
    delete reader;
}

static __forceinline bool IsExtensionSupported(const NiImageReader* reader, const char* extension)
{
    return reader->CanReadFile(extension);
}

static __forceinline NiPixelData* ReadImageFile(NiImageReader* reader, NiBinaryStream& file, NiPixelData* destination)
{
    return reader->ReadImage(&file, destination);
}

static __forceinline bool ReadImageHeader(NiImageReader* reader, NiBinaryStream* file,
    unsigned& width, unsigned& height, NiPixelFormat& format, bool& mipmaps, unsigned& faces)
{
    return reader->ReadHeader(*file, width, height, format, mipmaps, faces);
}

''')
