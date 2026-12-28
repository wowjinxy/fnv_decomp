#pragma once

struct HkDisplayConvexObj;
struct HkArrayRaw {
    void* m_pData;
    int m_iArrayLength;
    unsigned m_uCapFlags;
};
static_assert(sizeof(HkArrayRaw) == 12);
struct FUN_00ddfc30_cls {
    int fields[4];
    HkDisplayConvexObj* m_pConvex;
    HkDisplayConvexObj* hkpShapeDisplayBuilder_getCurrentRawGeometry(HkArrayRaw*);
};
namespace FnvPhysics {
void* createConvex(void* geometry);
HkDisplayConvexObj* cacheConvex(HkDisplayConvexObj*& slot, HkArrayRaw* out);
void releaseDisplayGeometry(void* display);
void freeDisplay(void* display);
}
