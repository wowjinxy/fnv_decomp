"""Win32 439260/4392C0 and the 49EC80/49ED40 stencil lifecycle."""
from build_x64 import ROOT
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_curve_owners import definition
from x86_scene_defaults import PROPERTY_CTOR, PROPERTY_DTOR, STENCIL_CTOR, WATER, SKY, STENCIL_HEADER


def run():
    ctor, dtor, stencil, water = map(source, (PROPERTY_CTOR, PROPERTY_DTOR, STENCIL_CTOR, WATER))
    fail = source('src/staging/blk_00520000_od.cpp')
    base = 'NiProperty::NiProperty() = default;'
    drop = 'NiProperty::~NiProperty() = default;'
    assert base in ctor and drop in dtor
    assert 'NiPropertyBase' not in ctor and 'FUN_00439260' not in stencil
    sky = source(SKY)
    assert all(STENCIL_HEADER in unit for unit in (sky, water, stencil))
    header = (ROOT / 'tools/x64/fnv_win32_stencil.h').read_text()
    assert 'new ::FUN_0049ec80;' in sky and 'new FUN_0049ec80;' in water
    assert 'minY->NiStencilProperty_SetDrawMode( 3);' in ' '.join(water.split())
    settings = sky[sky.index('        obj->SetEnabled(true);', sky.index('new ::FUN_0049ec80;')):]
    settings = settings[:settings.index('        g_011deb34.m_pObject->AttachProperty(')]
    check('stencil_lifetime', '\n'.join([
        LAYOUT, base, drop,
        definition(dtor, 'void* NiProperty::DestroyAndFree('),
        definition(water, 'void NiObjectNET::SetField_00439360('),
        definition(water, 'void NiObjectNET::NiStencilProperty_SetStencilFunction('),
        definition(fail, 'void NiObjectNET::NiStencilProperty_SetStencilFailAction('),
        definition(water, 'void NiObjectNET::NiStencilProperty_SetStencilPassZFailAction('),
        definition(water, 'void NiObjectNET::NiStencilProperty_SetDrawMode('),
        definition(header, 'class FUN_0049ec80 : public NiProperty') + ';',
        definition(stencil, 'FUN_0049ec80::FUN_0049ec80()'),
        'void skySettings(FUN_0049ec80* obj) {', settings, '}',
        definition(water, 'void NiStencilProperty::Destroy()'),
        definition(water, 'void* NiStencilProperty::DestroyAndFree('),
        TEST,
    ]))


# Instrument the base and allocator, not the setters or the deleting paths.
LAYOUT = r'''
#include <cassert>
#include <new>
#include <cstring>
void* DAT_0101e07c;
unsigned created, dropped, released;
void* last;
struct NiMemObject {
    static void operator delete(void* p, size_t size) {
        assert(p == last && created == dropped && !released);
        released = size;
    }
};
struct NiObjectNET : NiMemObject {
    void* table;
    unsigned rest[5];
    NiObjectNET() { ++created; last=this; }
    ~NiObjectNET() { assert(last == this && !released); ++dropped; }
    void SetField_00439360(unsigned short, unsigned, unsigned);
    void NiStencilProperty_SetStencilFunction(unsigned short);
    void NiStencilProperty_SetStencilFailAction(unsigned short);
    void NiStencilProperty_SetStencilPassZFailAction(unsigned short);
    void NiStencilProperty_SetDrawMode(unsigned short);
};
struct NiProperty : NiObjectNET {
    NiProperty();
    ~NiProperty();
    void* DestroyAndFree(unsigned);
};
struct NiStencilProperty : NiProperty {
    unsigned payload[3];
    void Destroy();
    void* DestroyAndFree(unsigned);
};
'''

TEST = r'''
int main() {
    static_assert(sizeof(NiProperty)==0x18 && sizeof(NiStencilProperty)==0x24);
    static_assert(sizeof(FUN_0049ec80)==0x24);
    alignas(16) unsigned char bytes[0x34];
    memset(bytes, 0x5b, sizeof(bytes));
    auto* init = ::new (bytes+8) FUN_0049ec80;
    assert(init->table == &DAT_0101e07c && init->m_usFlags==0x4180);
    assert(!init->m_uiCount && init->m_iIndex==-1);
    init->NiStencilProperty_SetDrawMode(3);
    assert(init->m_usFlags==0x4d80 && !init->m_uiCount && init->m_iIndex==-1);
    init->~FUN_0049ec80();
    init = ::new (bytes+8) FUN_0049ec80;
    init->m_uiCount = 0x12345678;
    skySettings(init);
    assert(init->m_usFlags==0x4101 && init->m_uiCount==0xff && init->m_iIndex==-1);
    assert(bytes[8+0x1a]==0x5b && bytes[8+0x1b]==0x5b);
    init->~FUN_0049ec80();
    for (unsigned flags=0; flags<4; ++flags) {
        released = 0;
        auto* base = ::new (bytes+8) NiProperty;
        assert(base->DestroyAndFree(flags)==base);
        assert(released==((flags&1)?0x18:0) && created==dropped);
        released = 0;
        auto* st = ::new (bytes+8) NiStencilProperty;
        assert(st->DestroyAndFree(flags)==st);
        assert(released==((flags&1)?0x24:0) && created==dropped);
    }
    assert(created == 10 && dropped == 10);
    for (int i=0;i<8;++i) assert(bytes[i]==0x5b && bytes[i+0x2c]==0x5b);
}
'''


if __name__ == '__main__':
    run()
