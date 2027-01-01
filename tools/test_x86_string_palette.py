"""Win32 palette byte layout, legacy group ids, equality, and stream ranges."""
from build_x64 import ROOT
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_string_palette import SDM, PALETTE


def run():
    sdm = source(SDM)
    assert 'NiStream::RegisterObjectLoader(s_sz53, NiStringPalette_CreateObject);' in sdm
    assert 'NiStream::UnregisterObjectLoader(s_sz53);' in sdm
    assert '#include "fnv_win32_string_palette.inl"' in source(PALETTE)
    native = ROOT / 'tools/x64'
    io = (native / 'fnv_native_stream_bytes.h').read_text()
    base = (native / 'fnv_native_niobject.inl').read_text()
    body = (native / 'fnv_win32_string_palette.inl').read_text()
    code = r'''
#include <cassert>
#include <cstring>
#include <stdexcept>
#include "NiRTTI.h"
#include "fnv_native_nirtti.inl"
#include "fnv_native_allocator.h"
struct Binary {
    unsigned m_uiAbsoluteCurrentPos=0;
    unsigned char bytes[64]{};
    static unsigned read(Binary* b, void* p, unsigned n, unsigned* width, unsigned count) {
        assert(n && count==1 && (*width==1 || (n==4 && *width==4)));
        assert(b->m_uiAbsoluteCurrentPos+n <= sizeof(b->bytes));
        memcpy(p,b->bytes+b->m_uiAbsoluteCurrentPos,n);
        return n;
    }
    static unsigned write(Binary* b,const void* p,unsigned n,unsigned* width,unsigned count) {
        assert(n && count==1 && (*width==1 || (n==4 && *width==4)));
        assert(b->m_uiAbsoluteCurrentPos+n <= sizeof(b->bytes));
        memcpy(b->bytes+b->m_uiAbsoluteCurrentPos,p,n);
        return n;
    }
    decltype(&read) m_pfnRead=read;
    decltype(&write) m_pfnWrite=write;
};
struct NiStream {
    unsigned m_uiNifFileVersion;
    Binary *m_pkIstr, *m_pkOstr;
    struct { unsigned m_usSize=1; } m_kGroups;
    void* GetObjectGroup(unsigned id) { assert(!id); return this; }
};
struct NiObject {
    static const NiRTTI ms_RTTI;
    unsigned refs=0;
    virtual ~NiObject() = default;
    virtual const NiRTTI* GetRTTI() const { return &ms_RTTI; }
    virtual bool IsEqual(NiObject* other) const;
    virtual void SaveBinary(NiStream&) {}
    virtual void LoadBinary(NiStream&);
    void SetGroup(void* group) { assert(group); }
};
const NiRTTI NiObject::ms_RTTI("NiObject", nullptr);
'''
    code += '\n'.join([io[io.index('namespace FnvStartup'):],
                       method(base, 'void NiObject::LoadBinary('),
                       method(base, 'bool NiObject::IsEqual('),
                       body[body.index('class NiStringPalette :'):]])
    check('string_palette', code + r'''
int main() {
    NiObject other;
    for(unsigned n=0;n<=17;++n) {
        Binary in,out,legacy;
        const unsigned used=n>2?n-2:n;
        memcpy(in.bytes,&n,4);
        for(unsigned i=0;i<n;++i)
            in.bytes[i+4]=static_cast<unsigned char>((i%3) ? 65+i : 0);
        memcpy(in.bytes+4+n,&used,4);
        memcpy(legacy.bytes+4,in.bytes,n+8);
        NiStream now{0x14010002,&in,&out}, old{0x0a010071,&legacy,&out};
        NiObject* p=NiStringPalette_CreateObject();
        NiStringPalette b;
        auto& a=*static_cast<NiStringPalette*>(p);
        assert(!a.m_capacity && !a.m_used && !a.m_data && p->IsEqual(&b));
        assert(!p->IsEqual(nullptr) && !p->IsEqual(&other));
        assert(p->GetRTTI()->m_pkBaseRTTI==&NiObject::ms_RTTI);
        p->LoadBinary(now);
        b.LoadBinary(old);
        assert(in.m_uiAbsoluteCurrentPos==n+8 && legacy.m_uiAbsoluteCurrentPos==n+12);
        assert(a.m_capacity==n && a.m_used==used && p->IsEqual(&b));
        if(n) {
            assert(a.m_data && a.m_data!=b.m_data && !memcmp(a.m_data,in.bytes+4,n));
            for(unsigned j=0;j<n;++j) {
                b.m_data[j]^=1;
                assert(!p->IsEqual(&b));
                b.m_data[j]^=1;
            }
        } else assert(!a.m_data && !b.m_data);
        ++b.m_used;
        assert(!p->IsEqual(&b));
        --b.m_used;
        ++b.m_capacity;
        assert(!p->IsEqual(&b));
        --b.m_capacity;
        p->SaveBinary(now);
        assert(out.m_uiAbsoluteCurrentPos==8+used);
        assert(!memcmp(out.bytes,&used,4) && !memcmp(out.bytes+4,in.bytes+4,used));
        assert(!memcmp(out.bytes+4+used,&used,4));
        delete p;
    }
}
''', native_allocator=True)


if __name__ == '__main__':
    run()
