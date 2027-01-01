"""Exercise E8F200 with a recording D3D9 device and a pre-generated Win32 tree."""
import argparse
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import compile_allocator, is_native_image
from test_vector_checks import release_image


def run(tree):
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='index-pack-') as folder:
        work = Path(folder)
        allocator = compile_allocator(cl, env, work, tree)
        (work / 'pack.cpp').write_text(TEST, encoding='ascii')
        for mode in ('Od', 'O2'):
            exe = work / (mode + '.exe')
            try:
                subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/Gy', '/std:c++17',
                                '/Zc:sizedDealloc-', '/' + mode,
                                '/I' + str(ROOT / 'tools/x64'), '/I' + str(tree / 'include'),
                                '/FI' + str(tree / 'include/fnv_x64.h'), 'pack.cpp', allocator,
                                '/Fe:' + str(exe), '/link', '/OPT:REF'],
                               cwd=work, env=env, check=True)
                assert is_native_image(exe, 'x86')
                subprocess.run([exe], cwd=work, env=env, timeout=15, check=True)
                print('Win32', mode, 'index pack passed', flush=True)
            finally:
                if exe.exists():
                    release_image(exe, timeout=60)


TEST = r'''
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <cassert>
#include "fnv_native_dx9_index_buffers.inl"
#include "fnv_native_nirefobject.inl"

static void* deviceSlots[105];
static void** device = deviceSlots;
static void* bufferSlots[14];
struct Buffer {
    void** slots = bufferSlots;
    D3DINDEXBUFFER_DESC desc{};
    unsigned short data[8]{};
    IDirect3DIndexBuffer9* ptr() { return reinterpret_cast<IDirect3DIndexBuffer9*>(this); }
} old, fresh;
static unsigned refs, capacity;
static bool failDesc, failLock, failUnlock, failCreate, nullCreate;
static char logEvents[32];
static unsigned used;
static void record(char op) { assert(used < sizeof(logEvents)); logEvents[used++] = op; }
static void expect(const char* operations) {
    assert(used == std::strlen(operations) && !std::memcmp(logEvents, operations, used));
    used = 0;
}
static ULONG __stdcall add(void* self) { assert(self == &device); return ++refs; }
static ULONG __stdcall drop(void* self) { assert(self == &device && refs); record('D'); return --refs; }
static HRESULT __stdcall unbind(void* self, IDirect3DIndexBuffer9* indices) {
    assert(self == &device && !indices);
    record('B');
    return S_OK;
}
static HRESULT __stdcall create(void* self, UINT bytes, DWORD usage, D3DFORMAT format, D3DPOOL pool,
                                IDirect3DIndexBuffer9** out, HANDLE* shared) {
    assert(self == &device && !*out && !shared);
    assert(format == D3DFMT_INDEX16 && usage == D3DUSAGE_WRITEONLY && pool == D3DPOOL_MANAGED);
    record('C');
    fresh.desc = {format, D3DRTYPE_INDEXBUFFER, usage, pool, bytes};
    if (!nullCreate) *out = fresh.ptr();
    return failCreate ? E_FAIL : S_OK;
}
static HRESULT __stdcall describe(Buffer* buffer, D3DINDEXBUFFER_DESC* desc) {
    assert(buffer == &old);
    record('G');
    *desc = buffer->desc;
    return failDesc ? E_FAIL : S_OK;
}
static HRESULT __stdcall lock(Buffer* buffer, UINT offset, UINT bytes, void** out, DWORD flags) {
    assert(!offset && bytes == 6 && !flags && !*out);
    assert(capacity == (buffer == &old ? 99u : 12u));
    record(buffer == &old ? 'L' : 'l');
    if (failLock) return E_FAIL;
    *out = buffer->data;
    return S_OK;
}
static HRESULT __stdcall unlock(Buffer* buffer) {
    record(buffer == &old ? 'U' : 'u');
    return failUnlock ? E_FAIL : S_OK;
}
static ULONG __stdcall release(Buffer* buffer) {
    // The PC returns the address even after this final Release.
    record(buffer == &old ? 'R' : 'r');
    return 0;
}

int main() {
    deviceSlots[1] = (void*)add;
    deviceSlots[2] = (void*)drop;
    deviceSlots[27] = (void*)create;
    deviceSlots[104] = (void*)unbind;
    bufferSlots[2] = (void*)release;
    bufferSlots[11] = (void*)lock;
    bufferSlots[12] = (void*)unlock;
    bufferSlots[13] = (void*)describe;
    const unsigned short src[] = {0x4001, 0x22, 0x8800};
    constexpr D3DINDEXBUFFER_DESC good = {
        D3DFMT_INDEX16, D3DRTYPE_INDEXBUFFER, D3DUSAGE_WRITEONLY, D3DPOOL_MANAGED, 12
    };
    capacity = 99;
    {
        NiDX9IndexBufferManager none(nullptr);
        assert(!none.PackBuffer(src, 3, 6, old.ptr(), capacity, good.Pool, good.Usage));
    }
    {
        NiDX9IndexBufferManager manager(reinterpret_cast<IDirect3DDevice9*>(&device));
        assert(refs == 1);
        assert(!manager.PackBuffer(nullptr, 3, 6, old.ptr(), capacity, good.Pool, good.Usage));
        assert(capacity == 99);
        expect("");
        const auto pack = [&](IDirect3DIndexBuffer9* previous, unsigned count = 3, unsigned max = 6) {
            capacity = 99;
            return manager.PackBuffer(src, count, max, previous, capacity, good.Pool, good.Usage);
        };
        old.desc = good;
        old.data[3] = 33;
        assert(pack(old.ptr()) == old.ptr() && capacity == 99);
        expect("GLU");
        assert(!std::memcmp(src, old.data, 6) && old.data[3] == 33);
        old.desc.Size = 32;
        assert(pack(old.ptr(), 0) == old.ptr() && capacity == 99);
        expect("G");
        assert(pack(nullptr, 0, 0) == fresh.ptr() && capacity == 0);
        expect("C");
        for (int mismatch = 0; mismatch < 6; ++mismatch) {
            old.desc = good;
            failDesc = mismatch == 0;
            if (mismatch == 1) old.desc.Format = D3DFMT_INDEX32;
            if (mismatch == 2) old.desc.Type = D3DRTYPE_VERTEXBUFFER;
            if (mismatch == 3) old.desc.Usage = 0;
            if (mismatch == 4) old.desc.Pool = D3DPOOL_DEFAULT;
            if (mismatch == 5) old.desc.Size = 10;
            fresh.data[0] = 0;
            fresh.data[3] = 42;
            assert(pack(old.ptr()) == fresh.ptr() && capacity == 12);
            expect("GClu");
            assert(!std::memcmp(src, fresh.data, 6) && fresh.data[3] == 42);
        }
        failCreate = true;
        assert(!pack(old.ptr()) && capacity == 99);
        expect("GC");
        failCreate = false;
        nullCreate = true;
        assert(!pack(nullptr) && capacity == 99);
        expect("C");
        nullCreate = false;
        failUnlock = true;
        assert(pack(nullptr) == fresh.ptr());
        expect("Clu");
        failUnlock = false;
        failLock = true;
        old.desc = good;
        assert(pack(old.ptr()) == old.ptr() && capacity == 99);
        expect("GLUR");
        assert(pack(nullptr) == fresh.ptr() && capacity == 12);
        expect("Clur");
    }
    expect("BD");
    assert(!refs && !NiRefObject::ms_lObjectCount);
}
'''


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--tree', type=Path, required=True, help='Read-only prepared Win32 source tree')
    run(parser.parse_args().tree.resolve())
