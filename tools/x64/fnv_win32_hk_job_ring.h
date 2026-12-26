#pragma once
#include <cstring>
#include "hkMemoryRouter.h"

struct S_00d056a0_Elem
{
    int unk00, unk04, unk08, unk0c, unk10, unk14, unk18, unk1c;
    int unk20, unk24, unk28, unk2c, unk30, unk34, unk38, unk3c;
    int unk40, unk44, unk48, unk4c, unk50, unk54, unk58, unk5c;
    int unk60, unk64, unk68, unk6c, unk70, unk74, unk78, unk7c;
};

struct hkQueue128
{
    void releaseStorage();
    S_00d056a0_Elem* m_data;
    int m_pRayCursor;
    int m_pFirstNode;
    int m_pTail;
    int m_iNodeCount;

    void hkQueue_struct_hkJobQueue_JobQueueEntry_setCapacity(int capacity);

    void increaseCapacity()
    {
        if (m_pRayCursor == 0)
            hkQueue_struct_hkJobQueue_JobQueueEntry_setCapacity(8);
        else
            hkQueue_struct_hkJobQueue_JobQueueEntry_setCapacity(m_pRayCursor * 2);
    }

    // @fnv 0x00d057f0
    template<class Job>
    void enqueueInFront(const Job& element)
    {
        static_assert(sizeof(Job) == sizeof(*m_data));
        if (m_iNodeCount >= m_pRayCursor)
            increaseCapacity();
        if (m_pFirstNode == 0)
            m_pFirstNode = m_pRayCursor;
        --m_pFirstNode;
        std::memcpy(&m_data[m_pFirstNode], &element, sizeof(element));
        m_iNodeCount++;
    }

    // @fnv 0x00d057a0
    template<class Job>
    void enqueue(const Job& element)
    {
        static_assert(sizeof(Job) == sizeof(*m_data));
        if (m_iNodeCount >= m_pRayCursor)
            increaseCapacity();
        if (m_pTail == m_pRayCursor)
            m_pTail = 0;
        std::memcpy(&m_data[m_pTail], &element, sizeof(element));
        ++m_pTail;
        m_iNodeCount++;
    }
};

struct PoolTable
{
    static void* operator new(size_t nbytes) throw()
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(nbytes);
    }

    unsigned short m_counts[12];
    int m_i18;
    int m_i1c;
    unsigned char m_b20;
    unsigned char m_b21;
    unsigned short waiting[5];
    hkQueue128 m_entries[16]{};
    void reserveEntries()
    {
        for (auto& queue : m_entries)
            queue.hkQueue_struct_hkJobQueue_JobQueueEntry_setCapacity(0x80);
    }
    int m_i16c;
};

static_assert(sizeof(S_00d056a0_Elem) == 128 && sizeof(hkQueue128) == 20);
static_assert(offsetof(hkQueue128, m_iNodeCount) == 16);
static_assert(offsetof(PoolTable, waiting) == 0x22 && offsetof(PoolTable, m_entries) == 0x2c);
static_assert(sizeof(PoolTable) == 0x170);
