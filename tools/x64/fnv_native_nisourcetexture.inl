#include "NiSourceTexture.h"
#include "NiImageConverter.h"
#include "NiFile.h"
#include "NiPersistentSrcTextureRendererData.h"
#include "NiPixelData.h"
#include "NiRTTI.h"
#if defined(_M_IX86)
#include "NiViewerStrings.h"
#include <cstddef>
static_assert(offsetof(NiSourceTexture, m_kPlatformFilename) == 0x34);
static_assert(offsetof(NiSourceTexture, m_pFile) == 0x44);
#endif
#include "fnv_native_stream_bytes.h"
#include <memory>
#include <utility>

extern bool DAT_011a9594; // source-texture preloading
extern "C" { unsigned char DAT_011f4448 = 0; } // one shared discard-pixels flag (PC 0x011f4448)
void NiStandardizeFilePath(NiFixedString*);
namespace fnv_00a76960 { void NiImageConverter_ConvertFilenameToPlatformSpecific(char**, char**); }
namespace FnvStartup { bool UploadSourceTextureOnCurrentRenderer(NiSourceTexture&); }
void AppendNativeViewerTitle(NiViewerStringsArray*, const NiRTTI&);

namespace {
void AssignTextureString(NiFixedString& destination, char* handle)
{
    if (destination.m_kHandle == handle)
        return;
    NiGlobalStringTable::IncRefCount(handle);
    NiGlobalStringTable::DecRefCount(destination.m_kHandle);
    destination.m_kHandle = handle;
}

void SetTexturePath(NiSourceTexture& texture, const NiFixedString& name)
{
    AssignTextureString(texture.m_kFilename, name.m_kHandle);
    if (name.m_kHandle)
        NiStandardizeFilePath(&texture.m_kFilename);
    fnv_00a76960::NiImageConverter_ConvertFilenameToPlatformSpecific(&texture.m_kFilename.m_kHandle,
        &texture.m_kPlatformFilename.m_kHandle);
}

template <class T> void AssignTextureObject(NiPointer<T>& destination, T* object)
{
    if (destination.m_pObject == object)
        return;
    if (object)
        object->NiRefObject::IncRefCount();
    if (auto* previous = std::exchange(destination.m_pObject, object))
        previous->NiRefObject::DecRefCount();
}
}

const NiRTTI NiSourceTexture::ms_RTTI("NiSourceTexture", &NiTexture::ms_RTTI);
const NiRTTI* NiSourceTexture::GetRTTI() const { return &ms_RTTI; }

NiSourceTexture::NiSourceTexture() throw() // PC 0x00a5fc10
    : m_bStatic(true), m_bLoadDirectToRendererHint(true), m_bSrcRendererDataIsPersistent(false), cLooked(0), m_pFile(nullptr)
{
    m_spPersistentSrcRendererData.m_pObject = nullptr;
    m_spSrcPixelData.m_pObject = nullptr;
}

NiSourceTexture::~NiSourceTexture()
{
    SetAppPixelData(nullptr);
    AssignTextureObject(m_spPersistentSrcRendererData, static_cast<NiPersistentSrcTextureRendererData*>(nullptr));
    delete m_pFile;
}

#if defined(_M_IX86)
// PC 0x00a5ff10 takes a nullable C string, even when the caller interns it.
NiSourceTexture* NiSourceTexture::Create(NiPixelData* pixels, const char* name, const TextureFormatPreferences& prefs)
{
    auto texture = std::make_unique<NiSourceTexture>();
    texture->m_kFormatPrefs = prefs;
    texture->SetAppPixelData(pixels);
    if (name)
        SetTexturePath(*texture, NiFixedString(name));
    // The temporary string is gone before the preload flag is sampled.
    if (DAT_011a9594 && !texture->CreateRendererData())
        return nullptr;
    return texture.release();
}
#endif

// Native renderer callers can supply a fixed string and explicit preload policy.
NiSourceTexture* NiSourceTexture::Create(NiPixelData* pixels, const NiFixedString& name, const TextureFormatPreferences& prefs)
{
    return Create(pixels, name, prefs, DAT_011a9594);
}

NiSourceTexture* NiSourceTexture::Create(NiPixelData* pixels, const NiFixedString& name,
                                         const TextureFormatPreferences& prefs, bool preload)
{
    auto texture = std::make_unique<NiSourceTexture>();
    texture->m_kFormatPrefs = prefs;
    texture->SetAppPixelData(pixels);
    SetTexturePath(*texture, name);
    if (preload && !texture->CreateRendererData())
        return nullptr;
    return texture.release();
}

NiSourceTexture* NiSourceTexture::Create(const NiFixedString& name, TextureFormatPreferences& prefs,
                                         bool directToRenderer, bool persistent)
{
    auto texture = std::make_unique<NiSourceTexture>();
    texture->m_kFormatPrefs = prefs;
    texture->m_bLoadDirectToRendererHint = directToRenderer;
    texture->m_bSrcRendererDataIsPersistent = persistent;
    SetTexturePath(*texture, name);
    if (DAT_011a9594 && !texture->CreateRendererData())
        return nullptr;
    return texture.release();
}

void NiSourceTexture::SetAppPixelData(NiPixelData* pixels) { AssignTextureObject(m_spSrcPixelData, pixels); }
void NiSourceTexture::DestroyAppPixelData() { SetAppPixelData(nullptr); }

void NiSourceTexture::LoadPixelDataFromFile()
{
    if (!m_kFilename.m_kHandle || m_spSrcPixelData.m_pObject || m_spPersistentSrcRendererData.m_pObject)
        return;
    if (auto* converter = NiImageConverter::GetSharedImageConverter())
        SetAppPixelData(converter->ReadImage(m_kPlatformFilename.m_kHandle, nullptr, 0));
}

bool NiSourceTexture::CreateRendererData()
{
    std::unique_ptr<NiFile> sourceFile(std::exchange(m_pFile, nullptr));
    if (m_pkRendererData)
        return true;
    if (!FnvStartup::UploadSourceTextureOnCurrentRenderer(*this))
        return false;
    if (DAT_011f4448 && m_pkRendererData && m_bStatic)
        DestroyAppPixelData();
    return true;
}

unsigned NiSourceTexture::GetWidth()
{
    if (m_pkRendererData)
        return NiTexture::GetWidth();
    if (auto* data = m_spPersistentSrcRendererData.m_pObject)
        return data->GetWidth();
    const auto* pixels = m_spSrcPixelData.m_pObject;
    return pixels && pixels->m_uiMipmapLevels ? pixels->GetWidth() : 0;
}

unsigned NiSourceTexture::GetHeight()
{
    if (m_pkRendererData)
        return NiTexture::GetHeight();
    if (auto* data = m_spPersistentSrcRendererData.m_pObject)
        return data->GetHeight();
    const auto* pixels = m_spSrcPixelData.m_pObject;
    return pixels && pixels->m_uiMipmapLevels ? pixels->GetHeight() : 0;
}

const NiFixedString& NiSourceTexture::GetPath() const { return m_kFilename; }
const NiFixedString& NiSourceTexture::GetFilename() { return m_kFilename; }
void NiSourceTexture::Unk_23() // PC 0x00a60090: upload on renderer data marked for deferred load
{
    if (m_pkRendererData && (m_pkRendererData->DegradePriorityRange[3] == 2 ||
                            m_pkRendererData->DegradePriorityRange[3] == 3))
    {
#if defined(_M_IX86)
        m_pFile = NiFile::GetFile(GetPath().m_kHandle, NiFile::READ_ONLY, 0x8000);
        if (!m_pFile)
            return;
#endif
        m_pkRendererData->ReloadFromSource(*this);
#if defined(_M_IX86)
        // The callback can consume the file (LoadPixelDataFromFile takes ownership).
        delete m_pFile;
        m_pFile = nullptr;
#endif
    }
}
void NiSourceTexture::Unk_24() // PC 0x00a60100: upload when the asynchronous decode finishes
{
    if (m_pkRendererData && m_pkRendererData->DegradePriorityRange[3] == 4)
        m_pkRendererData->FinishSourceLoad(*this);
}

void NiSourceTexture::LinkObject(NiStream& stream)
{
    NiObjectNET::LinkObject(stream);
    if (!stream.GetLinkID())
        return;
    auto* object = stream.GetLoadedObject();
    if (stream.m_uiNifFileVersion >= 0x14020004 && m_bSrcRendererDataIsPersistent)
    {
        AssignTextureObject(m_spPersistentSrcRendererData, static_cast<NiPersistentSrcTextureRendererData*>(object));
        SetAppPixelData(nullptr);
    }
    else
    {
        SetAppPixelData(static_cast<NiPixelData*>(object));
        AssignTextureObject(m_spPersistentSrcRendererData, static_cast<NiPersistentSrcTextureRendererData*>(nullptr));
    }
}

bool NiSourceTexture::RegisterStreamables(NiStream& stream)
{
    if (!NiTexture::RegisterStreamables(stream) || !stream.RegisterFixedString(m_kFilename))
        return false;
    if (auto* persistent = m_spPersistentSrcRendererData.m_pObject)
        return persistent->RegisterStreamables(stream);
    auto* pixels = m_spSrcPixelData.m_pObject;
    return !pixels || pixels->RegisterStreamables(stream);
}

void NiSourceTexture::SaveBinary(NiStream& stream)
{
    using FnvStartup::WriteStreamValue;
    NiObjectNET::SaveBinary(stream);
    const auto* persistent = m_spPersistentSrcRendererData.m_pObject;
    const auto* pixels = m_spSrcPixelData.m_pObject;
    WriteStreamValue(stream, static_cast<unsigned char>(!persistent && !pixels));
    stream.WriteFixedString(m_kFilename);
    stream.SaveLinkID(m_bSrcRendererDataIsPersistent ? static_cast<const NiObject*>(persistent) : pixels);
    WriteStreamValue(stream, m_kFormatPrefs.m_ePreferredPixelLayout);
    WriteStreamValue(stream, m_kFormatPrefs.m_eMipFlag);
    WriteStreamValue(stream, m_kFormatPrefs.m_eAlphaFormat);
    WriteStreamValue(stream, static_cast<unsigned char>(m_bStatic));
    WriteStreamValue(stream, static_cast<unsigned char>(m_bLoadDirectToRendererHint));
    WriteStreamValue(stream, static_cast<unsigned char>(m_bSrcRendererDataIsPersistent));
}

bool NiSourceTexture::IsEqual(NiObject* object) const
{
    if (!NiTexture::IsEqual(object))
        return false;
    const auto& other = *static_cast<const NiSourceTexture*>(object);
    const auto equalObjects = [](NiObject* a, NiObject* b) { return a == b || (a && b && a->IsEqual(b)); };
    return m_kFilename.m_kHandle == other.m_kFilename.m_kHandle &&
        m_kFormatPrefs.m_ePreferredPixelLayout == other.m_kFormatPrefs.m_ePreferredPixelLayout &&
        m_kFormatPrefs.m_eAlphaFormat == other.m_kFormatPrefs.m_eAlphaFormat &&
        m_kFormatPrefs.m_eMipFlag == other.m_kFormatPrefs.m_eMipFlag && m_bStatic == other.m_bStatic &&
        m_bLoadDirectToRendererHint == other.m_bLoadDirectToRendererHint &&
        m_bSrcRendererDataIsPersistent == other.m_bSrcRendererDataIsPersistent &&
        equalObjects(m_spSrcPixelData.m_pObject, other.m_spSrcPixelData.m_pObject) &&
        equalObjects(m_spPersistentSrcRendererData.m_pObject, other.m_spPersistentSrcRendererData.m_pObject);
}

void NiSourceTexture::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiTexture::GetViewerStrings(strings);
    AppendNativeViewerTitle(strings, ms_RTTI);
#if defined(_M_IX86)
    // 00A60770: platform filename, not the source filename at +0x30.
    AppendViewerString(*strings, NiGetViewerString_00a7d5e0("File:", m_kPlatformFilename.m_kHandle));
#endif
}
