"""Check Win32 controller construction and NiPointer release in guarded storage."""
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_controller_lifetime import CALLERS, TIME


def run():
    unit = source(TIME)
    start = unit.index('static_assert(sizeof(NiTimeController) == 0x34);')
    body = unit[start:unit.index('\n}', unit.index('void __fastcall FnvConstructTimeController(', start)) + 2]
    for path, args in CALLERS.items():
        s = source(path)
        assert s.count('::FnvConstructTimeController(') == len(args), path
    check('time_controller_lifetime', '\n'.join([r'''
#include <cassert>
#include <cstddef>
#include <cfloat>
#include <cstring>
#include <new>
#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiPointer.h"

static int sequence;
struct NiObject {
    unsigned int refs;
    NiObject() : refs(0) {}
    void IncRefCount() { ++refs; }
    void DecRefCount() { assert(refs); if (!--refs) DeleteThis(); }
    virtual ~NiObject() { sequence = 10 * sequence + 2; }
    virtual void DeleteThis() { sequence = 10 * sequence + 1; }
};
struct NiTimeController : NiObject {
    enum {CLAMP=2, ACTIVE_MASK=8, COMPUTESCALEDTIME_MASK=64};
    unsigned short m_uiObjectFlags;
    unsigned char pad[2];
    float m_fFrequency, m_fPhase, m_fLoKeyTime, m_fHiKeyTime;
    float m_fStartTime, m_fLastTime, m_fWeightedLastTime, m_fScaledTime;
    NiObject* m_pkTarget;
    NiPointer<NiTimeController> m_spNext;
    NiTimeController();
    ~NiTimeController() override;
    virtual bool TargetIsRequiredType() const = 0;
};
struct Child : NiTimeController { bool TargetIsRequiredType() const override { return true; } };
''', body, r'''
int main()
{
    NiObject target;
    Child other;
    for (unsigned int refs=0; refs<=2; ++refs) {
        sequence = 0;
        alignas(NiTimeController) unsigned char data[0x3c];
        memset(data, 0xcd, sizeof data);
        FnvConstructTimeController(data);
        auto* c = reinterpret_cast<NiTimeController*>(data);
        assert(!c->refs && c->m_uiObjectFlags == 0x4c);
        assert(data[10] == 0xcd && data[11] == 0xcd);
        assert(c->m_fFrequency == 1 && c->m_fPhase == 0);
        assert(c->m_fLoKeyTime == FLT_MAX && c->m_fHiKeyTime == -FLT_MAX);
        assert(c->m_fStartTime == -FLT_MAX && c->m_fLastTime == -FLT_MAX);
        assert(c->m_fWeightedLastTime == 0 && c->m_fScaledTime == -FLT_MAX);
        assert(!c->m_pkTarget && !c->m_spNext.m_pObject);
        c->m_pkTarget = &target;
        target.refs = 7;
        other.refs = refs;
        if (refs) c->m_spNext.m_pObject = &other;
        c->~NiTimeController();
        assert(sequence == (refs == 1 ? 12 : 2));
        assert(other.refs == (refs == 2 ? 1u : 0u) && target.refs == 7);
        for (auto i=0x34; i<sizeof data; ++i) assert(data[i] == 0xcd);
    }
}
''']), headers=('include/NiPointer.h',))


if __name__ == '__main__':
    run()
