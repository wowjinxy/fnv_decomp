#include "fnv_win32_hk_buffered.h"
#include "hkErrStream.h"
#include "hkClass.h"
#include "hkStatisticsCollector.h"
#include "hkMemoryRouter.h"
#include "hkFileSystem.h"
#include <cstring>
#include <new>

// @fnv 0x00cc00b0
hkOstream::hkOstream(hkStreamWriter* destination) : m_writer(destination)
{
    if (destination)
        destination->addReferenceLockUnchecked();
}

extern hkFileSystem* DAT_01268364;

// @fnv 0x00cc04d0
// The file system transfers its writer reference to the new stream.
hkOstream::hkOstream(const char* filename) : m_writer(DAT_01268364->OpenWriter(filename)) {}

// @fnv 0x00cb1600
// Three two-argument signatures name the same in-place error stream.
// The PC reserves 32 bytes for the 28-byte writer. Placement preserves
// the allocation flags: the extra reference protects nonzero flags.
hkOstream::hkOstream(void* memory, int bytes) throw() : hkOstream(static_cast<hkStreamWriter*>(nullptr))
{
    const int capacity = bytes - 32;
    m_writer = ::new (static_cast<char*>(memory) + capacity)
        hkBufferedStreamWriter(memory, capacity, true);
    m_writer->addReferenceLockUnchecked();
}

hkOstream::hkOstream(char* memory, int bytes) : hkOstream(static_cast<void*>(memory), bytes) {}
hkErrStream::hkErrStream(void* memory, int bytes) throw() : hkOstream(memory, bytes) {}

// @fnv 0x00cc0500
hkOstream::hkOstream(char* memory, int bytes, hkBool string)
    : m_writer(new hkBufferedStreamWriter(memory, bytes, string))
{
}

// @fnv 0x00cc00e0
hkOstream::~hkOstream() throw()
{
    if (m_writer)
        m_writer->removeReferenceLockUnchecked();
}

hkErrStream::~hkErrStream() throw() = default;

// @fnv 0x00cb17b0: compiler supplies the destructor and flag test.
// Only the deleting path passes the stored allocation size to the router.
void hkOstream::operator delete(void* object) noexcept
{
    unsigned short size;
    std::memcpy(&size, static_cast<char*>(object) + offsetof(hkReferencedObject, m_memSizeAndFlags),
                sizeof(size));
    hkMemoryRouter::getInstance().heap().blockFree(object, size);
}

// @fnv 0x00cc04c0
const hkClass* hkOstream::getClassType() const
{
    // FBE250, not the separate parented descriptor at 126EBA0.
    static char name[] = "hkOstream";
    static hkClass descriptor{name, nullptr, sizeof(hkOstream)};
    return &descriptor;
}

// @fnv 0x00cc04a0
void hkOstream::calcContentStatistics(hkStatisticsCollector* collector, const hkClass*) const
{
    collector->addReferencedObject("writer", m_writer, 0);
}
