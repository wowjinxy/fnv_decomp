"""Win32 439260/4392C0 and the 49EC80/49ED40 stencil lifecycle."""
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_curve_owners import definition
from x86_scene_defaults import PROPERTY_CTOR, PROPERTY_DTOR, STENCIL_CTOR, WATER, SKY, STENCIL_HEADER


def run():
    ctor, dtor, stencil, water = map(source, (PROPERTY_CTOR, PROPERTY_DTOR, STENCIL_CTOR, WATER))
    header = source('include/NiStencilProperty.h')
    base = 'NiProperty::NiProperty() = default;'
    drop = 'NiProperty::~NiProperty() = default;'
    assert base in ctor and drop in dtor
    assert 'NiPropertyBase' not in ctor and 'FUN_00439260' not in stencil
    sky = source(SKY)
    assert all(STENCIL_HEADER in unit for unit in (sky, water, stencil))
    assert all('DAT_0101e07c' not in text for text in (sky, water, stencil))
    assert 'new ::NiStencilProperty;' in sky and 'new NiStencilProperty;' in water
    assert 'minY->NiStencilProperty_SetDrawMode( 3);' in ' '.join(water.split())
    settings = sky[sky.index('        obj->SetEnabled(true);', sky.index('new ::NiStencilProperty;')):]
    settings = settings[:settings.index('        g_011deb34.m_pObject->AttachProperty(')]
    check('stencil_lifetime', '\n'.join([
        LAYOUT, base, drop,
        definition(dtor, 'void* NiProperty::DestroyAndFree('),
        'struct NiStencilProperty : NiProperty { NiStencilProperty(); unsigned short mode;',
        'unsigned reference, mask; void Destroy(); void* DestroyAndFree(unsigned);',
        definition(header, '    void SetEnabled('),
        definition(header, '    void SetPassAction('),
        definition(header, '    void SetReference('),
        '};',
        definition(water, 'void NiObjectNET::SetField_00439360('),
        definition(water, 'void NiObjectNET::NiStencilProperty_SetDrawMode('),
        definition(stencil, 'NiStencilProperty::NiStencilProperty()'),
        'void skySettings(NiStencilProperty* obj) {', settings, '}',
        definition(water, 'void NiStencilProperty::Destroy()'),
        definition(water, 'void* NiStencilProperty::DestroyAndFree('),
        TEST,
    ]))


# Instrument the base and allocator, not the setters or the deleting paths.
LAYOUT = r'''
#include <cassert>
#include <new>
#include <cstring>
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
    void NiStencilProperty_SetDrawMode(unsigned short);
};
struct NiProperty : NiObjectNET {
    NiProperty();
    ~NiProperty();
    void* DestroyAndFree(unsigned);
};
'''

TEST = r'''
int main() {
    static_assert(sizeof(NiProperty)==0x18 && sizeof(NiStencilProperty)==0x24);
    alignas(16) unsigned char bytes[0x34];
    memset(bytes, 0x5b, sizeof(bytes));
    auto* init = ::new (bytes+8) NiStencilProperty;
    assert(init->mode==0x4180);
    assert(!init->reference && init->mask==0xffffffffu);
    init->NiStencilProperty_SetDrawMode(3);
    assert(init->mode==0x4d80 && !init->reference && init->mask==0xffffffffu);
    init->~NiStencilProperty();
    init = ::new (bytes+8) NiStencilProperty;
    init->reference = 0x12345678;
    skySettings(init);
    assert(init->mode==0x4101 && init->reference==0xff && init->mask==0xffffffffu);
    assert(bytes[8+0x1a]==0x5b && bytes[8+0x1b]==0x5b);
    init->~NiStencilProperty();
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
