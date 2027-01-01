"""Win32 Boolean data loader, NIF version boundary, key replacement and virtual dispatch."""
from build_x64 import ROOT
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_bool_data import ANIM, EMITTER, UNIT, SDM
from x86_key_io import BOOL, CRT, OWNER, READ


def run():
    sdm = source(SDM)
    for slot in ('09', '70'):
        assert f'NiStream::RegisterObjectLoader(s_sz{slot}, NiBoolData_CreateObject);' in sdm
        assert f'NiStream::UnregisterObjectLoader(s_sz{slot});' in sdm
    data, owner, crt, reader = map(source, (UNIT, OWNER, CRT, READ))
    decls = source(ANIM + 'nibooldata_decls.h')
    native = ROOT / 'tools/x64'
    body = (native / 'fnv_win32_bool_data.inl').read_text()
    base = (native / 'fnv_native_niobject.inl').read_text()
    header = source('include/NiBoolData.h')
    writes = [line for line in crt.splitlines() if '[35] =' in line and
              any(s in line for s in ('::Create]', '::Save]', '::Fill]', '::Equal]', '::Delete]', '.sizes['))]
    assert len(writes) == 6
    code = r'''
#include <cassert>
#include <cstring>
#include <initializer_list>
#include "NiAnimationKey.h"
#include "NiRTTI.h"
#include "fnv_native_nirtti.inl"
#include "fnv_native_allocator.h"
#include "fnv_animation_keys.h"
#include "fnv_win32_bool_keys.h"
#include "fnv_win32_key_release.h"
#include "fnv_win32_key_io.h"
FnvKeys::Registry FnvKeys::registry{};
struct NiBinaryStream {
    unsigned m_uiAbsoluteCurrentPos=0;
    unsigned char bytes[48]{};
    static unsigned read(NiBinaryStream* stream,void* p,unsigned n,unsigned* width,unsigned count) {
        assert(*width==n && count==1 && stream->m_uiAbsoluteCurrentPos+n<=48);
        memcpy(p,stream->bytes+stream->m_uiAbsoluteCurrentPos,n);
        return n;
    }
    static unsigned write(NiBinaryStream* stream,const void* p,unsigned n,unsigned* width,unsigned count) {
        assert(*width==n && count==1 && stream->m_uiAbsoluteCurrentPos+n<=48);
        memcpy(stream->bytes+stream->m_uiAbsoluteCurrentPos,p,n);
        return n;
    }
    decltype(&read) m_pfnRead=read;
    decltype(&write) m_pfnWrite=write;
    void BinaryRead(void* p,unsigned n,unsigned* width,unsigned count) {
        m_uiAbsoluteCurrentPos+=m_pfnRead(this,p,n,width,count);
    }
};
struct NiStream {
    unsigned m_uiNifFileVersion;
    NiBinaryStream *m_pkIstr, *m_pkOstr;
    struct { unsigned m_usSize=1; } m_kGroups;
    void* GetObjectGroup(unsigned id) { assert(!id); return this; }
};
struct NiViewerStringsArray { unsigned entries=0; };
static unsigned displayed;
void AppendViewerString(NiViewerStringsArray& strings,const char* text) {
    assert(text && ++strings.entries<=3);
}
const char* NiViewerStrings_NiGetViewerString_Title(const char* s) { return s; }
const char* NiGetViewerString_00a7d510(const char* s,unsigned n) {
    assert(!strcmp(s,"m_uiNumKeys"));
    displayed=n;
    return s;
}
struct NiObject {
    static const NiRTTI ms_RTTI;
    unsigned refs=0;
    void IncRefCount() { ++refs; }
    virtual ~NiObject() = default;
    virtual const NiRTTI* GetRTTI() const { return &ms_RTTI; }
    virtual bool IsEqual(NiObject* other) const;
    virtual void SaveBinary(NiStream&) {}
    virtual void LoadBinary(NiStream&);
    virtual void GetViewerStrings(NiViewerStringsArray* s) { ++s->entries; }
    void SetGroup(void* g) { assert(g); }
};
const NiRTTI NiObject::ms_RTTI("NiObject",nullptr);
struct Memory {
    unsigned live=0;
    void* Allocate(size_t n) { ++live; return FnvMemory::Allocate(n); }
    void Deallocate(void* p) { assert(p && live); --live; FnvMemory::Free(p); }
} g_memoryManager;
static unsigned filled;
void __cdecl Object_DoNothing() { ++filled; }
'''
    code += '\n'.join([method(base, 'void NiObject::LoadBinary('), method(base, 'bool NiObject::IsEqual('),
        'template<class T> struct NiPointer;',
        header[header.index('class BooleanKey;'):],
        decls[decls.index('static auto* const DAT_011f3776'):decls.rindex('#endif')],
        body[body.index('static_assert'):],
        owner[owner.index('struct Arr8 {'):owner.index('struct FUN_00a2d200_arg')],
        method(owner, 'void __cdecl NiStepPosKey_DeleteArray('),
        method(owner, 'int __cdecl AreFloatsEqual(const float*'),
        method(owner, 'bool NiBoolKey_Equal('),
        method(owner, 'bool __cdecl NiBoolKey_Equal_ForwardCall_00a2cc30('),
        method(owner, 'void __cdecl FnvKeyIO::WriteWord('),
        method(source(BOOL), 'void __cdecl FnvKeyIO::WriteStep('),
        method(owner, 'void __cdecl FnvKeyIO::WriteSteps('),
        method(reader, 'static void ReadBoolStep('),
        method(reader, 'NiAnimationKey* __cdecl FnvKeyIO::ReadSteps('),
        method(data, 'void NiBoolData::LoadBinary('), method(data, 'void NiBoolData::SetColorKeys('),
        data[data.index('typedef bool(__cdecl* FUN_00a53830_elemcmp)'):data.index('// Clones this NiBoolData')],
        r'''
void NiBoolData::DecrementRefCount() { if (!--refs) delete this; }
template<class T> struct NiPointer {
    T* m_pObject=nullptr;
    NiPointer& operator=(T*);
};
struct NiBoolInterpolator {
    NiPointer<NiBoolData> m_spBoolData;
    unsigned m_uiLastIdx;
    void SetAnimationKeys(void*, unsigned, unsigned);
};
template<>''',
        method(source(ANIM + 'niboolinterpolator.cpp'),
               'inline NiPointer<NiBoolData>& NiPointer<NiBoolData>::operator='),
        method(source(EMITTER), 'void NiBoolInterpolator::SetAnimationKeys('),
        'int main() {', *writes])
    check('bool_data', code + r'''
    NiObject other;
    NiBoolInterpolator emitter;
    emitter.m_uiLastIdx=42;
    emitter.SetAnimationKeys(nullptr,5,0);
    assert(!emitter.m_spBoolData.m_pObject && emitter.m_uiLastIdx==42);
    emitter.SetAnimationKeys(AllocateArr8Array(2),5,2);
    auto* held=emitter.m_spBoolData.m_pObject;
    assert(held && held->refs==1 && held->m_uiNumKeys==2 && held->m_eType==NiAnimationKey::STEPKEY);
    assert(!emitter.m_uiLastIdx && g_memoryManager.live==1);
    emitter.m_uiLastIdx=8;
    emitter.SetAnimationKeys(AllocateArr8Array(1),5,1);
    assert(emitter.m_spBoolData.m_pObject==held && held->m_uiNumKeys==1 && !emitter.m_uiLastIdx);
    emitter.m_uiLastIdx=9;
    emitter.SetAnimationKeys(nullptr,5,0);
    assert(emitter.m_uiLastIdx==9 && held->refs==1 && !held->m_pkKeys && !g_memoryManager.live);
    emitter.m_spBoolData=nullptr;
    const unsigned char wire[]={2,0,0,0,5,0,0,0,0,0,128,63,1,0,0,0,64,0};
    for (unsigned version : {0x0a010067u,0x0a010068u,0x0a010072u,0x14010002u}) {
        NiBinaryStream in,out;
        NiStream stream{version,&in,&out};
        unsigned pos=version<0x0a010072 ? 4 : 0;
        memcpy(in.bytes+pos,wire,4);
        pos+=4;
        unsigned start=version<0x0a010068 ? 8 : 4;
        memcpy(in.bytes+pos,wire+start,sizeof(wire)-start);
        NiObject* a=NiBoolData_CreateObject();
        auto* b=static_cast<NiBoolData*>(NiBoolData_CreateObject());
        assert(a->GetRTTI()->m_pkBaseRTTI==&NiObject::ms_RTTI);
        assert(!strcmp(a->GetRTTI()->m_pcName,"NiBoolData"));
        assert(!b->m_pkKeys && !b->m_ucKeySize && !b->m_uiNumKeys && !b->m_eType);
        assert(a->IsEqual(b) && !a->IsEqual(nullptr) && !a->IsEqual(&other));
        auto old=filled;
        for (NiObject* p : {a,static_cast<NiObject*>(b),a}) {
            in.m_uiAbsoluteCurrentPos=0;
            p->LoadBinary(stream);
            assert(in.m_uiAbsoluteCurrentPos==pos+sizeof(wire)-start);
        }
        assert(filled==old+3 && g_memoryManager.live==2 && a->IsEqual(b));
        assert(b->m_uiNumKeys==2 && b->m_eType==NiAnimationKey::STEPKEY && b->m_ucKeySize==8);
        b->m_pkKeys[1].m_bValue=true;
        assert(!a->IsEqual(b));
        b->m_pkKeys[1].m_bValue=false;
        NiViewerStringsArray strings;
        a->GetViewerStrings(&strings);
        assert(strings.entries==3 && displayed==2);
        a->SaveBinary(stream);
        assert(out.m_uiAbsoluteCurrentPos==sizeof wire && !memcmp(out.bytes,wire,sizeof wire));
        memset(in.bytes,0,sizeof in.bytes);
        in.m_uiAbsoluteCurrentPos=0;
        a->LoadBinary(stream);
        assert(a->IsEqual(b) && g_memoryManager.live==2);
        b->SetColorKeys(nullptr,0,NiAnimationKey::NOINTERP);
        assert(!b->m_pkKeys && !b->m_ucKeySize && !b->m_uiNumKeys && !b->m_eType);
        assert(!a->IsEqual(b) && g_memoryManager.live==1);
        out.m_uiAbsoluteCurrentPos=0;
        b->SaveBinary(stream);
        assert(out.m_uiAbsoluteCurrentPos==4 && !memcmp(out.bytes,in.bytes,4));
        delete a;
        delete b;
        assert(!g_memoryManager.live);
    }
}
''', native_allocator=True)


if __name__ == '__main__':
    run()
