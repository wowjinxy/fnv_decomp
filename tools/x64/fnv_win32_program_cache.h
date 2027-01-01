#pragma once

class NiD3DShaderProgramFactory;
class NiD3DVertexShader;
class NiD3DPixelShader;
template<class V> class NiTStringPointerMap;

// PC 0126FA10. Separate from the creator registry and NiD3DShaderFactory.
namespace FnvProgramCache {
    extern NiD3DShaderProgramFactory* instance;
    void Release(NiD3DVertexShader*);
    void Release(NiD3DPixelShader*);

    // Each map's full set of policies is instantiated by its own shader unit.
    template<class T> struct Cache {
        using Map = NiTStringPointerMap<T*>;
        static Map* Create();
        static void Destroy(Map*);
        static T* Find(Map*, const char*);
        static void Insert(Map*, T*);
        static void Erase(Map*, const char*);
    };
}
NiD3DShaderProgramFactory* __cdecl NiD3DShaderProgramFactory_GetInstance();
void __cdecl DestroyProgram();
