"""Native Win32 image converter ownership and PC dispatch tables."""
from x86_converter import CONVERTER, DEV
from x86_doors import block, edit

FACE = 'src/staging/blk_00640000_o2_od_oy_noo2_variant.cpp'

BASE_HEADER = '''#pragma once
#include "NiRefObject.h"
#include "NiNIFImageReader.h"
#include <stddef.h>

class NiFile;
class NiPixelData;
class NiPixelFormat;

// 0109D9A4: two NiRefObject slots and four converter operations.
class NiImageConverter : public NiRefObject
{
public:
    NiImageConverter();
    ~NiImageConverter() override;
    virtual bool ReadFileWithReader(const char*, NiPixelFormat&, bool&, unsigned&, unsigned&, unsigned&);
    virtual NiPixelData* ReadImage(const char*, NiPixelData*, NiFile*);
    virtual bool CanConvertPixelFormat(const NiPixelFormat&, const NiPixelFormat&);
    virtual NiPixelData* ConvertImageData(const NiPixelData&, const NiPixelFormat&, NiPixelData*, bool);
    static NiImageConverter* GetSharedImageConverter();

    unsigned char reserved[0x80 - sizeof(NiRefObject)];
    NiNIFImageReader m_reader;
};
static_assert(offsetof(NiImageConverter, m_reader) == 0x80);
static_assert(sizeof(NiImageConverter) == 0x780);
'''

BASE = '''
static char* DAT_011f4a78 = nullptr;

// 00A76650 / 00A76680: the reader owns the stream. The compiler
// destroys it after the platform subdirectory and before NiRefObject.
NiImageConverter::NiImageConverter() = default;

NiImageConverter::~NiImageConverter()
{
    if (DAT_011f4a78)
        _NiFree_00aa10f0(DAT_011f4a78);
    DAT_011f4a78 = nullptr;
}

// 00A76AB0
void CreateImageConverter()
{
    void* storage = NiMemObject::operator new(sizeof(NiImageConverter));
    NiImageConverter* value = nullptr;
    if (storage) {
        try {
            value = new (storage) NiImageConverter;
        } catch (...) {
            NiMemObject::operator delete(storage, sizeof(NiImageConverter));
            throw;
        }
    }
    fnv_00a76b60::AssignImageConverter(value);
}

// 00A76890
bool NiImageConverter::CanConvertPixelFormat(const NiPixelFormat& a, const NiPixelFormat& b)
{
    return a == b;
}

'''

READ = '''
// 00A766D0. Header output order differs from the converter's arguments.
bool NiImageConverter::ReadFileWithReader(const char* path, NiPixelFormat& format,
    bool& mipmaps, unsigned& width, unsigned& height, unsigned& faces)
{
    FileNameComponents parts(path);
    if (!m_reader.CanReadFile(parts.m_acExtension))
        return false;
    NiFile* file = NiFile::GetFile(path, NiFile::READ_ONLY, 0x8000);
    bool result = file && *file &&
        m_reader.ReadHeader(*file, width, height, format, mipmaps, faces);
    delete file;
    return result;
}

// 00A767C0. Even an unsupported extension consumes the supplied file.
// The stream, not the converter, retains the pixel data.
NiPixelData* NiImageConverter::ReadImage(const char* path, NiPixelData* dest, NiFile* file)
{
    FileNameComponents parts(path);
    NiPixelData* result = nullptr;
    if (m_reader.CanReadFile(parts.m_acExtension)) {
        if (!file)
            file = NiFile::GetFile(path, NiFile::READ_ONLY, 0x8000);
        if (file && *file)
            result = m_reader.ReadImage(file, dest);
    }
    delete file;
    return result;
}

'''

DEV_CTOR = '''
// 00A7B110: the native base and codec are already constructed.
NiDevImageConverter::NiDevImageConverter() : m_kImageReaderList{}
{
    FnvReaders::Push(m_kImageReaderList, FnvReaders::CreateBmp());
    FnvReaders::Push(m_kImageReaderList, FnvReaders::CreateTga());
    FnvReaders::Push(m_kImageReaderList, FnvReaders::CreateDds());
}

'''

DEV_DTOR = '''
// 00A7AFF0: release the reader nodes before the codec and base reader.
NiDevImageConverter::~NiDevImageConverter()
{
    FnvReaders::Clear(m_kImageReaderList);
}

// 00A76D40: slots 8 and 9, in order with short-circuiting.
bool NiDevImageConverter::IsSupportedFormat(const NiPixelFormat& format)
{
    return IsSupportedDestinationFormat(format) || IsSupportedSourceFormat(format);
}

'''


def converter_classes(text, path):
    if path == 'include/NiImageConverter.h':
        if text.count('virtual NiPixelData* ReadImage(') != 1:
            raise ValueError('unexpected converter declaration')
        return BASE_HEADER
    if path == 'include/NiDevImageConverter.h':
        text = edit(text, ' (here 0x99c)', '')
        text = block(text, '    virtual ~NiDevImageConverter();',
                     '    virtual bool CanReadImageFile(', '''    ~NiDevImageConverter() override;
    bool ReadFileWithReader(const char*, NiPixelFormat&, bool&, unsigned&, unsigned&, unsigned&) override;
    NiPixelData* ReadImage(const char*, NiPixelData*, NiFile*) override;
    bool CanConvertPixelFormat(const NiPixelFormat&, const NiPixelFormat&) override;
    NiPixelData* ConvertImageData(const NiPixelData&, const NiPixelFormat&, NiPixelData*, bool) override;
''')
        text = edit(text, 'virtual void vfn_1c();', 'virtual bool IsSupportedFormat(const NiPixelFormat&);')
        text = edit(text, 'ConvertBetweenPixelData(const NiPixelData*, NiPixelData*) throw();',
                    'GenerateMipmaps(const NiPixelData*, NiPixelData*);')
        text = block(text, '    bool ReadFileWithReader(const char*, NiPixelFormat&, bool&, unsigned&, unsigned&, unsigned&);',
                     '    const NiPixelFormat* GetDestinationPixelFormat(', '')
        text = edit(text, '    void* DestroyIfFlagged(unsigned int auiFlags);\n', '')
        text = edit(text, '    unsigned char m_base[0x780 - sizeof(NiImageConverter)];\n', '')
        return edit(text, '    NiTPointerList<NiImageReader*> m_kImageReaderList;',
                    '    NiTPointerList<NiImageReader*> m_kImageReaderList;\n'
                    '    unsigned char tail[0x64];  // PC sized delete: 0xA00')
    if path == CONVERTER:
        text = block(text, 'struct Sub80\n{\n    void FUN_00a8ae50() throw();\n};\nstruct NiImageConverter2',
                     'namespace fnv_00a76960 {', BASE)
        text = edit(text, 'extern const char* DAT_011f4a78;\n', '')
        text = edit(text, 'extern char* DAT_011f4a78;\n', '')
        text = block(text, 'struct FUN_00aa27d0', '#include "fnv_pixel_remap.inl"', READ)
        if text.count('namespace fnv_00a76bb0 {') != 1 or 'struct ImageOwner' not in text:
            raise ValueError('unexpected converter reader tail')
        return text[:text.index('namespace fnv_00a76bb0 {')]
    if path == DEV:
        text = block(text, 'extern int DAT_0109d9c4;', 'int __fastcall IsPalettizedFormat(', DEV_DTOR)
        text = block(text, 'void* NiDevImageConverter::DestroyIfFlagged(',
                     'void __cdecl ConvertPalettizedToFormat(', '')
        text = block(text, 'void __fastcall InitializeConverterBase(',
                     'extern "C" void __cdecl FUN_00ec65a6(', DEV_CTOR)
        text = edit(text, 'NiDevImageConverter::ReadImageFile_00a77d10(', 'NiDevImageConverter::ReadImage(')
        text = edit(text, 'NiDevImageConverter::GenerateMipmaps(NiPixelData* pkSrc,',
                    'NiDevImageConverter::GenerateMipmaps(const NiPixelData* pkSrc,')
        text = edit(text, 'NiDevImageConverter::ConvertPixelData(', 'NiDevImageConverter::ConvertImageData(')
        text = edit(text, 'NiPixelData* pkOptDest, bool bMipmap) throw()\n{',
                    'NiPixelData* pkOptDest, bool bMipmap)\n{')
        return edit(text, '__stdcall NiDevImageConverter_GenerateBumpMap(const NiPixelData& kSrc, const NiPixelFormat& kDestFmt)',
                    'NiDevImageConverter::ConvertToBumpMap(const NiPixelData& kSrc, const NiPixelFormat& kDestFmt) throw()')
    if path == FACE:
        # 0064D6CA calls 00A78090 directly, followed by NiSourceTexture creation.
        return edit(text, 'NiTexture* createdTex = 0;', 'NiPixelData* createdTex = 0;')
    return text
