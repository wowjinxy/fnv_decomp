"""Exercise Win32 NiMain's texture-property callback through the native registry."""
from build_x64 import ROOT
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_curve_owners import definition
from x86_scene_defaults import SDM, TEXTURE


def run():
    sdm, texture = source(SDM), source(TEXTURE)
    register = 'NiStream::RegisterObjectLoader("NiTexturingProperty", LoadTexturingProperty);'
    unregister = 'NiStream::UnregisterObjectLoader("NiTexturingProperty");'
    assert sdm.count(register) == sdm.count(unregister) == 1
    assert sdm.index('NiTexturingProperty::InitializePoint3();') < sdm.index(register)
    assert sdm.index(unregister) < sdm.index('        NiTexturingProperty__SDMShutdown();')
    native = (ROOT / 'tools/x64/fnv_native_nistream.cpp').read_text(encoding='latin1')
    check('texture_loader', '\n'.join([
        '#include <cassert>\n#include <map>\n#include <mutex>',
        '#include "fnv_native_nistream.h"\n#include "NiStream.h"',
        definition(native, 'struct Registry') + ';',
        definition(native, 'Registry& RegistryInstance()'),
        definition(native, 'int NiStream::RegisterObjectLoader('),
        definition(native, 'void NiStream::UnregisterObjectLoader('),
        'namespace FnvNif {', definition(native, 'Factory FindFactory('), '}',
        # Isolate allocation and dispatch from the still-unlinked property vtable.
        # Record each construction and use a nonzero base adjustment in the probe.
        PROBE,
        definition(texture, 'NiTexturingProperty* CreateTexturingProperty()'),
        definition(sdm, 'static NiObject* __cdecl LoadTexturingProperty()'),
        'int main() { for (int i=0; i!=2; ++i) {',
        '    assert(!FnvNif::FindFactory("NiTexturingProperty"));',
        register,
        '    auto load = FnvNif::FindFactory("NiTexturingProperty");',
        '    assert(load == LoadTexturingProperty && !FnvNif::FindFactory("NiTexture"));',
        '    assert(constructed == i);',
        '    auto* base = load();',
        '    assert(constructed == i+1 && base == actual && base->tag == 53);',
        unregister,
        '    assert(!FnvNif::FindFactory("NiTexturingProperty"));',
        '    delete actual;',
        '} }',
    ]))


PROBE = r'''
struct Prefix { unsigned prefix; };
class NiObject { public: unsigned tag = 53; };
static class NiTexturingProperty* actual;
static int constructed;
class NiTexturingProperty : public Prefix, public NiObject {
    unsigned char tail[0x28];
public:
    NiTexturingProperty() { actual = this; ++constructed; }
};
enum TexturingPropertyAllocation { TEXTURING_PROPERTY_ALLOCATION };
void* operator new(size_t bytes, TexturingPropertyAllocation) {
    assert(bytes == 0x30);
    return ::operator new(bytes);
}
void operator delete(void* p, TexturingPropertyAllocation) noexcept {
    ::operator delete(p);
}
'''


if __name__ == '__main__':
    run()
