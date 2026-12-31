"""PC shade property: slot 35 returns 3, while offset 1C holds a shader subtype."""
from x86_doors import block, edit
from x86_scene_defaults import SHADE, SDM, owner


def shade_property(text, path):
    if path == 'include/NiShadeProperty.h':
        return block(text, '#ifndef __clang__   // declared, never defined or called;',
                     '    static NiShadeProperty* GetDefault();',
                     '    enum NiProperty::Type GetType() const override { return SHADE; }  // 00A6A000\n')
    if path == SDM:
        text = edit(text, 'void __cdecl FUN_00a814e0();', '')
        return '#include "NiShadeProperty.h"\n' + edit(
            text, 'FUN_00a64900("NiShadeProperty", FUN_00a814e0);',
            'NiStream::RegisterObjectLoader("NiShadeProperty", NiShadeProperty::CreateObject);')
    if path == 'src/fallout/interface/menus/racesexmenu.cpp':
        return edit(text, 'property->FUN_00441110()', 'property->GetShaderType()', 2)
    if path == 'src/fallout_shared/facegen/bsfacegenmanager.cpp':
        return edit(text, 'pprop->FUN_00441110()', 'pprop->GetShaderType()', 6)
    if path != SHADE:
        return text
    # A814E0 and A81520 use the same 0x20 allocation and A5C200 parent.
    # Reuse the SDM owner and shutdown. No imported 0109E274 vtable.
    text = block(text, 'extern int DAT_0109e274;', '// @fnv 0x00a81520',
                 owner('shade') + '#include "fnv_win32_shade.inl"\n')
    return block(text, '    void* allocation = NiMemObject::operator new(32);',
                 '    fnv_scene::shade.Set(replacement);',
                 '    auto* replacement = NewShadeProperty();\n')
