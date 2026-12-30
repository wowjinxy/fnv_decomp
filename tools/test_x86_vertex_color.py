"""Run the Win32 vertex-color methods with a byte stream and clone observers."""
from build_x64 import ROOT
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_curve_owners import definition
from x86_vertex_color import HEADER, VERTEX, SDM


def run():
    native = ROOT / 'tools/x64'
    sdm = source(SDM)
    assert 'NiStream::RegisterObjectLoader("NiVertexColorProperty", NiVertexColorProperty_CreateObject);' in sdm
    assert 'NiStream::UnregisterObjectLoader("NiVertexColorProperty");' in sdm
    header = source('include/NiProperty.h')
    cls = source(HEADER)
    unit = source(VERTEX)
    assert '#include "fnv_win32_vertex_color.inl"' in unit
    body = (native / 'fnv_win32_vertex_color.inl').read_text()
    io = (native / 'fnv_native_stream_bytes.h').read_text()
    stream = (native / 'fnv_native_objectnet_stream.inl').read_text()
    system = source('src/gamebryo2.2/corelibs/nisystem/console/nisystem.inl')
    code = r'''
#include <cassert>
#include <cstdio>
#include <cstring>
#include <cstddef>
#include <stdexcept>
#include "NiRTTI.h"
#include "fnv_native_nirtti.inl"
struct Binary {
    unsigned m_uiAbsoluteCurrentPos=0;
    unsigned char bytes[10]{};
    static unsigned read(Binary* b, void* p, unsigned n, unsigned* width, unsigned count) {
        auto off = b->m_uiAbsoluteCurrentPos;
        assert(n == (off ? 4 : 2) && *width == n && count == 1 && off+n <= 10);
        memcpy(p, b->bytes+off, n);
        return n;
    }
    static unsigned write(Binary* b, const void* p, unsigned n, unsigned* width, unsigned count) {
        assert(!b->m_uiAbsoluteCurrentPos && n == 2 && *width == n && count == 1);
        memcpy(b->bytes, p, n);
        return n;
    }
    decltype(&read) m_pfnRead=read;
    decltype(&write) m_pfnWrite=write;
};
struct NiStream {
    unsigned m_uiNifFileVersion;
    Binary *m_pkIstr, *m_pkOstr;
    char rest[0x288 - 12];
    unsigned short m_usNiPropertyFlags;
};
struct CloningProcess { void* registered=nullptr; int copies=0; };
struct NiViewerStringsArray { const char* lines[4]{}; int count=0; };
char labels[2][64];
int allocated;
void* _NiMalloc_00aa1070(unsigned n) {
    assert(allocated < 2 && n == strlen(allocated ? "Lighting Mode" : "Source Mode") + 0x1a);
    return labels[allocated++];
}
const char* NiViewerStrings_NiGetViewerString_Title(const char* name) { return name; }
void AppendViewerString(NiViewerStringsArray& a, const char* s) {
    assert(a.count < 4);
    a.lines[a.count++]=s;
}
struct NiObject {
    virtual ~NiObject() {}
    virtual NiObject* MakeClone(CloningProcess&) = 0;
    virtual const NiRTTI* GetRTTI() const = 0;
    virtual void GetViewerStrings(NiViewerStringsArray*) = 0;
    void CopyMemberData(NiObject* dest, CloningProcess& c) {
        assert(this == dest && !c.registered);
        c.registered=dest;
    }
};
struct NiObjectNET : NiObject {
    unsigned padding[2]{};
    void* m_spControllers=nullptr;
    unsigned rest[2]{};
    virtual bool IsEqual(NiObject* p) const { return p != nullptr; }
    virtual void LoadBinary(NiStream&) {}
    virtual void SaveBinary(NiStream&) {}
    void CopyMemberData(NiObjectNET* dest, CloningProcess& c) {
        assert(dest && dest != this && !c.registered);
        ++c.copies;
    }
};
struct NiProperty : NiObjectNET {
''' + header[header.index('    enum Type'):header.index('    NiProperty();')] + r'''
    static const NiRTTI ms_RTTI;
    virtual Type GetType() const = 0;
    void LoadBinary(NiStream&) override;
    void GetViewerStrings(NiViewerStringsArray* a) override { AppendViewerString(*a, "parent"); }
};
const NiRTTI NiProperty::ms_RTTI("NiProperty", nullptr);
'''
    code += '\n'.join([io[io.index('namespace FnvStartup'):],
                       method(stream, 'void NiProperty::LoadBinary('),
                       cls[cls.index('class NiVertexColorProperty :'):],
                       definition(system, 'int __cdecl NiSprintf('),
                       method(unit, 'char* __cdecl BuildLightingEnumString('),
                       method(unit, 'char* BuildSourceString('),
                       body[body.index('static_assert'):]])
    check('vertex_color', code + r'''
int main() {
    auto* p=static_cast<NiVertexColorProperty*>(NiVertexColorProperty_CreateObject());
    assert(p->m_uFlags == 8 && p->GetType()==10 && p->GetRTTI()->m_pkBaseRTTI==&NiProperty::ms_RTTI);
    assert(!p->IsEqual(nullptr));
    CloningProcess same;
    assert(p->MakeClone(same)==p && same.registered==p && !same.copies);
    p->m_spControllers=&same;
    p->m_uFlags=0xbeef;
    CloningProcess separate;
    auto* clone=static_cast<NiVertexColorProperty*>(p->MakeClone(separate));
    assert(clone!=p && separate.copies==1 && !separate.registered && clone->m_uFlags==0xbeef);
    for (unsigned i=0; i<16; ++i) {
        clone->m_uFlags=static_cast<unsigned short>(p->m_uFlags ^ (1u<<i));
        assert(p->IsEqual(clone)==(i<3 || i>5));
    }
    delete clone;
    unsigned versions[]={0x0a000101,0x0a000102,0x14010001,0x14010002};
    unsigned short expected[]={0x0027,0xbfe7,0xbfe7,0xbfff};
    for (unsigned i=0;i<4;++i) {
        Binary in,out;
        in.bytes[0]=0xff; in.bytes[1]=0xbf;
        in.bytes[2]=2; in.bytes[6]=0;
        NiStream s{versions[i],&in,&out};
        p->LoadBinary(s);
        assert(p->m_uFlags==expected[i] && in.m_uiAbsoluteCurrentPos==(i==3 ? 2 : 10));
        p->SaveBinary(s);
        assert(out.m_uiAbsoluteCurrentPos==2 && !memcmp(out.bytes,expected+i,2));
    }
    Binary odd;
    odd.bytes[2]=0x41; odd.bytes[6]=0x81;
    NiStream s{0x14010001,&odd,nullptr};
    p->LoadBinary(s);
    assert(p->m_uFlags==0x418);
    const char* names[]={"Source Mode = SOURCE_IGNORE","Source Mode = SOURCE_EMISSIVE",
                        "Source Mode = SOURCE_AMB_DIFF","Source Mode = UNKNOWN!!!"};
    for(unsigned i=0;i<8;++i) {
        NiViewerStringsArray a;
        allocated=0;
        p->m_uFlags=static_cast<unsigned short>(0xf007|(i<<3));
        p->GetViewerStrings(&a);
        assert(a.count==4 && allocated==2 && !strcmp(a.lines[0],"parent"));
        assert(!strcmp(a.lines[1],"NiVertexColorProperty") && !strcmp(a.lines[2],names[i>>1]));
        assert(!strcmp(a.lines[3],(i&1) ? "Lighting Mode = LIGHTING_E_A_D" : "Lighting Mode = LIGHTING_E"));
    }
    delete p;
}
''')


if __name__ == '__main__':
    run()
