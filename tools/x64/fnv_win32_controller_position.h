#pragma once

namespace FnvCharacter {
// PC 00C6E300 takes the full controller in ECX and writes all four
// lanes. It does not return a three-float point in game coordinates.
struct PositionView {
    template<class Vector>
    __forceinline void position(Vector* out) {
        static_assert(sizeof(Vector) == 16 && alignof(Vector) >= 16);
        writePosition(out);
    }
    float fallDistance();
private:
    void writePosition(void* out);
};
}
