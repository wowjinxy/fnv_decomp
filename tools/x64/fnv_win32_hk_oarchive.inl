#include "hkMemoryRouter.h"
#include <cstring>

static_assert(sizeof(hkOArchive) == 16);
static_assert(offsetof(hkOArchive, m_writer) == 8 && offsetof(hkOArchive, m_byteSwap) == 12);

// @fnv 0x00d60830
hkOArchive::hkOArchive(hkStreamWriter* writer, hkBool swap) : m_writer(writer), m_byteSwap(swap) {
    writer->addReference();
}

// @fnv 0x00d60590
hkOArchive::~hkOArchive() throw() {
    m_writer->removeReference();
}

// @fnv 0x00ddabb0
void hkOArchive::operator delete(void* p) noexcept {
    unsigned short size;
    std::memcpy(&size, static_cast<char*>(p) + offsetof(hkReferencedObject, m_memSizeAndFlags), sizeof(size));
    hkMemoryRouter::getInstance().heap().blockFree(p, size);
}

// @fnv 0x00d607e0
hkBool hkOArchive::isOk() const {
    return m_writer->isOk();
}
