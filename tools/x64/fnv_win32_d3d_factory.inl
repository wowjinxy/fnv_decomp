// Derived PC factory table 010F0CC4. Version and directory methods are
// defined by fnv_win32_program_directories.inl in this same unit.
#include "fnv_win32_registered_shaders.h"
#include "fnv_win32_d3d_shader_types.h"
#include "fnv_win32_shader_library.h"
#include "fnv_win32_sync.h"

int __cdecl NiSprintf(char*, unsigned, const char*, ...);

static_assert(offsetof(NiD3DShaderFactory, m_pkRenderer) == 0x24);
static_assert(offsetof(NiShader, m_kName) == 8 && offsetof(NiShader, m_uiImplementation) == 12);

NiD3DShaderFactory::~NiD3DShaderFactory()
{
    NiD3DShaderFactory::RemoveAllShaders();
    NiD3DShaderFactory::RemoveAllLibraries();
    DestroyFactoryMap<ShaderStringMap>(m_pkShaderMap);
    DestroyFactoryMap<ShaderLibraryStringMap>(m_pkLibraryMap);
    m_pkShaderMap = nullptr;
    m_pkLibraryMap = nullptr;
    m_pkRenderer = nullptr;
    FnvSync::DeleteCriticalSection(m_kShaderMapLock);
}

// E92A40-E92C40. Library names are borrowed and values hold one reference.
// GetAt/GetNext use a temporary reference but return a borrowed pointer.
void NiD3DShaderFactory::InsertLibrary(NiShaderLibrary* library)
{
    if (library)
        static_cast<ShaderLibraryMapBase*>(m_pkLibraryMap)->SetAt(library->GetName(), library);
}

NiShaderLibrary* NiD3DShaderFactory::FindLibrary(const char* name)
{
    ShaderLibraryValue value;
    return static_cast<ShaderLibraryMapBase*>(m_pkLibraryMap)->GetAt(name, value)
        ? value.m_pObject : nullptr;
}

void NiD3DShaderFactory::RemoveLibrary(const char* name)
{
    ShaderLibraryValue value;
    auto* map = static_cast<ShaderLibraryMapBase*>(m_pkLibraryMap);
    if (map->GetAt(name, value) && value.m_pObject->m_uiRefCount == 2)
        static_cast<ShaderLibraryMapBase*>(m_pkLibraryMap)->RemoveAt(name);
}

NiShaderLibrary* NiD3DShaderFactory::GetFirstLibrary()
{
    if (!m_pkLibraryMap)
        return nullptr;
    m_kLibraryIter = static_cast<ShaderLibraryMapBase*>(m_pkLibraryMap)->GetFirstPos();
    return NiD3DShaderFactory::GetNextLibrary();
}

NiShaderLibrary* NiD3DShaderFactory::GetNextLibrary()
{
    if (!m_pkLibraryMap || !m_kLibraryIter)
        return nullptr;
    const char* key;
    ShaderLibraryValue value;
    static_cast<ShaderLibraryMapBase*>(m_pkLibraryMap)->GetNext(m_kLibraryIter, key, value);
    return value.m_pObject;
}

void NiD3DShaderFactory::RemoveAllLibraries()
{
    if (!m_pkLibraryMap)
        return;
    for (auto* lib = NiD3DShaderFactory::GetFirstLibrary(); lib;
         lib = NiD3DShaderFactory::GetNextLibrary())
        static_cast<ShaderLibraryMapBase*>(m_pkLibraryMap)->RemoveAt(lib->GetName());
    static_cast<ShaderLibraryMapBase*>(m_pkLibraryMap)->RemoveAll();
}

// E91E60 / E91EA0 / E92470.
void NiD3DShaderFactory::SetRenderer(GraphicsRenderer* renderer)
{
    if (renderer == m_pkRenderer)
        return;
    m_pkRenderer = renderer;
    for (auto* lib = GetFirstLibrary(); lib; lib = GetNextLibrary())
        lib->SetRenderer(renderer);
}

void NiD3DShaderFactory::PurgeAllShaderRendererData()
{
    if (m_pkRenderer)
        FnvRendererShaders::Purge(m_pkRenderer);
}

void NiD3DShaderFactory::RestoreAllShaderRendererData()
{
    if (!m_pkRenderer || !m_pkShaderMap)
        return;
    auto* pos = static_cast<ShaderMapBase*>(m_pkShaderMap)->GetFirstPos();
    while (pos) {
        const char* key;
        NiShader* value;
        static_cast<ShaderMapBase*>(m_pkShaderMap)->GetNext(pos, key, value);
        if (value && !value->IsFormInitialized()) {
            auto* shader = static_cast<NiD3DShaderInterface*>(value);
            shader->SetShaderObject(m_pkRenderer);
            shader->RecreateRendererData();
            FnvRendererShaders::Register(m_pkRenderer, shader);
        }
    }
}

// E921D0, E929C0, E923F0: "%s%d" includes the signed spelling of ~0u.
NiShader* NiD3DShaderFactory::FindShader(const char* name, unsigned implementation)
{
    if (!m_pkShaderMap)
        return nullptr;
    char key[260];
    NiSprintf(key, sizeof(key), "%s%d", name, static_cast<int>(implementation));
    NiShader* shader = nullptr;
    return static_cast<ShaderMapBase*>(m_pkShaderMap)->GetAt(key, shader) ? shader : nullptr;
}

void NiD3DShaderFactory::InsertShader(NiShader* shader, unsigned implementation)
{
    if (!shader)
        return;
    char key[260];
    NiSprintf(key, sizeof(key), "%s%d", shader->m_kName.m_kHandle, static_cast<int>(implementation));
    if (m_pkShaderMap)
        static_cast<ShaderMapBase*>(m_pkShaderMap)->SetAt(key, shader);
}

void NiD3DShaderFactory::RemoveShader(const char* name, unsigned implementation)
{
    if (m_pkShaderMap) {
        char key[260];
        NiSprintf(key, sizeof(key), "%s%d", name, static_cast<int>(implementation));
        static_cast<ShaderMapBase*>(m_pkShaderMap)->RemoveAt(key);
    }
}

void NiD3DShaderFactory::RemoveAllShaders()
{
    if (m_pkShaderMap)
        static_cast<ShaderMapBase*>(m_pkShaderMap)->RemoveAll();
}

bool NiD3DShaderFactory::IsDefaultImplementation(NiShader* shader)
{
    // E92730: interface descriptor 0126F75C, then slot 57 (+E4).
    auto* d3d = shader ? static_cast<NiD3DShaderInterface*>(
        shader->DynamicCast(&FnvShaderTypes::interfaceType)) : nullptr;
    return d3d && d3d->IsShaderEnabled();
}

// E920A0. The second lookup follows the first library query under the
// lock. Cache hits do not register the shader or touch its D3D device.
NiShader* NiD3DShaderFactory::RetrieveShader(const char* name, unsigned id, bool report)
{
    if (!m_pkRenderer) {
        if (g_coreMessage)
            g_coreMessage->Log(4, "Attempting to RetrieveShader w/out a valid renderer!\n", 0, 0, 0);
        return nullptr;
    }
    if (!name || !*name) {
        NiShaderFactory_ReportError(1, 0, "Attempting to RetrieveShader w/out a valid name!\n");
        return nullptr;
    }
    auto* shader = FindShader(name, id);
    if (!shader) {
        FnvSync::EnterCriticalSection(m_kShaderMapLock);
        auto* lib = GetFirstLibrary();
        shader = FindShader(name, id);
        while (!shader && lib) {
            shader = lib->CreateShader(m_pkRenderer, name, id);
            if (shader) {
                InsertShader(shader, id);
                auto* d3d = static_cast<NiD3DShaderInterface*>(shader);
                FnvRendererShaders::Register(m_pkRenderer, d3d);
                d3d->SetShaderObject(m_pkRenderer);
                break;
            }
            lib = GetNextLibrary();
        }
        FnvSync::LeaveCriticalSection(m_kShaderMapLock);
    }
    if (report && !shader)
        NiShaderFactory_ReportError(1, 0, "Failed to find shader %s, Implementation %d\n",
                                    name, static_cast<int>(id));
    return shader;
}

// E92330: the exact or default lookup must return this specific object.
bool NiD3DShaderFactory::ReleaseShaderFromLibrary(NiShader* shader)
{
    if (!shader || (FindShader(shader->m_kName.m_kHandle, shader->m_uiImplementation) != shader &&
                    FindShader(shader->m_kName.m_kHandle, ~0u) != shader))
        return false;
    FnvSync::EnterCriticalSection(m_kShaderMapLock);
    bool released = false;
    for (auto* lib = GetFirstLibrary(); lib; lib = GetNextLibrary()) {
        if (lib->ReleaseShader(shader)) {
            released = true;
            break;
        }
    }
    FnvSync::LeaveCriticalSection(m_kShaderMapLock);
    return released;
}

// E92270: only the fallback lookup checks the stored implementation.
bool NiD3DShaderFactory::ReleaseShaderByName(const char* name, unsigned id)
{
    if (!name || !*name)
        return false;
    if (!FindShader(name, id)) {
        auto* shader = FindShader(name, ~0u);
        if (!shader || shader->m_uiImplementation != id)
            return false;
    }
    FnvSync::EnterCriticalSection(m_kShaderMapLock);
    bool released = false;
    for (auto* lib = GetFirstLibrary(); lib; lib = GetNextLibrary()) {
        if (lib->ReleaseShaderByName(name, id)) {
            released = true;
            break;
        }
    }
    FnvSync::LeaveCriticalSection(m_kShaderMapLock);
    return released;
}
