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
