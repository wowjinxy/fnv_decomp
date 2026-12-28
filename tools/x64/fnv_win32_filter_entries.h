#pragma once
#include <stddef.h>

// The filter's destruction prefix, not its allocation size. Each incoming
// interface has its own vptr. Let the compiler recover the complete object.
namespace fnv_00dff470 {
struct FUN_00dff470_cls;
struct SpawnedBase0 {
    virtual ~SpawnedBase0() {}
    unsigned short m_uSize;
    unsigned short m_u06;
};
struct SpawnedBase1 {
    virtual ~SpawnedBase1() {}
    FUN_00dff470_cls* Destroy_00c66630(unsigned char flags);
    FUN_00dff470_cls* Destroy_00dff440(unsigned char flags);
};
struct SpawnedBase2 {
    virtual ~SpawnedBase2() {}
    FUN_00dff470_cls* Destroy_00c66640(unsigned char flags);
    FUN_00dff470_cls* Destroy_00dff450(unsigned char flags);
};
struct SpawnedBase3 {
    virtual ~SpawnedBase3() {}
    FUN_00dff470_cls* Destroy_00c66650(unsigned char flags);
    FUN_00dff470_cls* Destroy_00cbfc00(unsigned char flags);
};
struct SpawnedBase4 {
    virtual ~SpawnedBase4() {}
    FUN_00dff470_cls* Destroy_00c66660(unsigned char flags);
    FUN_00dff470_cls* Destroy_00dff460(unsigned char flags);
};
struct FUN_00dff470_cls : SpawnedBase0, SpawnedBase1, SpawnedBase2, SpawnedBase3, SpawnedBase4
{
    FUN_00dff470_cls* DestroySelf(unsigned char flags);
};
static_assert(offsetof(FUN_00dff470_cls, m_uSize) == 4);
static_assert(sizeof(SpawnedBase0) == 8 && sizeof(SpawnedBase1) == 4 && sizeof(SpawnedBase2) == 4);
static_assert(sizeof(SpawnedBase3) == 4 && sizeof(SpawnedBase4) == 4 && sizeof(FUN_00dff470_cls) == 0x18);
}
