// Win32 01088158 / 010883F8: the actor and list tables share slots 1..6.
// Not the unrelated WaitableObject queue recovered as ::QueuedMessage.
#include "BSTFreeList.h"
#include <new>

using PathQueue = BSTCommonLLMessageQueue<ActorPathingMessage>;
using PathPool = BSTFreeList<ActorPathingMessage>;
using PathLink = BSTFreeListElem<ActorPathingMessage>;
static_assert(sizeof(ActorPathingMessage)==8 && offsetof(ActorPathingMessage, spSolution)==4);
static_assert(sizeof(PathLink)==12 && offsetof(PathLink, pNext)==8);
static_assert(sizeof(PathPool)==12 && offsetof(PathPool, m_uiLockState)==4 && offsetof(PathPool, pFree)==8);
static_assert(sizeof(PathQueue)==0x14 && offsetof(PathQueue, kLock)==4 &&
              offsetof(PathQueue, pFreeList)==8 && offsetof(PathQueue, pHead)==12 &&
              offsetof(PathQueue, ppTail)==16);
static_assert(sizeof(ActorPathingMessageQueue)==0x1c && offsetof(ActorPathingMessageQueue, m_uiRefCount)==0x18);

extern "C" long __cdecl _InterlockedCompareExchange(long volatile*, long, long);
#pragma intrinsic(_InterlockedCompareExchange)
namespace {
    // 0043B460 takes destination, comparand, exchange (opposite intrinsic order).
    bool takePathLock(unsigned& word, bool wait) {
        do {
            if (!_InterlockedCompareExchange(reinterpret_cast<volatile long*>(&word), 1, 0))
                return true;
        } while (wait);
        return false;
    }
    void dropPathLock(unsigned& word) {
        _InterlockedCompareExchange(reinterpret_cast<volatile long*>(&word), 0, 1);
    }
}

// 006E9BD0 and 00800190. Copy construction (006E9C30) retains spSolution.
ActorPathingMessage::ActorPathingMessage() : msgType(-1), spSolution(nullptr) {}
ActorPathingMessage::~ActorPathingMessage() = default;

// 00905580. The lock constructor initializes its word to zero.
PathQueue::BSTCommonLLMessageQueue(PathPool* pool) : pFreeList(pool), pHead(nullptr), ppTail(&pHead) {}
// 009055C0 calls 006EC390, not the waiting Pop.
PathQueue::~BSTCommonLLMessageQueue() {
    ActorPathingMessage message;
    while (TryPop(message)) {}
}

// 009054A0/006EC0D0 and 00905510/006EC390 dispatch slots +14h/+18h.
bool PathQueue::Push(const ActorPathingMessage& message) {
    takePathLock(kLock.m_uiLockState, true);
    bool ok = EnqueueMessage(message);
    dropPathLock(kLock.m_uiLockState);
    return ok;
}
bool ActorPathingMessageQueue::Push(const ActorPathingMessage& message) {
    return PathQueue::Push(message);
}
bool PathQueue::TryPush(const ActorPathingMessage& message) {
    if (!takePathLock(kLock.m_uiLockState, false)) return false;
    bool ok = EnqueueMessage(message);
    dropPathLock(kLock.m_uiLockState);
    return ok;
}
bool PathQueue::Pop(ActorPathingMessage& message) {
    takePathLock(kLock.m_uiLockState, true);
    bool ok = RemoveMessage(message);
    dropPathLock(kLock.m_uiLockState);
    return ok;
}
bool PathQueue::TryPop(ActorPathingMessage& message) {
    if (!takePathLock(kLock.m_uiLockState, false)) return false;
    bool ok = RemoveMessage(message);
    dropPathLock(kLock.m_uiLockState);
    return ok;
}

// 009056F0 -> 00905AA0 -> 006ECD60 / 00905B00. Copy only after
// releasing the free-list lock; empty pools do not grow.
bool PathQueue::EnqueueMessage(const ActorPathingMessage& message) {
    if (!pFreeList) return false;
    takePathLock(pFreeList->m_uiLockState, true);
    auto* link = pFreeList->pFree;
    if (link) {
        pFreeList->pFree = link->pNext;
        link->pNext = nullptr;
    }
    dropPathLock(pFreeList->m_uiLockState);
    if (!link) return false;
    ::new (link->kRawElem) ActorPathingMessage(message);
    if (!pHead) ppTail = &pHead;
    *ppTail = link;
    link->pNext = nullptr;
    ppTail = &link->pNext;
    return true;
}

// 00905770 -> 009059C0 -> 00905AE0 (destroy, no free) / 006ECC70.
bool PathQueue::RemoveMessage(ActorPathingMessage& message) {
    auto* link = pHead;
    if (!link) return false;
    auto* item = reinterpret_cast<ActorPathingMessage*>(link->kRawElem);
    message = *item;
    pHead = link->pNext;
    item->~ActorPathingMessage();
    takePathLock(pFreeList->m_uiLockState, true);
    link->pNext = pFreeList->pFree;
    pFreeList->pFree = link;
    dropPathLock(pFreeList->m_uiLockState);
    return true;
}
