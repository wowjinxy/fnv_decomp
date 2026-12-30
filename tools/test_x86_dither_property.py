"""Exercise PC dither and specular properties sharing the one-bit methods."""
from build_x64 import ROOT
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_camera_stream import SDM
from x86_scene_defaults import DITHER
from x86_specular_property import HEADER, UNIT


def run():
    check_property('NiDitherProperty', 'm_bDither', 8)
    check_property('NiSpecularProperty', 'm_bSpec', 9)


def check_property(cls, flag_name, code_id):
    sdm = source(SDM)
    assert f'NiStream::RegisterObjectLoader("{cls}", {cls}_CreateObject);' in sdm
    assert f'NiStream::UnregisterObjectLoader("{cls}");' in sdm
    native = ROOT / 'tools/x64'
    if cls == 'NiDitherProperty':
        dither = source(DITHER)
        production = dither[dither.index('static const NiRTTI ditherRTTI'):]
    else:
        assert '#include "fnv_win32_specular.inl"' in source(UNIT)
        decl = source(HEADER)
        body = (native / 'fnv_win32_specular.inl').read_text()
        production = decl[decl.index('class NiSpecularProperty :'):] + '\n' + body[body.index('static_assert'):]
    io = (native / 'fnv_native_stream_bytes.h').read_text()
    stream = (native / 'fnv_native_objectnet_stream.inl').read_text()
    header = source('include/NiProperty.h')
    code = r'''
#include <cassert>
#include <cstddef>
#include <cstring>
#include <stdexcept>
#include "NiRTTI.h"
#include "fnv_native_nirtti.inl"
struct Binary {
    unsigned m_uiAbsoluteCurrentPos = 0;
    unsigned short value = 0;
    static unsigned read(Binary* b, void* p, unsigned n, unsigned* size, unsigned count) {
        assert(n == 2 && *size == 2 && count == 1 && !b->m_uiAbsoluteCurrentPos);
        memcpy(p, &b->value, 2);
        return 2;
    }
    static unsigned write(Binary* b, const void* p, unsigned n, unsigned* size, unsigned count) {
        assert(n == 2 && *size == 2 && count == 1 && !b->m_uiAbsoluteCurrentPos);
        memcpy(&b->value, p, 2);
        return 2;
    }
    decltype(&read) m_pfnRead = read;
    decltype(&write) m_pfnWrite = write;
};
struct NiStream {
    unsigned m_uiNifFileVersion;
    Binary *m_pkIstr, *m_pkOstr;
    char rest[0x288 - 12];
    unsigned short m_usNiPropertyFlags;
};
struct CloningProcess {};
struct NiViewerStringsArray { int count = 0; };
bool flag;
int loads, saves, copied;
char* NiGetViewerString(const char* name, bool value) {
    assert(!strcmp(name, EXPECTED_FLAG)); flag = value; return nullptr;
}
char* NiViewerStrings_NiGetViewerString_Title(const char* name) {
    assert(!strcmp(name, EXPECTED_TITLE)); return nullptr;
}
void AppendViewerString(NiViewerStringsArray& lines, const char*) { ++lines.count; }
struct NiObject {
    virtual ~NiObject() {}
    virtual NiObject* MakeClone(CloningProcess&) = 0;
    virtual const NiRTTI* GetRTTI() const = 0;
    virtual void GetViewerStrings(NiViewerStringsArray*) = 0;
};
struct NiObjectNET : NiObject {
    char padding[20]{};
    virtual bool IsEqual(NiObject* other) const { return other != nullptr; }
    virtual void LoadBinary(NiStream&) { ++loads; }
    virtual void SaveBinary(NiStream&) { ++saves; }
    void CopyMemberData(NiObjectNET* dest, CloningProcess&) { assert(dest && dest != this); ++copied; }
};
struct NiProperty : NiObjectNET {
''' + header[header.index('    enum Type'):header.index('    NiProperty();')] + r'''
    static const NiRTTI ms_RTTI;
    virtual Type GetType() const = 0;
    void LoadBinary(NiStream&) override;
    void GetViewerStrings(NiViewerStringsArray* lines) override { assert(lines->count++ == 0); }
};
const NiRTTI NiProperty::ms_RTTI("NiProperty", nullptr);
'''
    code += '\n'.join([io[io.index('namespace FnvStartup'):],
                       method(stream, 'void NiProperty::LoadBinary('),
                       production])
    code = (f'#define EXPECTED_FLAG "{flag_name}"\n#define EXPECTED_TITLE "{cls}"\n'
            f'#define EXPECTED_TYPE {code_id}\n' + code)
    harness = r'''
int main()
{
    auto* p = static_cast<PropertyClass*>(PropertyClass_CreateObject());
    assert(p->GetType() == EXPECTED_TYPE && !p->m_uFlags && p->GetRTTI()->m_pkBaseRTTI == &NiProperty::ms_RTTI);
    assert(!strcmp(p->GetRTTI()->m_pcName, EXPECTED_TITLE));
    assert(!p->IsEqual(nullptr));
    for (unsigned i = 0; i < 4; ++i) {
        Binary in, out;
        in.value = static_cast<unsigned short>(0xab00 | (i & 1));
        NiStream s{i < 2 ? 0x0A000101u : 0x0A000102u, &in, &out};
        p->LoadBinary(s);
        assert(p->m_uFlags == (i < 2 ? (i & 1) : in.value));
        assert(in.m_uiAbsoluteCurrentPos == 2);
        p->SaveBinary(s);
        assert(out.m_uiAbsoluteCurrentPos == 2 && out.value == p->m_uFlags);
        NiViewerStringsArray lines;
        p->GetViewerStrings(&lines);
        assert(lines.count == 3 && flag == (i & 1));
        CloningProcess context;
        auto* clone = static_cast<PropertyClass*>(p->MakeClone(context));
        assert(p != clone && p->IsEqual(clone) && clone->m_uFlags == p->m_uFlags);
        clone->m_uFlags ^= 0xfffe;
        assert(p->IsEqual(clone));
        clone->m_uFlags ^= 1;
        assert(!p->IsEqual(clone));
        delete clone;
    }
    assert(loads == 4 && saves == 4 && copied == 4);
    delete p;
}
'''
    check(cls, code + harness.replace('PropertyClass', cls))


if __name__ == '__main__':
    run()
