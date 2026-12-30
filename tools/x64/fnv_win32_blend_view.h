#pragma once
class NiObject;
class NiInterpolator;

namespace FnvBlendView {
    // 011F36F4 / 011F36F8: borrowed controller managers from the object tree.
    extern NiObject* current;
    extern NiObject* previous;
    bool FindName(NiInterpolator* child, const char*& name);
}
