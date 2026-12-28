"""Exercise Win32 pathing queue slots, pool reuse, reference order and drain."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_actor_queue import MANAGER, STAGE, QUEUE


def run():
    manager = source(MANAGER + '.cpp')
    assert 'fnv_win32_actor_queue.inl' in manager
    assert source(STAGE + '900000_o2.cpp') == QUEUE
    decls = source(MANAGER + '_decls.h')
    decls = decls[decls.index('enum PATHING_MESSAGE_TYPE'):decls.index('#include "../../../include/NiMemObject.h"')]
    ctor = source('src/gamebryo2.2/corelibs/nimain/nismartpointer.h')
    start = ctor.index('ActorPathingMessageQueue::ActorPathingMessageQueue()')
    ctor = ctor[start:ctor.index('\n{}', start) + 3]
    assign = method(manager, 'ActorPathingMessage& ActorPathingMessage::operator=')
    check('actor_queue', r'''
#include <cassert>
#include <cstddef>
#include <cstdlib>
#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiPointer.h"
#include "ActorPathingMessageQueue.h"
static unsigned inc, dec, releases, frees;
static unsigned* poolWord;
struct PathingSolution {
    int refs = 0;
    void IncRefCount() {
        assert(!*poolWord);
        ++refs; ++inc;
    }
    void DecRefCount() {
        assert(!*poolWord && refs);
        --refs; ++dec;
    }
};
''' + decls + assign + r'''
#include "fnv_win32_actor_queue.inl"
template<> PathPool::BSTFreeList() : m_uiLockState(0), pFree(nullptr) {}
template<> PathPool::~BSTFreeList() = default;
template<> PathLink::BSTFreeListElem() : pNext(nullptr) {}
template<> PathLink::~BSTFreeListElem() = default;
static PathPool g_011d77f0;
LockPrimitive::LockPrimitive() : m_uiLockState(0) {}
LockPrimitive::~LockPrimitive() {}
NiRefObject::NiRefObject() : m_uiRefCount(0) {}
NiRefObject::~NiRefObject() { ++releases; }
void NiRefObject::DeleteThis() { delete this; }
void* NiMemObject::operator new(size_t n) { assert(n==28); return malloc(n); }
void NiMemObject::operator delete(void* p, size_t n) { assert(n==28 && releases); ++frees; free(p); }
''' + ctor + '\n' + QUEUE + r'''
int main() {
    auto& pool = g_011d77f0;
    poolWord = &pool.m_uiLockState;
    PathLink first, second;
    first.pNext = &second;
    pool.pFree = &first;
    PathingSolution a, b;
    {
        ActorPathingMessage x, y, out;
        assert(out.msgType==-1 && !out.spSolution.m_pObject);
        x.msgType=0; x.spSolution=&a;
        y.msgType=1; y.spSolution=&b;
        PathQueue noPool(nullptr);
        assert(!noPool.Push(x) && !noPool.Pop(out));
        auto* q = new ActorPathingMessageQueue;
        q->kLock.m_uiLockState = 1;
        assert(!q->TryPush(y) && !q->TryPop(out) && q->kLock.m_uiLockState==1);
        q->kLock.m_uiLockState = 0;
        assert(q->Push(x) && q->TryPush(y) && !q->Push(y));
        assert(!pool.pFree && a.refs==2 && b.refs==2);
        assert(q->TryPop(out) && out.msgType==0 && out.spSolution.m_pObject==&a);
        assert(q->Pop(out) && out.msgType==1 && out.spSolution.m_pObject==&b);
        assert(a.refs==1 && b.refs==2 && !q->Pop(out));
        assert(pool.pFree==&second && second.pNext==&first);
        assert(q->Push(y) && q->Push(x) && q->pHead==&second && !*poolWord);
        delete static_cast<NiRefObject*>(q);
        assert(releases==1 && frees==1 && pool.pFree==&first && first.pNext==&second);
        assert(a.refs==1 && b.refs==2 && !*poolWord);
        // 009055C0 stops if another caller holds the lock. Recover the
        // retained link with a second owner so the fixture leaks nothing.
        auto* busy = new ActorPathingMessageQueue;
        assert(busy->Push(x));
        auto* pending = busy->pHead;
        busy->kLock.m_uiLockState = 1;
        delete static_cast<NiRefObject*>(busy);
        assert(releases==2 && frees==2 && a.refs==2 && pool.pFree!=pending);
        PathQueue recovery(&pool);
        recovery.pHead = pending;
        recovery.ppTail = &pending->pNext;
        assert(recovery.Pop(out) && out.spSolution.m_pObject==&a);
        assert(pool.pFree==pending && b.refs==1);
    }
    assert(!a.refs && !b.refs && inc==dec);
}
''')


if __name__ == '__main__':
    run()
