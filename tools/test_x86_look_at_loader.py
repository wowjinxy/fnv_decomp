"""Test generated look-at factory, range, target strings and reverse release."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_look_at_loader import DTOR, LEGACY, LOOK, SDM


def run():
    look, dtor = source(LOOK), source(DTOR)
    sdm = source(SDM)
    assert 's_sz40[] = "NiLookAtInterpolator";' in sdm
    assert 'NiStream::RegisterObjectLoader(s_sz40, NiLookAtInterpolator_CreateObject);' in sdm
    assert '&NiLookAtInterpolator::ms_RTTI, track' in source(LEGACY)
    assert 'NiLookAtInterpolator::ms_RTTI("NiLookAtInterpolator", &NiInterpolator::ms_RTTI)' in look
    check('look_at_loader', '\n'.join([
        SETUP,
        method(dtor, 'inline NiFixedString& NiFixedString::operator=('),
        method(look, 'NiObject* __cdecl NiLookAtInterpolator_CreateObject('),
        method(look, 'bool NiLookAtInterpolator::IsTransformValueSupported('),
        method(look, 'void NiLookAtInterpolator::GetInterpolatorTimeRange('),
        method(look, 'void NiLookAtInterpolator::SetLookAtName('),
        method(look, 'bool NiLookAtInterpolator::PrepareForSequence('),
        method(look, 'void NiLookAtInterpolator::GetViewerStrings('),
        method(dtor, 'NiLookAtInterpolator::~NiLookAtInterpolator()'),
        TEST,
    ]), ['include/NiFixedString.h', 'include/NiGlobalStringTable.h'])


SETUP = r'''
#include <cassert>
#include <cfloat>
#include <cstdlib>
#include <intrin.h>
#include "NiFixedString.h"
#include "fnv_native_string_table.inl"
int live;
void* _NiMalloc_00aa1070(unsigned bytes) { ++live; return malloc(bytes); }
void _NiFree_00aa10f0(void* p) { --live; free(p); }

struct NiObject { virtual ~NiObject() = default; };
struct Target { NiFixedString m_kName; };
struct NiViewerStringsArray { const char* text[8]; int count; };
void AppendViewerString(NiViewerStringsArray& a, const char* text) { a.text[a.count++] = text; }
const char* NiViewerStrings_NiGetViewerString_Title(const char* s) { return s; }
const char* NiGetViewerString_00a7d5a0(const char* key, void* value) {
    assert(!strcmp(key, "m_pkLookAt") && value);
    return "target";
}
struct Transform {
    void GetViewerStrings(NiViewerStringsArray* s) { AppendViewerString(*s, "pose"); }
};

static int order[3], releases;
static NiFixedString* ownerName;
struct NiInterpolator : NiObject {
    virtual bool IsTransformValueSupported() const { return false; }
    virtual void GetInterpolatorTimeRange(float& x, float& y) const { x = start; y = end; }
    virtual void GetViewerStrings(NiViewerStringsArray* s) { AppendViewerString(*s, title); }
    void DecRefCount() {
        assert(!ownerName->m_kHandle && refs && releases < 3);
        order[releases++] = id;
        --refs;
    }
    float start = 0, end = 0;
    int id = 0, refs = 0;
    const char* title = "base";
};
static bool fail;
struct NiLookAtInterpolator : NiInterpolator {
    static void* operator new(size_t size) {
        assert(size == 0x44);
        return fail ? nullptr : malloc(size);
    }
    static void operator delete(void* p) { free(p); }
    NiLookAtInterpolator(unsigned target, unsigned axis, bool flip) {
        assert(!target && !axis && !flip);
    }
    ~NiLookAtInterpolator() override;
    Target* m_pkLookAt = nullptr;
    NiFixedString m_kLookAtName;
    Transform m_kTransformValue;
    NiInterpolator* m_aspInterpolators[3]{};
    static inline struct Type { const char* m_pcName; } ms_RTTI{"look"};
    bool PrepareForSequence();
    bool IsTransformValueSupported() const override;
    void SetLookAtName(const NiFixedString&);
    void GetInterpolatorTimeRange(float&, float&) const override;
    void GetViewerStrings(NiViewerStringsArray*) override;
};
static_assert(sizeof(NiLookAtInterpolator) <= 0x44);
'''

TEST = r'''
int main() {
    fail = true;
    assert(!NiLookAtInterpolator_CreateObject());
    fail = false;
    {
        NiInterpolator a, b;
        auto* look = static_cast<NiLookAtInterpolator*>(NiLookAtInterpolator_CreateObject());
        NiInterpolator* base = look;
        ownerName = &look->m_kLookAtName;
        assert(base && base->IsTransformValueSupported());
        auto range = [&](float l, float r) {
            float x = 42, y = 95;
            base->GetInterpolatorTimeRange(x, y);
            assert(x == l && y == r);
        };
        range(0,0);
        a.id = 1; a.title = "A"; a.refs = 2;
        b.id = 2; b.title = "B"; b.refs = 1;
        look->m_aspInterpolators[0] = &a;
        a.start = a.end = 9;
        range(0,0);
        look->m_aspInterpolators[2] = &b;
        b.start = -4; b.end = -1;
        range(-4,-1);
        a.start = -8; a.end = -3;
        look->m_aspInterpolators[1] = &a;
        range(-8,-1);
        Target anonymous, named{NiFixedString("camera")};
        auto* h = named.m_kName.m_kHandle;
        look->SetLookAtName(named.m_kName);
        look->SetLookAtName(named.m_kName);
        assert(StringRecord(h)->refs == 2);
        look->m_pkLookAt = &anonymous;
        assert(!look->PrepareForSequence() && !ownerName->m_kHandle);
        assert(look->m_pkLookAt == &anonymous && StringRecord(h)->refs == 1);
        look->m_pkLookAt = &named;
        NiViewerStringsArray lines{};
        base->GetViewerStrings(&lines);
        const char* expected[] = {"base","look","target","pose","A","A","B"};
        assert(lines.count == 7);
        for (int i = 0; i < 7; ++i) assert(!strcmp(lines.text[i], expected[i]));
        assert(look->PrepareForSequence() && !look->m_pkLookAt);
        assert(ownerName->m_kHandle == h && StringRecord(h)->refs == 2);
        delete base;
        assert(StringRecord(h)->refs == 1 && !a.refs && !b.refs);
        assert(releases == 3 && order[0] == 2 && order[1] == 1 && order[2] == 1);
    }
    NiGlobalStringTable_FreeUnusedStrings();
    assert(!live);
}
'''


if __name__ == '__main__':
    run()
