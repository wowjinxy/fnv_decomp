#include "fnv_win32_scrap_manager.h"
#include "fnv_combat_array.inl"

// 006F4320 -> AA5410 -> AA57B0. 512 56-byte nodes round to one 64K
// chunk. The cache may supply a larger block and update the size.
DoorAStar::Storage::Storage()
{
    static_assert(sizeof(Node) * 512 == 0x7000);
    unsigned bytes = (sizeof(Node) * 512 + 0xFFFFu) & ~0xFFFFu;
    base = ScrapHeapManager::Instance().RequestBuffer(bytes);
    cursor = base;
    limit = base + bytes;
    header = nullptr;
}

// 00982610 -> AA5460. Return the actual commitment, not the request.
DoorAStar::Storage::~Storage()
{
    ScrapHeapManager::Instance().ReleaseBuffer(base, static_cast<unsigned>(limit - base));
    base = cursor = nullptr;
}

DoorAStar::AStarSearch() : buckets{}, count(0), priority(-1.0f), queue{},
    best(nullptr), current(nullptr), first(nullptr), yielding(false) {}
DoorAStar::~AStarSearch() = default;

// 006F33B0. Construct StartLocation and DoorList. No scalar resets in the
// derived part of the object; BuildNodePath initializes the chosen fields.
TeleportDoorSearch::TeleportDoorSearch() = default;
static_assert(sizeof(TeleportDoorSearch) == 0x20B8);
static_assert(offsetof(TeleportDoorSearch, start) == 0x2058);
static_assert(offsetof(TeleportDoorSearch, StartLocation) == 0x2064);
static_assert(offsetof(TeleportDoorSearch, GoalNode) == 0x208C);
static_assert(offsetof(TeleportDoorSearch, Restrictions) == 0x2098);
static_assert(offsetof(TeleportDoorSearch, fMaxDist) == 0x209C);
static_assert(offsetof(TeleportDoorSearch, pLockData) == 0x20A0);
static_assert(offsetof(TeleportDoorSearch, DoorList) == 0x20A4);
static_assert(offsetof(TeleportDoorSearch, DoorLockDisposition) == 0x20B4);

// 006F47F0. The space and door reference are filled by the caller.
DoorAStar::Node::AStarNode() : cost(0), fitness(0), parent(nullptr), link(nullptr),
    next(nullptr), key(0), bucketNext(nullptr) {}

// 006F4340 -> 006A1F90 -> 00AA54A0, specialized for aligned, fixed-size
// nodes. Each eight-byte allocation header links back to its predecessor.
DoorAStar::Node* DoorAStar::Storage::AllocateNode()
{
    struct Record { unsigned size; void* previous; };
    static_assert(sizeof(Record) == 8 && alignof(Node) == 4);
    static_assert(std::is_trivially_destructible_v<Node>);
    const unsigned stride = sizeof(Record) + sizeof(Node);
    const unsigned size = static_cast<unsigned>(limit - base);
    if (limit - cursor <= stride && size < 0x800000)
    {
        ScrapHeapManager::Instance().ExpandBuffer(base, size, size);
        limit += size;
    }
    if (limit - cursor <= stride)
        return nullptr;
    header = new (cursor) Record{sizeof(Node), header};
    auto* node = cursor + sizeof(Record);
    cursor += stride;
    return new (node) Node;
}

// 006F4430: the back link addresses a bucket head or the prior node's next.
void DoorAStar::Unlink(Node* n)
{
    if (n->link)
        *n->link = n->next;
    if (n->next)
        n->next->link = n->link;
    n->link = nullptr;
    n->next = nullptr;
}

// 006F4390 / 006F4790. Equal scores go before existing entries.
void DoorAStar::Insert(Node* n)
{
    const float score = n->Score();
    const unsigned index = score >= priority ? 19 : static_cast<unsigned>(score * 19.0 / priority);
    Node** cursor = &queue[index];
    while (*cursor && (*cursor)->Score() < score)
        cursor = &(*cursor)->next;
    if (*cursor)
        (*cursor)->link = &n->next;
    n->next = *cursor;
    n->link = cursor;
    *cursor = n;
}

DoorAStar::Node* DoorAStar::Pop()
{
    for (Node* head : queue)
        if (head)
        {
            Unlink(head);
            return head;
        }
    return nullptr;
}

// 006F3E30 / 00996840. An unchanged entry leaves the output alone.
// The hash chain is independent of the queue links.
int DoorAStar::InsertOrUpdateNode(void* key, float cost, Node*& result)
{
    unsigned id = reinterpret_cast<unsigned>(key);
    Node*& head = buckets[id % 2039];
    for (Node* n = head; n; n = n->bucketNext)
    {
        if (n->key != id)
            continue;
        if (!(n->cost > cost))
            return ASTARNODE_UNCHANGED;
        result = n;
        Unlink(n);
        n->cost = cost;
        return ASTARNODE_UPDATED;
    }
    result = storage.AllocateNode();
    result->key = id;
    result->cost = cost;
    result->bucketNext = head;
    head = result;
    return ASTARNODE_CREATED;
}

// 006F3D00 copies a 12-byte space record, not XYZ coordinates.
DoorAStar::Node* DoorAStar::AddStartNode(void* key, const ParentSpaceNode& space, float estimate)
{
    Node* node;
    switch (InsertOrUpdateNode(key, 0.0f, node))
    {
    case ASTARNODE_CREATED:
        node->fitness = estimate;
        node->space = space;
        Insert(node);
        first = node;
        return node;
    case ASTARNODE_UPDATED:
        return node;
    default:
        return nullptr;
    }
}
