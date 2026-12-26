#include "fnv_win32_hk_endian.h"
#include "havok/hkpSerializedAgentNnEntry.h"
#include <cstring>

static_assert(offsetof(hkpSerializedAgentNnEntry, m_atom) == 0x20);
static_assert(offsetof(hkpSimpleContactConstraintAtom, m_numUserDatasForBodyA) == 8);
static_assert(offsetof(hkpSimpleContactConstraintAtom, m_contactPointPropertiesStriding) == 10);
static_assert(offsetof(hkpSerializedAgentNnEntry, m_propertiesStream) == 0x50);
static_assert(offsetof(hkpSerializedAgentNnEntry, m_nnEntryData) == 0x74);
static_assert(offsetof(hkpSerializedAgentNnEntry, m_trackInfo) == 0x114);
static_assert(offsetof(hkpSerializedAgentNnEntry, m_endianCheckBuffer) == 0x12c);

static void swapContactWord(unsigned char* p)
{
    const unsigned char a = p[0], b = p[1];
    p[0] = p[3];
    p[1] = p[2];
    p[2] = b;
    p[3] = a;
}

// E062A0. The PC count comes from body A twice, not the sum of A and B.
void __cdecl swapContactEndian(void* collisionInput, hkpSerializedAgentNnEntry* saved)
{
    int consumed;
    bool nested;
    ProcessInput(static_cast<Context**>(collisionInput), reinterpret_cast<Input*>(saved->m_nnEntryData),
                 &saved->m_trackInfo, true, &consumed, &nested);
    int stride = saved->m_atom.m_contactPointPropertiesStriding;
    int count = saved->m_propertiesStream.getSize() / stride;
    const unsigned int marker = 0x103;
    std::memcpy(saved->m_endianCheckBuffer, &marker, sizeof(marker));
    for (int i = 0; i < count; ++i) {
        auto* record = saved->m_propertiesStream.m_data + i * stride;
        swapContactWord(record + 16);
        swapContactWord(record);
        swapContactWord(record + 4);
        swapContactWord(record + 8);
        for (int j = 0; j < 2 * saved->m_atom.m_numUserDatasForBodyA; ++j)
            swapContactWord(record + 20 + j * 4);
    }
}

// Preserve the matching unit's original external signature for older callers.
struct S_00e062a0_Mesh;
void __cdecl SwapMeshRecords(void* context, S_00e062a0_Mesh* entry)
{
    swapContactEndian(context, reinterpret_cast<hkpSerializedAgentNnEntry*>(entry));
}
