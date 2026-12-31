"""PC C31AF0/C31B10: real volume factory and copy bodies with isolated table/parent boundaries."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_particle_loaders import unit


def run():
    box, cylinder, sphere, staging = map(source, map(unit, (
        'nipsysboxemitter', 'nipsyscylinderemitter', 'nipsyssphereemitter', 'blk_00c20000_o2')))
    for code in (box, cylinder, sphere):
        assert '->FUN_00c31af0(' not in code
        assert code.count(') NiPSysVolumeEmitter;') == 2
        assert 'CopyMemberData(' in code
    emitter = box.index('NiPSysEmitter::NiPSysEmitter()')
    check('particle_volumes', '\n'.join([
        r'''
#include <cassert>
#include <new>
#include <cstring>
#include "NiColorA.h"
struct CloningProcess { unsigned calls; };
struct NiObject {};
struct BSFadeNode {};
struct NiMemObject {
    static void* operator new(size_t);
};
static int DAT_010bda2c, DAT_010bd974;
static void* DAT_010bd8b4;
alignas(16) static unsigned char slot[0x68];
static bool fail;
static unsigned bytes;
void* NiMemObject::operator new(size_t n) {
    bytes = n;
    assert(n <= 0x64);
    return fail ? nullptr : slot;
}
struct NiPSysModifier {
    void* table;
    unsigned prefix[5];
    void CopyMembers(NiPSysModifier* dst, CloningProcess& process) {
        assert(dst != this && dst->prefix[4] == 0x55555555);
        dst->prefix[4] = prefix[4];
        ++process.calls;
    }
};
struct NiPSysEmitter : NiPSysModifier {
    float m_fSpeed, m_fSpeedVar, m_fDeclination, m_fDeclinationVar, m_fPlanarAngle, m_fPlanarAngleVar;
    NiColorA m_kInitialColor;
    float m_fInitialRadius, m_fRadiusVar, m_fLifeSpan, m_fLifeSpanVar, m_fScale;
    NiPSysEmitter();
};
struct NiPSysVolumeEmitter : NiPSysEmitter {
    void* m_pkEmitterObj;
    NiPSysVolumeEmitter();
    void CopyMemberData(NiPSysVolumeEmitter*, CloningProcess&);
};
static_assert(sizeof(NiPSysVolumeEmitter) == 0x58);
''',
        method(source('src/bsshader/imagespaceeffectparam.h'), 'NiColorA::NiColorA('),
        box[emitter:box.index('\n{}', emitter) + 3],
        method(sphere, 'NiPSysVolumeEmitter::NiPSysVolumeEmitter()'),
        method(staging, 'static void CopyEmitterMembers('),
        method(staging, 'void NiPSysVolumeEmitter::CopyMemberData('),
        *[method(code, 'NiObject* __cdecl NiPSys' + name + 'Emitter_CreateObject()')
          for code, name in ((box, 'Box'), (cylinder, 'Cylinder'), (sphere, 'Sphere'))],
        r'''
static void exercise(NiObject* (*make)(), unsigned size, void* table) {
    memset(slot, 0x55, sizeof slot);
    fail = true;
    assert(!make() && bytes == size);
    for (unsigned char b : slot) assert(b == 0x55);
    fail = false;
    assert(static_cast<void*>(make()) == slot && bytes == size);
    auto* dst = reinterpret_cast<NiPSysVolumeEmitter*>(slot);
    assert(dst->table == table && !dst->m_pkEmitterObj);
    const float defaults[] = {0,0,0,0,0,0,1,1,1,1,1,0,0,0,1};
    assert(!memcmp(slot+0x18, defaults, sizeof defaults));
    for (unsigned i=0x58; i<size; ++i) assert(!slot[i]);
    for (unsigned i=size; i<sizeof slot; ++i) assert(slot[i] == 0x55);
    NiPSysVolumeEmitter src;
    src.prefix[4] = 456;
    const float values[] = {1,2,3,4,5,6,7,8,9,10,11,12,13,14};
    memcpy(reinterpret_cast<unsigned char*>(&src)+0x18, values, sizeof values);
    src.m_fScale = 37;
    src.m_pkEmitterObj = &src;
    CloningProcess process = {};
    src.CopyMemberData(dst, process);
    assert(process.calls == 1 && dst->prefix[4] == 456);
    assert(!memcmp(slot+0x18, values, sizeof values));
    assert(dst->m_fScale == 1 && !dst->m_pkEmitterObj && dst->table == table);
    for (unsigned i=0x58; i<size; ++i) assert(!slot[i]);
    for (unsigned i=size; i<sizeof slot; ++i) assert(slot[i] == 0x55);
}
int main() {
    exercise(NiPSysBoxEmitter_CreateObject, 0x64, &DAT_010bda2c);
    exercise(NiPSysCylinderEmitter_CreateObject, 0x60, &DAT_010bd8b4);
    exercise(NiPSysSphereEmitter_CreateObject, 0x5c, &DAT_010bd974);
}''']), headers=('include/NiColorA.h',))


if __name__ == '__main__':
    run()
