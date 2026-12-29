"""Win32 NiFogProperty: typed factory, default reference and stream vtable."""
from x86_doors import block, edit
from x86_scene_defaults import FOG, SDM


def fog_property(text, path):
    if path == 'include/NiProperty.h':
        return edit(text, '        DITHER = 8  //', '        FOG = 13,  // 00E09620\n        DITHER = 8  //')
    if path == 'include/NiFogProperty.h':
        return edit(text, '    virtual ~NiFogProperty();', '''    ~NiFogProperty() override;
    static const NiRTTI ms_RTTI;
    void CopyFogMembers(NiFogProperty*, CloningProcess&);
    const NiRTTI* GetRTTI() const override;
    enum NiProperty::Type GetType() const override;
    NiObject* MakeClone(CloningProcess&) override;
    void LoadBinary(NiStream&) override;
    void SaveBinary(NiStream&) override;
    bool IsEqual(NiObject*) const override;
    void GetViewerStrings(NiViewerStringsArray*) override;''')
    if path == SDM:
        text = edit(text, 'void __cdecl CreateNiFogProperty();',
                    'NiObject* __cdecl CreateNiFogProperty();')
        return edit(text, 'FUN_00a64900("NiFogProperty", CreateNiFogProperty);',
                    'NiStream::RegisterObjectLoader("NiFogProperty", CreateNiFogProperty);')
    if path == 'src/bsshader/bsfogproperty.cpp':
        # Remove the stale base RTTI getter and deleting destructor. The
        # distinct, shared NiObjectNET teardown entry remains in this file.
        return block(text, 'extern char const* const g_012007e0_arg1;',
                     'void __cdecl ReleaseObjectArray(void*);', '')
    if path != FOG:
        return text
    text = block(text, 'extern NiFogProperty* DAT_011f5f3c;', 'extern NiColor DAT_011f4998;',
                 '#include "fnv_native_allocator.h"\n')
    text = edit(text, 'void* __cdecl NiMalloc(unsigned int);', '')
    text = edit(text, 'NiMalloc(uiLen + 20)', '_NiMalloc_00aa1070(uiLen + 20)')
    text = edit(text, 'char* __cdecl NiSprintf(', 'int __cdecl NiSprintf(')
    return (text[:text.index('// The shared NiFogProperty does not yet declare these routines.')]
            + '#include "fnv_win32_fog.inl"\n')
