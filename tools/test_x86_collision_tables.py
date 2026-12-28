"""Exercise Win32 collision table ownership, loader dispatch and shutdown."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_collision_tables import OWNER, READER


def run():
    owner, reader = source(OWNER), source(READER)
    registry = source('tools/x64/fnv_native_nistream.cpp')
    check('collision_tables', '\n'.join([
        '#include <cassert>\n#include <cstdlib>\n#include <cstring>\n#include <map>\n#include <mutex>',
        '#include "fnv_native_nistream.h"\n#include "fnv_win32_collision_tables.inl"',
        'struct NiStream { static int RegisterObjectLoader(const char*, FnvNif::Factory);'
        ' static void UnregisterObjectLoader(const char*); };',
        registry[registry.index('struct Registry {'):registry.index('bool Fail(')],
        method(registry, 'int NiStream::RegisterObjectLoader('),
        method(registry, 'void NiStream::UnregisterObjectLoader('),
        'namespace FnvNif {', method(registry, 'Factory FindFactory('), '}',
        reader[reader.index('struct e9Sink\n'):reader.index('// Reads a 4-byte type')],
        method(reader, 'unsigned int __cdecl NiBoundingVolume_CreateFromStream('),
        FIXTURE,
        method(owner, 'void __cdecl NiCollisionSDM_Shutdown()\n{'),
        TEST,
    ]))


FIXTURE = r'''
using namespace FnvCollision;

static_assert(sizeof(tables.loaders) == 24);
static_assert(offsetof(Tables, test) == 24);
static_assert(offsetof(Tables, toSphereFast) == 40);

static int type, freed;
static e9Obj stream;
static void* blocks[4];

static int readType(e9Sink* sink, void* dst, int size, int* count, int stride)
{
    assert(sink == stream.m_pSink && size == 4 && *count == 4 && stride == 1);
    std::memcpy(dst, &type, size);
    return size;
}

template<int I> unsigned int load(e9Obj* input)
{
    assert(input == &stream && type == I);
    return I + 10;
}

static NiObject* factory() { std::abort(); }
static void NiFree(void* block)
{
    assert(!initialized && !FnvNif::FindFactory("NiCollisionData"));
    for (auto loader : tables.loaders) assert(!loader);
    assert(freed < 4 && blocks[freed] == block);
    ++freed;
    std::free(block);
}

static Callback* allocate(int id, int count)
{
    blocks[id] = std::calloc(count, sizeof(Callback));
    assert(blocks[id]);
    return static_cast<Callback*>(blocks[id]);
}
'''

TEST = r'''
int main()
{
    assert(!initialized && !tables.test && !tables.find);
    assert(!tables.triangleTest && !tables.triangleFind);
    assert(!tables.toSphereFast && !tables.toSphereSafe && !tables.toBox);
    for (auto loader : tables.loaders) assert(!loader);
    assert(!std::strcmp(g_0126fab4_arg0, "NiCollisionData"));
    NiCollisionSDM_Shutdown();
    assert(!freed);

    e9Sink sink = {0, 0, readType};
    stream.m_pSink = &sink;
    e9Dispatch handlers[] = {load<0>, load<1>, load<2>, load<3>, load<4>, load<5>};
    for (int cycle = 0; cycle < 2; ++cycle) {
        freed = 0;
        initialized = true;
        NiStream::RegisterObjectLoader(g_0126fab4_arg0, factory);
        assert(FnvNif::FindFactory("NiCollisionData") == factory);
        for (int i = 0; i < 6; ++i)
            tables.loaders[i] = reinterpret_cast<Callback>(handlers[i]);
        tables.test = allocate(0, 36);
        tables.find = allocate(1, 36);
        tables.triangleTest = allocate(2, 6);
        tables.triangleFind = allocate(3, 6);
        tables.toSphereFast = tables.toSphereSafe = tables.toBox = tables.loaders[1];
        for (type = -1; type <= 6; ++type) {
            auto before = sink.m_04;
            auto result = NiBoundingVolume_CreateFromStream(&stream);
            assert(result == (type < 0 || type == 6 ? 0u : unsigned(type + 10)));
            assert(sink.m_04 == before + 4);
        }
        NiCollisionSDM_Shutdown();
        assert(!initialized && !tables.test && !tables.find);
        assert(!tables.triangleTest && !tables.triangleFind);
        assert(!tables.toSphereFast && !tables.toSphereSafe && !tables.toBox);
        NiCollisionSDM_Shutdown();
        assert(freed == 4);
    }
}
'''


if __name__ == '__main__':
    run()
