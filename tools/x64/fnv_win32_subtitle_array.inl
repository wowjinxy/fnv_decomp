// PC 010738CC. The HUD owns the records. This array owns just the pointer buffer.
#include "fnv_win32_trivial_array.h"
#include "BSSimpleArray.h"

using SubtitlePointers = BSSimpleArray<HUDMainMenu__SubtitleData*, 1024>;
using SubtitleEntry = HUDMainMenu__SubtitleData*;
static_assert(sizeof(SubtitlePointers) == 16 && sizeof(SubtitleEntry) == 4);
static_assert(offsetof(SubtitlePointers, pBuffer) == 4 &&
              offsetof(SubtitlePointers, iSize) == 8 &&
              offsetof(SubtitlePointers, SimpleArrayStorage) == 12);

template<> SubtitleEntry* SubtitlePointers::_Allocate(unsigned count) {
    return static_cast<SubtitleEntry*>(FormHeap_Allocate(count * sizeof(SubtitleEntry)));
}
template<> void SubtitlePointers::_Deallocate(SubtitleEntry* buffer) {
    FormHeapFreeAndLog_00401030(buffer);
}
template<> SubtitleEntry* SubtitlePointers::_Reallocate(SubtitleEntry* buffer, unsigned count) {
    return static_cast<SubtitleEntry*>(Reallocate(buffer, count * sizeof(SubtitleEntry)));
}

// 006B3EB0 and 008454F0: placement initialization and destruction are
// empty for pointers. Neither operation touches the objects themselves.
template<> void SubtitlePointers::_InitialSetup(unsigned capacity, unsigned initialSize) {
    pBuffer = nullptr;
    iSize = SimpleArrayStorage = 0;
    if (initialSize > capacity) capacity = initialSize;
    if (capacity) {
        pBuffer = _Allocate(capacity);
        SimpleArrayStorage = capacity;
    }
    iSize = initialSize;
}
template<> void SubtitlePointers::Clear(bool freeBuffer) {
    if (!pBuffer) return;
    if (freeBuffer) {
        _Deallocate(pBuffer);
        pBuffer = nullptr;
        SimpleArrayStorage = 0;
    }
    iSize = 0;
}

// 007CB2E0 -> 00761540. At capacity the entire buffer is retained, so
// 0042FC00 uses virtual slot +0xC, not the partial-copy allocation path.
template<> unsigned SubtitlePointers::Add(SubtitleEntry& value) {
    if (iSize == SimpleArrayStorage) {
        const unsigned capacity = SimpleArrayStorage;
        if (capacity == 0) {
            pBuffer = _Allocate(4);
            SimpleArrayStorage = 4;
        } else {
            const unsigned next = capacity > 1024 ? capacity + 1024 : capacity * 2;
            pBuffer = _Reallocate(pBuffer, next);
            SimpleArrayStorage = next;
        }
    }
    const unsigned index = iSize++;
    pBuffer[index] = value;
    return index;
}
