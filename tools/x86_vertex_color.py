"""Native Win32 NiVertexColorProperty and its two verified constructors."""
from x86_doors import block, edit
from x86_scene_defaults import SDM, VERTEX, CONSOLE

HEADER = 'include/NiVertexColorProperty.h'


def vertex_color(text, path):
    if path == SDM:
        text = edit(text, 'void __cdecl NiVertexColorProperty_CreateObject();',
                    'NiObject* __cdecl NiVertexColorProperty_CreateObject();')
        return edit(text, 'FUN_00a64900("NiVertexColorProperty", NiVertexColorProperty_CreateObject);',
                    'NiStream::RegisterObjectLoader("NiVertexColorProperty", NiVertexColorProperty_CreateObject);')
    if path == 'include/NiProperty.h':
        return edit(text, '        FOG = 13,', '        VERTEX_COLOR = 10,  // 00DC9E60; not a scene slot\n        FOG = 13,')
    if path == HEADER:
        text = block(text, '#pragma pack(push, 2)', 'class NiVertexColorProperty : public NiProperty', '')
        text = edit(text, '#pragma pack(pop)', '')
        text = edit(text, 'unsigned short m_uiObjectFlags;', 'unsigned short m_uFlags;')
        return edit(text, '    bool IsVertexColorPropertyEqual(NiObject*);', '''    static const NiRTTI ms_RTTI;
    const NiRTTI* GetRTTI() const override;
    enum NiProperty::Type GetType() const override;
    NiObject* MakeClone(CloningProcess& cloning) override;
    void LoadBinary(NiStream& stream) override;
    void SaveBinary(NiStream& stream) override;
    bool IsEqual(NiObject* other) const override;
    void GetViewerStrings(NiViewerStringsArray* strings) override;''')
    if path == CONSOLE:
        text = block(text, 'extern "C" void* g_011f4430;', 'extern "C" int NiZBufferProperty_ms_RTTI;', '')
        return block(text, '  // The original allocation includes tail padding beyond the shared property layout.',
                     '  properties->SetSlot(p1);', '''  auto* p1 = new NiVertexColorProperty;
  p1->m_uFlags = (p1->m_uFlags & 0xffd7) | 0x10;
''')
    if path == 'src/staging/blk_00a40000_o2.cpp':
        return block(text, '// Constructor of a derived object: base ctor call, then a 16-bit field',
                     'class A5F4D0Property', '')
    if path == VERTEX:
        expected = ['00a5f280', '00a5f090', '00a5f3a0', '00a5f210', '00a5f160', '00a5f0d0', '00a5f2b0']
        if [l[10:] for l in text.splitlines() if l.startswith('// @fnv 0x')] != expected:
            raise ValueError('Review vertex color definitions')
        # Retain the two enum formatters, using AA1070 and A305B0 in both.
        text = block(text, 'extern int DAT_0109b72c;', 'extern "C" size_t __cdecl strlen(', '''
#include "fnv_native_allocator.h"
int __cdecl NiSprintf(char*, unsigned int, const char*, ...);
''')
        text = block(text, 'void* __cdecl NiMalloc(', '// Allocates a buffer and formats name', '')
        text = block(text, 'void* _NiMalloc(', '// Allocates a string of uiLen', '')
        text = edit(text, '(char*)NiMalloc(size)', '(char*)_NiMalloc_00aa1070(size)')
        text = edit(text, '(char*)_NiMalloc(uiLen', '(char*)_NiMalloc_00aa1070(uiLen')
        text = edit(text, 'FUN_00a305b0(buffer,', 'NiSprintf(buffer,', 3)
        text = edit(text, '_NiSprintf(pcString,', 'NiSprintf(pcString,', 4)
        return text[:text.index('namespace f2b {')] + '#include "fnv_win32_vertex_color.inl"\n'
    return text
