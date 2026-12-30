#include "NiDynamicEffect.h"
#include "NiTListItem.h"
#include "NiViewerStrings.h"
#include "fnv_native_stream_bytes.h"
#include "fnv_win32_light_types.h"
#include <cstdio>
#include <new>

static_assert(sizeof(NiDynamicEffect) == 0xc4);
static_assert(offsetof(NiDynamicEffect, switchState) == 0x9c && offsetof(NiDynamicEffect, effectType) == 0x9d);
static_assert(offsetof(NiDynamicEffect, iIndex) == 0xa0 && offsetof(NiDynamicEffect, pushCount) == 0xa4);
static_assert(offsetof(NiDynamicEffect, revID) == 0xa8);
static_assert(offsetof(NiDynamicEffect, affectedNodes) == 0xac && offsetof(NiDynamicEffect, unaffectedNodes) == 0xb8);

namespace {
volatile long effectIndex = 1; // 011A9B58, incremented before assignment
using Nodes = NiTPointerList<NiNode*>;
using Cell = NiTListItem<NiNode*>;
static_assert(sizeof(Cell) == 12 && offsetof(Cell, m_element) == 8);

void PrependNode(Nodes& list, NiNode* node)
{
    auto* item = ::new (list.m_kItemCount.Allocate()) Cell{list.m_pkHead, nullptr, node};
    if (list.m_pkHead)
        list.m_pkHead->m_pkPrev = item;
    else
        list.m_pkTail = item;
    list.m_pkHead = item;
    ++list.m_kItemCount.m_uiCount;
}

// 00B71300: only the cells belong to the effect, not the scene nodes.
void ClearNodes(Nodes& list)
{
    for (Cell* item = list.m_pkHead; item;) {
        Cell* next = item->m_pkNext;
        item->m_element = nullptr;
        list.m_kItemCount.Deallocate(item);
        item = next;
    }
    list.m_pkHead = list.m_pkTail = nullptr;
    list.m_kItemCount.m_uiCount = 0;
}

bool SameOccupancy(const Nodes& a, const Nodes& b)
{
    if (a.m_kItemCount.m_uiCount != b.m_kItemCount.m_uiCount)
        return false;
    if (!a.m_kItemCount.m_uiCount)
        return true;
    auto* left = a.m_pkHead;
    auto* right = b.m_pkHead;
    while (left) {
        if (!!left->m_element != !!right->m_element)
            return false;
        left = left->m_pkNext;
        right = right->m_pkNext;
    }
    return true;
}
}

// 00A69320
NiDynamicEffect::NiDynamicEffect()
    : switchState(true), effectType(0xff), pushCount(0), revID(1), affectedNodes{}, unaffectedNodes{}
{
    iIndex = FnvWin32InterlockedIncrement(&effectIndex);
}

const NiRTTI* NiDynamicEffect::GetRTTI() const
{
    return &FnvLightTypes::DynamicEffect;
}

// 00A69030 calls 00A68E30 before the two list destructors.
NiDynamicEffect::~NiDynamicEffect()
{
    auto& list = unaffectedNodes;
    while (list.m_kItemCount.m_uiCount) {
        Cell* item = list.m_pkHead;
        list.m_pkHead = item->m_pkNext;
        if (list.m_pkHead)
            list.m_pkHead->m_pkPrev = nullptr;
        else
            list.m_pkTail = nullptr;
        item->m_element = nullptr;
        list.m_kItemCount.Deallocate(item);
        --list.m_kItemCount.m_uiCount;
    }
    ClearNodes(unaffectedNodes);
    ClearNodes(affectedNodes);
}

// 00A68EA0
void NiDynamicEffect::LoadBinary(NiStream& stream)
{
    NiAVObject::LoadBinary(stream);
    const unsigned version = stream.m_uiNifFileVersion;
    if (version >= 0x0a010066) {
        unsigned char on;
        FnvStartup::ReadStreamValue(stream, on);
        switchState = on != 0;
    }
    if (version < 0x04010000) {
        int count;
        FnvStartup::ReadStreamValue(stream, count);
        for (int i = 0; i < count; ++i) {
            unsigned discarded;
            FnvStartup::ReadStreamValue(stream, discarded);
        }
    }
    if (version >= 0x0a00010e)
        stream.ReadLinkArray();
}

// 00A69070
void NiDynamicEffect::LinkObject(NiStream& stream)
{
    NiAVObject::LinkObject(stream);
    if (stream.m_uiNifFileVersion >= 0x0a00010e) {
        for (unsigned n = stream.GetLinkID(); n; --n)
            if (auto* object = stream.GetLoadedObject())
                PrependNode(unaffectedNodes, reinterpret_cast<NiNode*>(object));
    }
}

// 00A68F80: the stream order is the reverse of the in-memory list.
void NiDynamicEffect::SaveBinary(NiStream& stream)
{
    NiAVObject::SaveBinary(stream);
    FnvStartup::WriteStreamValue(stream, static_cast<unsigned char>(switchState));
    const int count = static_cast<int>(unaffectedNodes.m_kItemCount.m_uiCount);
    FnvStartup::WriteStreamValue(stream, count);
    if (count <= 0)
        return;
    for (auto* item = unaffectedNodes.m_pkTail; item; item = item->m_pkPrev)
        stream.SaveLinkID(reinterpret_cast<NiObject*>(item->m_element));
}

// 00A68D80
bool NiDynamicEffect::IsEqual(NiObject* object) const
{
    if (!NiAVObject::IsEqual(object))
        return false;
    const auto& other = *static_cast<const NiDynamicEffect*>(object);
    return SameOccupancy(affectedNodes, other.affectedNodes) && SameOccupancy(unaffectedNodes, other.unaffectedNodes);
}

// 00A69140
void NiDynamicEffect::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiAVObject::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(FnvLightTypes::DynamicEffect.m_pcName));
    if (!affectedNodes.m_kItemCount.m_uiCount)
        return;
    int index = 0;
    auto append = [&](const Nodes& list, const char* format) {
        for (auto* item = list.m_pkHead; item; item = item->m_pkNext) {
            char label[64];
            std::snprintf(label, sizeof(label), format, index++);
            AppendViewerString(*strings, NiGetViewerString_00a7d5a0(label, item->m_element));
        }
    };
    append(affectedNodes, "affected node[%d]");
    append(unaffectedNodes, "unaffected node[%d]");
}
