"""Win32 activation call sites for the mapped A34F20 sequence method."""
from x86_curve_owners import definition
from x86_doors import edit

ANIM = 'src/gamebryo2.2/corelibs/nianimation/'
SEQUENCE = ANIM + 'nicontrollersequence.cpp'
MANAGER = ANIM + 'nicontrollermanager.inl'
TILE = 'src/bsmenu/tile3d.cpp'


def sequence_calls(text, path):
    if path == TILE:
        # A20DF5/A20E2D/A211BC call Deactivate via slot +8C. A20E55
        # activates the selected sequence directly, with no transition.
        for method in ('StopSequence', 'ActivateControllerSequence'):
            text = edit(text, definition(text, 'inline bool NiControllerManager::' + method + '('), '')
        text = edit(text, '((NiControllerManager*)pAniManager)->StopSequence((NiControllerSequence*)pCurrentSequence);',
                    '((NiControllerSequence*)pCurrentSequence)->Deactivate(0.0f, false);')
        text = edit(text, '((NiControllerManager*)pAniManager)->StopSequence(pseq);',
                    'pseq->Deactivate(0.0f, false);')
        text = edit(text, 'manager->StopSequence(sequence);', 'sequence->Deactivate(0.0f, false);')
        text = edit(text, '((NiControllerManager*)pAniManager)->ActivateControllerSequence(pseq);',
                    'pseq->StartSequence(0, false, 1.0f, 0.0f, nullptr, false);')
    elif path == MANAGER:
        text = edit(text, 'sequence->Activate((char)priority,', 'sequence->StartSequence((char)priority,')
    elif path == 'src/fallout_shared/animation.cpp':
        text = edit(text, 'anim->Activate(100, true,', 'anim->StartSequence(100, true,')
    elif path == SEQUENCE:
        text = edit(text, 'if (Activate((char)iPriority,', 'if (StartSequence((char)iPriority,')
        # A34F4B checks the remaining chain, A34F57 matches the text keys.
        text = edit(text, '!CanSyncWithSequence(pkPartner)', '!IsNotInChain(pkPartner)')
        text = edit(text, 'if (SetTimeSyncSequence(pkTimeSyncSeq))', 'if (MatchesTextKeys(pkTimeSyncSeq))')
        # A34F71, A3512B and A35231 attach with a signed byte priority.
        text = edit(text, 'SetAnimationCycleType(', 'AttachInterpolators(', 2)
        text = edit(text, 'pkDestSequence->SetPriorityStub(', 'pkDestSequence->AttachInterpolators(')
        # A34FCB / A35003 reach E7EC00 on the playing list at owner +44.
        text = edit(text, definition(text, 'struct SeqPtrArray') + ';', '')
        text = edit(text, definition(text, 'struct ActiveArray') + ';', '')
        text = '#include "fnv_sequence_array.h"\n' + text
        text = edit(text, 'SeqPtrArray m_kPlayingSequences;\n};',
                    '''ActiveArray m_kPlayingSequences;
};
static_assert(offsetof(SeqOwner, m_kPlayingSequences) == 0x44);
static_assert(offsetof(NiControllerSequence, m_pkOwnerManager) == 0x40);
static_assert(offsetof(NiControllerSequence, m_eAnimationState) == 0x44);
static_assert(offsetof(NiControllerSequence, m_pkTimeSyncSequence) == 0x58);''')
        text = edit(text, 'm_kPlayingSequences.AddSeq(this);', 'm_kPlayingSequences.FindOrAdd(this);')
    elif path == 'src/unmapped/nitset.cpp':
        text = edit(text, definition(text, 'struct FUN_00a311e0_s') + ';', '#include "fnv_sequence_array.h"')
        text = edit(text, '_NiMalloc(', '_NiMalloc_00aa1070(', 2)
        text = edit(text, '_NiFree(', '_NiFree_00aa10f0(', 2)
        text = edit(text, 'm_uiElementCount', 'capacity', 2)
        text = edit(text, 'm_uiAllocatedCapacity', 'size')
        text = edit(text, 'm_pBase', 'items', 3)
        text = edit(text, 'unsigned int* pNewBase;', 'void** pNewBase;')
        text = edit(text, '(unsigned int*)_NiMalloc_00aa1070(uiCapacity * 4)',
                    'static_cast<void**>(_NiMalloc_00aa1070(uiCapacity * sizeof(*items)))')
    return text
