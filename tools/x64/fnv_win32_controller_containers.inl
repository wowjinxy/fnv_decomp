#pragma once

#include "NiPointer.h"
#include "NiTPrimitiveArray.h"
#include "fnv_native_allocator.h"

class NiControllerSequence;
using FnvPooledValue = NiControllerSequence*;
#include "fnv_win32_pooled_string_map.inl"
using SequenceMapBase = FnvPooledBase;
using SequenceNameMap = FnvPooledMap;
// A2E7D0 also removes a name through the base in the sibling unit.
template bool SequenceMapBase::RemoveAt(const char*);
template void SequenceMapBase::RemoveAll();

// Manager +34: 01096258, derived from 01096184. The array owns references,
// unlike the map at +50. 00A2EED0 and 00A2EFA0 allocate no initial slots.
#include "fnv_win32_screen_arrays.h"

using SequenceSlot = NiPointer<NiControllerSequence>;
using SequenceSlots = NiTArray<SequenceSlot, NiTNewInterface<SequenceSlot>>;
using SequenceArray = NiTObjectArray<SequenceSlot>;

template<> inline SequenceSlot::NiPointer() : m_pObject(nullptr) {}
template<> inline SequenceSlot::NiPointer(const SequenceSlot& other) : NiPointer(other.m_pObject) {}
template<> SequenceSlots::NiTArray(unsigned capacity, unsigned grow)
{
    m_usMaxSize = static_cast<unsigned short>(capacity);
    m_usGrowBy = static_cast<unsigned short>(grow);
    m_usSize = m_usESize = 0;
    m_pBase = m_usMaxSize ? FnvScreenCamera::Allocate<SequenceSlot>(m_usMaxSize) : nullptr;
}
template<> SequenceArray::NiTObjectArray(unsigned capacity, unsigned grow) : SequenceSlots(capacity, grow) {}
template<> SequenceSlots::~NiTArray() { FnvScreenCamera::Release(m_pBase); }
template<> void SequenceSlots::SetSize(unsigned count) { FnvScreenCamera::Resize(*this, count); }

// A2E620 releases the live range forwards and retains the backing allocation.
template<> void SequenceSlots::RemoveAll()
{
    for (unsigned i = 0; i < m_usSize; ++i)
        m_pBase[i] = SequenceSlot();
    m_usSize = m_usESize = 0;
}

// A47540 returns an owning pointer and does not move another slot into the hole.
template<> SequenceSlot SequenceSlots::RemoveAt(unsigned i)
{
    if (i >= m_usSize)
        return SequenceSlot();
    SequenceSlot result(m_pBase[i].m_pObject);
    m_pBase[i] = SequenceSlot();
    if (result.m_pObject)
        --m_usESize;
    if (i == m_usSize - 1u)
        --m_usSize;
    return result;
}

// 00A2E680: caller grows the array before insertion.
template<> void SequenceSlots::SetAt(unsigned i, const SequenceSlot& p) throw()
{
    FnvScreenCamera::Assign(*this, i, p);
}

// 010976F4 identifies BSAnimNoteListener::BSAnimReceiverType*, not
// BSAnimNoteListener*. The receiver records are freed without a destructor.
class BSAnimNoteListener {
public:
    struct BSAnimReceiverType;
    NiTPrimitiveArray<BSAnimReceiverType*> receivers;
    BSAnimNoteListener();
    ~BSAnimNoteListener();
};
using Receiver = BSAnimNoteListener::BSAnimReceiverType;
using ReceiverSlots = NiTArray<Receiver*, NiTMallocInterface<Receiver*>>;
template<> ReceiverSlots::NiTArray(unsigned capacity, unsigned grow)
{
    m_usMaxSize = static_cast<unsigned short>(capacity);
    m_usGrowBy = static_cast<unsigned short>(grow);
    m_usSize = m_usESize = 0;
    m_pBase = m_usMaxSize ? static_cast<Receiver**>(_NiMalloc_00aa1070(m_usMaxSize * 4)) : nullptr;
}
template<> ReceiverSlots::~NiTArray() { _NiFree_00aa10f0(m_pBase); }
template<> NiTPrimitiveArray<Receiver*>::NiTPrimitiveArray(unsigned capacity, unsigned grow)
    : ReceiverSlots(capacity, grow) {}

// 00A414F0 / 00A41450. The primitive array's destructor frees its buffer
// after the listener has drained its owned receiver records back to front.
BSAnimNoteListener::BSAnimNoteListener() : receivers(0, 1) {}
BSAnimNoteListener::~BSAnimNoteListener()
{
    for (unsigned left = receivers.m_usSize; left; --left) {
        if (!receivers.m_usSize)
            continue;
        auto& slot = receivers.m_pBase[--receivers.m_usSize];
        auto* record = slot;
        slot = nullptr;
        if (record) {
            --receivers.m_usESize;
            g_memoryManager.Deallocate(record);
        }
    }
}
static_assert(sizeof(BSAnimNoteListener) == 0x10);
static_assert(sizeof(SequenceArray) == 0x10);
static_assert(offsetof(SequenceArray, m_usGrowBy) == 14);
