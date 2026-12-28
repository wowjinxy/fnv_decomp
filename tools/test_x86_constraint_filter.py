"""Exercise the generated PC filter through the constraint-listener table."""
from test_x86_actor_stop import source
from test_x86_pair_filter import fixture
from test_x86_pair_map import check
from x86_constraint_filter import CONSTRAINT, CONTEXT, FILTER, HEADER, LISTENER, QUEUE


def run():
    pair = fixture()
    main = source(CONSTRAINT)
    context = source(CONTEXT)
    queue = source(QUEUE)
    parent = source(FILTER)
    deletion = parent[parent.index('hkpConstraintCollisionFilter::~hkpConstraintCollisionFilter()'):
                      parent.index('// @fnv 0x00d47280')]
    default = context[context.index('hkpConstraintListener::~'):context.index(
        'template <typename T> __forceinline void hkArrayBase<T>::removeAt',
        context.index('hkpConstraintListener::~'))]
    callbacks = main[main.index('// @fnv 0x00d87c20'):main.index('__forceinline void hkpWorld::lockCriticalOperations')]
    events = main[main.index('struct ConstraintChange'):main.index('struct Sub_b1297')]
    retain = queue[queue.index('    case 35:\n        reinterpret_cast'):queue.index('        hkReferencedObject_unlockAll();',
                   queue.index('    case 35:\n        reinterpret_cast'))]
    drain = queue[queue.index('        case 35: {'):queue.index('        case 23:', queue.index('        case 35: {'))]
    # Fixture boundary: record the two engine refs separately from the child.
    pair = pair.replace('int sequence;', 'int sequence; static const hkReferencedObject *queued[2]; static int held;')
    pair = pair.replace('    assert(sequence==0 && m_referenceCount==1);',
                        '    if (this==queued[0] || this==queued[1]) { assert(this==queued[held++]); ++m_referenceCount; return; }\n'
                        '    assert(sequence==0 && m_referenceCount==1);')
    pair = pair.replace('    assert(sequence++==0 && m_referenceCount==2);',
                        '    if (this==queued[0] || this==queued[1]) { assert(this==queued[2-held--]); --m_referenceCount; return; }\n'
                        '    assert(sequence++==0 && m_referenceCount==2);')
    code = pair + HEADER + default + deletion + '\n' + callbacks + r'''
// Stop at the world and entity boundaries, not at the event or map methods.
struct hkpWorld {
    unsigned char pad[0x94];
    int m_criticalOperationsLockCount;
    void hkpWorld_queueOperation(void*);
};
class hkpConstraintInstance : public hkReferencedObject {};
struct Payload { int type; int* f04; int f08, f0c, f10; };
static int changes, queueCalls;
static hkpConstraintInstance* expected;
void hkpConstraintCollisionFilter::ConstraintAddedCallback(hkpConstraintInstance* arg) {
    assert(arg==expected && held!=1);
    ++changes;
}
void hkpConstraintCollisionFilter::ConstraintRemovedCallback(hkpConstraintInstance* arg) {
    assert(arg==expected && held!=1);
    --changes;
}
''' + events + r'''
static ConstraintChange record;
void hkpWorld::hkpWorld_queueOperation(void* ptr) {
    ++queueCalls;
    std::memcpy(&record, ptr, sizeof record);
    Payload payload;
    static_assert(sizeof(payload)==sizeof(record));
    std::memcpy(&payload,ptr,sizeof payload);
    Payload* dst=&payload;
    switch(record.kind) {
''' + retain + r'''
        break;
    default: assert(false);
    }
}

using Byte=unsigned char;
using UShort=unsigned short;
struct Body;
''' + queue[queue.index('struct Op\n'):queue.index('struct OpArray')] + r'''
void runPending() {
    Op pending;
    static_assert(sizeof(Op)==sizeof(record));
    std::memcpy(&pending,&record,sizeof pending);
    Op* p=&pending;
    switch (p->type) {
''' + drain + r'''
    default: assert(false);
    }
}

__declspec(noinline) void fire(hkpConstraintListener* slot, ConstraintFilterEvent* ev, bool broken) {
    if (broken) slot->ConstraintBreakingCallback(ev);
    else slot->ConstraintRepairedCallback(ev);
}

int main() {
    Recorder heap;
    hkMemoryRouter router;
    router.setHeap(&heap);
    hkMemoryRouter::replaceInstance(&router);
    Child child;
    hkpWorld world{};
    hkpConstraintInstance constraint;
    expected=&constraint;
    ConstraintFilterEvent event{&world,&constraint};
    for (int i=0;i<6;++i) {
        alignas(16) unsigned char data[0x44];
        heap.expected=data;
        sequence=changes=queueCalls=0;
        auto* p=::new (data) hkpConstraintCollisionFilter(&child);
        p->m_memSizeAndFlags=0x8123;
        hkpConstraintListener* slot=p;
        assert((unsigned char*)slot==data+0x40 && p->m_type==6);
        queued[0]=p;
        queued[1]=&constraint;
        for (int locked=0;locked<2;++locked) {
            world.m_criticalOperationsLockCount=locked;
            for (int broken=0;broken<2;++broken) {
                const int before=changes;
                fire(slot,&event,broken!=0);
                if (locked) {
                    assert(changes==before && queueCalls==broken+1 && held==2);
                    assert(record.filter==p && record.constraint==expected && record.broken==broken);
                    assert(constraint.getReferenceCount()==2 && p->getReferenceCount()==2);
                    runPending();
                } else assert(!queueCalls);
                assert(changes==before+(broken?-1:1) && held==0);
                assert(constraint.getReferenceCount()==1 && p->getReferenceCount()==1);
            }
        }
        switch(i) {
        case 0: dispose<hkReferencedObject>(p); break;
        case 1: dispose<hkpCollidableCollidableFilter>(p); break;
        case 2: dispose<hkpShapeCollectionFilter>(p); break;
        case 3: dispose<hkpRayShapeCollectionFilter>(p); break;
        case 4: dispose<hkpRayCollidableFilter>(p); break;
        default: dispose<hkpConstraintListener>(p);
        }
        assert(sequence==3 && child.getReferenceCount()==1);
    }
}
'''
    check('constraint_filter', code, (LISTENER,))


if __name__ == '__main__':
    run()
