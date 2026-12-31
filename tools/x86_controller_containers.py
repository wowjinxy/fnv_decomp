"""Native Win32 sequence manager arrays and name index."""
from x86_controller_targets import ANIM
from x86_doors import block, edit
from x86_manager_stream import manager_stream

MANAGER = ANIM + 'nicontrollermanager.cpp'
REMOVE = 'src/staging/blk_00a20000_o2_noehsc_variant.cpp'


def controller_containers(text, path):
    if path == 'include/NiControllerManager.h':
        return edit(text, '    using NiTimeController::Update;', '''    void LoadBinary(NiStream&) override;
    void LinkObject(NiStream&) override;
    bool RegisterStreamables(NiStream&) override;
    void SaveBinary(NiStream&) override;
    bool IsEqual(NiObject*) const override;
    using NiTimeController::Update;''')
    if path == REMOVE:
        text = block(text, '// RemoveAtAndFill at 0x00a47540', '// Gamebryo container accessors',
                     '// 00A2E85E calls 00A47540: leave a hole, do not move the last sequence.\n')
        return edit(text, 'm_kSequences.RemoveAtAndFill(ui);', 'm_kSequences.RemoveAt(ui);')
    if path != MANAGER:
        return text

    # Make the local reference policy visible before instantiating the arrays.
    refs = text[text.index('inline void AcquireSequenceReference('):text.index('// @fnv 0x00a2ec90')]
    text = edit(text, refs, '')
    text = block(text, '// RTTI vftables 0x01096124', 'namespace fnv_00a2ebb0 {',
                 refs + '#include "fnv_win32_controller_containers.inl"\n\n')
    text = block(text, 'template <class TAlloc, class TKEY, class TVAL>\n__forceinline void* NiTMapBase',
                 'struct FNV_Comparable', '')
    text = block(text, '// Visible here for the insertion caller', 'namespace fnv_00a2f170 {', '')
    text = block(text, 'namespace fnv_00a2eb80 {', 'extern "C" void _ReadWriteBarrier(void);', '')
    text = block(text, 'extern int DAT_01096164;', 'struct ItemBinding', '')
    text = block(text, 'extern int ListenerArrayVftable;', 'struct FNV_Comparable', '')
    text = block(text, '__declspec(noinline) NiTPrimitiveArray<BSAnimNoteListener*>* __fastcall ConstructListenerArray(',
                 'template <>\n__declspec(nothrow) unsigned int NiTArray', '')
    text = block(text, 'void* __cdecl _NiMalloc(unsigned int);', 'inline void SetPalette(',
                 'extern void* DAT_0109619c;\n')
    text = block(text, 'inline void InitializeSequenceArray(', 'struct NiListStandin', '')
    text = edit(text, 'InitializeSequenceArray(self->m_kSequenceArray, 0, 10);',
                '::new (&self->m_kSequenceArray) SequenceArray(0, 10);')
    text = edit(text, 'InitializeSequenceMap(&self->m_kStringMap, 0x25);',
                '::new (&self->m_kStringMap) SequenceNameMap(37, false);')
    text = edit(text, '(BSAnimNoteListener*)(pLookupMem ? ConstructListenerArray((NiTPrimitiveArray<BSAnimNoteListener*>*)pLookupMem) : 0)',
                'pLookupMem ? ::new (pLookupMem) BSAnimNoteListener : nullptr')
    text = block(text, 'inline void ClearSequenceArrayStorage(', '// Constructs the controller manager',
                 'extern int DAT_0109619c;\n\n')
    text = block(text, '    NiTObjectArray<NiPointer<NiControllerSequence> >* array = &self->m_kSequenceArray;',
                 '    *(volatile bool*)&self->m_bCumulative', '''    ::new (&self->m_kSequenceArray) SequenceArray(0, 10);
    self->m_kPlayingSequences.m_pBase = nullptr;
    self->m_kPlayingSequences.m_uiAlloced = 0;
    self->m_kPlayingSequences.m_uiUsed = 0;
    ::new (&self->m_kStringMap) SequenceNameMap(37, false);
''')
    text = edit(text, '(BSAnimNoteListener*)ConstructListenerArray((NiTPrimitiveArray<BSAnimNoteListener*>*)i)',
                '::new (i) BSAnimNoteListener')

    # 00A2EBB0 is the non-deleting manager destructor. Embedded arrays and
    # the name table end their lifetimes here; never delete their storage.
    text = block(text, 'namespace fnv_00a2ebb0 {', 'extern NiRTTI DAT_011f36ac;', '''namespace fnv_00a2ebb0 {
extern int DAT_0109619c;
}
static_assert(sizeof(NiControllerManager) == 0x7c);
static_assert(offsetof(NiControllerManager, m_kSequenceArray) == 0x34);
static_assert(offsetof(NiControllerManager, m_kStringMap) == 0x50);
static_assert(offsetof(NiControllerManager, pListener) == 0x64);
static_assert(offsetof(NiControllerManager, m_spControllerManager) == 0x78);

// @fnv 0x00a2ebb0
void __fastcall DestroyControllerManager(NiControllerManager* self)
{
    *(void**)self = &fnv_00a2ebb0::DAT_0109619c;
    self->m_kSequenceArray.RemoveAll();
    self->m_kSequenceSet.m_uiUsed = 0;
    if (auto* listener = self->pListener) {
        listener->~BSAnimNoteListener();
        g_memoryManager.Deallocate(listener);
    }
    if (auto* palette = self->m_spControllerManager.m_pObject)
        palette->DecRefCount();
    FnvScreenCamera::Release(self->m_kSequenceSet.m_pBase);
    self->m_kStringMap.SequenceNameMap::~SequenceNameMap();
    _NiFree_00aa10f0(self->m_kPlayingSequences.m_pBase);
    self->m_kSequenceArray.SequenceArray::~SequenceArray();
    self->NiTimeController::~NiTimeController();
}

''')
    text = block(text, '__declspec(nothrow) void __cdecl _NiFreeAlias(void*);',
                 '// @fnv 0x00a2ef80', 'void __fastcall DestroyControllerManager(NiControllerManager*);\n\n')
    text = edit(text, 'NiTObjectArray_UpdateReferenceState_00a2ebb0(pThis);',
                'DestroyControllerManager(static_cast<NiControllerManager*>(pThis));')
    text = manager_stream(text)
    return edit(text, 'FUN_00aa1460(pThis, size_t{0x7c});',
                'NiMemObject::operator delete(pThis, sizeof(NiControllerManager));')
