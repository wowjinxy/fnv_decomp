#pragma once

// D10EA0 consumes four-byte entries whose first word is the key. The
// two local endpoint views name that word differently (key vs. value).
const void* __stdcall sweepLowerBoundRaw(const void* first, const void* last, unsigned short key);

template<class T>
inline const T* sweepLowerBound(const T* first, const T* last, unsigned short key) {
    static_assert(sizeof(T) == 4);
    return static_cast<const T*>(sweepLowerBoundRaw(first, last, key));
}
