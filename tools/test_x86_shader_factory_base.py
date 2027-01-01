"""Win32 AA0390/AA05A0 with the real fixed-string map, callbacks and base table."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from test_x86_shader_constants import SETUP, constant_methods
from x86_shader_factory import BASE


def run():
    factory = source(BASE)
    check('shader_factory_base', '\n'.join([
        SETUP, '#include "fnv_win32_shader_slot.h"', *constant_methods(factory),
        '#include "fnv_win32_shader_factory_base.inl"',
        'NiShaderFactory* NiShaderFactory::ms_pShaderFactory = nullptr;',
        method(factory, 'NiShaderFactory* __cdecl NiShaderFactory::GetInstance()'),
        method(factory, 'NiShaderFactory::~NiShaderFactory() throw()'),
        TEST,
    ]), headers=('include/NiFixedString.h', 'include/NiShaderFactory.h'))


TEST = r'''
#include <type_traits>
#include <new>
static_assert(std::is_abstract_v<NiShaderFactory>);
static unsigned calls;
// Only the platform boundary is simulated. Calling any pure platform slot
// from the base's initialization or cleanup is a failure.
struct Probe final : NiShaderFactory {
    unsigned GetMinorPixelShaderVersion(unsigned) override { std::abort(); }
    unsigned GetMajorPixelShaderVersion(unsigned) override { std::abort(); }
    unsigned CreatePixelShaderVersion(unsigned, unsigned) override { std::abort(); }
    unsigned GetMinorVertexShaderVersion(unsigned) override { std::abort(); }
    unsigned GetMajorVertexShaderVersion(unsigned) override { std::abort(); }
    unsigned CreateVertexShaderVersion(unsigned, unsigned) override { std::abort(); }
    const char* GetRendererString() override { std::abort(); }
    const char* GetFirstProgramDirectory(void*&) override { std::abort(); }
    const char* GetNextProgramDirectory(void*&) override { std::abort(); }
    void AddProgramDirectory(const char*) override { std::abort(); }
    void RemoveProgramDirectory(const char*) override { std::abort(); }
    void RemoveAllProgramDirectories() override { std::abort(); }
    void RemoveAllShaders() override { calls = calls * 10 + 8; }
    void RemoveAllLibraries() override { calls = calls * 10 + 3; }
};

__declspec(noinline) void defaults(NiShaderFactory* f) {
    assert(!f->RetrieveShader("a", ~0u, true) && !f->FindShader("b", 1));
    assert(!f->ReleaseShaderFromLibrary(nullptr) && !f->ReleaseShaderByName("x", 2));
    f->InsertShader(nullptr, 3);
    f->RemoveShader("a", 0);
    assert(!f->IsDefaultImplementation(nullptr));
    f->InsertLibrary(nullptr);
    assert(!f->FindLibrary("a"));
    f->RemoveLibrary("b");
    assert(!f->GetFirstLibrary() && !f->GetNextLibrary());
}

int main() {
    NiGlobalStringTable__SDMInit();
    alignas(Probe) unsigned char buf[sizeof(Probe)];
    std::memset(buf, 0xa5, sizeof(buf));
    Probe* f = ::new (buf) Probe;
    assert(!f->m_uiRefCount && NiRefObject::ms_lObjectCount == 1);
    assert(!f->m_pfnClassCreate && !f->m_pfnRunParser && !f->m_pfnErrorCallback);
    auto& map = f->m_kGlobalConstantMap;
    assert(map.m_uiHashSize == 37 && !map.GetFirstPos() && rawBytes == 148);
    defaults(f);
    ShaderFactorySlot::Get() = f;
    {
        Probe other;
        assert(NiShaderFactory::GetInstance() == f);
    }
    assert(calls == 83 && ShaderFactorySlot::Get() == f && raw == 1);
    {
        NiFixedString key("material");
        unsigned bytes = 42;
        assert(NiShaderFactory_RegisterGlobalShaderConstant(key, 1, 4, &bytes));
        NiGlobalConstantEntry* entry = nullptr;
        assert(map.GetAt(key, entry) && entry && objects == 1 && nodes == 1);
        lastPayload = entry->m_pvDataSource;
        f->~Probe();
        assert(!ShaderFactorySlot::Get() && calls == 83 && released);
        // The interned key remains live until the external pins are released.
        assert(!objects && !nodes && raw == 1 && !NiRefObject::ms_lObjectCount);
    }
    for (int i = 0; i < wrappers; ++i) {
        pins[i]->~NiFixedString();
        std::free(pins[i]);
    }
    NiGlobalStringTable__SDMShutdown();
    assert(!raw);
}
'''


if __name__ == '__main__':
    run()
