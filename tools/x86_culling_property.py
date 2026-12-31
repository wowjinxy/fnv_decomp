"""PC 0109F68C: load the separate culling word even on legacy streams."""
from x86_doors import block, edit
from x86_scene_defaults import CULLING, SDM, owner


def culling_property(text, path):
    if path == 'include/NiCullingProperty.h':
        return block(text, '    virtual NiCullingProperty* MakeClone(', '    void NiProperty_CopyMembers(', '''    explicit NiCullingProperty(unsigned short storageFlags);
    ~NiCullingProperty() override;
    const NiRTTI* GetRTTI() const override;
    NiObject* MakeClone(CloningProcess&) override;
    void LoadBinary(NiStream&) override;
    void SaveBinary(NiStream&) override;
    bool IsEqual(NiObject*) const override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    enum NiProperty::Type GetType() const override { return CULLING; }

''')
    if path == SDM:
        text = edit(text, 'void __cdecl CreateProperty();', 'NiObject* __cdecl NiCullingProperty_CreateObject();')
        return edit(text, 'FUN_00a64900("NiCullingProperty", CreateProperty);',
                    'NiStream::RegisterObjectLoader("NiCullingProperty", NiCullingProperty_CreateObject);')
    if path != CULLING:
        return text
    # Keep the separate 00A8FD80 initialization and 00A90A50 constructor.
    text = block(text, 'extern int DAT_0109f68c;\nstruct CloningProcess', '// @fnv 0x00a8f5b0',
                 owner('culling') + '#include "fnv_win32_culling_property.inl"\n')
    text = block(text, '    NiCullingProperty* allocated = ', '    fnv_scene::culling.Set(fresh);',
                 '    auto* fresh = NewCullingProperty();\n')
    if not text.rstrip().endswith('return 0;\n}') or text.count('NiProperty* __cdecl CreateProperty()') != 1:
        raise ValueError('Review NiCullingProperty viewer and factory')
    return text[:text.index('template <class T, class TAlloc> inline unsigned int NiTArray<T, TAlloc>::SetAtGrow(')]
