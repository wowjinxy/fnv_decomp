"""Win32 geometry block sizing, strip streams, references and replacement."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_screen_geometry import GEOMETRY
from x86_triangle_data import STRIPS


def run():
    geom, strip = source(GEOMETRY), source(STRIPS)
    load = source('tools/x64/fnv_native_nistream_load.cpp')
    check('strip_storage', '\n'.join([r'''
#include <cassert>
#include <cstdlib>
#include <cstring>
#include <intrin.h>
#include "NiObjectGroup.h"
static NiObjectGroup* geometryGroup;
static int releases, drops;
namespace FnvMemory { void Free(void*) { ++drops; } }
void* _NiMalloc_00aa1070(unsigned size) { return std::malloc(size); }
void _NiFree_00aa10f0(void* p) { if (p) ++releases; std::free(p); }
struct NiBound { int m_kCenter; float m_fRadius; };
struct NiObject {
    virtual unsigned GetBlockAllocationSize() { return 0; }
};
struct NiGeometryData : NiObject {
    unsigned short m_usDataFlags = 0, m_usVertices = 0;
    void *m_pkVertex = nullptr, *m_pkNormal = nullptr, *m_pkTexture = nullptr, *m_pkColor = nullptr;
    NiBound m_kBound{4, 9};
    virtual void SetObjectBound(NiBound*);
    unsigned GetBlockAllocationSize() override;
    virtual NiObjectGroup* GetGroup();
    virtual void SetGroup(NiObjectGroup*);
};
struct NiStream;
struct NiTriBasedGeomData : NiGeometryData {
    unsigned short m_usTriangles = 3;
    void LoadBinary(NiStream&) {}
};
struct NiTriStripsData : NiTriBasedGeomData {
    unsigned short m_usStrips = 0;
    unsigned short *m_pusStripLengths = nullptr, *m_pusStripLists = nullptr;
    unsigned GetBlockAllocationSize() override;
    ~NiTriStripsData();
    void LoadBinary(NiStream&);
};
''',
        method(load, 'void NiObjectGroup::DecRefCount('),
        method(load, 'void* NiObjectGroup::Allocate('),
        *(method(geom, sig) for sig in (
            'NiObjectGroup* __cdecl NiGeometryData_GetGroup()', 'void __stdcall NiGeometryData_SetGroup(',
            'void NiGeometryData::SetObjectBound(', 'unsigned int NiGeometryData::GetBlockAllocationSize(',
            'NiObjectGroup* NiGeometryData::GetGroup()', 'void NiGeometryData::SetGroup(')),
        strip[strip.index('namespace fnv_00a761c0 {'):strip.index('// @fnv 0x00a761c0')],
        *(method(strip, sig) for sig in (
            'unsigned NiTriStripsData::GetBlockAllocationSize(', 'NiTriStripsData::~NiTriStripsData()',
            'void __fastcall NiTriStripsData_Replace(', 'void NiTriStripsData::LoadBinary(')),
        r'''
using fnv_00a761c0::BinaryA;
const unsigned char data[] = {2,0, 4,0,3,0, 1, 0,0,1,0,2,0,3,0,4,0,5,0,6,0};
unsigned readBytes(BinaryA* stream, void* out, unsigned n, unsigned*, unsigned) {
    assert(stream->pos+n <= sizeof(data));
    std::memcpy(out, data+stream->pos, n);
    return n;
}
struct NiStream {
    char pad[0xd8];
    unsigned version = 0x0a000111;
    char pad2[0x24c-0xdc];
    BinaryA* stream;
};
int main() {
    NiGeometryData g;
    NiBound out{};
    g.SetObjectBound(nullptr);
    g.SetObjectBound(&out);
    assert(out.m_kCenter==4 && out.m_fRadius==9);
    g.m_usVertices=4;
    g.m_pkVertex=g.m_pkNormal=g.m_pkTexture=g.m_pkColor=&out;
    assert(g.GetBlockAllocationSize()==4*(12+12+16));
    g.m_usDataFlags=0x1001;
    assert(g.GetBlockAllocationSize()==4*(12+36+16+8));
    BinaryA binary{0,0,readBytes};
    NiStream s;
    s.stream=&binary;
    unsigned short storage[9]{};
    NiObjectGroup group{sizeof(storage),storage,storage,1};
    g.SetGroup(&group);
    {
        NiTriStripsData shared;
        shared.LoadBinary(s);
        assert(binary.pos==sizeof(data) && shared.GetBlockAllocationSize()==sizeof(storage));
        assert(shared.m_pusStripLengths==storage && shared.m_pusStripLists==storage+2);
        assert(group.m_uiRefCount==3 && storage[8]==6);
        NiTriStripsData_Replace(&shared,nullptr,2,storage,storage+2);
        assert(group.m_uiRefCount==3 && shared.m_usTriangles==3);
        shared.m_usTriangles=65535;
        assert(shared.GetBlockAllocationSize()==10);
    }
    assert(group.m_uiRefCount==1 && !drops && !releases);
    g.SetGroup(nullptr);
    binary.pos=0;
    {
        NiTriStripsData owned;
        owned.LoadBinary(s);
        auto lengths=owned.m_pusStripLengths;
        auto indices=static_cast<unsigned short*>(_NiMalloc_00aa1070(14));
        NiTriStripsData_Replace(&owned,nullptr,2,lengths,indices);
        assert(owned.m_pusStripLengths==lengths && owned.m_pusStripLists==indices && releases==1);
    }
    assert(releases==3 && !drops);
}
''']))


if __name__ == '__main__':
    run()
