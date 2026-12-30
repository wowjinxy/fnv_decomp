#pragma once
#include <cstddef>

// Common PC view for the strip updater, reset and ring insertion.
// The value at +1c belongs to each entry, not to the particle itself.
struct TrailVector { float x, y, z; };
struct TrailColor { float r, g, b, a; };
struct TrailRecord
{
    TrailVector position, direction, axis0, axis1, axis2;
    TrailVector tangent, normal, binormal, auxiliary;
    TrailColor color;
    float size, scale;
    float Radius() const { return scale * size; }
};
struct TrailBuffer
{
    TrailRecord* records;
    unsigned short count, added;
    int remaining, unk0c;
    int capacity, first, next;
    float lastTime;
};
struct TrailParticle
{
    float unk00, unk04, unk08, age, lifetime, unk14, unk18;
};
struct TrailSystem
{
    unsigned char prefix[0x20];
    TrailVector* positions;
    int unk24;
    TrailColor* colors;
    unsigned char unk2c[0x20];
    float* scales;
    unsigned short activeCount, unk52;
    float* sizes;
    unsigned char unk58[0x18];
    TrailParticle* particles;
    int unk74, unk78;
    TrailBuffer* buffers;
    unsigned short maxCount;
    void ResetEntry(unsigned short index);
    float GetEntryFloat(unsigned short index);
    void AddTrailPoint(unsigned short index, float time);
};
static_assert(sizeof(TrailRecord) == 0x84 && sizeof(TrailBuffer) == 32);
static_assert(offsetof(TrailBuffer, lastTime) == 0x1c);
static_assert(offsetof(TrailSystem, activeCount) == 0x50);
static_assert(offsetof(TrailSystem, particles) == 0x70);
static_assert(offsetof(TrailSystem, buffers) == 0x7c && offsetof(TrailSystem, maxCount) == 0x80);
