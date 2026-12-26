#include <cassert>
#include <new>
#include <cstring>
#include "fnv_win32_inverse.inl"
#include "fnv_win32_ragdoll.h"

// Only the warning sink and physical relocation are observed, not run.
struct TestStream {
    char* text;
    TestStream(void* buffer, int size) : text(static_cast<char*>(buffer)) { assert(size == 512); }
    void operator<<(const char* value) { strcpy_s(text, 512, value); }
};
struct TestSink {
    static TestSink* s_instance;
    int calls = 0, line = 0;
    void message(int kind, unsigned id, const char* text, const char* file, int n) {
        assert(kind == 1 && !strcmp(file, ".\\Utils\\hkaRagdollUtils.cpp"));
        assert(id == (n == 308 ? 0xabba876du : 0xabbabf3bu));
        assert(!strcmp(text, n == 308 ? "Unusual : Aligning constraint spaces of a stiff spring." :
                             n == 230 ? "Unsupported type of constraint in rag doll." :
                                        "Unsupported type of constraint in rag doll"));
        line = n;
        ++calls;
    }
};
static TestSink sink;
TestSink* TestSink::s_instance = &sink;
static TestSink* DAT_01268360 = &sink;
#define hkErrStream TestStream
#define hkError TestSink
#include "ragdoll_methods.inl"
#undef hkError
#undef hkErrStream

static int moves;
static hkpEntity* entity;
int FnvRagdoll::movePivot(const void* packet, hkpEntity* target) {
    assert(target == entity);
    float values[12];
    std::memcpy(values, packet, 48);
    assert(values[0] == 2 && values[3] == 81);
    for (int i=4; i<12; ++i) assert(values[i] == (i >= 7 ? 1 : 0));
    ++moves;
    return 0;
}

static int typeCode;
static int __fastcall readType(const void*, void*) { return typeCode; }

int main() {
    // Supply a layout fixture with only the PC +20h dispatch slot.
    void* table[9]{};
    table[8] = reinterpret_cast<void*>(&readType);
    struct alignas(16) Fixture {
        void** vtable;
        unsigned char storage[0xac];
    } data{table};
    alignas(16) unsigned char a[0x130]{}, b[0x130]{}, record[0x38]{};
    auto* constraint = reinterpret_cast<hkpConstraintInstance*>(record);
    constraint->m_data = reinterpret_cast<hkpConstraintData*>(&data);
    entity = constraint->m_entities[0] = reinterpret_cast<hkpEntity*>(a);
    constraint->m_entities[1] = reinterpret_cast<hkpEntity*>(b);
    FnvRagdoll::Constraints list{&constraint, 1};
    const float p[4] = {7,8,9,23};
    const float transform[16] = {0,1,0,0, -1,0,0,0, 0,0,1,0, 3,5,7,0};
    std::memcpy(a+0x120, p, 16);
    std::memcpy(b+0xf0, transform, 64);
    auto bytes = reinterpret_cast<unsigned char*>(&data);
    for (int t=-1; t<=9; ++t) {
        typeCode = t;
        sink = {};
        moves = 0;
        std::memset(data.storage, 0xdb, sizeof(data.storage));
        const bool allowed = (t>=0 && t<=2) || (t>=6 && t<=8);
        assert(FnvRagdoll::supported(constraint,false) == allowed && !sink.calls);
        if (!allowed) {
            assert(alignChildrenToConstraints(&list,nullptr) == 1 && !moves);
            assert(sink.calls == 1 && sink.line == 129);
            assert(alignConstraintSpacesToChildren(&list) == 0 && sink.calls == 2);
            assert(!FnvRagdoll::pivotA(constraint) && sink.line == 180);
            assert(!FnvRagdoll::pivotB(constraint) && sink.line == 230);
            for (auto c : data.storage) assert(c == 0xdb);
            continue;
        }
        const int offA = (t == 0 || t == 8) ? 0x20 : 0x50;
        const int offB = t == 0 ? 0x30 : t == 8 ? 0x20 : 0x90;
        assert(FnvRagdoll::pivotA(constraint) == bytes+offA);
        assert(FnvRagdoll::pivotB(constraint) == bytes+offB);
        float start[4] = {0.0005f,0,0,81};
        std::memcpy(bytes+offA,start,16);
        assert(!alignChildrenToConstraints(&list,nullptr) && !moves);
        start[0] = 2;
        std::memcpy(bytes+offA,start,16);
        assert(!alignChildrenToConstraints(&list,nullptr) && moves == 1);
        assert(!alignConstraintSpacesToChildren(&list));
        assert(sink.calls == (t==8) && (!sink.calls || sink.line==308));
        float result[4];
        std::memcpy(result,bytes+offB,16);
        assert(result[0] == 3 && result[1] == -4 && result[2] == 2);
        for (int i=4; i<sizeof(data); ++i) {
            if (i>=offB && i<offB+16) continue;
            assert(bytes[i] == ((i>=offA && i<offA+16) ? 0 : 0xdb));
        }
    }
}
