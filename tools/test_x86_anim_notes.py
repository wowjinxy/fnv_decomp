"""Check BSAnimNotes stream passes, registration and ownership in isolation."""
from build_x64 import ROOT
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_anim_notes import SDM, UNIT


def run():
    sdm, notes = source(SDM), source(UNIT)
    assert 'NiStream::RegisterObjectLoader(s_sz62, BSAnimNotes_CreateObject);' in sdm
    assert 'NiStream::UnregisterObjectLoader(s_sz62);' in sdm
    assert 'ResetStreamState' not in notes
    header = source('include/BSAnimNotes.h')
    body = (ROOT / 'tools/x64/fnv_win32_anim_notes.inl').read_text()
    check('anim_notes', r'''
#include <cassert>
#include <cstring>
#include "NiRTTI.h"
#include "fnv_native_nirtti.inl"
#include "fnv_native_allocator.h"
struct ArrayTracker {
    void* block=nullptr;
    unsigned drops=0;
    void* Allocate(unsigned n) {
        assert(n==12 && !block);
        return block=FnvMemory::Allocate(n);
    }
    void Deallocate(void* p) {
        assert(p==block);
        if(p) { FnvMemory::Free(p); block=nullptr; ++drops; }
    }
};
using MemoryManager = ArrayTracker;
MemoryManager g_memoryManager;
struct NiObject;
struct Binary {
    unsigned m_uiAbsoluteCurrentPos=0;
    unsigned char buf[18]{};
    static unsigned read(Binary* b,void* p,unsigned n,unsigned* size,unsigned count) {
        assert(n==2 && *size==2 && count==1);
        memcpy(p,b->buf+b->m_uiAbsoluteCurrentPos,2);
        return 2;
    }
    static unsigned write(Binary* b,const void* p,unsigned n,unsigned* size,unsigned count) {
        assert(n==2 && *size==2 && count==1);
        memcpy(b->buf+b->m_uiAbsoluteCurrentPos,p,2);
        return 2;
    }
    decltype(&read) m_pfnRead=read;
    decltype(&write) m_pfnWrite=write;
};
struct NiStream {
    Binary *m_pkIstr, *m_pkOstr;
    unsigned queue[4]={0x12345678}, used=1, cursor=1;
    NiObject* objects[3];
    void ReadLinkID() {
        assert(used<4);
        memcpy(&queue[used++],m_pkIstr->buf+m_pkIstr->m_uiAbsoluteCurrentPos,4);
        m_pkIstr->m_uiAbsoluteCurrentPos+=4;
    }
    NiObject* GetLoadedObject() {
        assert(cursor<used && queue[cursor]<3);
        return objects[queue[cursor++]];
    }
    void SaveLinkID(NiObject* obj) {
        unsigned id=0;
        while(id<3 && objects[id]!=obj) ++id;
        assert(id<3);
        memcpy(m_pkOstr->buf+m_pkOstr->m_uiAbsoluteCurrentPos,&id,4);
        m_pkOstr->m_uiAbsoluteCurrentPos+=4;
    }
};
struct NiObject {
    static const NiRTTI ms_RTTI;
    unsigned refs=0;
    virtual ~NiObject() = default;
    virtual const NiRTTI* GetRTTI() const { return &ms_RTTI; }
    virtual void LoadBinary(NiStream&) {}
    virtual void LinkObject(NiStream&) {}
    virtual void SaveBinary(NiStream&) {}
    virtual bool RegisterStreamables(NiStream&) { return true; }
    void IncRefCount() { ++refs; }
};
const NiRTTI NiObject::ms_RTTI("NiObject",nullptr);
static unsigned visits, deleted;
struct Note : NiObject {
    bool accept=true;
    bool RegisterStreamables(NiStream&) override { ++visits; return accept; }
    ~Note() { assert(refs==1 && g_memoryManager.block); ++deleted; }
};
''' + header[header.index('class BSAnimNotes :'):] + '\n' + body + '\n' +
          method(notes, 'bool __thiscall BSAnimNotes::RegisterStreamables(') + r'''
int main() {
    Binary in,out;
    NiStream stream{&in,&out};
    const unsigned char bytes[]={3,0,2,0,0,0,0,0,0,0,1,0,0,0};
    memcpy(in.buf,bytes,sizeof bytes);
    for(auto& p : stream.objects) p=new Note;
    auto* obj=BSAnimNotes_CreateObject();
    assert(!strcmp(obj->GetRTTI()->m_pcName,"BSAnimNotes"));
    assert(obj->GetRTTI()->m_pkBaseRTTI==&NiObject::ms_RTTI);
    obj->LoadBinary(stream);
    assert(stream.queue[0]==0x12345678 && stream.used==4 && stream.cursor==1);
    assert(in.m_uiAbsoluteCurrentPos==14 && g_memoryManager.block);
    for(auto* p : stream.objects) assert(!p->refs);
    obj->LinkObject(stream);
    assert(stream.cursor==4);
    for(auto* p : stream.objects) assert(p->refs==1);
    auto* second=static_cast<Note*>(stream.objects[0]);
    second->accept=false;
    assert(!obj->RegisterStreamables(stream) && visits==2);
    second->accept=true;
    assert(obj->RegisterStreamables(stream) && visits==5);
    obj->SaveBinary(stream);
    assert(out.m_uiAbsoluteCurrentPos==14 && !memcmp(out.buf,bytes,14));
    delete obj;
    assert(deleted==3 && !g_memoryManager.block && g_memoryManager.drops==1);
    // The factory doesn't assign NoteA. Seed a known empty array for the
    // zero-count path, where the original leaves that member unchanged.
    auto* empty=static_cast<BSAnimNotes*>(BSAnimNotes_CreateObject());
    empty->NoteA=nullptr;
    empty->LoadBinary(stream);
    assert(empty->usNumNotes==0 && !empty->NoteA && in.m_uiAbsoluteCurrentPos==16);
    assert(stream.used==4 && stream.cursor==4);
    delete empty;
    assert(g_memoryManager.drops==1);
}
''', native_allocator=True)


if __name__ == '__main__':
    run()
