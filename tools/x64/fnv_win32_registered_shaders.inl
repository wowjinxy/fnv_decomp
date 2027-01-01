// E752B0 / E75380. The renderer keeps an intrusive-pool list of borrowed
// shaders, not the string map maintained by the D3D shader factory.
#include "fnv_win32_registered_shaders.h"
#include "NiTPointerList.h"
#include "NiTListItem.h"
#include <cstddef>
#include <new>

namespace FnvRendererShaders {
using Node = NiTListItem<NiD3DShaderInterface*>;
using List = NiTPointerList<NiD3DShaderInterface*>;
static_assert(sizeof(Node) == 12 && offsetof(Node, m_element) == 8);
static_assert(sizeof(List) == 12 && offsetof(List, m_kItemCount) == 8);

void Initialize(GraphicsRenderer* renderer) // E7563C
{
    ::new (reinterpret_cast<unsigned char*>(renderer) + 0x90c) List{};
}

static List& Registered(GraphicsRenderer* renderer)
{
    return *reinterpret_cast<List*>(reinterpret_cast<unsigned char*>(renderer) + 0x90c);
}

void Register(GraphicsRenderer* renderer, NiD3DShaderInterface* shader)
{
    List& list = Registered(renderer);
    auto* node = ::new (list.m_kItemCount.Allocate()) Node{list.m_pkHead, nullptr, shader};
    if (list.m_pkHead)
        list.m_pkHead->m_pkPrev = node;
    else
        list.m_pkTail = node;
    ++list.m_kItemCount.m_uiCount;
    list.m_pkHead = node;
}

// E75310: a destructor clears the device binding even when this shader
// was never registered. E7DB70 removes only the first matching node.
void Detach(GraphicsRenderer* renderer, NiD3DShaderInterface* shader)
{
    shader->SetShaderObject(nullptr);
    List& list = Registered(renderer);
    for (auto* node = list.m_pkHead; node; node = node->m_pkNext) {
        if (node->m_element != shader)
            continue;
        if (node->m_pkPrev)
            node->m_pkPrev->m_pkNext = node->m_pkNext;
        else
            list.m_pkHead = node->m_pkNext;
        if (node->m_pkNext)
            node->m_pkNext->m_pkPrev = node->m_pkPrev;
        else
            list.m_pkTail = node->m_pkPrev;
        node->m_element = nullptr;
        list.m_kItemCount.Deallocate(node);
        --list.m_kItemCount.m_uiCount;
        break;
    }
}

void Purge(GraphicsRenderer* renderer)
{
    List& list = Registered(renderer);
    while (list.m_kItemCount.m_uiCount) {
        auto* shader = list.m_pkHead->m_element;
        shader->UnloadShader();
        Detach(renderer, shader);
    }
}
}
