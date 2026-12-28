#pragma once
#include "hkpWorldViewerBase.h"
#include "hkProcessFactory.h"
#include "fnv_win32_hk_ptr_lookup.h"
#include "fnv_win32_viewer_worlds.h"

extern int DAT_01268fe0;

// Primary slots 3/4 are D652A0/D653F0. The secondary tables start at
// +08 (process), +20 (world observer), +28 (entity), +2C (post simulation).
class hkpShapeDisplayViewer final : public hkpWorldViewerBase,
                                    public hkpEntityListener,
                                    public hkpWorldPostSimulationListener {
public:
    explicit hkpShapeDisplayViewer(const hkProcessFactory::Contexts&);
    ~hkpShapeDisplayViewer() throw() override;
    int GetOperationType() override { return DAT_01268fe0; }
    void init() override;
    void WorldAddedCallback(hkpWorld*) override;
    void WorldRemovedCallback(hkpWorld*) override;
    void EntityAddedCallback(hkpEntity*) override;
    void EntityRemovedCallback(hkpEntity*) override;
    void postSimulationCallback(hkpWorld*) override;
    void EntityRemovalCallback(hkpEntity*) override;
    virtual void synchronizeTransforms(hkpWorld*);
    virtual void synchronizeDisplay(int, hkpWorld*);

    hkArrayBase<FnvPhysics::ViewerRecord*> worlds;
    FUN_00cb18f0_t geometry, users, seen;
    unsigned char enabled, instanceGeometry, rememberShapes, build, show, color, overrideColor;
    float time;
    unsigned int fixedColor, movingColor;
};
static_assert(sizeof(hkpShapeDisplayViewer) == 0x74);
static_assert(offsetof(hkpShapeDisplayViewer, m_displayHandler) == 0x18);
static_assert(offsetof(hkpShapeDisplayViewer, worlds) == 0x30);
static_assert(offsetof(hkpShapeDisplayViewer, geometry) == 0x3c);
static_assert(offsetof(hkpShapeDisplayViewer, users) == 0x48);
static_assert(offsetof(hkpShapeDisplayViewer, seen) == 0x54);
static_assert(offsetof(hkpShapeDisplayViewer, enabled) == 0x60);
static_assert(offsetof(hkpShapeDisplayViewer, overrideColor) == 0x66);
static_assert(offsetof(hkpShapeDisplayViewer, time) == 0x68);
static_assert(offsetof(hkpShapeDisplayViewer, fixedColor) == 0x6c);
static_assert(offsetof(hkpShapeDisplayViewer, movingColor) == 0x70);
hkProcess* CreateNativehkpShapeDisplayViewer(const hkProcessFactory::Contexts&);
void hkpShapeDisplayViewer_registerViewer();
