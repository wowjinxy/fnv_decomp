"""PC NiSkinData (0109E574) and the two NiSkinInstance operations using it."""
from x86_bound_owners import MAIN
from x86_doors import block, edit
from x86_scene_defaults import SDM


def skin_data(text, path):
    if path == SDM:
        text = edit(text, 'void __cdecl NiSkinData_CreateObject();',
                    'NiObject* __cdecl NiSkinData_CreateObject();')
        return edit(text, 'FUN_00a64900("NiSkinData", NiSkinData_CreateObject);',
                    'NiStream::RegisterObjectLoader("NiSkinData", NiSkinData_CreateObject);')
    if path == 'include/NiSkinData.h':
        text = edit(text, '#include "GO.h"', '#include "NiPointer.h"')
        text = block(text, 'struct SkinMapContext;', '// pdb: class NiSkinData', '\n')
        text = block(text, '    union\n', '    NiSkinData();', '''    NiPointer<NiObject> m_spPartition;
    NiTransform m_kSkinTransform;
    SkinBoneData* m_pBoneData;
    unsigned int m_uiBoneCount;

    static const NiRTTI ms_RTTI;
''')
        return block(text, '    bool MapSkinData(', '};', '''    void FreeWeights();
    void NiSkinData_ComputeBoneBounds(NiPoint3* vertices);
''')
    if path == MAIN + 'niskininstance.cpp':
        text = block(text, 'class NiPtrAssignHelper\n', '// @fnv 0x00a86740', '')
        text = block(text, '    reinterpret_cast<NiPtrAssignHelper*>', '    if (rSkinLink.m_pObject', '''    m_pkSkinMeshPartition = data->m_spPartition.m_pObject;
    auto& rSkinLink = static_cast<NiSkinData*>(m_pSkinData.m_pObject)->m_spPartition;
''')
        return text + '\n#include "fnv_win32_skin_clone_check.inl"\n'
    if path == MAIN + 'nitransform.cpp':
        text = block(text, 'inline void NiBinaryStream::Read(float*', '// @fnv 0x00a86bf0',
                     '#include "fnv_native_stream_bytes.h"\n#include "fnv_win32_skin_points.inl"\n\n')
        text = edit(text, 'stream.m_pkIstr->Read(&m_fScale);', 'FnvStartup::ReadStreamValue(stream, m_fScale);')
        return edit(text, 'stream->m_pkOstr->Write(static_cast<const void*>(&m_fScale));',
                    'FnvStartup::WriteStreamValue(*stream, m_fScale);')
    if path == MAIN + 'niskindata.cpp':
        if text.count('// @fnv ') != 11 or '::NiStricmp(' not in text:
            raise ValueError('Review skin stream and bound routines')
        # Keep the separate A84E70 point-set growth and A853C0 bounds code.
        text = block(text, '#include "niskindata_packet.h"', 'struct S_00a84e70_Pool',
                     '#define FNV64_NIPOINTER_INLINE_BODIES\n#include "fnv_win32_skin_data.inl"\n\n')
        text = block(text, 'template <class T> inline void SkinSaveBinary', 'struct PoolBounds', '')
        text = block(text, '// NiSphere does not yet declare', '// For each bone,', '')
        text = edit(text, 'void SkinDataBounds::NiSkinData_ComputeBoneBounds(',
                    'void NiSkinData::NiSkinData_ComputeBoneBounds(')
        text = block(text, '        reinterpret_cast<BoundBuilder*>(&m_pBoneData[i].m_kBound)\n'
                           '            ->ComputeBoundingSphere', '        points.m_uiItemCount', '''        NiBound bound;
        bound.ComputeBoundingSphere(points.m_uiItemCount, points.m_data);
        bound.Update(bound, m_pBoneData[i].m_kSkinToBoneTransform);
        const auto& c = bound.m_kCenter;
        m_pBoneData[i].m_kBound = {c.x, c.y, c.z, bound.m_fRadius};
''')
        return block(text, '#pragma pack(push, 8)', '#include "fnv_win32_skin_bounds.inl"', '')
    if path == 'src/gamebryo2.2/corelibs/niparticle/nimeshparticlesystem.cpp':
        text = edit(text, 'extern void(__cdecl* DAT_011ac2ac)(char* buffer, const char* message, int value);',
                    '#include "fnv_win32_message_box.h"')
        return edit(text, 'DAT_011ac2ac', 'g_niMessageBox', 2)
    if path == 'src/unmapped/sprintf_o2_variant.cpp':
        text = edit(text, 'const char* pcTitle)', 'const char* pcTitle, int)')
        return '#include "fnv_win32_message_box.h"\n' + text + '''
// 011AC2AC points to AA29E0, which ignores the third argument.
NiMessageBoxCallback g_niMessageBox = NiMessageBoxUtilities_DefaultMessageBox;
'''
    return text
