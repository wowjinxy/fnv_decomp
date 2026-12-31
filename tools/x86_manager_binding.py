"""Win32 scene roots, sequence binding, and manager clone ownership."""
from x86_controller_containers import MANAGER
from x86_controller_targets import ANIM
from x86_doors import block, edit


def manager_binding(text, path):
    if path == 'include/NiControllerManager.h':
        return edit(text, '    using NiTimeController::Update;', '''    NiObject* MakeClone(CloningProcess&) override;
    void ProcessClone(CloningProcess&) override;
    void PostLinkObject(NiStream&) override;
    bool AttachSequence(NiControllerSequence*, const NiFixedString&, bool);
    using NiTimeController::Update;''')
    if path == 'include/NiControllerSequence.h':
        text = edit(text, '    bool Attach(bool pkRoot, NiAVObject* pkObjectPalette, bool aiTransformControllerCount);\n', '')
        text = edit(text, 'bool StoreTargets(bool pkRoot);', 'bool StoreTargets(NiAVObject* pkRoot);')
        return edit(text, 'NiAVObject* pkObjectPalette, int aiTransformControllerCount',
                    'NiAVObjectPalette* pkObjectPalette, int aiTransformControllerCount')
    if path == 'src/fallout_shared/bsanimgroupsequence.cpp':
        return edit(text, 'reinterpret_cast<NiAVObject*>(m_pkOwnerManager->GetStringAtOffset())',
                    'm_pkOwnerManager->GetStringAtOffset()')
    if path == ANIM + 'nicontrollersequence.cpp':
        return bind_root(text)
    if path != MANAGER:
        return text

    text = block(text, '// These ABI adapters cover target/name overloads', '// @fnv 0x00a2e220',
                 'struct ThisCallStub {};\n\n')
    text = block(text, 'class NiShader;', '// @fnv 0x00a2f6c0', BIND)
    text = block(text, 'struct CloningProcess\n{', '// @fnv 0x00a2e420', COPY)
    text = block(text, 'struct CloneProc;', 'typedef NiTPointerMap<NiObject*, NiObject*> CloneMap;', SET)
    text = block(text, 'struct CloneProc\n', 'struct CtrlSeqOwner', PROCESS)
    text = block(text, 'template <class T> class S00a2f170_Ptr', '}  // namespace fnv_00a2f170', '')
    text = edit(text, 'extern S00a2f170_FS DAT_011f49e0;', '')
    text = block(text, '        ((S00a2f170_TmpSet*)&m_kSequenceSet)', '    else\n    {\n        sequence->ClearTargets();',
                 '''        m_kSequenceSet.Add(SequenceSlot(sequence));
        AttachSequence(sequence, NiFixedString(), false);
    }
''')
    return edit(text, '*(S00a2f170_FS*)&sequence->m_kAccumulationRootName = *(S00a2f170_FS*)&m_pkTarget->m_kName;',
                'sequence->m_kAccumulationRootName = m_pkTarget->m_kName;')


def bind_root(text):
    text = edit(text, 'NiAVObject* pkObjectPalette, int aiTransformControllerCount',
                'NiAVObjectPalette* pkObjectPalette, int aiTransformControllerCount')
    text = edit(text, '    BindObj* root;', '    NiAVObjectPalette* palette;')
    text = edit(text, '    virtual bool Supports(BindObj*);', '    virtual bool Supports(NiAVObjectPalette*);')
    text = block(text, 'bool NiControllerSequence::StoreTargets(bool pkRoot)',
                 '    for (unsigned int index = 0; index < m_uiNumControlledBlocks; ++index)', '''
static_assert(offsetof(BindOwner, palette) == 0x78 && offsetof(BindOwner, target) == 0x2c);
static_assert(offsetof(NiControllerSequence, m_pkAccumulationRoot) == 0x60);
bool NiControllerSequence::StoreTargets(NiAVObject* pkRoot)
{
    auto* palette = reinterpret_cast<BindOwner*>(m_pkOwnerManager)->palette;
    if (m_kAccumulationRootName.m_kHandle != NiGlobalStringTable::ms_pcEmptyString)
        m_pkAccumulationRoot = palette->FindAVObject(m_kAccumulationRootName);
    bool added = ResolveTransformInterpolators(pkRoot, palette, 0);
''')
    text = edit(text, 'interpolator->Supports(root)', 'interpolator->Supports(palette)')
    text = edit(text, 'BindObj* object = root->Find(&tag.object);',
                '''auto* object = reinterpret_cast<BindObj*>(
            palette->FindAVObject(reinterpret_cast<const NiFixedString&>(tag.object)));''')
    text = edit(text, '            pkRoot = true;', '            added = true;')
    return edit(text, '''    if (pkRoot)
    {
        bool result;
        ((BindOwner*)m_pkOwnerManager)->target->Update(&result, 1, &pkRoot);
    }''', '''    if (added) {
        bool selective;
        auto* owner = reinterpret_cast<BindOwner*>(m_pkOwnerManager);
        reinterpret_cast<NiAVObject*>(owner->target)->SetSelectiveUpdateFlags(selective, true, added);
    }''')


COPY = '''
#include "fnv_win32_clone_process.h"
class CloningProcess : public FnvCloneState {};
static_assert(sizeof(CloningProcess) == 0x10);
void __fastcall CopyTimeControllerMembers(NiTimeController*, int, NiTimeController*, CloningProcess&);
namespace fnv_00a2efa0 { inline void SetPalette(NiControllerManager*, NiAVObjectPalette*); }

// @fnv 0x00a2f380
void NiControllerManager::CopyMembers(NiControllerManager* dest, CloningProcess* process)
{
    CopyTimeControllerMembers(this, 0, dest, *process);
    dest->m_bCumulative = m_bCumulative;
    for (unsigned i = 0; i < m_kSequenceArray.m_usSize; ++i) {
        if (auto* sequence = m_kSequenceArray.m_pBase[i].m_pObject) {
            auto* clone = static_cast<NiControllerSequence*>(sequence->MakeClone(*process));
            dest->AttachSequence(clone, NiFixedString(), false);
        }
    }
    if (auto* palette = m_spControllerManager.m_pObject)
        fnv_00a2efa0::SetPalette(dest, static_cast<NiAVObjectPalette*>(palette->MakeClone(*process)));
}

'''


BIND = '''
// @fnv 0x00a2f0c0
bool NiControllerManager::AttachSequence(NiControllerSequence* sequence, const NiFixedString& name, bool bind)
{
    if (sequence->m_pkOwnerManager)
        return false;
    sequence->m_pkOwnerManager = this;
    if (!sequence->m_kAccumulationRootName.m_kHandle)
        sequence->m_kAccumulationRootName = m_pkTarget->m_kName;
    if (bind && !sequence->StoreTargets(static_cast<NiAVObject*>(m_pkTarget))) {
        sequence->m_pkOwnerManager = nullptr;
        return false;
    }
    if (name.m_kHandle != NiGlobalStringTable::ms_pcEmptyString)
        sequence->m_kName = name;
    m_kSequenceArray.AddFirstEmpty(SequenceSlot(sequence));
    m_kStringMap.SetAt(sequence->m_kName.m_kHandle, sequence);
    return true;
}

NiControllerManager* __fastcall ConstructControllerManager(NiControllerManager*) throw();

// @fnv 0x00a2f850
NiObject* NiControllerManager::MakeClone(CloningProcess& process)
{
    auto* storage = static_cast<NiControllerManager*>(NiMemObject::operator new(sizeof(NiControllerManager)));
    auto* dest = storage ? ConstructControllerManager(storage) : nullptr;
    CopyMembers(dest, &process);
    return dest;
}

// @fnv 0x00a2e2e0
void NiControllerManager::PostLinkObject(NiStream& stream)
{
    NiTimeController::PostLinkObject(stream);
    auto* root = static_cast<NiAVObject*>(m_pkTarget);
    for (unsigned i = 0; i < m_kSequenceArray.m_usSize; ++i)
        if (auto* sequence = m_kSequenceArray.m_pBase[i].m_pObject)
            sequence->StoreTargets(root);
}

'''


SET = '''
using BlendSequences = NiTSet<SequenceSlot, NiTNewInterface<SequenceSlot>>;
static_assert(offsetof(NiControllerManager, m_kSequenceSet) == 0x6c);
static_assert(offsetof(BlendSequences, m_uiAlloced) == 4 && offsetof(BlendSequences, m_uiUsed) == 8);

// E8E3A0 uses C1D790 with a full 32-bit count (unlike NiTArray).
template<> void BlendSequences::Realloc(unsigned capacity)
{
    if (capacity == m_uiAlloced)
        return;
    auto* slots = capacity ? FnvScreenCamera::AllocateWide<SequenceSlot>(capacity) : nullptr;
    if (capacity)
        for (unsigned i = 0; i < m_uiUsed; ++i)
            slots[i] = m_pBase[i];
    FnvScreenCamera::Release(m_pBase);
    m_pBase = slots;
    m_uiAlloced = capacity;
}

// @fnv 0x00e8ea60
template<> void BlendSequences::Add(const SequenceSlot& sequence)
{
    if (m_uiUsed == m_uiAlloced)
        Realloc(m_uiAlloced ? m_uiAlloced * 2 : 1);
    m_pBase[m_uiUsed++] = sequence;
}

'''


PROCESS = '''
// @fnv 0x00a2f420
void NiControllerManager::ProcessClone(CloningProcess& process)
{
    NiTimeController::ProcessClone(process);
    for (unsigned i = 0; i < m_kSequenceArray.m_usSize; ++i) {
        if (auto* sequence = m_kSequenceArray.m_pBase[i].m_pObject) {
            sequence->ProcessClone(process);
            sequence->StoreTargets(static_cast<NiAVObject*>(m_pkTarget));
        }
    }
    auto* map = process.m_pCloneMap;
    NiObject* clone = nullptr;
    map->GetAt(this, clone);
    auto* dest = static_cast<NiControllerManager*>(clone);
    for (unsigned i = 0; i < m_kSequenceSet.m_uiUsed; ++i) {
        const auto& slot = m_kSequenceSet.m_pBase[i];
        NiObject* replacement;
        if (map->GetAt(slot.m_pObject, replacement))
            dest->m_kSequenceSet.Add(SequenceSlot(static_cast<NiControllerSequence*>(replacement)));
        else
            dest->m_kSequenceSet.Add(slot);
    }
    if (auto* palette = m_spControllerManager.m_pObject)
        palette->ProcessClone(process);
}

'''
