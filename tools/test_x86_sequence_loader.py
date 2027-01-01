"""Exercise PC NiSequence construction, paired ownership, load and link on Win32."""
from test_x86_actor_stop import ROOT, source
from test_x86_pair_map import check
from x86_sequence_helper import ANIMATION
from x86_sequence_loader import CONVERSION, SEQUENCE


def run():
    sdm = source(ANIMATION)
    assert 'static const char s_sz51[] = "NiSequence";' in sdm
    assert sdm.count('NiStream::RegisterObjectLoader(s_sz51, NiSequence_CreateObject);') == 1
    assert sdm.count('NiStream::UnregisterObjectLoader(s_sz51);') == 1
    assert 'fnv_win32_sequence.inl' in source(SEQUENCE)
    native = ROOT / 'tools/x64'
    assert 'NiPointer<NiGPUProgram>& aspSequence' not in source(CONVERSION)
    assert 'object->DynamicCast(&NiSequence::ms_RTTI)' in (native / 'fnv_win32_keyframe_file.inl').read_text()
    # Use the production class, methods, arrays, smart pointers and allocator.
    # Supply only a recording stream, small parent and link targets.
    header = (native / 'fnv_win32_sequence.h').read_text()
    implementation = (native / 'fnv_win32_sequence.inl').read_text()
    transfers = (native / 'fnv_native_stream_bytes.h').read_text()
    code = '\n'.join([r'''
#include <cassert>
#include <cstring>
#include <stdexcept>
#include "MemoryManagerGlobals.h"
#include "NiMemObject.h"
#include "fnv_native_allocator.h"
#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiPointer.h"
#include "NiTPrimitiveArray.h"
#include "fnv_win32_screen_arrays.h"
struct NiRTTI { const char* name; const NiRTTI* parent;
    NiRTTI(const char* n,const NiRTTI* p) : name(n),parent(p) {} };
struct NiStream;
static int load,linkCount;
struct NiObject : NiMemObject {
    unsigned refs=0;
    static const NiRTTI ms_RTTI;
    virtual ~NiObject() = default;
    virtual const NiRTTI* GetRTTI() const { return &ms_RTTI; }
    virtual void LoadBinary(NiStream&) { ++load; }
    virtual void LinkObject(NiStream&) { ++linkCount; }
    void IncRefCount() { ++refs; }
    void DecRefCount() { assert(refs); if (!--refs) OnZero(); }
    virtual void OnZero() {}
};
const NiRTTI NiObject::ms_RTTI("NiObject",nullptr);
static int order[10], num;
struct NiTransformController : NiObject {
    int id;
    char* activeName=nullptr;
    void OnZero() override {
        if (activeName) assert(FnvMemory::Size(activeName));
        order[num++]=id;
    }
};
struct NiTextKeyExtraData : NiObject {
    void OnZero() override { order[num++]=9; }
};
struct Input {
    unsigned words[2],m_uiAbsoluteCurrentPos=0;
    static unsigned Read(Input* in, void* dst, unsigned n, unsigned* width,unsigned count) {
        assert(n==4 && *width==4 && count==1 && in->m_uiAbsoluteCurrentPos<8);
        memcpy(dst,&in->words[in->m_uiAbsoluteCurrentPos/4],4);
        return n;
    }
    decltype(&Read) m_pfnRead=Read;
};
struct NiStream {
    Input* m_pkIstr;
    const char* names[4];
    NiObject* objects[4];
    unsigned strings=0,ids=0,next=0;
    void ReadCString(char*& result) {
        assert(!result && load && strings<4 && strings==ids);
        const char* s=names[strings++];
        if (s) {
            unsigned n=strlen(s)+1;
            result=static_cast<char*>(_NiMalloc_00aa1070(n));
            strcpy_s(result,n,s);
        }
    }
    void ReadLinkID() { assert(ids+1==strings); ++ids; }
    NiObject* GetLoadedObject() {
        assert(linkCount && next<ids);
        return objects[next++];
    }
};
namespace FnvStartup {
''', transfers[transfers.index('inline void ReadStreamBytes'):transfers.index('inline void WriteStreamBytes')],
        transfers[transfers.index('template <class T> void ReadStreamValue'):transfers.index('template <class T> void WriteStreamValue')],
        '}', header[header.index('class NiTextKeyExtraData;'):],
        implementation[implementation.index('const NiRTTI NiSequence::ms_RTTI'):],
        r'''
int main() {
    assert(FnvMemory::Initialize());
    NiTransformController a,b;
    a.id=1; b.id=2;
    NiTextKeyExtraData keys;
    NiObject* object=NiSequence_CreateObject();
    auto* s=static_cast<NiSequence*>(object);
    assert(object->GetRTTI()==&NiSequence::ms_RTTI);
    assert(object->GetRTTI()->parent==&NiObject::ms_RTTI);
    auto& names=s->m_kStringArray;
    auto& slots=s->m_kControllers;
    assert(!s->m_pcName && !s->m_uiSequenceValue && !s->m_spTextKeyData.m_pObject);
    assert(names.m_usMaxSize==12 && names.m_usGrowBy==12 && !names.m_usSize);
    assert(slots.m_usMaxSize==12 && slots.m_usGrowBy==12 && !slots.m_usSize);
    for(int i=0;i<12;++i) assert(!slots.m_pBase[i].m_pObject && !names.m_pBase[i]);
    Input input{{0xabcde123,3}};
    NiStream stream{&input,{"walk","left",nullptr,"right"},{&keys,&a,nullptr,&b}};
    object->LoadBinary(stream);
    assert(load==1 && !linkCount && stream.ids==4 && !stream.next);
    assert(input.m_uiAbsoluteCurrentPos==8 && s->m_uiSequenceValue==0xabcde123);
    assert(!strcmp(s->m_pcName,"walk") && !strcmp(names.m_pBase[2],"right"));
    assert(names.m_usSize==3 && names.m_usESize==2 && !names.m_pBase[1]);
    assert(!slots.m_usSize && slots.m_usMaxSize==12 && !a.refs && !keys.refs);
    object->LinkObject(stream);
    assert(linkCount==1 && stream.next==4 && a.refs==1 && b.refs==1 && keys.refs==1);
    assert(slots.m_usMaxSize==3 && slots.m_usSize==3 && slots.m_usESize==2);
    assert(slots.m_pBase[0].m_pObject==&a && !slots.m_pBase[1].m_pObject);
    assert(slots.m_pBase[2].m_pObject==&b && s->m_spTextKeyData.m_pObject==&keys);
    a.activeName=names.m_pBase[0]; b.activeName=names.m_pBase[2];
    void* tracked[]={object,s->m_pcName,names.m_pBase,reinterpret_cast<unsigned*>(slots.m_pBase)-1,
                     a.activeName,b.activeName};
    delete object;
    assert(num==3 && order[0]==1 && order[1]==2 && order[2]==9);
    for(auto p:tracked) assert(!FnvMemory::Size(p));
    a.activeName=b.activeName=nullptr;
    {
        char name[]="run";
        NiSequence growing(name,1,2);
        assert(growing.AddNameControllerPair(name,&a)==0);
        name[0]='s';
        assert(growing.AddNameControllerPair(name,&a)==1);
        assert(a.refs==2 && growing.m_kControllers.m_usMaxSize==3);
        assert(growing.AddNameControllerPair("",nullptr)==2);
        assert(!strcmp(growing.m_pcName,"run") && !strcmp(growing.m_kStringArray.m_pBase[0],"run"));
        assert(!strcmp(growing.m_kStringArray.m_pBase[1],"sun"));
        assert(growing.m_kControllers.m_usESize==2 && growing.m_kStringArray.m_usESize==3);
    }
    assert(!a.refs && num==4 && order[3]==1);
    {
        NiSequence empty(nullptr,12,12);
        Input zero{{1,0}};
        NiStream stream2{&zero,{nullptr},{nullptr}};
        empty.LoadBinary(stream2);
        empty.LinkObject(stream2);
        assert(stream2.next==1 && !empty.m_kStringArray.m_pBase && !empty.m_kControllers.m_pBase);
    }
}
'''])
    check('sequence_loader', code, native_allocator=True,
          companions=((native / 'fnv_native_global_new.cpp').read_text(),))


if __name__ == '__main__':
    run()
