#pragma once
#define FNV_VEC4_SIMD
#include "Vec4.h"
#undef FNV_VEC4_SIMD
#include "hkMemoryRouter.h"
#include "hkpWorldViewerBase.h"
#include "hkpWorldPostSimulationListener.h"

extern int DAT_01268fdc;

struct FUN_00de1210 {
    virtual ~FUN_00de1210();
    FUN_00de1210();
    void hkDisplayAABB_setExtents(Vec4*, Vec4*);
    int fields[31];
};
using Elem = FUN_00de1210;
static_assert(sizeof(Elem) == 0x80);

struct IslandBounds {
    Elem* m_pData = nullptr;
    int m_iArrayLength = 0;
    int m_iCapacity = int(0x80000000);
    void Resize(int);
    void release();
};

class hkpSimulationIslandViewer final : public hkpWorldViewerBase, public hkpWorldPostSimulationListener {
public:
    explicit hkpSimulationIslandViewer(const hkArray<hkProcessContext*>&);
    ~hkpSimulationIslandViewer() throw() override;
    int GetOperationType() override;
    void WorldAddedCallback(hkpWorld*) override;
    void WorldRemovedCallback(hkpWorld*) override;
    void postSimulationCallback(hkpWorld*) override;
    bool m_04 = true;
    bool m_05 = true;
    IslandBounds m_contB, m_contA;
};
static_assert(sizeof(hkpSimulationIslandViewer) == 0x48);
static_assert(offsetof(hkpSimulationIslandViewer, m_04) == 0x2c);
static_assert(offsetof(hkpSimulationIslandViewer, m_contB) == 0x30);
static_assert(offsetof(hkpSimulationIslandViewer, m_contA) == 0x3c);
