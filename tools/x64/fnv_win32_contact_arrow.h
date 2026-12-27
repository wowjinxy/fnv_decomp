#pragma once

struct Vec67 { float x, y, z, w; };
struct Contact67 { Vec67 position, normal; };
static_assert(sizeof(Vec67) == 16 && sizeof(Contact67) == 32);
struct Target {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20();
    virtual void Draw(const Vec67* a, const Vec67* b, int color, void* body, int tag);
};

void hkContactPointViewer_displayArrow(Target*, Contact67* volatile, const Vec67*, int, void*, int);
