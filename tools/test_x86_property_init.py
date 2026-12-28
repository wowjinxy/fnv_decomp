"""Win32 manual property factories: observe the A5C200 parent and allocation bounds."""
from build_x64 import ROOT
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_curve_owners import definition
from x86_scene_defaults import CULLING, SEQUENCE, SHADE, STENCIL


def run():
    parent = (ROOT / 'tools/x64/fnv_native_niobjectnet.inl').read_text(encoding='latin1')
    check('property_init', '\n'.join([
        LAYOUT,
        definition(parent, 'NiObjectNET::NiObjectNET()'),
        definition(source(SEQUENCE), 'void* __cdecl NiSequenceStreamHelper_CreateObject()'),
        definition(source(CULLING), 'void __cdecl CreateCullingProperty()'),
        definition(source(SHADE), 'void __cdecl NiShadeProperty__SDMInit()'),
        definition(source(STENCIL), 'void* __cdecl NiStencilProperty_CreateObject()'),
        TEST,
    ]))


LAYOUT = r'''
#include <cassert>
#include <cstring>
#include <new>
alignas(16) unsigned char buffer[0x40];
bool fail;
unsigned used;
int DAT_010983bc, DAT_0109f68c, DAT_0109e274, DAT_0101e07c;

struct NiMemObject {
    static void* operator new(size_t n) {
        assert(!used && n <= 0x24);
        used = n;
        memset(buffer, 0x5b, sizeof(buffer));
        return fail ? nullptr : buffer+8;
    }
};
using BSFadeNode = NiMemObject;
struct NiObjectNET : NiMemObject {
    void* table;
    unsigned references = 0;
    const char* name = nullptr;
    void *m_spControllers, *m_ppkExtra;
    unsigned short m_usExtraDataSize, m_usMaxSize;
    NiObjectNET();
};
struct NiProperty : NiObjectNET { NiProperty() = delete; };
struct NiCullingProperty : NiProperty { unsigned short m_uFlags; };
struct NiShadeProperty : NiProperty { unsigned short m_uFlags; int iShaderPropertyType; };
struct NiStencilProperty : NiProperty { unsigned short mode; unsigned flags, mask; };
namespace fnv_scene {
struct Record {
    NiProperty* value;
    void Set(NiProperty* p) { value = p; }
} culling, shade;
}
'''

TEST = r'''
void inspect(unsigned n, void* result, void* table) {
    assert(used == n);
    used = 0;
    for (unsigned i=0; i<sizeof(buffer); ++i)
        if (fail || i<8 || i>=8+n) assert(buffer[i] == 0x5b);
    if (fail) { assert(!result); return; }
    assert(result == buffer+8);
    auto* p = static_cast<NiObjectNET*>(result);
    assert(p->table == table && !p->references && !p->name);
    assert(!p->m_spControllers && !p->m_ppkExtra && !p->m_usExtraDataSize && !p->m_usMaxSize);
}
int main() {
    for (int pass=0; pass<2; ++pass) {
        fail = pass != 0;
        inspect(0x18, NiSequenceStreamHelper_CreateObject(), &DAT_010983bc);
        CreateCullingProperty();
        auto* c = static_cast<NiCullingProperty*>(fnv_scene::culling.value);
        inspect(0x1c, c, &DAT_0109f68c);
        if (c) assert(c->m_uFlags == 0x5b5a);
        NiShadeProperty__SDMInit();
        auto* s = static_cast<NiShadeProperty*>(fnv_scene::shade.value);
        inspect(0x20, s, &DAT_0109e274);
        if (s) assert(s->iShaderPropertyType == -1 && s->m_uFlags == 1);
        auto* t = static_cast<NiStencilProperty*>(NiStencilProperty_CreateObject());
        inspect(0x24, t, &DAT_0101e07c);
        if (t) assert(t->mode == 0x4180 && !t->flags && t->mask == 0xffffffff);
    }
}
'''


if __name__ == '__main__':
    run()
