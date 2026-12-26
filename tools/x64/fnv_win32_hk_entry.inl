#include "fnv_win32_hk_byte_array.inl"
#include "havok/hkpSerializedAgentNnEntry.h"
#include <cstring>
#include <new>

using ContactEntry = hkpSerializedAgentNnEntry;
static_assert(sizeof(ContactEntry) == 0x140 && alignof(ContactEntry) == 16);
static_assert(offsetof(ContactEntry, m_bodyA) == 8 && offsetof(ContactEntry, m_agentType) == 0x19);
static_assert(offsetof(ContactEntry, m_atom) == 0x20 && sizeof(hkpSimpleContactConstraintAtom) == 0x30);
static_assert(offsetof(ContactEntry, m_propertiesStream) == 0x50);
static_assert(offsetof(ContactEntry, m_contactPoints) == 0x5c && sizeof(hkContactPoint) == 32);
static_assert(offsetof(ContactEntry, m_cpIdMgr) == 0x68);
static_assert(offsetof(ContactEntry, m_nnEntryData) == 0x74);
static_assert(offsetof(ContactEntry, m_trackInfo) == 0x114);
static_assert(offsetof(ContactEntry, m_endianCheckBuffer) == 0x12c);
static_assert(offsetof(ContactEntry, m_version) == 0x130);
static_assert(sizeof(hkpSerializedTrack1nInfo) == 24 && sizeof(hkpSerializedSubTrack1nInfo) == 32);

// DCE930 leaves agent data and the unused atom fields uninitialized.
hkpSerializedAgentNnEntry::hkpSerializedAgentNnEntry()
    : m_bodyA(nullptr), m_bodyB(nullptr), m_bodyAId(~0ul), m_bodyBId(~0ul),
      m_useEntityIds(false), m_endianCheckBuffer{3, 1, 0, 0}, m_version(1)
{
    m_atom.m_type = 22;
    m_atom.m_info = 0;
    m_atom.unk12 = 3;
    std::memset(&m_atom.unk14, 0, 0x1c);
}

extern "C" ContactEntry* __fastcall SolverEntry_ConstructInPlace(void* storage, void*)
{
    return ::new(storage) ContactEntry;
}

hkpSerializedAgentNnEntry::hkpSerializedAgentNnEntry(FinishingFlag f)
    : hkReferencedObject(f), m_propertiesStream(f), m_contactPoints(f), m_cpIdMgr(f), m_trackInfo(f)
{
    if (f.m_bFinishing)
        m_atom.m_contactPointPropertiesStriding = static_cast<unsigned char>(
            (m_atom.m_numUserDatasForBodyA + m_atom.m_numUserDatasForBodyB + 5) * 4);
}

// E05D10 releases the bodies before the track and the three arrays.
hkpSerializedAgentNnEntry::~hkpSerializedAgentNnEntry() throw()
{
    if (m_bodyA) reinterpret_cast<hkReferencedObject*>(m_bodyA)->removeReference();
    if (m_bodyB) reinterpret_cast<hkReferencedObject*>(m_bodyB)->removeReference();
}

void hkpSerializedAgentNnEntry::operator delete(void* storage)
{
    unsigned short bytes;
    std::memcpy(&bytes, static_cast<char*>(storage) + offsetof(hkReferencedObject, m_memSizeAndFlags), sizeof(bytes));
    hkMemoryRouter::getInstance().heap().blockFree(storage, bytes);
}

// E05C20: when a pointer array is borrowed, its contents are borrowed too.
// Member destructors subsequently free the owned buffers in reverse order.
hkpSerializedTrack1nInfo::~hkpSerializedTrack1nInfo()
{
    if (!(m_sectors.m_iCapacityState & 0x80000000u))
        for (int i = 0; i < m_sectors.m_iElementCount; ++i)
            if (auto* sector = m_sectors.m_data[i])
                hkMemoryRouter::getInstance().heap().blockFree(sector, 0x200);
    if (!(m_subTracks.m_iCapacityState & 0x80000000u))
        for (int i = 0; i < m_subTracks.m_iElementCount; ++i)
            if (auto* child = m_subTracks.m_data[i]) {
                child->~hkpSerializedSubTrack1nInfo();
                hkMemoryRouter::getInstance().heap().blockFree(child, sizeof(*child));
            }
}

void __cdecl cleanupContactTrack(void* storage)
{
    static_cast<hkpSerializedTrack1nInfo*>(storage)->~hkpSerializedTrack1nInfo();
}
