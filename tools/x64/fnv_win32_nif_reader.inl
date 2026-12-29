// Win32 0109F3E4: NiImageReader base, then an embedded NiStream.
// The stream retains its root until the next read or reader destruction.
#include "NiNIFImageReader.h"
#include "NiPixelData.h"
#include "NiRTTI.h"
#include "fnv_image_reader_lock.h"

static_assert(sizeof(NiImageReader) == 0x100);
static_assert(offsetof(NiNIFImageReader, m_kReadCriticalSection) == 0x80);
static_assert(offsetof(NiNIFImageReader, m_stream) == 0x100);
static_assert(offsetof(NiStream, m_kTopObjects) == 0x21c);
static_assert(sizeof(NiNIFImageReader) == 0x700);
static_assert(offsetof(NiPixelData, m_kPixelFormat) == 8 && sizeof(NiPixelFormat) == 0x44);
static_assert(offsetof(NiPixelData, m_puiWidth) == 0x54 && offsetof(NiPixelData, m_puiHeight) == 0x58);
static_assert(offsetof(NiPixelData, m_uiMipmapLevels) == 0x60 && offsetof(NiPixelData, m_uiFaces) == 0x6c);

// 00A8AE50 / 00A8ADA0: destroy the stream before the base releases its lock.
NiNIFImageReader::NiNIFImageReader() = default;
NiNIFImageReader::~NiNIFImageReader() = default;

bool NiNIFImageReader::CanReadFile(const char* extension) const
{
    return IsNifExtension(extension) != 0;
}

// 00A8AEC0: pkOptDest and the Boolean return from Load are not consulted.
NiPixelData* NiNIFImageReader::ReadImage(NiBinaryStream* input, NiPixelData*)
{
    struct Guard {
        FnvImageLock* lock;
        ~Guard() { LeaveCriticalSection(lock); }
    };
    auto* lock = reinterpret_cast<FnvImageLock*>(m_kReadCriticalSection);
    EnterCriticalSection(lock);
    Guard guard{lock};
    m_stream.ClearTopLevelObjects();
    m_stream.Load(input);
    if (m_stream.GetObjectCount() != 1)
        return nullptr;
    NiObject* root = m_stream.GetRootObject(0);
    for (auto* type = root ? root->GetRTTI() : nullptr; type; type = type->m_pkBaseRTTI)
        if (type == &NiPixelData::ms_RTTI)
            return static_cast<NiPixelData*>(root);
    return nullptr;
}

// 00A8ADD0: retain only for the duration of the header copy.
bool NiNIFImageReader::ReadHeader(NiBinaryStream& stream, unsigned& width, unsigned& height,
                                  NiPixelFormat& format, bool& mipmaps, unsigned& faces)
{
    NiPixelData* pixels = ReadImage(&stream, nullptr);
    if (!pixels)
        return false;
    pixels->IncRefCount();
    width = pixels->GetWidth();
    height = pixels->GetHeight();
    format = pixels->m_kPixelFormat;
    mipmaps = pixels->m_uiMipmapLevels > 1;
    faces = pixels->m_uiFaces;
    pixels->DecRefCount();
    return true;
}
