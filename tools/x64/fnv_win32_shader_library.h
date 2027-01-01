#pragma once
#include "NiRefObject.h"
#include <cstddef>
class NiShader;
class GraphicsRenderer;

// D47A30 and the library calls from E920A0/E92330/E92270. Describe the
// verified prefix only; a library retains ownership of its own name.
class NiShaderLibrary : public NiRefObject
{
public:
    virtual NiShader* CreateShader(GraphicsRenderer*, const char*, unsigned) = 0;
    virtual bool ReleaseShader(NiShader*) = 0;
    virtual bool ReleaseShaderByName(const char*, unsigned) = 0;

    const char* GetName() const { return m_pcName; }
    void SetRenderer(GraphicsRenderer* renderer)
    {
        // E91E60 calls +1C. Do not invent signatures for the intervening slots.
        using Notify = void (__thiscall*)(NiShaderLibrary*, GraphicsRenderer*);
        reinterpret_cast<Notify>((*reinterpret_cast<void***>(this))[7])(this, renderer);
    }
    const char* m_pcName;
};
static_assert(offsetof(NiShaderLibrary, m_pcName) == 8);
