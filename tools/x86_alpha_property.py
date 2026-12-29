"""Use a native Win32 alpha vtable for both stream creation and SDM startup."""
from x86_doors import block, edit
from x86_scene_defaults import ALPHA, SDM
from x86_manager_slots import FACE


def alpha_property(text, path):
    if path == 'include/BSFaceGenManager.h':
        return edit(text, 'FaceGenAlphaProperty', 'NiAlphaProperty', 2)
    if path == FACE:
        text = block(text, 'class FaceGenAlphaProperty\n', 'namespace fnv_00650ea0 {',
                     '#include "NiAlphaProperty.h"\n\n')
        text = edit(text, 'new FaceGenAlphaProperty;', 'new NiAlphaProperty;')
        text = edit(text, 'm_spAlpha->NiAlphaProperty_SetTestMode(4);', 'm_spAlpha->SetTestMode(4);')
        text = block(text, 'struct NPX\n', 'namespace fnv_00655320 {', '''// @fnv 0x00655270
// The temporary pointer on the null-manager path is empty. This read
// borrows the manager's property; neither caller acquires a reference here.
NiAlphaProperty* __cdecl BSFaceGenManager_GetHairTeethAlphaProperty()
{
    return DAT_011d59e8 ? DAT_011d59e8->m_spAlpha.m_pObject : nullptr;
}

''')
        return edit(text, 'NiObject* __cdecl BSFaceGenManager_GetHairTeethAlphaProperty();', '')
    if path == 'src/fallout_shared/speedtree/bstreenode.cpp':
        text = block(text, 'struct FUN_0094db80_shell\n', '// Looks up the node for a type;', '')
        return edit(text, '((FUN_0094db80_shell*)property)->', 'static_cast<NiAlphaProperty*>(property)->')
    if path == 'include/NiAlphaProperty.h':
        text = edit(text, '    virtual void LoadBinary(NiStream& kStream);', '''    const NiRTTI* GetRTTI() const override;
    enum NiProperty::Type GetType() const override;
    NiObject* MakeClone(CloningProcess&) override;
    void LoadBinary(NiStream&) override;
    void SaveBinary(NiStream&) override;
    bool IsEqual(NiObject*) const override;
    void GetViewerStrings(NiViewerStringsArray*) override;''')
        return edit(text, '''    void ForwardCall_00439320();
    void* FUN_004392f0(unsigned int flags);
''', '')
    if path == SDM:
        text = edit(text, 'void __cdecl CreateNiAlphaProperty();',
                    'NiObject* __cdecl CreateNiAlphaProperty();')
        return edit(text, 'FUN_00a64900("NiAlphaProperty", CreateNiAlphaProperty);',
                    'NiStream::RegisterObjectLoader("NiAlphaProperty", CreateNiAlphaProperty);')
    if path == 'src/fallout_shared/multiboundmarkerdata.cpp':
        return block(text, 'struct GlobalObjectO2_00a7b610;', 'struct Call_439090_tgt', '')
    if path in ('src/bsshader/bsfadenode.cpp', 'src/bsshader/distantlodshaderproperty.cpp',
                'src/staging/blk_00ba0000_o2.cpp', 'src/staging/blk_00e80000_o2.cpp'):
        sig = 'inline NiAlphaProperty::NiAlphaProperty()'
        start = text.index(sig)
        return edit(text, text[start:text.index('}', start) + 1], '')
    if path == 'src/staging/blk_00b60000_o2.cpp':
        # 00B61980: retain the local shader-specific view for slot 3, but
        # use the real list lookup and real alpha objects for slot 0.
        text = block(text, 'extern unsigned char vftable_NiAlphaProperty[];',
                     'class B61AVObject : public B61Ref', '#include "NiAlphaProperty.h"\n')
        text = edit(text, '    B61Property* FUN_00a59d30(int iType);', '')
        text = edit(text, 'pkGeom->FUN_00a59d30(3)',
                    'reinterpret_cast<NiAVObject*>(pkGeom)->NiAVObject::GetProperty(3)', 3)
        text = edit(text, 'NiPointer<B61Property> m_sp', 'NiPointer<NiProperty> m_sp', 3)
        return block(text, '            B61Property* resultAlpha =', '            B61Bound kBound =', '''            auto* geometry = reinterpret_cast<NiAVObject*>(pkGeom);
            auto* pkAlpha = static_cast<NiAlphaProperty*>(geometry->GetProperty(NiProperty::ALPHA));
            const unsigned char threshold = pkAlpha ? pkAlpha->m_ucAlphaTestRef : 0;
            if (!pkAlpha)
                pkAlpha = new NiAlphaProperty();
            pkAlpha->m_ucAlphaTestRef = threshold;
            pkAlpha->m_uFlags = (pkAlpha->m_uFlags & 0xf3ff) | 0x1201;
            auto* q = new NiAlphaProperty();
            q->m_ucAlphaTestRef = threshold;
            q->m_uFlags = (q->m_uFlags & 0xf3fe) | 0x1200;
            NiProperty* pkExtra = geometry->GetProperty(NiProperty::STENCIL);
''')
    if path != ALPHA:
        return text
    text = block(text, 'struct EqBase', '#include "fnv_win32_scene_defaults.h"',
                 '#include "fnv_win32_alpha.inl"\n')
    # The old no-argument registration wrapper still has a staging caller.
    # It is separate from the real inherited stream virtual function.
    text = block(text, 'struct NiPropertyCtorStub', 'void __cdecl NiSequenceStreamHelper_RegisterStreamables();',
                 '''// @fnv 0x00a5cef0
void NiAlphaProperty__SDMInit()
{
    fnv_scene::alpha.Set(new NiAlphaProperty());
}

// @fnv 0x00a5ceb0
NiObject* __cdecl CreateNiAlphaProperty()
{
    return new NiAlphaProperty();
}

''')
    return text[:text.index('extern char DAT_011f4404;')]
