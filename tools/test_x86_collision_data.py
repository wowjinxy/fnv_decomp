"""Exercise the Win32 collision factory, lifetime, version gates and virtual slots."""
from build_x64 import ROOT
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_collision_data import BASE, DATA, OWNER, REGISTRATION, SHAPES, TYPES


def run():
    owner, data, base = map(source, (OWNER, DATA, BASE))
    assert '#include "fnv_win32_collision_factory.inl"' in source(SHAPES)
    assert '#include "fnv_win32_collision_data.inl"' in data
    assert REGISTRATION in source(TYPES)
    registration, = (s for s in owner.splitlines() if 'RegisterObjectLoader(' in s)
    assert 'g_0126fab4_arg0, NiCollisionData_CreateObject' in registration
    registry = source('tools/x64/fnv_native_nistream.cpp')
    native = ROOT / 'tools/x64'
    obj = (native / 'fnv_native_niobject.inl').read_text()
    collision = (native / 'fnv_native_collision_lookup.inl').read_text()
    stream = (native / 'fnv_native_binary_stream.inl').read_text()
    volume = (native / 'fnv_win32_volume_stream.inl').read_text()
    check('collision_data', '\n'.join([
        PRELUDE,
        registry[registry.index('struct Registry {'):registry.index('bool Fail(')],
        method(registry, 'int NiStream::RegisterObjectLoader('),
        method(registry, 'void NiStream::UnregisterObjectLoader('),
        'namespace FnvNif {', method(registry, 'Factory FindFactory('), '}',
        stream[stream.index('NiBinaryStream::NiBinaryStream()'):stream.index('void NiBinaryStream::Seek(int offset')],
        method(stream, 'unsigned NiBinaryStream::BinaryRead(void* data, unsigned bytes, unsigned*'),
        method(stream, 'unsigned NiBinaryStream::BinaryWrite(const void* data, unsigned bytes, unsigned*'),
        volume[volume.index('// 010F16F4'):],
        obj[obj.index('NiObject::NiObject()'):obj.index('void NiObject::GetViewerStrings(')],
        *(line for line in collision.splitlines() if line.startswith((
            'const NiRTTI NiCollisionObject::ms_RTTI(', 'const NiRTTI* NiCollisionObject::GetRTTI()'))),
        REGISTRATION,
        base[base.index('static inline void AssignCollisionObject'):base.index('#include "../../../../include/NiTMallocInterface.h"')],
        base[base.index('void NiCollisionObject::InitializeCollision'):base.index('// @fnv 0x00a81100')],
        '#include "fnv_win32_collision_data.inl"\n#include "fnv_win32_collision_factory.inl"',
        method(data, 'inline unsigned int GetFileVersion('),
        method(data, 'void NiCollisionData::SetModelSpaceABV('),
        method(data, 'void NiCollisionData::InitializeCollision('),
        data[data.index('struct FNV_CollideFlags\n'):data.index('// @fnv 0x00eada20')],
        'void install() {', registration, '}',
        '#include "collision_data_smoke.inl"',
    ]), ['include/NiCollisionObject.h', 'include/NiCollisionData.h', 'include/NiBoundingVolume.h'],
          native_allocator=True)


PRELUDE = r'''
#include <cassert>
#include <cstdlib>
#include <cstring>
#include <map>
#include <mutex>
#include <intrin.h>
#include "fnv_native_nistream.h"
#include "NiCollisionData.h"
#include "NiBinaryStream.h"
#include "MemoryManager.h"
#include "fnv_native_nirtti.inl"
#include "fnv_native_nirefobject.inl"
#include "fnv_win32_collision_tables.inl"
#include "fnv_native_allocator.h"
const NiPoint3 NiPoint3::ZERO{};
const NiRTTI NiObject::ms_RTTI("NiObject", nullptr);

// Only the stream's surroundings are synthetic. Exercise real parent
// load/link/register/save calls with a traceable scene and link queue.
struct NiStream {
    char prefix[0xc8];
    struct { unsigned short m_usSize; } m_kGroups;
    char rest[14];
    unsigned m_uiNifFileVersion;
    char pad[0x24c - 0xdc];
    NiBinaryStream *m_pkIstr, *m_pkOstr;
    int reads, links, saves;
    NiObject *loaded, *saved;
    bool accept;
    void ReadLinkID() { ++reads; }
    NiObject* GetLoadedObject() { ++links; return loaded; }
    void SaveLinkID(const NiObject* p) { ++saves; saved=const_cast<NiObject*>(p); }
    bool RegisterSaveObject(NiObject*) { return accept; }
    NiObjectGroup* GetObjectGroup(unsigned) { std::abort(); }
    static int RegisterObjectLoader(const char*, FnvNif::Factory);
    static void UnregisterObjectLoader(const char*);
};
class NiAVObject : public NiObject {
public:
    char first[0x1c - 8];
    struct { NiCollisionObject* m_pObject; } m_spCollisionObject{};
    char pad[0x68 - 0x20];
    char m_kWorld[0xb8 - 0x68];
    unsigned char* data;
    bool geometry;
    void AssignCollisionObject(NiCollisionObject* c) { m_spCollisionObject.m_pObject = c; }
    NiGeometry* IsGeometry() const override { return geometry ? (NiGeometry*)this : nullptr; }
};
static_assert(offsetof(NiAVObject,data)==0xb8);
void NiObject::GetViewerStrings(NiViewerStringsArray*) { std::abort(); }
void NiObject::ProcessClone(CloningProcess&) { std::abort(); }
void NiCollisionObject::Unk_24(NiUpdateData&) { std::abort(); }
void NiCollisionObject::Unk25() { std::abort(); }
void NiCollisionObject::GetViewerStrings(NiViewerStringsArray*) { std::abort(); }
void NiCollisionObject::AddViewerStrings(NiViewerStringsArray*) { std::abort(); }
void NiCollisionData::AddViewerStrings(NiViewerStringsArray*) { std::abort(); }
NiObject* NiCollisionData::MakeClone(CloningProcess&) { std::abort(); }
void NiCollisionData::Unk_24(NiUpdateData&) { std::abort(); }
void AppendViewerString(NiViewerStringsArray&, const char*) { std::abort(); }
char* NiViewerStrings_NiGetViewerString_Title(const char*) { std::abort(); }
'''


if __name__ == '__main__':
    run()
