"""Win32 NiAVObjectPalette: stream factory, two typed maps, and their verified readers."""
from x86_curve_owners import definition
from x86_doors import block, edit
from x86_scene_defaults import NI, SDM

PALETTE = NI + 'nidefaultavobjectpalette.cpp'
MAP = NI + 'nitfixedstringmap.inl'
MANAGER = NI.replace('/nimain/', '/nianimation/') + 'nicontrollermanager.cpp'


def palette_map(text):
    # Recover typed specializations from the existing matching bodies.
    for signature, shared in (
            ('void NiAVObjectFixedStringMap::GetNext(void*& pos, NiFixedString& key, NiAVObject*& value) const',
             'void NiTFixedStringMapBase<A,V>::GetNext(void*& pos, NiFixedString& key, V& value) const'),
            ('void NiCharFixedStringMap::SetAt(const NiFixedString& key, const char* value)',
             'void NiTFixedStringMapBase<A,V>::SetAt(const NiFixedString& key, V value)'),
            ('void NiAVObjectFixedStringMap::RemoveAll()', 'void NiTFixedStringMapBase<A,V>::RemoveAll()')):
        text = edit(text, signature, shared)
    text = edit(text, 'template<>', 'template<class A, class V>', 3)
    text = block(text, '    char* handle = item->m_key.m_kHandle;', '    value = item->m_val;',
                 '    FnvNif::AssignFixedString(key, item->m_key);\n')
    text = edit(text, '#include "nitfixedstringmap_decls.h"', '''#include "nitfixedstringmap_decls.h"
#include "fnv_win32_palette_map.inl"''')
    # Only request the methods used by these native instances. The generic
    # header also declares unrelated operations supplied by other units.
    text += '''
class NiGlobalConstantEntry;
using ShaderEntryMap = NiTFixedStringMapBase<DFALL<NiTMapItem<NiFixedString, NiGlobalConstantEntry*>>, NiGlobalConstantEntry*>;
class NiMaterial;
using MaterialMapBase = NiTFixedStringMapBase<DFALL<NiTMapItem<NiFixedString, NiMaterial*>>, NiMaterial*>;
'''
    for base, value in (('NiAVObjectFixedStringMap', 'NiAVObject*'), ('NiCharFixedStringMap', 'const char*'),
                        ('ShaderEntryMap', 'NiGlobalConstantEntry*'), ('MaterialMapBase', 'NiMaterial*')):
        text += f'''
template class NiTFixedStringMap<{value}>;
template void {base}::SetAt(const NiFixedString&, {value});
template void {base}::RemoveAll();
template void* {base}::GetFirstPos() const;
template void {base}::GetNext(void*&, NiFixedString&, {value}&) const;
'''
    return text + '''
template bool NiAVObjectFixedStringMap::GetAt(const NiFixedString&, NiAVObject*&) const;
template bool NiAVObjectFixedStringMap::RemoveAt(const NiFixedString&);
template bool ShaderEntryMap::GetAt(const NiFixedString&, NiGlobalConstantEntry*&) const;
template bool ShaderEntryMap::RemoveAt(const NiFixedString&);
template bool MaterialMapBase::GetAt(const NiFixedString&, NiMaterial*&) const;
template bool MaterialMapBase::RemoveAt(const NiFixedString&);
'''


def av_palette(text, path):
    if path == MAP:
        return palette_map(text)
    if path == 'include/NiAVObjectPalette.h':
        return block(text, '    virtual NiAVObject* FindAVObject(', '\n};', '''    static const NiRTTI ms_RTTI;
    const NiRTTI* GetRTTI() const override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    virtual NiAVObject* FindAVObject(const NiFixedString&) = 0;
    virtual void AddNamedAVObject(const NiFixedString&, NiAVObject*) = 0;''')
    if path == 'include/NiDefaultAVObjectPalette.h':
        text = edit(text, '#include "NiTFixedStringMap_NiAVObject___.h"', '#include "NiTFixedStringMap.h"')
        return block(text, '    virtual void LoadBinary(NiStream&);', '    NiAVObject* m_pkScene;', '''    explicit NiDefaultAVObjectPalette(NiAVObject* scene = nullptr, unsigned size = 37);
    ~NiDefaultAVObjectPalette() override;
    static const NiRTTI ms_RTTI;
    const NiRTTI* GetRTTI() const override;
    NiObject* MakeClone(CloningProcess&) override;
    void LoadBinary(NiStream&) override;
    void LinkObject(NiStream&) override;
    bool RegisterStreamables(NiStream&) override;
    void SaveBinary(NiStream&) override;
    bool IsEqual(NiObject*) const override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    void ProcessClone(CloningProcess&) override;
    NiAVObject* FindAVObject(const NiFixedString&) override;
    void AddNamedAVObject(const NiFixedString&, NiAVObject*) override;
    virtual void SetScene(NiAVObject*);
    virtual NiAVObject* GetScene();
    void ResetAndFillFromScenegraph();

    NiTFixedStringMap<NiAVObject*> m_kObjectMap;
''')
    if path == NI + 'niavobjectpalette.cpp':
        return '''#include "NiAVObjectPalette.h"
#include "NiViewerStrings.h"
#include "NiRTTI.h"

const NiRTTI NiAVObjectPalette::ms_RTTI("NiAVObjectPalette", &NiObject::ms_RTTI);
const NiRTTI* NiAVObjectPalette::GetRTTI() const { return &ms_RTTI; }

// @fnv 0x00a88a70
void NiAVObjectPalette::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiObject::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
}
'''
    if path == SDM:
        text = edit(text, 'void __cdecl NiDefaultAVObjectPalette_CreateObject();',
                    'NiObject* __cdecl NiDefaultAVObjectPalette_CreateObject();')
        return edit(text, 'FUN_00a64900("NiDefaultAVObjectPalette", NiDefaultAVObjectPalette_CreateObject);',
                    'NiStream::RegisterObjectLoader("NiDefaultAVObjectPalette", NiDefaultAVObjectPalette_CreateObject);')
    if path == PALETTE:
        emitter = text[text.index('struct BC1F550Point3'):text.index('class CloningProcess\n')]
        register = definition(text, 'bool NiDefaultAVObjectPalette::RegisterStreamables(')
        return ('#include "NiTArray.h"\n' + emitter
                + '#include "fnv_win32_palette.inl"\n' + register + '\n')
    return palette_consumers(text, path)


def palette_consumers(text, path):
    if path == 'src/staging/blk_00c80000_o2.cpp':
        # This viewer previously borrowed the palette file's inline SetAt.
        # Keep SetSize and Add local to the Havok array's own layout.
        return edit(text, '    void SetAt(unsigned int uiIndex, char*& element);', '''    void SetAt(unsigned int i, char*& value)
    {
        const bool occupied = i < m_usSize && m_pBase[i] != nullptr;
        if (i >= m_usSize)
            m_usSize = static_cast<unsigned short>(i + 1);
        if (value && !occupied)
            ++m_usESize;
        else if (!value && occupied)
            --m_usESize;
        m_pBase[i] = value;
    }''')
    if path == 'src/staging/blk_00a60000_o2.cpp':
        # A6EA00 and A6F000 now use the native map and palette destructors.
        text = block(text, 'extern int DAT_0109ca08;', 'extern int DAT_0109cd44;',
                     'extern MemoryManager _g_memoryManager;\nvoid _NiFree(void* p);\n')
        return block(text, 'void* __cdecl NiMallocA6F(', 'extern "C" int __cdecl tolower(int);', '')
    if path == MANAGER:
        text = block(text, 'extern int DAT_01096114;\nextern int DAT_0109618c;\nextern int DAT_01096284;\n\nvoid __fastcall _Call_a5d3a0',
                     'void __fastcall NiTObjectArray_UpdateReferenceState_00a2ebb0(void* pThis);',
                     '#include "NiDefaultAVObjectPalette.h"\n__declspec(nothrow) void __cdecl _NiFreeAlias(void*);\n')
        text = block(text, 'extern const char g_011f4a04_arg1[];', '// @fnv 0x00a2e420', '')
        text = block(text, 'struct GlobalObjectO2_00a7b610\n', 'class NiShader;', '')
        text = block(text, 'namespace fnv_00a2eb40 {', 'namespace fnv_00a2efa0 {', '')
        text = block(text, 'struct CtrlRefObj\n', 'inline void InitializeSequenceArray(', '''inline void SetPalette(NiControllerManager* self, NiAVObjectPalette* replacement)
{
    auto& slot = self->m_spControllerManager.m_pObject;
    if (slot == replacement)
        return;
    if (slot)
        slot->DecRefCount();
    slot = replacement;
    if (slot)
        slot->IncRefCount();
}
''')
        text = block(text, '    void* pControllerMem = BSFadeNode::operator new(0x1c);',
                     '    void* pLookupMem = ', '''    SetPalette(self, new NiDefaultAVObjectPalette(static_cast<NiAVObject*>(pkTarget), 0x4f));
''')
        text = block(text, 'struct FnvStandInB\n', '// @fnv 0x00a2f610', '')
        text = block(text, '    NiRefObject* pNewPalette;', '\n    return true;\n}\n\nextern int ListenerArrayVftable;',
                     '    fnv_00a2efa0::SetPalette(self, new NiDefaultAVObjectPalette(static_cast<NiAVObject*>(self->m_pkTarget), 0x25));')
        return block(text, '        NiAVObjectPalette* replacement = source->FUN_00a64620();',
                     '\n    }\n}\n\nstruct NiCtrlVt', '''        auto* stream = reinterpret_cast<NiStream*>(source);
        fnv_00a2efa0::SetPalette(self, static_cast<NiAVObjectPalette*>(stream->DeserializeObject()));''')
    if path == 'src/fallout_shared/bsanimgroupsequence.cpp':
        return edit(text, 'object->vf38()->GetObjectByName(', 'object->GetScene()->GetObjectByName(')
    if path == 'src/fallout_shared/tesnpc.cpp':
        return edit(text, 'void AddObjectToPalette(NiNode*, NiDefaultAVObjectPalette*);',
                    'void AddObjectToPalette(NiAVObject*, NiDefaultAVObjectPalette*);')
    if path == 'src/fallout_shared/animation.cpp':
        text = block(text, 'ResetPalette* __cdecl CastPalette(', '\nextern int NiDefaultAVObjectPalette_ms_RTTI,', '')
        text = edit(text, 'extern int NiDefaultAVObjectPalette_ms_RTTI, resetControllerRTTI,', 'extern int resetControllerRTTI,')
        text = edit(text, 'ResetPalette* castPalette3 = CastPalette(&NiDefaultAVObjectPalette_ms_RTTI, paletteVal);',
                    'auto* castPalette3 = static_cast<NiDefaultAVObjectPalette*>(static_cast<NiObject*>(paletteVal)->DynamicCast(&NiDefaultAVObjectPalette::ms_RTTI));')
    elif path == 'src/fallout/interface/menus/racesexmenu.cpp':
        text = block(text, 'extern unsigned NiDefaultAVObjectPalette_ms_RTTI;', 'void __cdecl FUN_00b57e30(', '')
        text = edit(text, 'ObjectB50* object = NiObject_DynamicCast(&NiDefaultAVObjectPalette_ms_RTTI, a);',
                    'auto* object = static_cast<NiDefaultAVObjectPalette*>(static_cast<NiObject*>(a)->DynamicCast(&NiDefaultAVObjectPalette::ms_RTTI));')
    elif path == MANAGER.replace('manager.cpp', 'sequence.cpp'):
        text = edit(text, 'DAT_011f36e4, NiDefaultAVObjectPalette_ms_RTTI, g_011f36ec;', 'DAT_011f36e4, g_011f36ec;')
        text = block(text, 'static bool IsKind31910(', 'static void Retain31910(', '')
        text = edit(text, 'IsKind31910(root, &NiDefaultAVObjectPalette_ms_RTTI)',
                    'reinterpret_cast<NiObject*>(root)->DynamicCast(&NiDefaultAVObjectPalette::ms_RTTI)')
    else:
        return text
    return '#include "NiDefaultAVObjectPalette.h"\n' + text
