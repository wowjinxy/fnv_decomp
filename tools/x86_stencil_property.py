"""Win32: one NiStencilProperty for the stream factory, defaults, sky and water."""
from x86_curve_owners import definition
from x86_doors import block, edit
from x86_scene_defaults import SDM, STENCIL, owner


def stencil_property(text, path):
    if path == 'include/NiStencilProperty.h':
        # Slots 20/21 jump to NiObjectNET. Do not introduce new overrides.
        text = block(text, '    virtual ~NiStencilProperty();', '    void* DestroyAndFree(', '''    ~NiStencilProperty() override;
    const NiRTTI* GetRTTI() const override;
    NiObject* MakeClone(CloningProcess&) override;
    void LoadBinary(NiStream&) override;
    void SaveBinary(NiStream&) override;
    bool IsEqual(NiObject*) const override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    enum NiProperty::Type GetType() const override;

    void SetEnabled(bool on) { mode = (mode & ~1u) | unsigned(on); }
    void SetPassAction(unsigned short value) { SetField_00439360(value, 0x380, 7); }
    void SetReference(unsigned int value) { reference = value; }

''')
        return block(text, '    void DestroyBase();', '    union', '')
    if path == SDM:
        text = edit(text, 'void __cdecl NiStencilProperty_CreateObject();',
                    'NiObject* __cdecl NiStencilProperty_CreateObject();')
        return edit(text, 'FUN_00a64900("NiStencilProperty", NiStencilProperty_CreateObject);',
                    'NiStream::RegisterObjectLoader("NiStencilProperty", NiStencilProperty_CreateObject);')
    if path != STENCIL:
        return text
    # Preserve the original enum-to-text switches (including fallback strings).
    helpers = []
    for addr, suffix in (('a6f2d0', '_00a6f2d0'), ('a6f1e0', '_00a6f1e0'), ('a6f0b0', '')):
        body = definition(text, 'char* NiStencilProperty_GetViewerString' + suffix + '(const char* pcPrefix,')
        helpers.append('// @fnv 0x00' + addr + '\n' + edit(body, 'NiMalloc(', '_NiMalloc_00aa1070('))
    viewer = definition(text, 'void NiStencilProperty::GetViewerStrings_00a6f7d0(')
    viewer = edit(viewer, 'GetViewerStrings_00a6f7d0(StrArr*', 'GetViewerStrings(NiViewerStringsArray*')
    viewer = edit(viewer, '((FUN_00a62a40_this*)this)->AppendString(', 'NiProperty::GetViewerStrings(')
    viewer = edit(viewer, 'DAT_011f4a0c', 'ms_kRTTI.m_pcName')
    viewer = edit(viewer, 'pcStrings->Append(', 'AppendViewerString(*pcStrings, ', 9)
    return ('''#include "fnv_win32_stencil.h"
#include "fnv_native_allocator.h"
#include "NiViewerStrings.h"
#include "NiRTTI.h"
#include <cstring>
int __cdecl NiSprintf(char*, unsigned int, const char*, ...);
''' + owner('stencil') + '\n\n'.join(helpers)
            + '\n\n// @fnv 0x00a6f7d0\n' + viewer + '\n'
            + '''#include "fnv_win32_stencil.inl"

// @fnv 0x00a6f450
void NiStencilProperty__SDMInit()
{
    fnv_scene::stencil.Set(NewStencilProperty());
}

// @fnv 0x00a6f4d0
void NiStencilProperty__SDMShutdown()
{
    fnv_scene::stencil.Set(nullptr);
}
''')
