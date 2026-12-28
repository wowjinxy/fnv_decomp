"""Win32 secondary-base ownership for the Havok constraint filter."""
from x86_doors import block, edit
from x86_havok_listeners import FILTER

CONSTRAINT = 'src/havok/physics/dynamics/collide/filter/constraint/hkpconstraintcollisionfilter.cpp'
CONTEXT = 'src/havok/physics/utilities/visualdebugger/hkpphysicscontext.cpp'
LISTENER = 'include/hkpConstraintListener.h'
CALLBACKS = 'src/staging/blk_00d80000_o2.cpp'
QUEUE = 'src/havok/physics/dynamics/world/util/hkpworldoperationqueue.cpp'
HEADER = '#include "fnv_win32_constraint_filter.h"\n'


def constraint_filter(text, path):
    if path == QUEUE:
        text = edit(text, '    void hkpConstraintCollisionFilter__constraintBreakingCallbackImmediate(Body*, int);\n', '')
        text = edit(text, 'struct Op\n', HEADER + '#include "hkpConstraintInstance.h"\nstruct Op\n')
        text = edit(text, 'struct OpArray\n', '''static_assert(sizeof(Op) == 20 && offsetof(Op, object) == 4);
static_assert(offsetof(Op, other) == 8 && offsetof(Op, enabled) == 12);
struct OpArray
''')
        # CF7AD0 -> CF771A retains both before unlocking. CF81F0
        # consumes the payload, then drops both references in order.
        text = block(text, '    case 35:\n        ((Obj*)dst->f04)', '        hkReferencedObject_unlockAll();',
                     '''    case 35:
        reinterpret_cast<hkpConstraintCollisionFilter*>(dst->f04)->addReference();
        reinterpret_cast<hkpConstraintInstance*>(dst->f08)->addReference();
''')
        text = block(text, '        case 35:\n            p->object->hkpConstraintCollisionFilter', '        case 23:',
                     '''        case 35: {
            auto* filter = reinterpret_cast<hkpConstraintCollisionFilter*>(p->object);
            auto* constraint = reinterpret_cast<hkpConstraintInstance*>(p->other);
            filter->DispatchConstraintChange(constraint, p->enabled != 0);
            filter->removeReference();
            constraint->removeReference();
            break;
        }
''')
    if path == LISTENER:
        text = edit(text, 'class hkpConstraintInstance;', '''class hkpConstraintInstance;
class hkpWorld;
struct ConstraintFilterEvent
{
    hkpWorld* world;
    hkpConstraintInstance* constraint;
};
static_assert(sizeof(ConstraintFilterEvent) == 8);''')
        return block(text, '    virtual void c0c();', '};', '''    virtual void c0c(void*);
    virtual void c10(void*);
    virtual void ConstraintBreakingCallback(const ConstraintFilterEvent*);
    virtual void ConstraintRepairedCallback(const ConstraintFilterEvent*);
''')
    if path == CONTEXT:
        text = edit(text, 'extern "C" void* const DAT_010cb1e4[];', '')
        return block(text, '// sub ecx,0x58; jmp target == MSVC adjustor thunk',
                     'template <typename T> __forceinline void hkArrayBase<T>::removeAt', LISTENER_METHODS)
    if path == FILTER:
        text = block(text, 'class FUN_00def160 :', '// @fnv 0x00d87bf0', HEADER + '\n')
        text = edit(text, 'FUN_00d87bf0::~FUN_00d87bf0()', 'hkpConstraintCollisionFilter::~hkpConstraintCollisionFilter()')
        text = edit(text, 'static_assert(sizeof(FUN_00def160) == 0x40);', '')
        return edit(text, 'static_assert(sizeof(FUN_00d87bf0) == 0x44);', '')
    if path == CALLBACKS:
        text = block(text, 'struct D85A0 {', 'struct D85Msg {', '')
        text = edit(text, '    D85A0* p;', '    ConstraintFilterEvent* p;')
        text = edit(text, '(D85Ctn*)(event.p->unk04 + 0x20)', 'reinterpret_cast<D85Ctn*>(&event.p->constraint->m_listeners)')
        text = block(text, '                // The shared c14 slot', '                hkMonitorStream* p2',
                     '''                auto* listener = static_cast<hkpConstraintListener*>(ctn->entries[i]);
                listener->ConstraintBreakingCallback(event.p);
''')
        text = block(text, 'struct D86050Self {', 'struct D86050Stamps {', '')
        text = edit(text, 'fireConstraintRepaired(D86050Self* event)', 'fireConstraintRepaired(ConstraintFilterEvent* event)')
        text = edit(text, '&event->unk04->m_listeners', '&event->constraint->m_listeners')
        text = block(text, '            // The shared c18 slot', '            prof = (hkMonitorStream*)TlsGetValue',
                     '''            auto* listener = static_cast<hkpConstraintListener*>(arr->m_pElements[i]);
            listener->ConstraintRepairedCallback(event);
''')
    if path != CONSTRAINT:
        return text
    text = block(text, 'struct VtableObject\n', '__forceinline void hkpWorld::lockCriticalOperations()', HEADER + CONSTRUCTOR)
    text = block(text, 'struct S_00d87e30_Typed\n', '// @fnv 0x00d87e30', '')
    text = block(text, 'void S_00d87e30::ProcessCollisionEvent(', '    hkpEntity* a = constraint->m_pEntityA;',
                 '''void hkpConstraintCollisionFilter::ConstraintRemovedCallback(hkpConstraintInstance* constraint)
{
    if (!constraint || constraint->m_data->getType() == 11)
        return;
    if (!constraint->m_entities[0]->m_kCollidable.m_pCollisionShape ||
        !constraint->m_entities[1]->m_kCollidable.m_pCollisionShape)
        return;
''')
    text = edit(text, 'constraint->m_pEntityA', 'constraint->m_entities[0]')
    text = edit(text, 'constraint->m_pEntityB', 'constraint->m_entities[1]')
    text = edit(text, 'hkpPairCollisionFilter_enableCollisionsBetween(a, b)', 'enableCollisionsBetween(a, b)')
    text = edit(text, 'if (m_pCollisionFilter &&', 'if (m_childFilter &&')
    text = edit(text, 'static_cast<CollidableFilterView*>(m_pCollisionFilter)',
                'static_cast<hkpCollidableCollidableFilter*>(m_childFilter)')
    text = block(text, '// FUN_00d87d70 candidate', '// @fnv 0x00d87d70', '')
    text = edit(text, 'void FUN_00d87d70_cls::hkpConstraintCollisionFilter_constraintAddedCallback(A* constraint)',
                'void hkpConstraintCollisionFilter::ConstraintAddedCallback(hkpConstraintInstance* constraint)')
    text = edit(text, 'constraint->m_prov->unk20()', 'constraint->m_data->getType()')
    text = edit(text, 'constraint->m_kPointB', 'constraint->m_entities[0]', 2)
    text = edit(text, 'constraint->m_iThirdValue', 'constraint->m_entities[1]', 3)
    text = edit(text, '((Cls40*)((char*)this - 0x40))->hkpPairCollisionFilter_disableCollisionsBetween(',
                'disableCollisionsBetween(')
    text = block(text, 'struct S_00d87f60_Arg\n', 'struct Sub_b1297\n', EVENTS)
    text = block(text, 'struct Thing_b1297\n', 'struct Elem_b1297;', '')
    text = block(text, 'struct WorldOpTask\n', '// @fnv 0x00d87ca0', '')
    text = edit(text, 'void WorldOpTask::hkpConstraintCollisionFilter_updateFromWorld(',
                'void hkpConstraintCollisionFilter::UpdateFromWorld(')
    text = edit(text, 'this->m_30.Init();', 'm_disabledPairs.ProcessEntries_00cb1e00();')
    text = edit(text, 'this->m_40.v1(pSub->GetItem(j));',
                'ConstraintAddedCallback(static_cast<hkpConstraintInstance*>(pSub->GetItem(j)));')
    # MSVC emits all five adjustors for the real filter. Preserve the world
    # traversal above; breaking/repair are now implemented together in EVENTS.
    cut = text.index('// sub ecx,0x14; jmp target')
    if text[cut:].count('// @fnv ') != 7:
        raise ValueError('Unexpected constraint-filter variant')
    return text[:cut]

# CD1EB0 and the six 010CB1E4 entries at A89AF0 (ret 4). No event is
# consumed by the listener base. Unsized delete uses global 00401030.
LISTENER_METHODS = '''hkpConstraintListener::~hkpConstraintListener() = default;
void hkpConstraintListener::ConstraintAddedCallback(hkpConstraintInstance*) {}
void hkpConstraintListener::ConstraintRemovedCallback(hkpConstraintInstance*) {}
void hkpConstraintListener::c0c(void*) {}
void hkpConstraintListener::c10(void*) {}
void hkpConstraintListener::ConstraintBreakingCallback(const ConstraintFilterEvent*) {}
void hkpConstraintListener::ConstraintRepairedCallback(const ConstraintFilterEvent*) {}

'''

CONSTRUCTOR = '''#include "hkpConstraintInstance.h"
#include "hkpConstraintData.h"

static_assert(offsetof(hkpConstraintInstance, m_data) == 0xc);
static_assert(offsetof(hkpConstraintInstance, m_entities) == 0x14);
static_assert(offsetof(hkpEntity, m_world) == 8 && offsetof(hkpEntity, m_kCollidable) == 0x10);
static_assert(offsetof(hkpWorld, m_criticalOperationsLockCount) == 0x94);

// @fnv 0x00d87c20
void hkpConstraintCollisionFilter::DispatchConstraintChange(hkpConstraintInstance* c, bool broken)
{
    if (broken)
        ConstraintRemovedCallback(c);
    else
        ConstraintAddedCallback(c);
}

// @fnv 0x00d87c50
hkpConstraintCollisionFilter::hkpConstraintCollisionFilter(hkpCollisionFilter* child)
    : hkpPairCollisionFilter(child)
{
    m_type = 6;
}

'''

EVENTS = '''struct ConstraintChange
{
    unsigned char kind;
    hkpConstraintCollisionFilter* filter;
    hkpConstraintInstance* constraint;
    unsigned char broken;
    unsigned char unused[7];  // CF7690 copies the entire five-word operation
};
static_assert(sizeof(ConstraintChange) == 20 && offsetof(ConstraintChange, broken) == 12);
static_assert(offsetof(ConstraintChange, filter) == 4 && offsetof(ConstraintChange, constraint) == 8);

static void ChangeConstraint(hkpConstraintCollisionFilter* self, const ConstraintFilterEvent* event, bool broken)
{
    if (event->world->m_criticalOperationsLockCount != 0)
    {
        ConstraintChange op{0x23, self, event->constraint, static_cast<unsigned char>(broken)};
        event->world->hkpWorld_queueOperation(&op);
    }
    else
        self->DispatchConstraintChange(event->constraint, broken);
}

// @fnv 0x00d87f00
void hkpConstraintCollisionFilter::ConstraintBreakingCallback(const ConstraintFilterEvent* event)
{
    ChangeConstraint(this, event, true);
}

// @fnv 0x00d87f60
void hkpConstraintCollisionFilter::ConstraintRepairedCallback(const ConstraintFilterEvent* event)
{
    ChangeConstraint(this, event, false);
}

'''
