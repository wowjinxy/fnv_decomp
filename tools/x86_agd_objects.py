"""Win32 geometry object and packed renderer variant, 0102E274 / 0102E1DC."""
from x86_doors import block, edit
from x86_light_types import MAIN
from x86_scene_defaults import SDM


def agd_objects(text, path):
    if path == SDM:
        for name in ('NiAdditionalGeometryData', 'BSPackedAdditionalGeometryData'):
            text = edit(text, f'void __cdecl {name}_CreateObject();',
                        f'NiObject* __cdecl {name}_CreateObject();')
            call = f'("{name}", {name}_CreateObject);'
            text = edit(text, 'FUN_00a64900' + call, 'NiStream::RegisterObjectLoader' + call)
        return text
    if path == 'include/NiAdditionalGeometryData.h':
        text = edit(text, 'class NiAGDDataBlock;', '''#include "NiTPrimitiveArray.h"
class NiAGDDataBlock;
struct NiAGDDataStream;''')
        text = edit(text, 'size 0x2c (here 0x34)', 'size 0x2c')
        text = edit(text, '    virtual bool IsPacked() const;', '''    NiAdditionalGeometryData();
    ~NiAdditionalGeometryData() override;
    static const NiRTTI ms_RTTI;
    const NiRTTI* GetRTTI() const override;
    void LoadBinary(NiStream&) override;
    void SaveBinary(NiStream&) override;
    bool IsEqual(NiObject*) const override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    bool RemoveDataBlock(unsigned, bool);
    void SetDataStreamCount(unsigned);
    virtual bool IsPacked() const;''')
        text = edit(text, '    bool __thiscall NiAdditionalGeometryData_IsEqual(const NiAdditionalGeometryData*);\n', '')
        text = edit(text, '    void* FUN_00537cb0(unsigned int flags);\n', '')
        return block(text, '    unsigned char unk08[0x24];', '};', '''    unsigned m_uiRevID;
    unsigned short m_usVertexCount;
    unsigned m_uiDataStreamCount;
    NiAGDDataStream* m_aDataStreamEntries;
    unsigned m_uiD3DStream;
    NiTPrimitiveArray<NiAGDDataBlock*> m_aDataBlocks;
''')
    if path == 'include/BSPackedAdditionalGeometryData.h':
        return text[:text.index('    struct NiBSPackedAGDDataBlock')] + '''    static const NiRTTI ms_RTTI;
    const NiRTTI* GetRTTI() const override;
    bool IsPacked() const override;
    NiAGDDataBlock* CreateNiAGDDataBlock() override;
    void LoadBinary(NiStream&) override;
    void SaveBinary(NiStream&) override;
    bool IsEqual(NiObject*) const override;
    void GetViewerStrings(NiViewerStringsArray*) override;

    unsigned m_uiShaderDeclarationIndex = 0;
    unsigned m_uiUnknownValue = 0;
};
'''

    if path == MAIN + 'bspackedadditionalgeometrydata.cpp':
        for key in ('00a7f740', '00a7f780', '00a7f680', '00a7f6e0'):
            if text.count('// @fnv 0x' + key) != 1:
                raise ValueError('Packed AGD unit changed: ' + key)
        return '#include "fnv_win32_agd_packed.inl"\n'
    if path == MAIN + 'console/nibound_console.cpp':
        # Keep the independent NiBound code below the packed buffer methods.
        return block(text, 'extern void* DAT_0109ded8;', 'struct Vec88',
                     '#include "fnv_win32_agd_buffers.inl"\n\n')
    if path == 'src/staging/blk_00a60000_o2.cpp':
        text = block(text, 'struct SceneEntry\n', 'struct BA726A0Entry', '')
        return block(text, 'struct ObjectWriter\n', 'extern int DAT_0109d55c;', '')
    if path == 'src/fallout_shared/tesland_od_variant.cpp':
        # 53A16A gets property 3. At 53A21A the PC calls its slot 39 with
        # the mesh, not NiTimeController's slot 39 (a Boolean predicate).
        text = edit(text, ' vertices->SetGeometry(object);', ''' {
     using BindMesh = void (__thiscall*)(void*, Mesh53*);
     auto** slots = *reinterpret_cast<void***>(vertices);
     reinterpret_cast<BindMesh>(slots[0x9c / 4])(vertices, object);
 }''')
        text = block(text, 'extern const char* const g_011f4aac_arg1;', 'struct FUN_00540800_Class', '')
        text = block(text, 'extern "C" void* BSPackedAdditionalGeometryData_ms_RTTI;',
                     'struct QuantityData', '')
        return block(text, 'class D40NiObject {', 'int TruncateFloatToInt(float value);', '')
    if path == 'src/bsshader/bsshaderpplightingproperty.cpp':
        text = edit(text, 'extern char BSPackedAdditionalGeometryData_ms_RTTI;',
                    '#include "BSPackedAdditionalGeometryData.h"\n')
        text = edit(text, 'bool IsSameKind(void* kind)', 'bool IsSameKind(const void* kind)')
        return edit(text, 'IsSameKind(&BSPackedAdditionalGeometryData_ms_RTTI)',
                    'IsSameKind(&BSPackedAdditionalGeometryData::ms_RTTI)')
    return text
