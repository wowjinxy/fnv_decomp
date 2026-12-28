#pragma once
#include "fnv_win32_shape_builder.h"
#include "Transform.h"

struct BaseShape;
struct Display;
template<class T> struct Array;
struct XfResult {
    void* data;
    int count, capacity;
};
static_assert(sizeof(XfResult) == 12 && offsetof(XfResult, count) == 4);
static_assert(sizeof(Transform) == 64);

// The two original units map these methods under Node. Keep this view
// private to the builder implementations, not the viewer's scene Node.
struct Node {
    int unk00, unk04;
    struct Env {
        int m_iFirstValue, m_iSecondValue;
    } m_kEnvironment;
    Display* current;
    Display* hkpShapeDisplayBuilder_getCurrentRawGeometry(Array<Display*>&);
    __forceinline Display* GetCurrentDisplay(Array<Display*>& a) {
        return hkpShapeDisplayBuilder_getCurrentRawGeometry(a);
    }
    void hkpShapeDisplayBuilder_buildShapeDisplay(const BaseShape*, const Transform&, Array<Display*>&);
    void hkpShapeDisplayBuilder_buildDisplayGeometries(void*, XfResult*);
};
static_assert(offsetof(Node, m_kEnvironment) == offsetof(FnvPhysics::ShapeBuilder, environment));
static_assert(offsetof(Node, current) == offsetof(FnvPhysics::ShapeBuilder, current));
static_assert(sizeof(Node) == sizeof(FnvPhysics::ShapeBuilder));
