#ifndef FNV_WIN32_HK_STRING_MAP_H
#define FNV_WIN32_HK_STRING_MAP_H
#include <cstddef>

// Win32 string map view. The table owns three parallel arrays of words,
// not the strings. D87790 only writes the first 12 bytes of a 16-byte slot.
struct FnvHkStringMap {
    unsigned* words;
    int count;
    int mask;
    unsigned operations;

    void init(int ops);
    void release();
    void clear();
    int first() const;
    int next(int index) const;
    char* valid(char* out, int index) const;
    const char* keyAt(int index) const;
    int valueAt(int index) const;
    void setValue(int index, int value);
    int find(const char* key) const;
    int get(const char* key, int* out) const;
    int getOrDefault(const char* key, int fallback) const;
    int getOrInsert(const char* key, int fallback);
    void insert(const char* key, int value);
    void resize(int capacity);
    void removeAt(int index);
    int remove(const char* key);
};
static_assert(sizeof(FnvHkStringMap) == 16 && offsetof(FnvHkStringMap, mask) == 8);
#endif
