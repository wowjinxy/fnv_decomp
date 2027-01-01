#pragma once
#include "fnv_win32_geometry_manager.h"
#include "fnv_win32_vb_set.h"
#include "NiTPointerMap.h"
#include "NiSkinPartition.h"
#include "NiGeometryBufferData.h"

using FnvPartition = NiSkinPartition::Partition;

// 010F1644: unlike the manager, the deleting destructor is LAST.
class NiGeometryGroup : public NiMemObject
{
public:
    NiGeometryGroup();
    virtual void Purge() = 0;
    virtual void AddScreen(NiScreenTexture*) = 0;
    virtual void AddData(NiGeometryData*, NiSkinInstance*, FnvPartition*) = 0;
    virtual void RemoveScreen(NiScreenTexture*) = 0;
    virtual void RemovePartition(FnvPartition*) = 0;
    virtual void RemoveData(NiGeometryData*) = 0;
    virtual NiVBChip* CreateChip(NiGeometryBufferData*, unsigned) = 0;
    virtual void ReleaseChip(NiGeometryBufferData*, unsigned) = 0;
    virtual bool NeedsRepack() = 0;
    virtual ~NiGeometryGroup();

    void AddObject(NiGeometryBufferData*);
    void RemoveObject(NiGeometryBufferData*);
    void AttachScreen(NiScreenTexture*, bool publish, bool dirty);
    void AttachGeometry(NiGeometryData*, FnvPartition*, bool dirty);
    void Detach(void*& slot, bool clearStreams);
    unsigned m_uiRefCount;
    IDirect3DDevice9* m_pkD3DDevice;
};

class NiStaticGeometryGroup : public NiGeometryGroup
{
public:
    NiStaticGeometryGroup();
    ~NiStaticGeometryGroup() override;
    void Purge() override;
    void AddScreen(NiScreenTexture*) override;
    void AddData(NiGeometryData*, NiSkinInstance*, FnvPartition*) override;
    void RemoveScreen(NiScreenTexture*) override;
    void RemovePartition(FnvPartition*) override;
    void RemoveData(NiGeometryData*) override;
    NiVBChip* CreateChip(NiGeometryBufferData*, unsigned) override;
    void ReleaseChip(NiGeometryBufferData*, unsigned) override;
    bool NeedsRepack() override { return false; } // EE8990
    NiTPointerMap<unsigned, NiVBSet*> m_kSets;
};

class NiUnsharedGeometryGroup : public NiGeometryGroup
{
public:
    static NiUnsharedGeometryGroup* Create();
    ~NiUnsharedGeometryGroup() override;
    void Purge() override {} // A29680
    void AddScreen(NiScreenTexture*) override;
    void AddData(NiGeometryData*, NiSkinInstance*, FnvPartition*) override;
    void RemoveScreen(NiScreenTexture*) override;
    void RemovePartition(FnvPartition*) override;
    void RemoveData(NiGeometryData*) override;
    NiVBChip* CreateChip(NiGeometryBufferData*, unsigned) override;
    void ReleaseChip(NiGeometryBufferData*, unsigned) override;
    bool NeedsRepack() override { return false; }
};

class NiDynamicGeometryGroup : public NiGeometryGroup
{
public:
    static NiDynamicGeometryGroup* Create();
    NiDynamicGeometryGroup();
    ~NiDynamicGeometryGroup() override;
    void Purge() override;
    void AddScreen(NiScreenTexture*) override;
    void AddData(NiGeometryData*, NiSkinInstance*, FnvPartition*) override;
    void RemoveScreen(NiScreenTexture*) override;
    void RemovePartition(FnvPartition*) override;
    void RemoveData(NiGeometryData*) override;
    NiVBChip* CreateChip(NiGeometryBufferData*, unsigned) override;
    void ReleaseChip(NiGeometryBufferData*, unsigned) override;
    bool NeedsRepack() override { return true; } // B606E0

    NiTPointerMap<unsigned, NiVBDynamicSet*> m_kSets;
    NiTPointerMap<unsigned, NiVBChip*> m_kChips;
    NiTPrimitiveArray<NiVBDynamicSet*> m_kMultiStreamSets;
    NiTPrimitiveArray<NiVBChip*> m_kMultiStreamChips;
    unsigned m_uiNextIndex;
};
static_assert(sizeof(NiGeometryGroup) == 0xc && offsetof(NiGeometryGroup, m_pkD3DDevice) == 8);
static_assert(sizeof(NiStaticGeometryGroup) == 0x1c && sizeof(NiUnsharedGeometryGroup) == 0xc);
static_assert(sizeof(NiDynamicGeometryGroup) == 0x50);
static_assert(offsetof(NiDynamicGeometryGroup, m_kSets) == 0xc);
static_assert(offsetof(NiDynamicGeometryGroup, m_kChips) == 0x1c);
static_assert(offsetof(NiDynamicGeometryGroup, m_kMultiStreamSets) == 0x2c);
static_assert(offsetof(NiDynamicGeometryGroup, m_kMultiStreamChips) == 0x3c);
static_assert(offsetof(NiDynamicGeometryGroup, m_uiNextIndex) == 0x4c);
static_assert(sizeof(NiGeometryBufferData) == 0x54 && offsetof(NiGeometryBufferData, m_pkOwnerGroup) == 8);
static_assert(offsetof(NiGeometryBufferData, m_uiVertexDataSize) == 0x1c);
static_assert(offsetof(NiGeometryBufferData, m_ppkVertexBuffers) == 0x28);
static_assert(offsetof(NiGeometryBufferData, m_uiBufferSize) == 0x38);
static_assert(sizeof(FnvPartition) == 0x2c && offsetof(FnvPartition, m_pkBuffData) == 0x28);
