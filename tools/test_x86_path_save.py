"""Check Win32 path records with the compiled port's writer and an in-memory sink."""
import argparse
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import compile_allocator, is_native_image
from test_save_buffer import writer_methods
from test_vector_checks import release_image
from test_x86_actor_stop import method, source
from x86_destination import SHARED


def run(sources):
    writer = ('src/fallout/misc/saveload/bgssavegamebuffer.cpp',
              'src/fallout/misc/saveload/bgssaveformbuffer.cpp', 'src/staging/blk_00860000_od.cpp',
              'src/fallout/misc/saveload/bgssaveloaddefines.cpp', 'src/fallout/misc/saveload/bgssaveloadfile.cpp')
    request = source(SHARED + 'pathingrequest.cpp')
    node = source('src/staging/blk_006c0000_od.cpp')
    cover = source(SHARED + 'pathingrequestcoveredmove.cpp')
    node_save = method(node, 'void PathingAvoidNode::SaveGame(')
    methods = '\n'.join([
        method(request, 'PathingAvoidNode* PathingAvoidNodeArray::BSSimpleArray_'),
        method(request, 'void PathingRequest::SaveGame('),
        cover[cover.index('struct SaveBuffer6e4;'):],
    ])
    cl, env = find_msvc('x86')
    smoke = (ROOT / 'tools/x64/save_buffer_smoke.cpp').read_text(encoding='latin1')
    with TemporaryDirectory(prefix='fnv-path-save-') as tmp:
        out = Path(tmp)
        (out / 'writer.inl').write_text(writer_methods(sources, writer), encoding='latin1')
        cpp = out / 'check.cpp'
        cpp.write_text(smoke.split('int main()')[0] + r'''
// Isolate this record from navigation and the rest of the save file.
// Each embedded location writes a different marker via virtual slot zero.
#include "PathingAvoidNode.h"
// Test fixtures overwrite all 36 bytes; this test does not exercise construction.
PathingAvoidNode::PathingAvoidNode(const NiPoint3&, float, float) {}
''' + node_save + r'''
namespace record {
struct PathingLocation {
    virtual void SaveGame(BGSSaveGameBuffer* b) { b->SaveData(&marker, 1, 0); }
    char marker, pad[35];
};
template<class T, unsigned> struct BSSimpleArray {
    unsigned v;
    T* pBuffer;
    unsigned iSize, capacity;
};
struct PathingAvoidNodeArray : BSSimpleArray<PathingAvoidNode, 1024> {
    PathingAvoidNode* BSSimpleArray_PathingAvoidNode_1024_GetAt(unsigned);
};
struct PathingRequest {
    unsigned header[3];
    PathingLocation origin, destination;
    unsigned char prefix[0x38];
    struct {
        PathingAvoidNodeArray* m_pObject;
        PathingAvoidNodeArray* operator->() { return m_pObject; }
    } spAvoidNodeArray;
    unsigned char suffix[0x18];
    void SaveGame(BGSSaveFormBuffer*);
};
static_assert(offsetof(PathingRequest, spAvoidNodeArray) == 0x94);
''' + methods + r'''
int check(int count, bool covered, bool simulated)
{
    manager.bSimulatedMode = simulated;
    BGSSaveFormBuffer b;
    Saver6e4 r{};
    r.origin.marker = 'A';
    r.destination.marker = 'B';
    auto* src = reinterpret_cast<unsigned char*>(&r);
    for (int i = 0x68; i < 0x94; ++i) src[i] = i;
    for (int i = 0x98; i < 0xe0; ++i) src[i] = i;
    r.m_bE0 = true;
    unsigned keys[] = {0x41424344, 0x49505152};
    NiPoint3 targets[3];
    for (unsigned i = 0; i < sizeof(targets); ++i)
        reinterpret_cast<unsigned char*>(targets)[i] = i + 13;
    r.m_kList4 = {0, keys, 2, 12};
    r.m_kList12 = {0, targets, 3, 15};
    const unsigned n = count < 0 ? 0u : count;
    std::vector<PathingAvoidNode> items;
    items.reserve(n);
    int types[] = {0, 1, 257, -1};
    for (unsigned i = 0; i < n; ++i) {
        auto& item = items.emplace_back(targets[0], 0.f, 0.f);
        for (int k = 0; k < 32; ++k)
            reinterpret_cast<unsigned char*>(&item)[k] = i + k;
        item.eType = types[i % 4];
    }
    PathingAvoidNodeArray array{};
    array.iSize = n;
    array.capacity = n + 10;
    array.pBuffer = items.data();
    r.spAvoidNodeArray.m_pObject = count < 0 ? nullptr : &array;
    std::vector<unsigned char> bytes;
    unsigned overhead = 0;
    auto emit = [&](const void* data, unsigned length) {
        auto* start = static_cast<const unsigned char*>(data);
        bytes.insert(bytes.end(), start, start + length);
        bytes.push_back('|');
        ++overhead;
    };
    emit("A", 1);
    emit("B", 1);
    const int writes[][2] = {
        {104,4},{108,4},{112,4},{116,4},{120,4},{136,4},{140,4},{153,1},
        {152,1},{154,1},{155,1},{156,1},{157,1},{159,1},{144,4},{160,1},
        {161,1},{124,12},{162,1},{163,1},{164,1},{168,4},{158,1},{172,1}
    };
    for (const auto& pair : writes) emit(src + pair[0], pair[1]);
    const unsigned width = n < 64 ? 1 : n < 16384 ? 2 : 4;
    const unsigned encoded = (n << 2) | (width >> 1);
    emit(&encoded, width);
    for (unsigned i = 0; i < n; ++i) {
        auto* p = reinterpret_cast<const unsigned char*>(&items[i]);
        emit(p + 32, 1);
        emit(p + 24, 4);
        emit(p + 28, 4);
        emit(p, 12);
        if (i % 4 == 1) emit(p + 12, 12);
    }
    if (covered) {
        for (int i = 0xb0; i < 0xc8; i += 4) emit(src + i, 4);
        emit(src + 0xc8, 12);
        emit(src + 0xd4, 12);
        emit(src + 0xe0, 1);
        emit("\x08", 1);
        for (auto& k : keys) emit(&k, 4);
        emit("\x0c", 1);
        for (auto& target : targets) emit(&target, 12);
        r.SaveToBuffer(reinterpret_cast<SaveBuffer6e4*>(&b));
    } else r.SaveGame(&b);
    CHECK(b.iBufferPosition == bytes.size() && b.iDebugOverhead == overhead);
    CHECK(simulated || !std::memcmp(bytes.data(), b.pBuffer, bytes.size()));
    CHECK(array.iSize == n && array.pBuffer == items.data() && !warnings);
    return 0;
}
}
int main() {
    CHECK(FnvMemory::Initialize());
    for (int n : {-1, 0, 4, 63, 64, 16383, 16384})
        for (bool covered : {false, true})
            for (bool simulated : {false, true})
                CHECK(!record::check(n, covered, simulated));
    std::puts("PASS: Win32 path request, avoid nodes, covered move, size-only pass");
}
''', encoding='latin1')
        allocator = compile_allocator(cl, env, out, sources)
        for opt in ('Od', 'O2'):
            image = out / (opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/Gy', '/' + opt,
                            '/I' + str(sources / 'include'), '/I' + str(sources / 'src/fallout/misc/saveload'),
                            str(cpp), str(allocator), '/Fe:' + str(image), '/link', '/INCREMENTAL:NO',
                            '/MACHINE:X86', '/OPT:REF'], cwd=out, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise RuntimeError('Expected Win32 path save check')
            subprocess.run([image], cwd=out, env=env, check=True, timeout=30)
            release_image(image)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('sources', type=Path, help='Generated Win32 sources including the save-buffer test units')
    run(parser.parse_args().sources.resolve())
