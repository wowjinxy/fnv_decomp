"""Give the startup texture objects native layouts without changing the x86 recipe."""

import re

from x64_startup_objects import drop_functions


NIMAIN = 'src/gamebryo2.2/corelibs/nimain/'
NIDX9 = 'src/gamebryo2.2/corelibs/niconsolerenderer/'


def port_textures(source, path):
    if path == 'src/fallout_shared/settings/xgamesetting_ob1_variant.cpp':
        # Replace the isolated matching helpers and their private RTTI import
        # together. The native renderer owns the source texture descriptor.
        start = source.index('inline bool IsKindOfC4BB(')
        end = source.index('\n}', source.index('void* __cdecl BSUtilities_GetTextureName(', start)) + 2
        return source[:start] + '#include "fnv_native_texture_name.inl"' + source[end:]
    if path == 'include/NiImageConverter.h':
        return source.replace('    virtual void vf03();',
                              '    virtual NiPixelData* ReadImage(const char*, NiPixelData*, unsigned);')
    if path == 'include/NiPersistentSrcTextureRendererData.h':
        source = source.replace('class ViewerArray;', 'class ViewerArray;\nclass NiSourceTexture;')
        return source.replace('    virtual void vf36();\n    virtual void vf37();',
                              '    virtual void ReloadFromSource(NiSourceTexture&);\n    virtual void* FinishSourceLoad(NiSourceTexture&);')
    if path == 'include/NiPixelData.h':
        source = source.replace('    NiPixelData(unsigned int uiWidth',
            '    static const NiRTTI ms_RTTI;\n    NiPixelData();\n\n    NiPixelData(unsigned int uiWidth', 1)
        for field in ('m_pucPixels', 'm_puiWidth', 'm_puiHeight', 'm_puiOffsetInBytes'):
            source = re.sub(r'(?m)^(    [\w *]+\b' + field + r');', r'\1 = nullptr;', source)
        for field in ('m_uiFaces', 'm_uiPixelStride', 'm_uiMipmapLevels', 'm_uiRevID'):
            source = source.replace('unsigned int ' + field + ';',
                                    'unsigned int ' + field + (' = 1;' if field == 'm_uiRevID' else ' = 0;'))
        return source.replace('bool bNoConvert;', 'bool bNoConvert = false;')
    if path == 'include/NiObjectNET.h':
        return source.replace('    virtual ~NiObjectNET();', '''    NiObjectNET();
    ~NiObjectNET() override;
    const NiRTTI* GetRTTI() const override;
    bool RegisterStreamables(NiStream&) override;
    void SaveBinary(NiStream&) override;''')
    if path == 'include/NiTexture.h':
        source = source.replace('    virtual ~NiTexture();', '''    ~NiTexture() override;
    static const NiRTTI ms_RTTI;
    const NiRTTI* GetRTTI() const override;
    void GetViewerStrings(NiViewerStringsArray* strings) override;
    void SetRendererData(RendererData* data);
    static NiTexture* GetFirstTexture();''')
        return source.replace('    virtual void vf40();', '    virtual unsigned int vf40(); // PC 0x00a62670, base-level pixel bytes')
    if path == 'include/NiSourceTexture.h':
        source = source.replace('    virtual ~NiSourceTexture();', '''    ~NiSourceTexture() override;
    static const NiRTTI ms_RTTI;
    const NiRTTI* GetRTTI() const override;
    void SetAppPixelData(NiPixelData* pixels);
    void LinkObject(NiStream&) override;
    bool RegisterStreamables(NiStream&) override;
    void SaveBinary(NiStream&) override;
    bool IsEqual(NiObject*) const override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    unsigned int GetWidth() override;
    unsigned int GetHeight() override;
    const NiFixedString& GetPath() const override;
    void Unk_23() override;
    void Unk_24() override;
    static NiSourceTexture* Create(NiPixelData*, const NiFixedString&, const TextureFormatPreferences&);
    static NiSourceTexture* Create(NiPixelData*, const NiFixedString&, const TextureFormatPreferences&, bool preload);''')
        return source
    if path == NIMAIN + 'nistream.cpp':
        start = source.index('struct NiStreamLoader\n')
        end = source.index('struct S_00a64670_Ctx;', start)
        source = source[:start] + source[end:]
        # Use the actual allocator ABI in the legacy string reader as well.
        return source.replace('char* __cdecl _NiMalloc_00aa1070(unsigned int size);',
                              'void* __cdecl _NiMalloc_00aa1070(unsigned int size);').replace(
            'void __cdecl _NiFree_00aa10f0(char* p);', 'void __cdecl _NiFree_00aa10f0(void* p);').replace(
            'char* tmp = _NiMalloc_00aa1070(len + 1);',
            'char* tmp = static_cast<char*>(_NiMalloc_00aa1070(len + 1));')
    if path == NIMAIN + 'niobjectnet.cpp':
        return '#include <mutex>\n' + source + '\n#include "fnv_native_niobjectnet.inl"\n'
    if path == NIMAIN + 'nitexture.cpp':
        # Include the definition before its forward declarations so MSVC uses
        # the same NiStream tag in the calls as in NiObjectNET's definitions.
        return '#include "NiStream.h"\n' + source + '\n#include "fnv_native_nitexture.inl"\n'
    if path == NIMAIN + 'nisourcetexture.cpp':
        return '#define FNV64_NIPOINTER_INLINE_BODIES\n#include "fnv_native_nisourcetexture.inl"\n'
    if path == NIDX9 + 'niconsolerenderer.cpp':
        return drop_functions(source, r'(?m)^__forceinline unsigned char\* NiPixelData::GetPixels\(\)\s*\{')
    if path == 'src/fallout/misc/main.cpp':
        return source.replace('extern unsigned char DAT_011f4448;', 'extern "C" unsigned char DAT_011f4448;')
    if path in {'src/bsshader/bsshaderutil.cpp', 'src/staging/blk_00a40000_o2.cpp'}:
        # These stand-in declarations all name retail's one byte, not per-unit globals.
        return ('extern "C" unsigned char DAT_011f4448;\n' + source.replace(
            'extern unsigned char DAT_011f4448;\n', '').replace('extern bool DAT_011f4448;\n', ''))
    if path == NIMAIN + 'nipixelformat.cpp':
        begin = source.index('void PixelFormatReader::NiPixelFormat_ConvertOldPixelFormat(')
        end = source.index('\n}', begin) + 2
        legacy = source[begin:end]
        # Keep a single implementation of the retail mask migration on the
        # actual descriptor, not a downcast to the old stream-reader shell.
        result = legacy.replace('void PixelFormatReader::NiPixelFormat_ConvertOldPixelFormat(Format eFormat,',
            'void NiPixelFormat::NiPixelFormat_ConvertOldPixelFormat(Format eFormat,')
        return source[:end] + '\n' + result + '''

void ConvertLegacyPixelFormat(NiPixelFormat& target, NiPixelFormat::Format format, unsigned char bits, unsigned* masks)
{
    target.NiPixelFormat_ConvertOldPixelFormat(format, bits, masks);
}
''' + source[end:]
    if path == NIMAIN + 'nipixeldata.cpp':
        for routine in (
            r'NiPixelData::NiPixelData\([^{};]*?\) throw\(\)',
            r'const NiRTTI\* NiPixelData::GetRTTI\(\) const',
            r'void\* __cdecl CreateSpawnedPixelData\(\)',
            r'void __fastcall NiPixelData_dtor\(void\* object\)',
            r'void NiPixelData::(?:LoadBinary|LinkObject|SaveBinary|GetViewerStrings)\([^;]*?\)',
            r'bool NiPixelData::(?:IsEqual|RegisterStreamables)\([^;]*?\)(?: const)?',
            r'unsigned int NiPixelData::CalculateMipmapLevels\([^;]*?\)',
        ):
            source = drop_functions(source, r'(?m)^' + routine + r'\s*\{')
        return source + '''
#include "fnv_native_pixel_storage.inl"
#include "fnv_native_pixel_stream.inl"

void __fastcall NiPixelData_dtor(void* object)
{
    static_cast<NiPixelData*>(object)->~NiPixelData();
}
'''
    if path == 'src/staging/blk_00a60000_o2.cpp':
        # This translation already has the PC NiSourceTexture stream logic;
        # just read via typed callbacks and stop reading the NIF version at an x86 offset.
        source = source.replace('    bool bOldVersion = 0;', '    bool bOldVersion = false;')
        source = source.replace('return *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 0xd8);',
                                'return m_uiNifFileVersion;')
        start = source.index('template <class T> inline void TextureBinaryStreamLoad(')
        stop = source.index('\ninline void ReadTextureValue(NiStream& stream, bool& value)', start)
        return '#include "fnv_native_stream_bytes.h"\n' + source[:start] + '''template <class T> inline void ReadTextureValue(NiStream& stream, T& value)
{
    FnvStartup::ReadStreamValue(stream, value);
}''' + source[stop:]
    return source
