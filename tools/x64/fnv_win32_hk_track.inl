#include "fnv_win32_hk_byte_array.inl"
#include "hkpAgent1nSector.h"
#include <cstring>
#include <new>

// 0126C308: the header's first word counts used bytes, not agent records.
struct ContactSector {
    unsigned int bytesAllocated;
    unsigned int pad[3];
    unsigned char data[hkpAgent1nSector::NET_SECTOR_SIZE];
};
static_assert(offsetof(ContactSector, data) == 16 && sizeof(ContactSector) == 512);
static_assert(offsetof(DCD6A0Context, m_entries) + offsetof(DCD6A0Entry, m_key) == 0x16dc);
static_assert(sizeof(DCD6A0Entry) == 80);

void* __cdecl Runtime_EvaluateValue_00d32ad0(int, char*);
int __cdecl hkpSaveContactPointsUtil_serializeEntry(CollisionRecordHeader*, char, DCD6A0Context**,
    int*, int*, void**, hkpSerializedTrack1nInfo*);

// DCDF70 copies the entire sector, but scans only the live prefix.
// Child locations are relative to the payload, not to the header.
int __cdecl hkpSaveContactPointsUtil_serialize1nTrack(
    void* track, DCD6A0Context** input, hkpSerializedTrack1nInfo* out)
{
    const auto& sectors = *static_cast<const hkArray<hkpAgent1nSector*>*>(track);
    auto& copies = out->m_sectors;
    auto& children = out->m_subTracks;
    copies.reserve(sectors.getSize());
    for (int i = 0; i < sectors.getSize(); ++i) {
        auto* sector = reinterpret_cast<ContactSector*>(sectors.m_data[i]);
        auto* cursor = sector->data;
        auto* end = cursor + sector->bytesAllocated;
        while (cursor < end) {
            void* trackAddress = nullptr;
            int size = 0, type;
            void* storage = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkpSerializedSubTrack1nInfo));
            auto* child = storage ? ::new(storage) hkpSerializedSubTrack1nInfo : nullptr;
            if (child) child->sectorIndex = -1;
            int result = hkpSaveContactPointsUtil_serializeEntry(
                reinterpret_cast<CollisionRecordHeader*>(cursor), 0, input, &size, &type, &trackAddress, child);
            if (!result && child->m_sectors.getSize()) {
                child->sectorIndex = i;
                child->offsetInSector = static_cast<unsigned char*>(trackAddress) - sector->data;
                if (children.getSize() == children.getCapacity())
                    hkArrayUtil::_reserveMore(hkMemoryRouter::getInstance().heap(), &children, sizeof(child));
                children.m_data[children.m_iElementCount++] = child;
            } else if (child) {
                child->~hkpSerializedSubTrack1nInfo();
                hkMemoryRouter::getInstance().heap().blockFree(child, sizeof(*child));
            }
            if (result) return 1;
            cursor += size;
        }
        if (copies.getSize() == copies.getCapacity())
            hkArrayUtil::_reserveMore(hkMemoryRouter::getInstance().heap(), &copies, sizeof(void*));
        ++copies.m_iElementCount;
        auto* copy = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(ContactSector));
        copies.m_data[i] = static_cast<hkpAgent1nSector*>(copy);
        std::memcpy(copy, sector, sizeof(ContactSector));
    }
    return 0;
}
