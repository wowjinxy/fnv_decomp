"""Win32 native material: factory, property slots, streams and cache lifetime."""
from build_x64 import ROOT
from test_x86_actor_stop import source, method
from test_x86_pair_map import check


def run():
    main = 'src/gamebryo2.2/corelibs/nimain/'
    lighting = source('src/bsshader/lighting30shaderproperty.cpp')
    material = source(main + 'nimaterialproperty.cpp')
    point = source(main + 'nipoint3.cpp')
    sdm = source(main + 'nimainsdm.cpp')
    registration = next(line for line in sdm.splitlines() if 'RegisterObjectLoader("NiMaterialProperty"' in line)
    startup = source('src/fallout/misc/main.cpp')
    a = startup.index('auto* p = new ::NiMaterialProperty;')
    b = startup.index('g_011dec94.m_pObject->NiAVObject::NiAVObject_AttachProperty(p);', a)
    header = source('include/NiMaterialProperty.h')
    streams = (ROOT / 'tools/x64/fnv_native_stream_bytes.h').read_text()
    assert 'DAT_0109d6c4' not in lighting + material
    check('material_start', '\n'.join((
        FIXTURE,
        streams[streams.index('namespace FnvStartup'):],
        method(point, 'void NiColor::LoadBinary('),
        method(point, 'void NiColor::SaveBinary('),
        header[header.index('class NiMaterialProperty :'):],
        'const NiRTTI NiMaterialProperty::ms_RTTI{"NiMaterialProperty"};',
        material[material.index('#include "fnv_material_updates.inl"'):],
        method(lighting, 'NiObject* __cdecl NiMaterialProperty_CreateObject()'),
        'NiMaterialProperty* menu() {', startup[a:b], 'return p; }',
        'int main() {', registration, TEST,
    )), headers=('include/NiColor.h',))


FIXTURE = r'''
#include <cassert>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <initializer_list>
#include <stdexcept>
#include <new>
#include "fnv_x64.h"
#include "NiColor.h"

struct NiRTTI {const char* m_pcName;};
struct NiViewerStringsArray {
    const char* keys[8]{};
    unsigned used=0;
};
void AppendViewerString(NiViewerStringsArray& v, const char* key) {
    assert(v.used<8); v.keys[v.used++]=key;
}
const char* NiViewerStrings_NiGetViewerString_Title(const char* key){return key;}
const char* NiGetViewerString_00a7d550(const char* key,float){return key;}
char* NiColor::GetViewerString(const char* key) const{return const_cast<char*>(key);}
NiColor DAT_011a9b7c(1,1,1);
static bool fail, parentEqual=true;
static int live, destroyed;
struct NiObject;
class NiMaterialProperty;
struct NiRenderer {
    static inline NiRenderer* ms_pRenderer;
    virtual void PurgeMaterial(NiMaterialProperty* p)=0;
};
struct NiMemObject {
    static void* operator new(size_t n) {
        assert(n==0x4c);
        if(fail)return nullptr;
        void* mem=malloc(n+4);
        memset(mem,0xcc,n+4);
        ++live;
        return mem;
    }
    static void* operator new(size_t,void* p){return p;}
    static void operator delete(void* p,size_t n){
        assert(n==0x4c && live>0);
        assert(!memcmp((char*)p+n,"\xcc\xcc\xcc\xcc",4));
        --live;
        free(p);
    }
};
struct Binary {
    float data[16]{};
    unsigned m_uiAbsoluteCurrentPos=0;
    static unsigned transfer(Binary* b,void* p,unsigned n,unsigned* width,unsigned count,bool writing) {
        assert(n==4 && *width==4 && count==1 && b->m_uiAbsoluteCurrentPos<=60);
        auto* slot=&b->data[b->m_uiAbsoluteCurrentPos/4];
        if (writing)memcpy(slot,p,n); else memcpy(p,slot,n);
        return n;
    }
    static inline auto m_pfnRead=+[](Binary* b,void* p,unsigned n,unsigned* w,unsigned c){
        return transfer(b,p,n,w,c,false);
    };
    static inline auto m_pfnWrite=+[](Binary* b,const void* p,unsigned n,unsigned* w,unsigned c){
        return transfer(b,const_cast<void*>(p),n,w,c,true);
    };
};
struct NiStream {
    static inline NiObject* (__cdecl *loader)();
    static void RegisterObjectLoader(const char* n, NiObject* (__cdecl *f)()){
        assert(!strcmp(n,"NiMaterialProperty") && !loader); loader=f;
    }
    struct { unsigned uiVersion=26; } m_BSStreamHeader;
    Binary input,output;
    Binary *m_pkIstr=&input,*m_pkOstr=&output;
    unsigned loads=0,saves=0;
};
struct CloningProcess {NiObject *src=nullptr,*dst=nullptr; unsigned calls=0;};
struct NiObject:NiMemObject {
    unsigned m_uiRefCount=0;
    virtual ~NiObject(){assert(!m_uiRefCount);++destroyed;}
    virtual void DeleteThis(){delete this;}
    virtual const NiRTTI* GetRTTI() const=0;
    virtual NiObject* MakeClone(CloningProcess&)=0;
    virtual bool IsEqual(NiObject*) const{return parentEqual;}
    void CopyMemberData(NiObject* to,CloningProcess& p){p.src=this;p.dst=to;++p.calls;}
};
struct NiObjectNET:NiObject {
    void *name=nullptr,*m_spControllers=nullptr;
    char pad[8];
    void CopyMemberData(NiObjectNET* to,CloningProcess& p) {
        NiObject::CopyMemberData(to,p);to->m_spControllers=m_spControllers;
    }
    virtual void SaveBinary(NiStream& s){assert(!s.output.m_uiAbsoluteCurrentPos);++s.saves;}
};
struct NiProperty:NiObjectNET {
    enum Type {MATERIAL=2};
    virtual Type GetType() const=0;
    virtual void LoadBinary(NiStream& s){assert(!s.input.m_uiAbsoluteCurrentPos);++s.loads;}
    virtual void GetViewerStrings(NiViewerStringsArray* out){AppendViewerString(*out,"parent");}
};
'''

TEST = r'''
    using M=NiMaterialProperty;
    assert(NiStream::loader==NiMaterialProperty_CreateObject);
    fail=true;
    assert(!NiStream::loader() && !live);
    NiMaterialProperty__SDMInit();
    assert(!fnv_scene::material.value && materialIndex==1);
    fail=false;
    NiMaterialProperty__SDMInit();
    auto* first=static_cast<M*>(fnv_scene::material.value);
    assert(first && first->m_uiRefCount==1 && first->m_iIndex==2 && live==1);
    NiMaterialProperty__SDMInit();
    assert(fnv_scene::material.value!=first && destroyed==1 && live==1);
    NiMaterialProperty__SDMShutdown(); NiMaterialProperty__SDMShutdown();
    assert(!live && !fnv_scene::material.value && destroyed==2);
    NiObject* root=NiStream::loader();
    auto* p=static_cast<M*>(root);
    NiProperty* prop=p;
    assert(!p->m_uiRefCount && p->m_iIndex==4 && p->m_uiRevID==1 && !p->m_pvRendererData);
    assert(prop->GetType()==NiProperty::MATERIAL && root->GetRTTI()==&M::ms_RTTI);
    assert(!p->m_spec.r && !p->m_spec.g && !p->m_spec.b && !p->m_emit.r && !p->m_emit.g && !p->m_emit.b);
    assert(p->m_fShine==4 && p->m_fAlpha==1 && p->m_fEmitMult==1 && !p->m_external_emit);
    auto* menuMat=menu();
    assert(menuMat->m_iIndex==5 && menuMat->m_uiRevID==2 && !menuMat->m_uiRefCount);
    assert(menuMat->m_emit.r==1 && menuMat->m_emit.g==1 && menuMat->m_emit.b==1);
    delete menuMat;
    for (unsigned version : {25u,26u,30u}) {
        NiStream stream;
        stream.m_BSStreamHeader.uiVersion=version;
        const unsigned offset=version<26?6:0;
        for(int i=0;i<9;++i) stream.input.data[i+offset]=i+2.f;
        p->m_fEmitMult=99;
        prop->LoadBinary(stream);
        assert(stream.loads==1 && stream.input.m_uiAbsoluteCurrentPos==(version<26?56:36));
        assert(p->m_fEmitMult==(version<26?99:10));
        assert(p->m_uiRevID==1 && p->m_fAlpha==9 && p->m_fShine==8);
        prop->SaveBinary(stream);
        assert(stream.saves==1 && stream.output.m_uiAbsoluteCurrentPos==36);
        assert(!memcmp(stream.output.data,stream.input.data+offset,32));
        assert(stream.output.data[8]==p->m_fEmitMult);
    }
    NiViewerStringsArray v;
    prop->GetViewerStrings(&v);
    assert(v.used==7 && !strcmp(v.keys[3],"m_emit") && !strcmp(v.keys[6],"m_fEmitMult"));
    CloningProcess process;
    assert(root->MakeClone(process)==root && process.src==p && process.dst==p && process.calls==1);
    NiColor external(2,3,4), other(2,3,4);
    int cache=42;
    p->m_external_emit=&external;
    p->m_pvRendererData=&cache;
    p->m_spControllers=&process;
    p->SetAlpha(.25f);
    v={};
    prop->GetViewerStrings(&v);
    assert(!strcmp(v.keys[3],"m_external_emit"));
    auto* copy=static_cast<M*>(root->MakeClone(process));
    assert(process.src==p && process.dst==copy && process.calls==2);
    assert(p!=copy && copy->m_iIndex==6 && !copy->m_pvRendererData && copy->m_uiRevID==1);
    assert(copy->m_external_emit==&external && copy->m_spControllers==&process && copy->m_fEmitMult==10);
    assert(copy->m_fAlpha==.25f && p->m_uiRevID==2 && root->IsEqual(copy));
    parentEqual=false; assert(!root->IsEqual(copy)); parentEqual=true;
    copy->m_external_emit=&other; assert(!root->IsEqual(copy)); copy->m_external_emit=&external;
    for (float* field : {&copy->m_spec.r,&copy->m_spec.g,&copy->m_spec.b,
                         &copy->m_emit.r,&copy->m_emit.g,&copy->m_emit.b,
                         &copy->m_fShine,&copy->m_fAlpha,&copy->m_fEmitMult}) {
        float old=*field; *field=NAN; assert(!root->IsEqual(copy)); *field=old;
        assert(root->IsEqual(copy));
    }
    delete copy;
    struct Renderer:NiRenderer {
        int calls=0;
        void PurgeMaterial(M* m) override {
            assert(m->m_pvRendererData && *static_cast<int*>(m->m_pvRendererData)==42);
            assert(destroyed==4);
            ++calls;
        }
    } renderer;
    NiRenderer::ms_pRenderer=&renderer;
    delete root;
    assert(renderer.calls==1 && !live && destroyed==5);
}
'''


if __name__ == '__main__':
    run()
