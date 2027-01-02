"""Win32 BSPSysMultiTargetEmitterCtlr: one typed owner per mapped method."""
from x86_doors import block, edit
from x86_scene_owners import OWNER, VARIANTS, OB1, EHS, RTM


HEADER = '''#pragma once
#include "NiPSysEmitterCtlr.h"
class BSMasterParticleSystem;

class BSPSysMultiTargetEmitterCtlr : public NiPSysEmitterCtlr
{
public:
    static const NiRTTI ms_RTTI;
    BSPSysMultiTargetEmitterCtlr();
    BSPSysMultiTargetEmitterCtlr(const char*, BSMasterParticleSystem*, unsigned short);
    ~BSPSysMultiTargetEmitterCtlr() override;
    const NiRTTI* GetRTTI() const override;
    NiObject* MakeClone(CloningProcess&) override;
    void LoadBinary(NiStream&) override;
    void LinkObject(NiStream&) override;
    bool RegisterStreamables(NiStream&) override;
    void SaveBinary(NiStream&) override;
    bool IsEqual(NiObject*) const override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    void ProcessClone(CloningProcess&) override;
    void Update(NiUpdateData&) override;
    void CopyMemberData(BSPSysMultiTargetEmitterCtlr*, CloningProcess&);
    void EmitParticles(float, float, float, float, float, float);

    BSMasterParticleSystem* m_pkMaster; // borrowed
    unsigned short m_usMaxFullEmitters;
};

NiObject* __cdecl BSPSysMultiTargetEmitterCtlr_CreateObject();
'''

CHECK = '''// @fnv 0x00c5e010
bool __cdecl Runtime_ProcessEntries_00c5e010(int object)
{
    auto* node = reinterpret_cast<NiObjectNET*>(object);
    for (auto* ctlr = node->m_spControllers; ctlr; ctlr = ctlr->m_spNext.m_pObject)
        if (ctlr->GetRTTI() == &BSPSysMultiTargetEmitterCtlr::ms_RTTI)
            return true;
    return false;
}

'''


def multi_emitter(text, path):
    if path == 'include/BSPSysMultiTargetEmitterCtlr.h':
        if text.count('virtual void LinkObject(NiStream& kStream);') != 1:
            raise ValueError('Recheck multi-target emitter header')
        return HEADER
    if path == OWNER:
        # C46E70 stores A7D5E0's returned string in the same pointer array.
        text = edit(text, 'unsigned int __cdecl NiGetViewerString_00a7d5e0(const char* pcPrefix, const char* pcValue);', '')
        text = edit(text, 'unsigned int value = NiGetViewerString_00a7d5e0(', 'char* value = NiGetViewerString_00a7d5e0(')
        text = edit(text, '((NiTPrimitiveArray<unsigned int>*)apStrings)->AddFirstEmpty(value);',
                    '((NiTPrimitiveArray<unsigned int>*)apStrings)->AddFirstEmpty(reinterpret_cast<unsigned int>(value));')
        text = block(text, '// @fnv 0x00c5cc90', 'extern int DAT_010c2e7c;',
                     '#include "fnv_win32_multi_emitter.inl"\n\n')
        for begin, end in (
            ('struct FUN_00c1c280_class {', 'struct FUN_00c5ced0 :'),
            ('struct FUN_00c5cc30_class {', 'char* __cdecl NiViewerStrings_NiGetViewerString_Title(char const*);'),
            ('// 0x00c5cb20 copies the multi-target count', 'struct FUN_00c5d260_view {'),
            ('// Constructor: member routine that installs the class vtable pointer into', 'struct EmitterObjectStub {'),
            ('unsigned int __cdecl NiGetViewerString_00a7d5a0(const char* pcPrefix, int pvValue);',
             'struct Node_00c5e080 {'),
        ):
            text = block(text, begin, end, '')
        return block(text, 'extern int g_01203340;', 'struct Walk_TreeNode_cls', CHECK)
    if path in VARIANTS:
        text = edit(text, 'extern int g_01203340;', '', 2)
        if path in (EHS, OB1, RTM):
            old = 'BSPSysMultiTargetEmitterCtlr' if path == EHS else 'BC5CBB0Object'
            text = edit(text, old + '* __cdecl BSPSysMultiTargetEmitterCtlr_CreateObject();', '')
        if path == OB1:
            text = block(text, 'double __cdecl FUN_00ec9130(double x, double y);',
                         'inline IDirect3DDevice9* GetD3DDevice(NiDX9Renderer* renderer)',
                         '#include "fnv_win32_multi_emission.inl"\n\n')
    return text
