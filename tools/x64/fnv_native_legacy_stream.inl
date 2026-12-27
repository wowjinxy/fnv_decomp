#include "TESSaveLoadGame.h"
#include <cstddef>
#include <cstring>

#if defined(_M_IX86)
static_assert(offsetof(TESSaveLoadGame, m_pBuffer) == 0x14);
static_assert(offsetof(TESSaveLoadGame, m_pCurrentlyLoadingFormHeader) == 0x84);
static_assert(offsetof(TESSaveLoadGame, m_pCurrentlySavingFormHeader) == 0x88);

// PC 004FD3C0. Borrowed; the next field is the separate write-side header.
void* TESSaveLoadGame::GetLoadingFormHeader()
{
    return reinterpret_cast<void*>(m_pCurrentlyLoadingFormHeader);
}

// PC 004FD3E0. Also borrowed; this slot is independent of the load path.
void* TESSaveLoadGame::GetSavingFormHeader()
{
    return reinterpret_cast<void*>(m_pCurrentlySavingFormHeader);
}
#endif

// 00825C00 and 00857BD0. This is a byte cursor, not a 32-bit integer.
char* TESSaveLoadGame::GetCurrentPosition() { return m_pBuffer; }
void TESSaveLoadGame::AdvanceBuffer(unsigned int count) { m_pBuffer += count; }

// 008579B0 / 008579E0 use the same overlap-aware copy and then advance.
void TESSaveLoadGame::TESSaveLoadGame_SaveGameDataOLD(void* data, unsigned int count)
{
    std::memmove(m_pBuffer, data, count);
    AdvanceBuffer(count);
}

void TESSaveLoadGame::TESSaveLoadGame_SaveGameDataOLD(void* data, int count)
{
    TESSaveLoadGame_SaveGameDataOLD(data, static_cast<unsigned int>(count));
}

void TESSaveLoadGame::TESSaveLoadGame_SaveGameDataOLD(int* data, int count)
{
    TESSaveLoadGame_SaveGameDataOLD(static_cast<void*>(data), static_cast<unsigned int>(count));
}

void TESSaveLoadGame::TESSaveLoadGame_LoadGameDataOLD(void* data, unsigned int count)
{
    std::memmove(data, m_pBuffer, count);
    AdvanceBuffer(count);
}
