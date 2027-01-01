"""Win32 E7A860/E7A6A0, all default packing slots and the E7A200 reader."""
import re

from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_shader_packing import PACKERS, OWNER


def packing_sources():
    assert '#include "fnv_win32_shader_packing.inl"' in source(OWNER)
    unit = source(PACKERS)
    assert 'cb_e7' not in unit and 'DAT_010ee898' not in unit
    # PC E7873C/7C/BC/FC targets, with the three-way float dispatch expanded.
    handlers = ('e78f80 e78d50 e78e30 e79160 e79370 e79540 e79760 e79920 e79b40 '
                'e79d00 e78880 e78910 e78a70 e79f40 e7a0a0 '
                'e77950 e77b50 e77d00 e77eb0 e78060 e78210 e783b0 '
                'e76c30 e76e30 e77010 e771f0 e773b0 e77590 e77770').split()
    parts = [next(line for line in unit.splitlines() if line.startswith('struct CopyFill {'))]
    for helper in ('static inline unsigned int PackColor_e78910(', 'static inline void S00e783b0_Pad('):
        parts.append(method(unit, helper))
    parts.append(next(line for line in unit.splitlines() if line.startswith('inline unsigned short minimum(')))
    types = set()
    expected = []
    for address in handlers:
        body = method(unit, '// @fnv 0x00' + address)
        fn, view = re.search(r' (\w+)\((\w+)\* \w+\)\s*\{', body).groups()
        if view not in types:
            parts.append(re.search(r'struct ' + view + r'\s*\{[^}]+\};', unit).group())
            types.add(view)
        parts.append(body)
        expected.append(f'FnvPacking::Pack<decltype(&{fn}), &{fn}>')
    parts.append('#include "fnv_win32_default_packing.inl"')
    parts.append('static const FnvPacking::Converter pc[] = {FnvPacking::NoData,\n' + ',\n'.join(expected) + '};')
    parts.append(unit[unit.index('struct E7Descriptor {'):unit.index('// Maps key to two output values,', unit.index('struct E7Descriptor {'))])
    return '\n'.join(parts)


def run():
    check('shader_packing', '\n'.join([SETUP, packing_sources(), CHECKS]))


SETUP = r'''
#include <cassert>
#include <algorithm>
#include <cstdlib>
#include <cstring>
#include "fnv_asm_helpers.h"
#include "fnv_win32_shader_packing.inl"
unsigned DAT_0126f508[17];
MemoryManager g_memoryManager;
MemoryManager::~MemoryManager() = default;
MemoryManager::ThreadScrapHeapMap::~ThreadScrapHeapMap() = default;
static unsigned made, freed, buffers, heaps, returned;
void* MemoryManager::Allocate(unsigned bytes) {
    assert(!heaps && bytes==16);
    ++heaps;
    return malloc(bytes);
}
void MemoryManager::Deallocate(void* p) {
    assert(heaps==1 && !buffers && freed==18 && p==FnvPacking::table);
    --heaps;
    free(p);
}
void* NiMemObject::operator new(size_t n) {
    assert(n==20 && made<18);
    ++made;
    return malloc(n);
}
void NiMemObject::operator delete(void* p,size_t bytes) {
    assert(bytes==20 && freed<18 && p==FnvPacking::table->m_pBase[freed]);
    ++freed;
    free(p);
}
void* _NiMalloc_00aa1070(unsigned n) {
    assert(n==152 || n==4*made);
    ++buffers;
    void* p=malloc(n);
    memset(p,0xcc,n);
    return p;
}
void _NiFree_00aa10f0(void* p) {
    if (!p) return;
    if (returned>=17) {
        auto* table=FnvPacking::table;
        if (freed<18) {
            assert(p==table->m_pBase[freed]->callbacks.m_pBase);
            for(unsigned i=0;i<38;++i) assert(!static_cast<PackFunction*>(p)[i]);
        } else {
            assert(p==table->m_pBase);
            for(unsigned i=0;i<18;++i) assert(!static_cast<PackEntry**>(p)[i]);
        }
    }
    ++returned;
    assert(buffers);
    --buffers;
    free(p);
}
struct NiPoint3 { float x,y,z; };
struct NiGeometryData {
    struct { void* m_pObject; } m_spAdditionalGeomData;
    NiPoint3* m_pkVertex;
    NiPoint3* m_pkNormal;
    void* m_pkColor;
    unsigned short m_usDataFlags,m_usVertices;
    void* NiGeometryData_GetTextureSet(unsigned short) { assert(false); return nullptr; }
};
struct BSFaceGenModel {
    bool NiAdditionalGeometryData_GetDataStream(...) { assert(false); return false; }
};
'''

CHECKS = r'''
// PC byte selectors at E7875C, E7879C, E787DC and E7881C.
static unsigned Expected(unsigned type, unsigned input) {
    if (input==0) return 0;
    if (input>32 || type>7) return 255;
    unsigned group=(input-1)/4;
    if(type<4) {
        if (!group) return input-1==type?1:input-1>type?2:3;
        const unsigned row[]={0,4,5,6,7,8,9,3};
        return row[group];
    }
    if(type==4) {
        const unsigned row[]={0,10,11,11,12,13,14,15};
        return row["00112000300000040005666677771111"[input-1]-'0'];
    }
    if(group==7) return 0;
    return (type==5?16:23)+group;
}
void CheckTable() {
    auto* t=FnvPacking::table;
    assert(t->m_usSize==18 && t->m_usESize==18 && t->m_usMaxSize==18 && t->m_usGrowBy==1);
    assert(made==18 && buffers==19 && returned==17 && !freed);
    unsigned n=0;
    for(unsigned i=0;i<18;++i) {
        auto* e=t->m_pBase[i];
        assert(e->key==i);
        auto& a=e->callbacks;
        assert(a.m_usSize==(i<8?33:1) && a.m_usESize==a.m_usSize && a.m_usMaxSize==38 && a.m_usGrowBy==1);
        for(unsigned j=0;j<38;++j) {
            unsigned which=Expected(i,j);
            auto fn=a.m_pBase[j];
            assert(fn==(which==255?nullptr:pc[which]));
            if (!fn) continue;
            ++n;
            // Exercise every registration, including the genuine empty
            // callback. No converter may overwrite row padding.
            alignas(4) unsigned char output[40];
            memset(output,0xcc,sizeof(output));
            FnvPacking::Parameters p{};
            p.destFormat=i; p.sourceFormat=j; p.count=2; p.dest=output;
            p.destBytes=i==17?0:DAT_0126f508[i];
            p.destStride=20;
            const unsigned width=which?p.destBytes:0;
            assert(fn(p)==2*width);
            for (unsigned k=0;k<40;++k)
                assert(output[k]==(k%20<width?(i==4?0xff:0):0xcc));
        }
    }
    assert(n==274);
    const unsigned sizes[17]={4,8,12,16,4,4,4,8,4,4,8,4,8,4,4,4,8};
    assert(!memcmp(DAT_0126f508,sizes,sizeof(sizes)));
}
void CheckData() {
    NiPoint3 points[2]={{1,2,3},{4,5,6}};
    NiGeometryData geometry{};
    geometry.m_pkVertex=points;
    E7Descriptor d{};
    E7Skin skin{};
    unsigned short remap[2]={1,0};
    skin.indices=remap;
    float dst[10]{};
    auto convert=[&](int semantic,unsigned type,unsigned stride=20) {
        d.semantic=semantic; d.format=type;
        std::fill_n(dst,10,-1.f);
        return ConvertGeometryData(2,&geometry,0,&skin,&d,stride,dst,false,0);
    };
    assert(convert(0,2)==24 && dst[0]==4 && dst[2]==6 && dst[3]==-1 && dst[5]==1);
    assert(convert(0,1)==16 && dst[0]==4 && dst[1]==5 && dst[2]==-1 && dst[5]==1);
    assert(convert(0,3)==32 && dst[0]==4 && dst[2]==6 && dst[3]==0 && dst[4]==-1 && dst[5]==1);
    const short row[]={4,5,6,0};
    assert(convert(0,7)==16 && !memcmp(dst,row,sizeof(row)) && dst[2]==-1);
    const unsigned char packed[]={4,5,6,0};
    assert(convert(0,5)==8 && !memcmp(dst,packed,4) && dst[1]==-1);
    NiPoint3 colors[]={{1.f,0.f,0.f},{0.f,1.f,0.f}};
    geometry.m_pkVertex=colors;
    const unsigned green=0xff00ff00,red=0xffff0000;
    assert(convert(0,4)==8 && !memcmp(dst,&green,4) && !memcmp(dst+5,&red,4));
    geometry.m_pkVertex=points;
    float weights[]={1,2,3,42,4,5,6,43};
    skin.weights=weights;
    skin.components=4;
    assert(convert(1,2)==24 && dst[0]==1 && dst[2]==3 && dst[3]==-1 && dst[5]==4 && dst[7]==6);
    unsigned char bytes[]={10,20,30,40,50,60,70,80};
    skin.packed=bytes;
    assert(convert(2,4)==8 && !memcmp(dst,bytes,4) && !memcmp(dst+5,bytes+4,4));
    assert(convert(0,8)==0 && dst[0]==-1);
    assert(convert(0,17)==0 && dst[0]==-1);
    FnvPacking::Parameters p{};
    p.dest=dst;
    assert(pc[0](p)==0 && dst[0]==-1);
    p.count=2; p.destStride=20; p.destBytes=4;
    assert(pc[11](p)==8);
    unsigned white=0xffffffff;
    assert(!memcmp(dst,&white,4) && !memcmp(dst+5,&white,4) && dst[1]==-1);
}
int main() {
    for (unsigned i=0;i<2;++i) {
        freed=made=returned=0;
        memset(DAT_0126f508,0,sizeof(DAT_0126f508));
        NiD3DShaderDeclaration__SDMInit();
        CheckTable();
        assert(Object_ProcessEntries_00e7a760());
        CheckTable();
        CheckData();
        DestroyBucketTable();
        assert(!heaps && !buffers && freed==18 && returned==36);
    }
}
'''

if __name__ == '__main__':
    run()
