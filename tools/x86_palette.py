"""Win32 NiPalette and renderer slot 84. Keep matching sources unchanged."""
from x86_doors import block, edit

MAIN = 'src/gamebryo2.2/corelibs/nimain/'


def palette(text, path):
    if path == 'include/NiPalette.h':
        text = block(text, '    NiPalette(const NiPalette&', '    unsigned int GetEntries', '''    static const NiRTTI ms_RTTI;
    NiPalette();
    NiPalette(const NiPalette&);
    NiPalette(bool, unsigned, const PaletteColorEntry*);
    NiPalette& operator=(const NiPalette&);
    ~NiPalette() override;
    const NiRTTI* GetRTTI() const override;
    void LoadBinary(NiStream&) override;
    void SaveBinary(NiStream&) override;
    bool IsEqual(NiObject*) const override;
    void GetViewerStrings(NiViewerStringsArray*) override;

''')
        text = edit(text, '    void* DestroyPalette(unsigned int);', '')
        for field, kind in [('m_bAlpha', 'bool'), ('m_pkPalette', 'PaletteColorEntry*'),
                            ('m_pkRendererData', 'void*'), ('m_pkPrev', 'NiPalette*'), ('m_pkNext', 'NiPalette*')]:
            text = edit(text, 'unsigned int ' + field + ';', kind + ' ' + field + ';')
        return text
    if path == 'include/NiDX9Renderer.h':
        return edit(text, 'virtual void vf84();', 'virtual void CreatePaletteData(class NiPalette*);')
    if path == MAIN + 'nipalette.cpp':
        if text.count('// @fnv 0x') != 12:
            raise ValueError('Review NiPalette method coverage')
        return '#include "fnv_native_palette.inl"\n'
    if path == 'src/generated/global_object_initializers_o2.cpp':
        return edit(text, 'GlobalObjectO2_00a7b610 NiPalette_ms_RTTI(g_011f5c08_arg0, g_011f5c08_arg1);', '')
    if path == MAIN + 'nimainsdm.cpp':
        text = edit(text, 'void __cdecl NiPalette_CreateObject();', 'NiObject* __cdecl NiPalette_CreateObject();')
        return edit(text, 'FUN_00a64900("NiPalette", NiPalette_CreateObject);',
                    'NiStream::RegisterObjectLoader("NiPalette", NiPalette_CreateObject);')
    if path == MAIN + 'nidevimageconverter.cpp':
        text = direct_rgb(indexed_rgba(indexed_rgb(text)))
        text = block(text, '// The shared palette header', 'static __forceinline void DestroyImageReader', '')
        text = edit(text, 'AssignPalette(kDest.GetPalette(), *kSrc.GetPalette());',
                    '*kDest.GetPalette() = *kSrc.GetPalette();', 3)
        return edit(text, 'kDest.NiPixelData_SetPalette(', 'kDest.SetPalette(', 5)
    if path == MAIN + 'niimageconverter.cpp':
        text = block(text, '// The shared palette supplies', '// @fnv 0x00a76c10', '')
        text = edit(text, '((PaletteCopyAccess*)pkOptDest->m_spPalette.value)->CopyFrom(*(NiPalette*)kSrc.m_spPalette.value);',
                    '*pkOptDest->GetPalette() = *kSrc.GetPalette();')
        text = edit(text, 'void* pal = BSFadeNode::operator new(0x24);',
                    'void* pal = NiMemObject::operator new(sizeof(NiPalette));')
        return edit(text, 'pkOptDest->NiPixelData_SetPalette(', 'pkOptDest->SetPalette(')
    return text


def indexed_rgb(text):
    # 00A7AE1E: eight cdecl arguments, including an unused source layout.
    text = block(text, 'void* _NiMalloc(unsigned int);', '// @fnv 0x00a78f70',
                 '#include "fnv_native_allocator.h"\n\n')
    text = block(text, 'void Convert4BitPalettedTo24Bit(', '    unsigned char* pTempBuffer = p;', '''void __cdecl Convert4BitPalettedTo24Bit(unsigned width, unsigned height, unsigned, unsigned char* dst,
    const NiPalette* pal, const NiDevImageConverter::PixelFormatBitLayout& bits,
    const unsigned char* src, const NiDevImageConverter::PixelFormatBitLayout&)
{
    const auto* entries = pal->m_pkPalette;
    if (bits.m_uiGreenMask != 0xff00)
        return;
    unsigned char* p = static_cast<unsigned char*>(_NiMalloc_00aa1070(width * height));
''')
    start = text.index('void __cdecl Convert4BitPalettedTo24Bit(')
    end = text.index('\n}', start)
    body = edit(text[start:end], 'fmt->mask0', 'bits.m_uiRedMask', 2)
    body = edit(body, '_NiFree(pTempBuffer);', '_NiFree_00aa10f0(pTempBuffer);')
    text = text[:start] + body + text[end:]
    return block(text, 'void __cdecl Object_ProcessEntries_00a79e20(', '    if (code == 0xff)', '''void __cdecl Object_ProcessEntries_00a79e20(unsigned width, unsigned height, unsigned, unsigned char* dst,
    const NiPalette* pal, const NiDevImageConverter::PixelFormatBitLayout& bits,
    const unsigned char* src, const NiDevImageConverter::PixelFormatBitLayout&)
{
    const auto* table = reinterpret_cast<const unsigned char*>(pal->m_pkPalette);
    if (bits.m_uiGreenMask != 0xff00)
        return;
    unsigned code = bits.m_uiRedMask;
''')


def indexed_rgba(text):
    # The three private structs all describe the same 24 bytes at
    # 00A779B0. Keep each routine's handling of alpha and index width.
    for key, name in [('a79310', 'NiPalette_ExpandFourBitPaletteIndices'),
                      ('a798c0', 'NiDevImageConverter_ConvertPAL8To32'),
                      ('a79ef0', 'ConvertPalettizedToFormat')]:
        text = edit(text, 'struct Format_' + key + '''
{
    unsigned int m_auiMask[4];
    unsigned char m_aucShl[4];
    unsigned char m_aucShr[4];
};
''', '')
        start = text.index('void __cdecl ' + name + '(')
        end = text.index('\n}', start)
        original = text[start:end]
        if 'Format_' + key + '* pkFormat' not in original:
            raise ValueError('Unexpected bit layout for ' + name)
        body = '''void __cdecl ''' + name + '''(unsigned uiWidth, unsigned uiHeight, unsigned, unsigned char* dst,
    const NiPalette* pkPalette, const NiDevImageConverter::PixelFormatBitLayout& bits,
    const unsigned char* pSrc, const NiDevImageConverter::PixelFormatBitLayout&)
{
    auto* pDst = reinterpret_cast<unsigned*>(dst);
''' + original.split('\n{\n', 1)[1]
        body = edit(body, 'NiPalette::PaletteColorEntry* pkEntries = reinterpret_cast<NiPalette::PaletteColorEntry*>(pkPalette->m_pkPalette);',
                    'const auto* pkEntries = pkPalette->m_pkPalette;')
        for index, channel in enumerate(('Red', 'Green', 'Blue', 'Alpha')):
            for old, field in [('auiMask', 'ui' + channel + 'Mask'),
                               ('aucShl', 'uc' + channel + 'DestinationShift'),
                               ('aucShr', 'uc' + channel + 'SourceShift')]:
                body = edit(body, f'pkFormat->m_{old}[{index}]', 'bits.m_' + field)
        body = body.replace('pkEntries[i].', '(unsigned)pkEntries[i].')
        body = body.replace('(unsigned int)(unsigned)', '(unsigned)')
        text = text[:start] + body + text[end:]
    text = edit(text, 'void NiFree(void* pvMem);', '')
    return edit(text, '    NiFree(pucIndices);', '    _NiFree_00aa10f0(pucIndices);')


def direct_rgb(text):
    # 00A7A160 uses argument six; 00A7A1F0 uses argument eight.
    start = text.index('void __cdecl Object_ConvertBGRPixels(')
    end = text.index('struct Format_a7a1f0', start)
    body = edit(text[start:end], 'fnv_zlib_memcpy(pDst, pSrc, uiWidth * uiHeight * 3);',
                '::memmove(pDst, pSrc, uiWidth * uiHeight * 3);')
    text = text[:start] + body.replace('kSrcBits', 'dstBits') + text[end:]
    text = block(text, 'struct Format_a7a1f0', '    if (format->unk04 != 0xff00)', '''// @fnv 0x00a7a1f0
void __cdecl NiDevImageConverter_ProcessEntries_00a7a1f0(unsigned width, unsigned height, unsigned,
    unsigned char* destination, const NiPalette*, const NiDevImageConverter::PixelFormatBitLayout&,
    const unsigned char* source, const NiDevImageConverter::PixelFormatBitLayout& srcBits)
{
''')
    start = text.index('void __cdecl NiDevImageConverter_ProcessEntries_00a7a1f0(')
    end = text.index('\n}', start)
    body = edit(text[start:end], 'format->unk04', 'srcBits.m_uiGreenMask')
    body = edit(body, 'format->unk00', 'srcBits.m_uiRedMask', 2)
    return text[:start] + body + text[end:]
