"""Exercise Win32 extra-data viewer order and storage with observed array/heap calls."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_rtti_owners import MAIN


def run():
    base = source(MAIN + 'niextradata.cpp')
    integer = source(MAIN + 'niintegerextradata.cpp')
    formatter = source(MAIN + 'niviewerstrings.cpp')
    check('extra_viewers', '\n'.join([r'''
#include <cassert>
#include <cstdlib>
#include "fnv_native_nirtti.inl"
#include "fnv_native_viewer_strings.inl"
static int live;
void* _NiMalloc_00aa1070(unsigned n) { ++live; return malloc(n); }
void _NiFree_00aa10f0(void* p) { --live; free(p); }
static const NiRTTI baseType("NiExtraData", nullptr);
static const NiRTTI intType("NiIntegerExtraData", &baseType);
struct NiExtraData {
    virtual const NiRTTI* GetRTTI() const { return &baseType; }
    const char* m_kName;
};
struct NiIntegerExtraData : NiExtraData {
    const NiRTTI* GetRTTI() const override { return &intType; }
    int m_iValue;
};
struct Subclass : NiIntegerExtraData {
    const NiRTTI* GetRTTI() const override { assert(false); return nullptr; }
};
struct StrArr {
    unsigned m_usSize=0, m_usMaxSize=0, m_usGrowBy=2, grows=0;
    char* lines[4]{};
    void SetSize(unsigned size) {
        assert(size==m_usMaxSize+2 && size<=4);
        m_usMaxSize=size;
        ++grows;
    }
    void SetAt(unsigned index, char* value) {
        assert(index==m_usSize && index<m_usMaxSize && value);
        lines[m_usSize++]=value;
    }
};
''', method(formatter, 'char* NiViewerStrings_NiGetViewerString_Title('),
        method(formatter, 'char* __cdecl NiGetViewerString_00a7d4d0('),
        method(formatter, 'char* NiGetViewerString_00a7d5e0('),
        method(base, 'inline void AppendExtraDataString('),
        method(base, 'void __fastcall GetExtraDataViewerStrings('),
        method(integer, 'void __fastcall GetIntegerExtraDataViewerStrings('), r'''
int main() {
    Subclass value;
    value.m_iValue = -17;
    for (int named = 0; named < 2; ++named) {
        value.m_kName = named ? "Example" : nullptr;
        StrArr strings;
        GetIntegerExtraDataViewerStrings(&value, nullptr, &strings);
        assert(strings.grows==2 && strings.m_usSize==4 && live==4);
        assert(!strcmp(strings.lines[0], "--- NiExtraData ---"));
        assert(!strcmp(strings.lines[1], named ? "m_pcName = Example" : "m_pcName = NULL"));
        assert(!strcmp(strings.lines[2], "--- NiIntegerExtraData ---"));
        assert(!strcmp(strings.lines[3], "m_iValue = -17"));
        for (auto* line : strings.lines) _NiFree_00aa10f0(line);
        assert(live==0);
    }
}
''']))


if __name__ == '__main__':
    run()
