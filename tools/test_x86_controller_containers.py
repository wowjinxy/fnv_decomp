"""Win32 sequence slots and borrowed names using the game's native allocator."""
from test_x86_actor_stop import ROOT, method, source
from test_x86_pair_map import check
from x86_controller_containers import MANAGER, REMOVE


def run():
    unit = source(MANAGER)
    for token in ('DAT_01096258', 'DAT_01096184', 'DAT_01096124', 'DAT_01096260',
                  'DAT_01096144', 'DAT_01096164', 'ListenerArrayVftable', 'RemoveAtAndFill'):
        assert token not in unit
    assert unit.count('::new (&self->m_kSequenceArray) SequenceArray(0, 10);') == 2
    assert unit.count('::new (&self->m_kStringMap) SequenceNameMap(37, false);') == 2
    assert 'm_kSequences.RemoveAt(ui);' in source(REMOVE)
    refs = unit[unit.index('inline void AcquireSequenceReference('):
                unit.index('#include "fnv_win32_controller_containers.inl"')]
    code = '\n'.join([r'''
#include <cassert>
#include <cctype>
#include <intrin.h>
#include "MemoryManagerGlobals.h"
#include "fnv_native_pointer_pool.inl"
#include "NiPointer.h"
#define FnvWin32InterlockedIncrement _InterlockedIncrement
#define FnvWin32InterlockedDecrement _InterlockedDecrement
static int released[12], count;
struct NiRefObject {
    long m_uiRefCount=0;
    int id;
    void DeleteThis() { assert(!m_uiRefCount); released[count++]=id; }
};
struct NiControllerSequence : NiRefObject {
    explicit NiControllerSequence(int n) { id=n; }
};
''', refs, '#include "fnv_win32_controller_containers.inl"',
        method(source('src/gamebryo2.2/corelibs/nisystem/console/nisystem.cpp'), 'int NiStricmp('),
        unit[unit.index('// @fnv 0x00a2ec90'):unit.index('namespace fnv_00a2f170 {')],
        r'''
int main()
{
    NiControllerSequence first(1), second(2), third(3);
    SequenceArray a(0, 10);
    assert(!a.m_pBase && !a.m_usSize && !a.m_usESize && !a.m_usMaxSize && a.m_usGrowBy==10);
    assert(a.AddFirstEmpty(SequenceSlot())==~0u);
    assert(a.AddFirstEmpty(SequenceSlot(&first))==0);
    assert(a.AddFirstEmpty(SequenceSlot(&second))==1);
    assert(a.AddFirstEmpty(SequenceSlot(&third))==2);
    assert(a.m_usMaxSize==10 && a.m_usSize==3 && a.m_usESize==3);
    assert(reinterpret_cast<unsigned*>(a.m_pBase)[-1]==10);
    assert(first.m_uiRefCount==1 && second.m_uiRefCount==1 && third.m_uiRefCount==1);
    {
        auto owned=a.RemoveAt(1);
        assert(owned.m_pObject==&second && second.m_uiRefCount==1);
        assert(a.m_usSize==3 && a.m_usESize==2 && !a.m_pBase[1].m_pObject);
        assert(a.m_pBase[2].m_pObject==&third && !a.RemoveAt(8).m_pObject);
        assert(a.AddFirstEmpty(owned)==1 && second.m_uiRefCount==2);
    }
    auto* old=a.m_pBase;
    a.SetSize(2);
    assert(a.m_usMaxSize==2 && a.m_usSize==2 && a.m_usESize==2);
    assert(!FnvMemory::Size(reinterpret_cast<unsigned*>(old)-1));
    assert(first.m_uiRefCount==1 && second.m_uiRefCount==1);
    assert(count==1 && released[0]==3);
    auto* slots=a.m_pBase;
    a.RemoveAll();
    assert(slots==a.m_pBase && !a.m_usSize && !a.m_usESize);
    assert(count==3 && released[1]==1 && released[2]==2);
    a.SetSize(0);
    assert(!a.m_pBase && count==3);

    NiControllerSequence left(4), right(5);
    char one[]="same", two[]="same";
    {
        SequenceNameMap names(37, false);
        assert(!names.m_bCopy && names.m_uiHashSize==37 && !names.m_kItemCount.m_uiCount);
        for (unsigned i=0; i<37; ++i) assert(!names.m_ppkHashTable[i]);
        char high[]={char(0xff),0};
        assert(names.KeyToHashIndex(high)==~0u%37);
        names.SetAt(one, &left);
        names.SetAt(two, &right);
        auto* node=names.m_ppkHashTable[names.KeyToHashIndex(one)];
        assert(names.m_kItemCount.m_uiCount==1 && node->m_key==two && node->m_val==&right);
        NiControllerSequence* result=nullptr;
        assert(names.GetAt(one,result) && result==&right && names.RemoveAt(one));
        assert(!names.GetAt(two,result) && !names.m_kItemCount.m_uiCount);
        names.SetAt("a", &left);
        names.SetAt("as", &right);
        assert(names.KeyToHashIndex("a")==names.KeyToHashIndex("as"));
        assert(names.GetAt("a", result) && result==&left);
    }
    assert(!left.m_uiRefCount && !right.m_uiRefCount && count==3);

    auto* x=static_cast<Receiver*>(g_memoryManager.Allocate(8));
    auto* y=static_cast<Receiver*>(g_memoryManager.Allocate(8));
    Receiver** buffer;
    {
        BSAnimNoteListener listener;
        auto& r=listener.receivers;
        assert(!r.m_usSize && !r.m_pBase && r.m_usGrowBy==1);
        buffer=r.m_pBase=static_cast<Receiver**>(_NiMalloc_00aa1070(12));
        buffer[0]=x;
        buffer[1]=nullptr;
        buffer[2]=y;
        r.m_usSize=r.m_usMaxSize=3;
        r.m_usESize=2;
    }
    assert(!FnvMemory::Size(x) && !FnvMemory::Size(y) && !FnvMemory::Size(buffer));
}
'''])
    check('controller_containers', code, headers=('include/NiTMapStorage.inl', 'include/NiTMapIteration.inl'),
          native_allocator=True, companions=((ROOT / 'tools/x64/fnv_native_global_new.cpp').read_text(),))


if __name__ == '__main__':
    run()
