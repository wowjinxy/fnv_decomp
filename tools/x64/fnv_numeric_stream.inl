// PC 00861B70 / 00861C00: this table stores 32-bit form IDs, not
// TESForm pointers or the separate 16-bit world-space indices.
#include <cstring>
#include <cstddef>
#include "NiTLargePrimitiveArray.h"
#include "NiTMallocInterface.h"

static_assert(offsetof(TESSaveLoadGame, m_pNumericIDArray) == 0x78);
static_assert(offsetof(TESSaveLoadGame, m_pWorldSpaceIDArray) == 0x7c);
static_assert(offsetof(TESSaveLoadGame, m_bUseNumericIDArray) == 0x81);
extern TESDataHandler* g_dataHandler;

unsigned TESSaveLoadGame::AddNumericIDToArray(unsigned id)
{
    if (::g_dataHandler->FormIDExists(id))
        return id;
    const unsigned count = m_pNumericIDArray->m_uiSize;
    for (unsigned i = 0; i < count; ++i)
        if (m_pNumericIDArray->m_pBase[i] == id)
            return i;
    return m_pNumericIDArray->Add(static_cast<const unsigned&>(id));
}

unsigned TESSaveLoadGame::GetNumericIDFromArray(unsigned index)
{
    if (::g_dataHandler->FormIDExists(index))
        return index;
    // 00861C38 includes equality. Do not silently change the PC boundary.
    if (index > m_pNumericIDArray->m_uiSize)
        return 0;
    return m_pNumericIDArray->m_pBase[index];
}

// 00861C60 / 00861CD0: world-space IDs have no generated-ID bypass.
unsigned short TESSaveLoadGame::AddWorldSpaceIDToArray(unsigned id)
{
    const unsigned count = m_pWorldSpaceIDArray->m_uiSize;
    for (unsigned i = 0; i < count; ++i)
        if (m_pWorldSpaceIDArray->m_pBase[i] == id)
            return static_cast<unsigned short>(i);
    return static_cast<unsigned short>(m_pWorldSpaceIDArray->Add(static_cast<const unsigned&>(id)));
}

unsigned TESSaveLoadGame::GetWorldSpaceIDFromArray(unsigned short index)
{
    if (index > m_pWorldSpaceIDArray->m_uiSize)
        return 0;
    return m_pWorldSpaceIDArray->m_pBase[index];
}

// 00574900
bool TESSaveLoadGame::GetUseNumericIDArray()
{
    return m_bUseNumericIDArray;
}

// 00857A10: encode whole words only. The source can be unaligned.
void TESSaveLoadGame::TESSaveLoadGame_SaveNumericID(void* src, unsigned size)
{
    const char* bytes = static_cast<const char*>(src);
    for (unsigned i = 0; i < size / 4; ++i)
    {
        unsigned id;
        std::memcpy(&id, bytes + i * 4, sizeof(id));
        if (GetUseNumericIDArray())
            id = AddNumericIDToArray(id);
        std::memmove(m_pBuffer, &id, sizeof(id));
        AdvanceBuffer(4);
    }
}

// 00857AA0: preserve trailing bytes and report any nonzero ID lost.
bool TESSaveLoadGame::LoadNumericID(void* dst, unsigned size)
{
    bool lost = false;
    std::memmove(dst, m_pBuffer, size);
    if (GetUseNumericIDArray())
    {
        char* bytes = static_cast<char*>(dst);
        for (unsigned i = 0; i < size / 4; ++i)
        {
            unsigned index;
            std::memcpy(&index, bytes + i * 4, sizeof(index));
            unsigned id = GetNumericIDFromArray(index);
            if (index && !id)
                lost = true;
            std::memcpy(bytes + i * 4, &id, sizeof(id));
        }
    }
    AdvanceBuffer(size);
    return lost;
}
