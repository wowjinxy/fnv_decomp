// E93AD0/E93E00: the two caches hold borrowed shader pointers. The directory
// list owns copies of the path strings still linked when the factory closes.
#include "NiD3DShaderProgramFactory.h"
#include "NiTListItem.h"
#include "fnv_native_allocator.h"
#include "fnv_ni_stricmp.h"
#include <cstddef>
#include <cstring>
#include <new>

using VertexCache = FnvProgramCache::Cache<NiD3DVertexShader>;
using PixelCache = FnvProgramCache::Cache<NiD3DPixelShader>;
using DirectoryNode = NiTListItem<char*>;
static_assert(sizeof(NiD3DShaderProgramFactory) == 0x1c);
static_assert(offsetof(NiD3DShaderProgramFactory, m_kProgramDirectories) == 8);
static_assert(offsetof(NiD3DShaderProgramFactory, m_pkVertexShaderMap) == 0x14);
static_assert(offsetof(NiD3DShaderProgramFactory, m_pkPixelShaderMap) == 0x18);
static_assert(sizeof(DirectoryNode) == 12 && offsetof(DirectoryNode, m_element) == 8);
static_assert(offsetof(NiTPointerList<char*>, m_kItemCount) == 8);

NiD3DShaderProgramFactory* FnvProgramCache::instance = nullptr;

NiD3DShaderProgramFactory::NiD3DShaderProgramFactory()
    : m_kProgramDirectories{}, m_pkVertexShaderMap(VertexCache::Create()),
      m_pkPixelShaderMap(PixelCache::Create()) {}

NiD3DShaderProgramFactory::~NiD3DShaderProgramFactory()
{
    VertexCache::Destroy(m_pkVertexShaderMap);
    PixelCache::Destroy(m_pkPixelShaderMap);
    RemoveAllProgramDirectories();
    m_kProgramDirectories.RemoveAll(); // B71300 also reclaims null-payload nodes.
}

// E92EB0 and E92EC0. Published until after the deleting destructor.
NiD3DShaderProgramFactory* __cdecl NiD3DShaderProgramFactory_GetInstance()
{
    return FnvProgramCache::instance;
}
void __cdecl DestroyProgram()
{
    delete FnvProgramCache::instance;
    FnvProgramCache::instance = nullptr;
}

// E93790 / E937C0 reload the global after calling the shader's +50h getter.
void FnvProgramCache::Release(NiD3DVertexShader* shader)
{
    if (instance && shader)
        if (const char* name = shader->GetName())
            VertexCache::Erase(instance->m_pkVertexShaderMap, name);
}
void FnvProgramCache::Release(NiD3DPixelShader* shader)
{
    if (instance && shader)
        if (const char* name = shader->GetName())
            PixelCache::Erase(instance->m_pkPixelShaderMap, name);
}

// E92FE0 / E93000: return the current element and advance the caller's iterator.
const char* NiD3DShaderProgramFactory::GetFirstName(void*& position)
{
    position = m_kProgramDirectories.m_pkHead;
    return GetNextName(position);
}
const char* NiD3DShaderProgramFactory::GetNextName(void*& position)
{
    auto* node = static_cast<DirectoryNode*>(position);
    if (!node)
        return nullptr;
    position = node->m_pkNext;
    return node->m_element;
}

static void ProgramDirectoryPath(char (&result)[260], const char* path)
{
    strcpy_s(result, sizeof(result), path);
    for (char* c = result; *c; ++c)
        if (*c == '/')
            *c = '\\';
}

// E93960. Preserve spelling, repeated slashes and the trailing separator.
void NiD3DShaderProgramFactory::AddProgramDirectory(const char* path)
{
    if (!path || !*path)
        return;
    char normalized[260];
    ProgramDirectoryPath(normalized, path);
    auto& list = m_kProgramDirectories;
    for (auto* node = list.m_pkHead; node; node = node->m_pkNext)
        if (node->m_element && !NiStricmp(node->m_element, normalized))
            return;
    const unsigned bytes = std::strlen(normalized) + 1;
    char* copy = static_cast<char*>(_NiMalloc_00aa1070(bytes));
    strcpy_s(copy, bytes, normalized);
    auto* node = ::new (list.m_kItemCount.Allocate()) DirectoryNode{list.m_pkHead, nullptr, copy};
    if (list.m_pkHead)
        list.m_pkHead->m_pkPrev = node;
    else
        list.m_pkTail = node;
    list.m_pkHead = node;
    ++list.m_kItemCount.m_uiCount;
}

// E93BB0 removes the stored pointer by identity but does not free the string.
void NiD3DShaderProgramFactory::RemoveProgramDirectory(const char* path)
{
    if (!path || !*path)
        return;
    char normalized[260];
    ProgramDirectoryPath(normalized, path);
    for (auto* node = m_kProgramDirectories.m_pkHead; node; node = node->m_pkNext) {
        char* current = node->m_element;
        if (current && !NiStricmp(current, normalized)) {
            m_kProgramDirectories.Remove(current);
            break;
        }
    }
}

// E93CC0 saves next before unlinking and releases only non-null payloads.
void NiD3DShaderProgramFactory::RemoveAllProgramDirectories()
{
    auto* node = m_kProgramDirectories.m_pkHead;
    while (node) {
        char* path = node->m_element;
        node = node->m_pkNext;
        if (path) {
            m_kProgramDirectories.Remove(path);
            _NiFree_00aa10f0(path);
        }
    }
}
