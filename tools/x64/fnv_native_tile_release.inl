// Native implementations of the Tile.obj lifetime paths. Included in the
// lookup unit so that attachment, release and destruction use the same lock.
#include "fnv_native_tile_action.h"
#if defined(_M_IX86)
#include "NiTPointerAllocator.h"
#include "fnv_win32_tile_list.h"
#endif
void __cdecl NiObjectGarbage_Add(NiRefObject*);
void __cdecl Warning_005b5e40(const char*, ...);

namespace {
constexpr unsigned Dirty = 0x400, Hibernating = 0x800, Promoted = 0x1000;
constexpr unsigned Released = 0x2000, Deleting = 0x4000;
constexpr int ChildCountTrait = 0xfb6;
using Children = NiTPointerList_Tile___;
using ChildLink = NiTListItem_Tile___;
using Traits = BSSimpleArray<Tile::Value*, 8>;

void* TileAllocate(size_t bytes)
{
    if (auto* memory = FnvMemory::Allocate(bytes))
        return memory;
    throw std::bad_alloc();
}

ChildLink* FindChild(Children& list, const Tile* tile)
{
    auto* link = list.m_pkHead;
    while (link && link->tile != tile)
        link = link->next;
    return link;
}

Tile* Unlink(Children& list, ChildLink* link)
{
    if (!link)
        return nullptr;
    Tile* tile = link->tile;
    if (link->previous)
        link->previous->next = link->next;
    else
        list.m_pkHead = link->next;
    if (link->next)
        link->next->previous = link->previous;
    else
        list.m_pkTail = link->previous;
#if defined(_M_IX86)
    // 004A49E0 clears the payload before 0045CEE0 recycles the slot.
    link->tile = nullptr;
    NiTPointerAllocator<unsigned>().Deallocate(link);
    --list.m_kItemCount.m_uiCount;
#else
    --list.m_kItemCount.m_uiCount;
    FnvMemory::Free(link);
#endif
    return tile;
}

void InsertAfter(Children& list, Tile* tile, ChildLink* after, bool front = false)
{
    auto* previous = front ? nullptr : (after ? after : list.m_pkTail);
    auto* next = previous ? previous->next : list.m_pkHead;
#if defined(_M_IX86)
    auto* link = ::new (NiTPointerAllocator<unsigned>().Allocate()) ChildLink{next, previous, tile};
#else
    auto* link = ::new (TileAllocate(sizeof(ChildLink))) ChildLink{next, previous, tile};
#endif
    if (previous)
        previous->next = link;
    else
        list.m_pkHead = link;
    if (next)
        next->previous = link;
    else
        list.m_pkTail = link;
    ++list.m_kItemCount.m_uiCount;
}

// PC 0x00a00b50 marks the entire subtree before any child can be deleted.
void MarkDeleting(Tile& tile)
{
    if (tile.uiFlags & (Released | Deleting))
        return;
    tile.uiFlags |= Deleting;
    for (auto* child = tile.xChildren.m_pkHead; child; child = child->next)
        if (child->tile)
            MarkDeleting(*child->tile);
}
}

#if defined(_M_IX86)
// PC 0057C730 returns the argument even on a miss. The caller, not
// this operation, owns deletion of the returned tile.
Tile* FnvTile::RemoveChild(NiTPointerList_Tile___& list, Tile* tile)
{
    auto* link = FindChild(list, tile);
    return link ? Unlink(list, link) : tile;
}
#endif

NiTPointerList_Tile___::NiTPointerList_Tile___()
{
    m_pkHead = m_pkTail = nullptr;
    m_kItemCount.m_uiCount = 0;
}

NiTPointerList_Tile___::~NiTPointerList_Tile___()
{
    while (m_pkHead)
        Unlink(*this, m_pkHead);
}

// PC 0x00a087d0: when a parent is releasing it already popped this entry.
void Tile::SetParent(Tile* parent, Tile* replaced)
{
    TileUpdateGuard lock;
    if (pParent && !(pParent->uiFlags & Released)) {
        pParent->Set(ChildCountTrait, pParent->GetFloat(ChildCountTrait) - 1.0f, true);
        Unlink(pParent->xChildren, FindChild(pParent->xChildren, this));
    }
    pParent = parent;
    if (parent) {
        parent->Set(ChildCountTrait, parent->GetFloat(ChildCountTrait) + 1.0f, true);
#if defined(_M_IX86)
        // 00A08964 follows the matched sibling. 00A08995/B5 insert at
        // the head; the separate pending/hibernating queues append.
        auto& list = parent->xChildren;
        auto* after = replaced ? FindChild(list, replaced) : nullptr;
        if (after)
            FnvTile::RemoveChild(list, this);
        InsertAfter(list, this, after, !after);
#else
        InsertAfter(parent->xChildren, this, replaced ? FindChild(parent->xChildren, replaced) : nullptr);
#endif
    }
}

namespace {
size_t TraitBytes(unsigned count)
{
    if (count > SIZE_MAX / sizeof(Tile::Value*))
        throw std::bad_array_new_length();
    return count * sizeof(Tile::Value*);
}
}
template<> Tile::Value** Traits::_Allocate(unsigned count)
{
    return static_cast<Tile::Value**>(TileAllocate(TraitBytes(count)));
}
template<> void Traits::_Deallocate(Tile::Value** buffer) { FnvMemory::Free(buffer); }
template<> Tile::Value** Traits::_Reallocate(Tile::Value** buffer, unsigned count)
{
    auto* result = FnvMemory::Reallocate(buffer, TraitBytes(count));
    if (!result && count)
        throw std::bad_alloc();
    return static_cast<Tile::Value**>(result);
}
template<> Traits::BSSimpleArray(unsigned capacity, bool fill)
    : pBuffer(nullptr), iSize(fill ? capacity : 0), SimpleArrayStorage(capacity)
{
    if (capacity) {
        pBuffer = _Allocate(capacity);
        std::fill_n(pBuffer, capacity, nullptr);
    }
}
template<> Traits::~BSSimpleArray() { _Deallocate(pBuffer); }

// Both supported PC layouts use one sorted array of pointers, not 4-byte
// tokens. The release path owns the values; the array owns its buffer.
namespace {
unsigned TraitIndex(const Traits& traits, int id)
{
    unsigned lo = 0, hi = traits.iSize;
    while (lo < hi) {
        const auto mid = lo + (hi - lo) / 2;
        if (traits.pBuffer[mid]->m_iValueId < id)
            lo = mid + 1;
        else
            hi = mid;
    }
    return lo;
}
}

Tile::Value* Tile::GetValue(int id)
{
    TileUpdateGuard lock;
    const auto i = TraitIndex(xTraits, id);
    return i < xTraits.iSize && xTraits.pBuffer[i]->m_iValueId == id ? xTraits.pBuffer[i] : nullptr;
}

void* Tile::Tile_GetValue(int id) { return GetValue(id); }
float Tile::GetFloat(int id)
{
    auto* value = GetValue(id);
    return value ? value->fValue : 0.0f;
}

Tile::Value* Tile::GetOrCreateTraitValue(int id)
{
    TileUpdateGuard lock;
    if (uiFlags & Released)
        return nullptr;
    auto& traits = xTraits;
    const auto i = TraitIndex(traits, id);
    if (i < traits.iSize && traits.pBuffer[i]->m_iValueId == id)
        return traits.pBuffer[i];
    if (traits.iSize == traits.SimpleArrayStorage) {
        if (traits.iSize > UINT_MAX - 8u)
            throw std::bad_array_new_length();
        traits.pBuffer = traits._Reallocate(traits.pBuffer, traits.iSize + 8);
        traits.SimpleArrayStorage += 8;
    }
    auto* value = ::new (TileAllocate(sizeof(Value))) Value{id, this, 0.0f, nullptr, nullptr};
    std::move_backward(traits.pBuffer + i, traits.pBuffer + traits.iSize, traits.pBuffer + traits.iSize + 1);
    traits.pBuffer[i] = value;
    ++traits.iSize;
    return value;
}

namespace {
struct FloatAction final : NativeTileAction {
    float value;
    FloatAction(int op, float v) : NativeTileAction(op), value(v) {}
    float GetFloat() const override { return value; }
    Tile::Value* GetReference() const override { return nullptr; }
};
using FnvTile::RefAction;
using FnvTile::ReactionsBySource;
void AppendAction(Tile::Value& value, NativeTileAction* action)
{
    auto** slot = &value.actions;
    while (*slot)
        slot = &(*slot)->next;
    *slot = action;
}
}

void Tile::Value::AppendFloatAction(int operation, float value)
{
    TileUpdateGuard lock;
    AppendAction(*this, ::new (TileAllocate(sizeof(FloatAction))) FloatAction(operation, value));
}

void Tile::Value::Tile_Value_AddRefValueAction(int op, Tile* sourceTile, int id)
{
    TileUpdateGuard lock;
    auto* source = sourceTile ? sourceTile->GetOrCreateTraitValue(id) : nullptr;
    if (!source)
        return;
    auto* action = ::new (TileAllocate(sizeof(RefAction))) RefAction(op, source, this);
    try {
        ReactionsBySource()[source].push_back(action);
    } catch (...) {
        FnvMemory::Free(action);
        throw;
    }
    AppendAction(*this, action);
}
void Tile::Value::Tile_Value_AddRefValueAction(int op, void* source, int id)
{
    Tile_Value_AddRefValueAction(op, static_cast<Tile*>(source), id);
}

// 0x00a09200 removes outgoing reactions before 0x00a09330 clears incoming
// ones. This also handles self-references and either destruction order.
void Tile::Value::ClearActions()
{
    TileUpdateGuard lock;
    auto& reactions = ReactionsBySource();
    while (actions) {
        auto* action = actions;
        actions = action->next;
        if (auto* source = action->GetReference()) {
            auto it = reactions.find(source);
            if (it != reactions.end()) {
                auto& refs = it->second;
                refs.erase(std::remove(refs.begin(), refs.end(), action), refs.end());
                if (refs.empty())
                    reactions.erase(it);
            }
        }
        FnvMemory::Free(action);
    }
}

Tile::Value::~Value()
{
    TileUpdateGuard lock;
    ClearActions();
    auto& reactions = ReactionsBySource();
    const auto it = reactions.find(this);
    if (it != reactions.end()) {
        for (auto* action : it->second)
            action->source = nullptr;
        reactions.erase(it);
    }
    FnvMemory::Free(pString);
}

namespace {
Children pendingTiles, sleepingTiles;
std::vector<Tile*> modelUpdates;
}

int renderUpdateCount = 0; // update count, reset by the interface each frame
int DAT_011f32d8 = 0; // hibernating tiles added since the last reset

namespace FnvTile {
void QueueModel(Tile* tile)
{
    TileUpdateGuard lock;
    if (tile && std::find(modelUpdates.begin(), modelUpdates.end(), tile) == modelUpdates.end())
        modelUpdates.push_back(tile);
}
void RemoveModel(Tile* tile)
{
    TileUpdateGuard lock;
    modelUpdates.erase(std::remove(modelUpdates.begin(), modelUpdates.end(), tile), modelUpdates.end());
}
unsigned ModelCount() { return static_cast<unsigned>(modelUpdates.size()); }
Tile* ModelAt(unsigned i) { return i < modelUpdates.size() ? modelUpdates[i] : nullptr; }
void ClearModels() { modelUpdates.clear(); }
unsigned PendingCount() { return pendingTiles.m_kItemCount.m_uiCount; }
unsigned HibernatingCount() { return sleepingTiles.m_kItemCount.m_uiCount; }
void ClearHibernating()
{
    TileUpdateGuard lock;
    while (sleepingTiles.m_pkHead)
        Unlink(sleepingTiles, sleepingTiles.m_pkHead)->uiFlags &= ~Hibernating;
    DAT_011f32d8 = 0;
}
}

void Tile_AddDirtyTile(Tile* tile)
{
    TileUpdateGuard lock;
    if (!tile)
        return;
    if (!(tile->uiFlags & Dirty)) {
        InsertAfter(pendingTiles, tile, nullptr);
        tile->uiFlags |= Dirty;
    }
    if (tile->uiFlags & Hibernating) {
        Unlink(sleepingTiles, FindChild(sleepingTiles, tile));
        tile->uiFlags &= ~Hibernating;
    }
}

Tile* Tile_GetNextDirtyTile(bool remove)
{
    TileUpdateGuard lock;
    auto* head = pendingTiles.m_pkHead;
    if (!head || !remove)
        return head ? head->tile : nullptr;
    auto* tile = Unlink(pendingTiles, head);
    tile->uiFlags &= ~Dirty;
    return tile;
}

void Tile_AddHibernatingTile(Tile* tile)
{
    TileUpdateGuard lock;
    if (!tile || (tile->uiFlags & Hibernating) ||
        (sleepingTiles.m_pkTail && sleepingTiles.m_pkTail->tile == tile))
        return;
    InsertAfter(sleepingTiles, tile, nullptr);
    ++DAT_011f32d8;
    tile->uiFlags = (tile->uiFlags | Hibernating) & ~Promoted;
}

// PC 0x00a040a0 checks the rendered model and its scene parents, not
// the list of child tiles. A model-less tile has no culled ancestor.
bool Tile::IsVisible()
{
    TileUpdateGuard lock;
    for (auto* node = spModel.m_pObject; node; node = node->m_pkParent)
        if (node->m_uFlags & 1u)
            return false;
    return true;
}

void Tile_CheckHibernatingTiles()
{
    TileUpdateGuard lock;
    for (auto* link = sleepingTiles.m_pkHead; link;) {
        Tile* tile = link->tile;
        link = link->next;
        if (tile->IsVisible()) {
            tile->uiFlags &= ~Promoted;
            Tile_AddDirtyTile(tile);
        }
    }
}

void Tile_PromoteHibernators()
{
    TileUpdateGuard lock;
    while (sleepingTiles.m_pkHead && renderUpdateCount + FnvTile::PendingCount() < 11u) {
        auto* tile = sleepingTiles.m_pkHead->tile;
        tile->uiFlags |= Promoted;
        Tile_AddDirtyTile(tile);
    }
}

namespace FnvTile {
FadeLink fades{};

Fade* NewFade()
{
    return ::new (TileAllocate(sizeof(Fade))) Fade{};
}

void AddFade(Fade* fade)
{
    TileUpdateGuard lock;
    if (fades.item)
        fades.next = ::new (TileAllocate(sizeof(FadeLink))) FadeLink{fades.item, fades.next};
    fades.item = fade;
}

// The first list node is static storage. Only its successors are allocated.
static void EraseFade(FadeLink* link, FadeLink* previous)
{
    FnvMemory::Free(link->item);
    if (previous)
        previous->next = link->next;
    else if (link->next) {
        link = link->next;
        fades = *link;
    } else {
        fades = {};
        return;
    }
    FnvMemory::Free(link);
}

void RemoveFade(Fade* fade)
{
    TileUpdateGuard lock;
    FadeLink* previous = nullptr;
    for (auto* link = &fades; link && link->item; previous = link, link = link->next)
        if (link->item == fade) {
            EraseFade(link, previous);
            return;
        }
}

void ClearFades()
{
    TileUpdateGuard lock;
    while (fades.item)
        EraseFade(&fades, nullptr);
}
}

void Tile::RemoveFadeItemsForTile(int trait)
{
    TileUpdateGuard lock;
    FnvTile::FadeLink* previous = nullptr;
    for (auto* link = &FnvTile::fades; link && link->item;) {
        if (link->item->tile == this && (trait == INT_MIN || link->item->trait == trait)) {
            FnvTile::EraseFade(link, previous);
            link = previous ? previous->next : &FnvTile::fades;
        } else {
            previous = link;
            link = link->next;
        }
    }
}

Tile::Tile() : xTraits(16, false), pParent(nullptr), uiFlags(0),
               bNeedsNiUpdate(false), bSpeechChallengeFailure(false) {}
TileText::TileText(Tile3D* parent) : fTextWidth(0), xOffset(0), unk40(0), unk44(0), unk48(0)
{
    if (parent)
        SetParent(parent, nullptr);
}

void* TileText::operator new(size_t bytes) { return TileAllocate(bytes); }
void TileText::operator delete(void* p) noexcept { FnvMemory::Free(p); }

// PC 0x00a0bbf0. C++ emits the deleting destructor and invokes the base
// destructor in both cases. The base still owns the final model reference.
TileText::~TileText()
{
    if (!(uiFlags & Released))
        Release();
}

// PC 0x009ff690. Detach first; never let an extra's destructor reach back
// into a tile whose model pointer is already being destroyed.
void Tile::Release()
{
    AutoMemContext context(13);
    TileUpdateGuard lock;
    if (uiFlags & Released)
        return;
    MarkDeleting(*this);
    Interface_TileIsBeingDeleted(this);
    uiFlags |= Released;
    SeverExtraData();
    SetParent(nullptr, nullptr);
    for (unsigned i = 0; i < xTraits.iSize; ++i) {
        auto* value = xTraits.pBuffer[i];
        if (value) {
            value->~Value();
            FnvMemory::Free(value);
        }
    }
    xTraits._Deallocate(xTraits.pBuffer);
    xTraits.pBuffer = nullptr;
    xTraits.iSize = xTraits.SimpleArrayStorage = 0;
    RemoveFadeItemsForTile(INT_MIN);
    if (spModel && spModel->m_pkParent)
        spModel->m_pkParent->RemoveObject(spModel);
    while (xChildren.m_pkHead)
        delete Unlink(xChildren, xChildren.m_pkHead);
}

// PC 0x009ff340: the interface notification occurs here even if Release
// already ran. Queue the model before the NiPointer member drops its ref.
Tile::~Tile()
{
    TileUpdateGuard lock;
    Interface_TileIsBeingDeleted(this);
    if (!(uiFlags & Released)) {
        Warning_005b5e40("Tile destroyed without Release");
        Release();
    }
    if (uiFlags & Dirty)
        Unlink(pendingTiles, FindChild(pendingTiles, this));
    uiFlags &= ~Dirty;
    if (Unlink(sleepingTiles, FindChild(sleepingTiles, this)) && (uiFlags & Hibernating))
        --DAT_011f32d8;
    uiFlags &= ~(Hibernating | Promoted);
    if (spModel)
        NiObjectGarbage_Add(spModel.m_pObject);
}
