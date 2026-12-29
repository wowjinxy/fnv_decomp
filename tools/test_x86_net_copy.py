"""Win32: registration, string ownership, clone selection and controller transfer."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_net_copy import NET


def run():
    net = source(NET)
    copy = method(source('tools/x64/fnv_native_niobject.inl'), 'void NiObject::CopyMemberData(')
    check('net_copy', r'''
#include <cstring>
#include "archive_clone_map_test.h"
#include "NiFixedString.h"
#include "fnv_native_allocator.h"
#define FnvWin32InterlockedIncrement InterlockedIncrement
#define FnvWin32InterlockedDecrement InterlockedDecrement
struct String { unsigned refs, length; char text[8]; };
String a{1, 3, "abc"}, b{1, 3, "old"}, c{0, 4, "abc#"};
char* NiGlobalStringTable::ms_pcEmptyString = nullptr;
char* NiGlobalStringTable::AddString(const char* text) {
    assert(!strcmp(text, c.text)); ++c.refs; return c.text;
}
class CloningProcess {
public:
    CloneTestTable* table;
    void* processed;
    int m_eCloneCopyMode;
    char m_bExactType;
};
struct NiObject {
    virtual NiObject* MakeClone(CloningProcess&) { assert(false); return nullptr; }
    unsigned refs = 1;
    void CopyMemberData(NiObject*, CloningProcess&);
};
struct NiExtraData : NiObject {
    bool selected = true;
    int calls = 0;
    bool IsCloneable() { return selected; }
    NiObject* MakeClone(CloningProcess& ctx) override {
        assert(ctx.table->allocated == 1 && selected);
        ++calls; return this;
    }
};
struct NiTimeController : NiObject {
    NiTimeController* result = nullptr;
    unsigned releases = 0;
    void DecRefCount() { ++releases; --refs; }
    void IncRefCount() { ++refs; }
    NiObject* MakeClone(CloningProcess&) override { return result; }
};
struct NiObjectNET : NiObject {
    enum { COPY_NONE, COPY_EXACT, COPY_UNIQUE };
    NiFixedString m_kName;
    NiTimeController* m_spControllers = nullptr;
    NiExtraData** m_ppkExtra = nullptr;
    unsigned short m_usExtraDataSize = 0;
    void AddExtraData(NiExtraData* e) { m_ppkExtra[m_usExtraDataSize++] = e; }
    void CopyMemberData(NiObjectNET*, CloningProcess&);
};
static_assert(offsetof(NiObjectNET, m_kName) == 8);
''' + '\n'.join((copy, method(net, 'void __fastcall AssignFixedString('),
                  method(net, 'void NiObjectNET::CopyMemberData('))) + r'''
int main() {
    CloneTestTable table;
    CloningProcess ctx{&table, nullptr, 0, '#'};
    {
        NiObjectNET src, dst;
        src.m_kName.m_kHandle = a.text;
        dst.m_kName.m_kHandle = b.text;
        NiTimeController head, old, replacement;
        src.m_spControllers = &head;
        dst.m_spControllers = &old;
        head.result = &replacement;
        NiExtraData first, skip, last;
        skip.selected = false;
        NiExtraData* in[] = {nullptr, &first, &skip, &last};
        NiExtraData* out[2]{};
        src.m_ppkExtra = in;
        src.m_usExtraDataSize = 4;
        dst.m_ppkExtra = out;
        src.CopyMemberData(&dst, ctx);
        assert(table.entries[0].m_key == &src && table.entries[0].m_val == &dst);
        assert(dst.m_kName.m_kHandle == b.text && a.refs == 1 && b.refs == 1);
        assert(dst.m_usExtraDataSize == 2 && out[0] == &first && out[1] == &last);
        assert(first.calls == 1 && !skip.calls && last.calls == 1);
        assert(old.releases == 1 && !old.refs && dst.m_spControllers == &replacement);
        assert(replacement.refs == 2);
        src.m_usExtraDataSize = 0;
        ctx.m_eCloneCopyMode = 1;
        src.CopyMemberData(&dst, ctx);
        src.CopyMemberData(&dst, ctx);
        assert(dst.m_kName.m_kHandle == a.text && a.refs == 2 && !b.refs);
        assert(replacement.refs == 2 && !replacement.releases);
        ctx.m_eCloneCopyMode = 2;
        head.result = nullptr;
        src.CopyMemberData(&dst, ctx);
        assert(dst.m_kName.m_kHandle == c.text && c.refs == 1 && a.refs == 1);
        assert(!dst.m_spControllers && replacement.releases == 1 && replacement.refs == 1);
        NiGlobalStringTable::DecRefCount(src.m_kName.m_kHandle);
        src.m_kName.m_kHandle = nullptr;
        src.CopyMemberData(&dst, ctx);
        assert(dst.m_kName.m_kHandle == c.text && table.allocated == 1);
    }
    assert(!a.refs && !b.refs && !c.refs);
}
''', headers=('include/NiFixedString.h',), native_allocator=True)


if __name__ == '__main__':
    run()
