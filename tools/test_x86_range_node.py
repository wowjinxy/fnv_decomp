"""Win32 BSRangeNode fields, serialization, naming and visibility callbacks."""
from test_x86_pair_map import check, ROOT


def run():
    unit = (ROOT / 'tools/x64/fnv_win32_range_node.inl').read_text(encoding='ascii')
    check('range_node', r'''
#include <cassert>
#include <cstdlib>
#include <cstring>
struct NiObject {};
struct NiStream {
    unsigned char bytes[3];
    int n = 0, parent = 0;
    bool ok = false;
};
namespace FnvStartup {
    void ReadStreamValue(NiStream& s, unsigned char& x) {
        assert(s.parent == 1 && s.n < 3);
        x = s.bytes[s.n++];
    }
    void WriteStreamValue(NiStream& s, unsigned char x) {
        assert(s.parent == 2 && s.n < 3);
        s.bytes[s.n++] = x;
    }
}
struct NiViewerStringsArray { unsigned count = 0; };
static int values[4];
static const char* names[] = {"Min", "Max", "Current", "Enabled"};
static int step;
static const char* NiGetViewerString_00a7d410(const char* name, unsigned char value) {
    assert(step < 4 && !strcmp(names[step], name));
    values[step++] = value;
    return name;
}
static const char* NiGetViewerString(const char* name, bool value) {
    return NiGetViewerString_00a7d410(name, value);
}
static void AppendViewerString(NiViewerStringsArray& a, const char* text) {
    assert(a.count && !strcmp(names[a.count-1], text));
    ++a.count;
}
struct NiNode : NiObject {
    unsigned m_uFlags = 0x7e00;
    struct { const char* m_kHandle; } m_kName;
    void LoadBinary(NiStream& s) { s.parent = 1; }
    void SaveBinary(NiStream& s) { s.parent = 2; }
    void LinkObject(NiStream& s) { s.parent = 3; }
    bool RegisterStreamables(NiStream& s) { return s.ok; }
    void GetViewerStrings(NiViewerStringsArray* a) { ++a->count; }
    bool IsEqual(NiObject* o) const { return o != nullptr; }
};
struct BSRangeNode : NiNode {
    unsigned char unkAC, unkAD, unkAE, unkAF;
    bool SetCurrent(unsigned char);
    void LoadBinary(NiStream&);
    void LinkObject(NiStream&);
    bool RegisterStreamables(NiStream&);
    void SaveBinary(NiStream&);
    bool IsEqual(NiObject*) const;
    void GetViewerStrings(NiViewerStringsArray*);
    void ParseNameForRanges();
};
static void (*DAT_01202e08)(void*,bool);
''' + unit[unit.index('bool BSRangeNode::SetCurrent'):] + r'''
int main() {
    BSRangeNode node{};
    auto parse = [&](const char* name, unsigned low, unsigned high) {
        node.m_kName.m_kHandle = name;
        node.ParseNameForRanges();
        assert(node.unkAE == low && node.unkAF == high);
    };
    parse("Mesh", 0, 255);
    parse("Level5", 5, 5);
    parse("Part-17", 0, 17);
    parse("Part8-", 8, 255);
    parse("Part42-9", 9, 42);
    parse("Part256-7", 7, 0);
    parse("Mesh2partA9-63", 9, 63);
    node.unkAD = 93;
    node.unkAC = 4;
    assert(!node.SetCurrent(8));
    static BSRangeNode* expected = &node;
    static int calls;
    DAT_01202e08 = [](void* self, bool visible) {
        assert(self == expected && !(expected->m_uFlags & 1) == visible);
        ++calls;
    };
    for (int n = 0; n < 256; ++n) {
        assert(node.SetCurrent(n) == (n >= 9 && n <= 63));
        assert(node.unkAD == 93 && node.unkAC == 4 && (node.m_uFlags & ~1u) == 0x7e00);
    }
    assert(calls == 2);
    NiStream stream{{32, 250, 211}};
    node.LoadBinary(stream);
    assert(stream.n == 3 && calls == 3 && node.unkAD == 93 && node.unkAC == 4);
    assert(node.unkAE == 32 && node.unkAF == 250 && node.m_uFlags == 0x7e00);
    node.LinkObject(stream);
    assert(stream.parent == 3 && !node.RegisterStreamables(stream));
    stream.ok = true;
    assert(node.RegisterStreamables(stream));
    stream.n = 0;
    node.SaveBinary(stream);
    assert(stream.n == 3 && stream.bytes[0] == 32 && stream.bytes[1] == 250 && stream.bytes[2] == 93);
    auto other = node;
    other.unkAC = 0;
    assert(node.IsEqual(&other) && !node.IsEqual(nullptr));
    other.unkAE++;
    assert(!node.IsEqual(&other));
    other = node;
    other.unkAF--;
    assert(!node.IsEqual(&other));
    other = node;
    other.unkAD--;
    assert(!node.IsEqual(&other));
    NiViewerStringsArray strings{};
    node.GetViewerStrings(&strings);
    assert(strings.count == 5 && values[0] == 32 && values[1] == 250 && values[2] == 93 && values[3] == 1);
}
''')


if __name__ == '__main__':
    run()
