#pragma once
#include "NiMemObject.h"

struct IDirect3DDevice9;
class NiDX9VertexBufferManager;
class NiGeometryGroup;
class NiGeometryData;
class NiSkinInstance;
class NiScreenTexture;

// 0109DF2C. Keep distinct method names: MSVC reverses overloaded
// entries within a vtable. The manager's deleting destructor is FIRST.
class NiGeometryGroupManager : public NiMemObject
{
public:
    enum RepackingBehavior { STATIC, UNSHARED, DYNAMIC };
    static NiGeometryGroupManager* current;
    NiGeometryGroupManager();
    virtual ~NiGeometryGroupManager();
    virtual NiGeometryGroup* CreateGroup(RepackingBehavior) { return nullptr; } // A38DE0
    virtual bool RemoveGroup(NiGeometryGroup*) { return false; } // C9A420
    virtual bool IsGroupEmpty(NiGeometryGroup*) { return true; } // AA09D0
    virtual bool AddScreen(NiGeometryGroup*, NiScreenTexture*) { return false; } // AA00C0
    virtual bool AddData(NiGeometryGroup*, NiGeometryData*, NiSkinInstance*) { return false; } // A57020
    virtual bool RemoveScreen(NiScreenTexture*) { return false; }
    virtual bool RemoveData(NiGeometryData*, NiSkinInstance*) { return false; }
};

// 010EF718
class NiD3DGeometryGroupManager : public NiGeometryGroupManager
{
public:
    static NiD3DGeometryGroupManager* Create(IDirect3DDevice9*, NiDX9VertexBufferManager*);
    void SetFlag(bool);
    ~NiD3DGeometryGroupManager() override;
    NiGeometryGroup* CreateGroup(RepackingBehavior) override;
    bool RemoveGroup(NiGeometryGroup*) override;
    bool IsGroupEmpty(NiGeometryGroup*) override;
    bool AddScreen(NiGeometryGroup*, NiScreenTexture*) override;
    bool AddData(NiGeometryGroup*, NiGeometryData*, NiSkinInstance*) override;
    bool RemoveScreen(NiScreenTexture*) override;
    bool RemoveData(NiGeometryData*, NiSkinInstance*) override;

    NiGeometryGroup** m_kGroups = nullptr;
    unsigned m_uiCapacity = 0;
    unsigned m_uiCount = 0;
    IDirect3DDevice9* m_pkD3DDevice = nullptr;
    NiDX9VertexBufferManager* m_pkVBManager = nullptr;
    bool m_bHWSkinning = false;
};
static_assert(sizeof(NiGeometryGroupManager) == 4 && sizeof(NiD3DGeometryGroupManager) == 0x1c);
static_assert(offsetof(NiD3DGeometryGroupManager, m_kGroups) == 4);
static_assert(offsetof(NiD3DGeometryGroupManager, m_uiCount) == 0xc);
static_assert(offsetof(NiD3DGeometryGroupManager, m_pkD3DDevice) == 0x10);
static_assert(offsetof(NiD3DGeometryGroupManager, m_pkVBManager) == 0x14);
static_assert(offsetof(NiD3DGeometryGroupManager, m_bHWSkinning) == 0x18);
