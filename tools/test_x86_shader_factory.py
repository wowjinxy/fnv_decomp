"""Exercise the compiled Win32 D3D factory with recording shaders and libraries."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from test_x86_shader_constants import SETUP as CONSTANTS, constant_methods
from x86_shader_factory import BASE, DX, FACTORY, REPORT, RELEASE, SHUTDOWN


def run():
    base, factory = source(BASE), source(FACTORY)
    shader = source('src/gamebryo2.2/corelibs/nimain/nitstringmap.inl')
    maps = source('src/gamebryo2.2/corelibs/nimain/nitmapbase.inl')
    shader_unit = source('src/gamebryo2.2/corelibs/nimain/nishader.h')
    assert '#include "fnv_win32_d3d_factory.inl"' in factory
    code = '\n'.join([
        '#include "fnv_x64.h"', CONSTANTS[:CONSTANTS.index('static int raw,')], SETUP,
        *constant_methods(base),
        '#include "fnv_win32_shader_factory_base.inl"',
        'NiShaderFactory* NiShaderFactory::ms_pShaderFactory = nullptr;',
        method(base, 'NiShaderFactory* __cdecl NiShaderFactory::GetInstance()'),
        method(base, 'NiShaderFactory::~NiShaderFactory() throw()'),
        method(source(REPORT), 'int __cdecl NiShaderFactory_ReportError('),
        method(source(RELEASE), 'void NiShaderFactory_ReleaseAllShaders()'),
        method(source(SHUTDOWN), 'void NiD3DShaderFactory__SDMShutdown()'),
        factory[factory.index('class NiShaderLibrary;'):factory.index('#include "NiProperty.h"')],
        factory[factory.index('NiD3DShaderFactory* FnvShaderFactory::d3d ='):
                factory.index('class ShaderMaterialCache;')],
        factory[factory.index('void NiD3DShaderFactory::_SDMInit()'):factory.index('struct ShaderRGB')],
        method(shader, 'template <>'),
        method(maps, 'template<>\n// @fnv 0x00a53c30'),
        method(maps, 'template<>\n// @fnv 0x00e91fd0'),
        method(source('src/gamebryo2.2/corelibs/nisystem/console/nisystem.cpp'), 'int NiStricmp('),
        method(shader_unit, '__forceinline bool NiShader::IsKindOfType('),
        method(shader_unit, 'NiShader* NiShader::DynamicCast(const NiRTTI*'),
        method(source(DX + 'nid3dshaderinterface.cpp'), 'void NiD3DShaderInterface::SetShaderObject('),
        '#include "fnv_win32_registered_shaders.inl"',
        '#include "fnv_win32_d3d_factory.inl"',
        'NiD3DPass* DAT_0126f74c;',
        '#include "fnv_win32_shader_cleanup.inl"',
        TEST,
    ])
    headers = ('NiFixedString', 'NiShaderFactory', 'NiD3DShaderFactory', 'NiD3DShaderProgramFactory',
               'NiShader', 'NiD3DShaderInterface', 'NiD3DShader', 'BSCoreMessage',
               'NiAlphaProperty', 'NiProperty', 'NiObjectNET', 'NiAVObject')
    check('shader_factory_slots', code, headers=tuple('include/' + f + '.h' for f in headers) +
          ('include/NiTMapStorage.inl', 'include/NiTMapIteration.inl'))


SETUP = r'''
#include <cctype>
#include <cstdarg>
#include <cstdio>
#include "fnv_win32_shader_factory.h"
#include "fnv_win32_shader_slot.h"
#include "fnv_win32_sync.h"
#include "NiD3DShaderFactory.h"
#include "NiD3DShaderProgramFactory.h"
#include "fnv_win32_renderer_diagnostics.h"
#include "fnv_native_pointer_pool.inl"
#include "fnv_native_nirtti.inl"
#include "fnv_win32_shader_rtti.inl"
#include "NiPointer.h"
#include "NiTStringPointerMap.h"
#include "BSCoreMessage.h"

static int raw, maps;
void* _NiMalloc_00aa1070(unsigned n) { ++raw; return std::malloc(n); }
void _NiFree_00aa10f0(void* p) { if (p) --raw; std::free(p); }
void NiFixedString::operator delete(void* p) { std::free(p); }
MemoryManager g_memoryManager{};
MemoryManager::ThreadScrapHeapMap::~ThreadScrapHeapMap() = default;
MemoryManager::~MemoryManager() = default;
MemoryManager& MemoryManager::Instance() { return g_memoryManager; }
void* MemoryManager::Allocate(unsigned n) { assert(n == 20); ++maps; return std::malloc(n); }
void MemoryManager::Deallocate(void* p) { --maps; std::free(p); }

alignas(16) static unsigned char storage[0x100];
static unsigned allocations, deletions, reports;
static bool fail;
void* NiMemObject::operator new(size_t n) {
    assert(n == sizeof(storage));
    ++allocations;
    memset(storage, 0xa5, n);
    return fail ? nullptr : storage;
}
void NiMemObject::operator delete(void* p, size_t n) {
    assert(p == storage && n == sizeof(storage));
    assert(maps == (ShaderFactorySlot::Get() ? 2 : 0));
    assert(FnvShaderFactory::d3d == p);
    ++deletions;
}

int __cdecl NiSprintf(char* out, unsigned n, const char* format, ...) {
    va_list args;
    va_start(args, format);
    int result = vsprintf_s(out, n, format, args);
    va_end(args);
    return result;
}
BSCoreMessage* g_coreMessage = nullptr;
NiD3DShaderProgramFactory* NiD3DShaderProgramFactory_GetInstance() { return nullptr; }
const char* NiD3DShaderProgramFactory::GetFirstName(void*&) { std::abort(); }
const char* NiD3DShaderProgramFactory::GetNextName(void*&) { std::abort(); }
void NiD3DShaderProgramFactory::AddProgramDirectory(const char*) { std::abort(); }
void NiD3DShaderProgramFactory::RemoveProgramDirectory(const char*) { std::abort(); }
void NiD3DShaderProgramFactory::RemoveAllProgramDirectories() { std::abort(); }

struct ShaderPassRenderer { void** m_ppVirtualMethodTable; };
struct GraphicsRenderer {
    unsigned char prefix[0x288];
    ShaderPassRenderer* m_pCurrentRenderState;
    unsigned char gap[0x8b8 - 0x28c];
    Direct3DDeviceInterface* m_pD3DDevice;
    unsigned char tail[0x90c - 0x8bc];
    NiTPointerList<NiD3DShaderInterface*> registered;
};
static_assert(offsetof(GraphicsRenderer, registered) == 0x90c);
'''

TEST = r'''
static NiD3DShaderFactory* factory;
static GraphicsRenderer renderer{};
static const NiRTTI* type;
static unsigned restores, purges;
static NiD3DShader* retiring;
static unsigned deviceReleases, groupReleases;
static unsigned __stdcall releaseDevice(void*) {
    assert(!retiring->m_pkD3DRenderer && retiring->m_bInitialized);
    assert(renderer.registered.m_kItemCount.m_uiCount == 3);
    assert(!factory->FindShader("retire", 17) && !factory->FindShader("retire", ~0u));
    ++deviceReleases;
    return 0;
}
void D3DRenderStateGroup::ReleaseRenderStateGroup(D3DRenderStateGroup* group) {
    if (!group)
        return;
    assert(retiring->m_pkRenderStateGroup == group && !retiring->m_bInitialized);
    assert(!retiring->m_pkD3DDevice && retiring->m_uiCurrentPass == 3 && DAT_0126f74c);
    assert(renderer.registered.m_kItemCount.m_uiCount == 2 && deviceReleases == 1);
    ++groupReleases;
}
static const NiRTTI* __fastcall getType(NiShader*, void*) { return type; }
static bool __fastcall isDefault(NiD3DShaderInterface* s, void*) { return s->m_bIsBestImplementation; }
static bool __fastcall ready(NiShader* s, void*) { return s->m_bInitialized; }
static void __fastcall restore(NiD3DShaderInterface* s, void*) {
    assert(s->m_pkD3DRenderer == &renderer && !renderer.registered.m_pkHead);
    ++restores;
}
static void __fastcall unload(NiD3DShaderInterface* s, void*) {
    assert(s->m_pkD3DRenderer == &renderer && renderer.registered.m_pkHead->m_element == s);
    ++purges;
}

struct Library : NiShaderLibrary {
    unsigned deleted{}, countAtDelete{}, released{}, byName{}, notifications{}, creates{};
    NiShader* result = nullptr;
    explicit Library(const char* key) { m_pcName = key; }
    void DeleteThis() override {
        assert(!m_uiRefCount);
        ++deleted;
        countAtDelete = static_cast<ShaderLibraryMapBase*>(factory->m_pkLibraryMap)->m_kItemCount.m_uiCount;
    }
    NiShader* CreateShader(GraphicsRenderer* r, const char* name, unsigned id) override {
        assert(r == &renderer && name && id == 11);
        ++creates;
        return result;
    }
    bool ReleaseShader(NiShader* shader) override { ++released; return shader == result; }
    bool ReleaseShaderByName(const char* name, unsigned id) override {
        assert(!strcmp(name, "test") && id == 11);
        ++byName;
        return true;
    }
    virtual void slot5() { std::abort(); }
    virtual void slot6() { std::abort(); }
    virtual void notify(GraphicsRenderer* r) {
        assert(r == factory->m_pkRenderer);
        ++notifications;
    }
};

static unsigned __cdecl record(const char* message, unsigned error, bool recoverable) {
    const char* expected[] = {"Invalid shader buffer\n", "a.vso in fx", "Error 0x8007000e",
        "Attempting to RetrieveShader w/out a valid name!\n",
        "Failed to find shader missing, Implementation 11\n"};
    assert(error == 1 && recoverable == (reports == 1));
    assert(reports < 5 && !strcmp(message, expected[reports]));
    return ++reports;
}

struct Race final : NiD3DShaderFactory {
    NiShader* result;
    unsigned calls = 0;
    NiShaderLibrary* GetFirstLibrary() override {
        assert(calls == 1);
        ++calls;
        return nullptr;
    }
    NiShader* FindShader(const char*, unsigned) override {
        return ++calls == 3 ? result : nullptr;
    }
};

static void exercise() {
    assert(NiShaderFactory::GetInstance() == factory && maps == 2);
    assert(factory->m_kGlobalConstantMap.m_uiHashSize == 37 && !factory->m_pkRenderer);
    assert(reinterpret_cast<uintptr_t>(factory->m_kLibraryIter) == 0xa5a5a5a5u);
    assert(!factory->GetFirstLibrary() && !factory->m_kLibraryIter);
    assert(factory->CreatePixelShaderVersion(3, 1) == 0xffff0301);
    assert(factory->CreateVertexShaderVersion(2, 0x403) == 0xfffe0603);
    assert(factory->GetMinorVertexShaderVersion(0xfffe0201) == 1);
    assert(factory->GetMajorPixelShaderVersion(0xffff0301) == 3);
    assert(!strcmp(factory->GetRendererString(), "DX9"));
    void* cursor = factory;
    assert(!factory->GetFirstProgramDirectory(cursor) && cursor == factory);
    assert(!factory->GetNextProgramDirectory(cursor) && cursor == factory);
    factory->m_pfnErrorCallback = record;
    assert(NiShaderFactory_ReportError(1, 0, "Invalid shader buffer\n") == 1);
    assert(NiShaderFactory_ReportError(1, 1, "%s in %s", "a.vso", "fx") == 2);
    assert(NiShaderFactory_ReportError(1, 0, "Error 0x%08x", 0x8007000eU) == 3);
    assert(!factory->RetrieveShader("test", 11, true) && reports == 3);

    Library a("a"), b("as"), owned("later");
    factory->InsertLibrary(&a);
    factory->InsertLibrary(&b);
    assert(factory->GetFirstLibrary() == &b && factory->GetNextLibrary() == &a);
    assert(!factory->GetNextLibrary() && a.m_uiRefCount == 1 && b.m_uiRefCount == 1);
    b.IncRefCount();
    factory->RemoveLibrary("as");
    assert(factory->FindLibrary("as") == &b && b.m_uiRefCount == 2);
    b.DecRefCount();
    factory->RemoveLibrary("as");
    assert(!factory->FindLibrary("as") && b.deleted == 1 && b.countAtDelete == 1);
    factory->SetRenderer(&renderer);
    factory->SetRenderer(&renderer);
    assert(a.notifications == 1 && !b.notifications);
    assert(!factory->RetrieveShader("", 11, false) && reports == 4);
    assert(!factory->RetrieveShader("missing", 11, false) && reports == 4);
    assert(!factory->RetrieveShader("missing", 11, true) && reports == 5);

    alignas(16) unsigned char memory[sizeof(NiD3DShaderInterface)]{};
    auto* s = reinterpret_cast<NiD3DShaderInterface*>(memory);
    void* slots[58]{};
    slots[2] = reinterpret_cast<void*>(getType);
    slots[18] = reinterpret_cast<void*>(ready);
    slots[51] = reinterpret_cast<void*>(unload);
    slots[52] = reinterpret_cast<void*>(restore);
    slots[57] = reinterpret_cast<void*>(isDefault);
    *reinterpret_cast<void***>(s) = slots;
    char name[] = "test";
    s->m_kName.m_kHandle = name;
    s->m_uiImplementation = 11;
    s->m_bIsBestImplementation = true;
    type = &FnvShaderTypes::shader;
    assert(!factory->IsDefaultImplementation(s) && !factory->IsDefaultImplementation(nullptr));
    type = &FnvShaderTypes::interfaceType;
    assert(factory->IsDefaultImplementation(s));
    type = &FnvShaderTypes::d3d;
    assert(factory->IsDefaultImplementation(s));
    s->m_bIsBestImplementation = false;
    assert(!factory->IsDefaultImplementation(s));

    a.result = s;
    assert(factory->RetrieveShader(name, 11, true) == s && a.creates == 3);
    assert(factory->RetrieveShader(name, 11, true) == s && a.creates == 3);
    assert(s->m_pkD3DRenderer == &renderer && renderer.registered.m_kItemCount.m_uiCount == 1);
    factory->PurgeAllShaderRendererData();
    assert(!s->m_pkD3DRenderer && !renderer.registered.m_pkTail && purges == 1);
    s->m_bInitialized = true;
    factory->RestoreAllShaderRendererData();
    assert(!s->m_pkD3DRenderer && !restores);
    s->m_bInitialized = false;
    factory->RestoreAllShaderRendererData();
    assert(restores == 1);
    factory->PurgeAllShaderRendererData();
    assert(purges == 2 && !renderer.registered.m_kItemCount.m_uiCount);
    assert(factory->ReleaseShaderByName(name, 11) && factory->ReleaseShaderFromLibrary(s));
    factory->RemoveShader(name, 11);
    assert(!factory->ReleaseShaderFromLibrary(s) && !factory->FindShader(name, 11));
    factory->InsertShader(s, ~0u);
    assert(!factory->ReleaseShaderByName(name, 10) && a.byName == 1);
    assert(factory->ReleaseShaderByName(name, 11) && factory->ReleaseShaderFromLibrary(s));
    assert(a.byName == 2 && a.released == 2 && !s->m_uiRefCount);
    NiShaderFactory_ReleaseAllShaders();
    assert(!factory->FindShader(name, ~0u));
    factory->SetRenderer(nullptr);
    assert(a.notifications == 2);
    factory->RemoveAllLibraries();
    assert(a.deleted == 1 && a.countAtDelete == 1);
    factory->InsertLibrary(&owned);
    factory->RemoveLibrary("later");
    assert(owned.deleted == 1 && owned.countAtDelete == 0);

    Race race;
    race.m_pkRenderer = &renderer;
    race.result = s;
    assert(race.RetrieveShader(name, 11, false) == s && race.calls == 3);
    assert(!s->m_pkD3DRenderer && !renderer.registered.m_pkHead);
}

static void cleanup() {
    // As in exercise(), use recording shader objects with the real field
    // layout. No rendering slots should be called by an individual detach.
    alignas(16) unsigned char first[sizeof(NiD3DShader)]{}, next[sizeof(NiD3DShader)]{};
    retiring = reinterpret_cast<NiD3DShader*>(first);
    auto* other = reinterpret_cast<NiD3DShader*>(next);
    auto& list = renderer.registered;
    auto& s = *retiring;
    s.m_kName.m_kHandle = NiGlobalStringTable::AddString("retire");
    other->m_kName.m_kHandle = s.m_kName.m_kHandle;
    s.m_uiImplementation = 17;
    s.m_bIsBestImplementation = true;
    s.m_bInitialized = true;
    s.m_uiCurrentPass = 3;
    s.m_pkRenderStateGroup = reinterpret_cast<D3DRenderStateGroup*>(next);
    DAT_0126f74c = reinterpret_cast<NiD3DPass*>(next);
    factory->InsertShader(&s, 17);
    factory->InsertShader(&s, ~0u);
    void* table[3] = {nullptr, nullptr, reinterpret_cast<void*>(releaseDevice)};
    ShaderPassRenderer device{table};
    s.m_pkD3DDevice = reinterpret_cast<Direct3DDeviceInterface*>(&device);
    s.m_pkD3DRenderer = &renderer;
    FnvRendererShaders::Register(&renderer, &s);
    FnvRendererShaders::Register(&renderer, &s);
    FnvRendererShaders::Register(&renderer, other);
    auto* firstNode = list.m_pkHead;
    auto* tail = list.m_pkTail;
    ReleaseShaderBindings(s);
    assert(list.m_pkHead == firstNode && firstNode->m_pkNext == tail && tail->m_pkPrev == firstNode);
    assert(tail->m_element == &s && !s.m_uiCurrentPass && !DAT_0126f74c);
    assert(!s.m_pkD3DRenderer && groupReleases == 1 && purges == 2);
    s.m_pkRenderStateGroup = nullptr;
    FnvRendererShaders::Detach(&renderer, &s);
    assert(list.m_pkTail == firstNode && !firstNode->m_pkNext);
    FnvRendererShaders::Detach(&renderer, other);
    assert(!list.m_pkHead && !list.m_pkTail && !list.m_kItemCount.m_uiCount);

    // An unregistered shader can be bound and have a stale name.
    s.m_pkD3DRenderer = &renderer;
    factory->InsertShader(other, 17);
    factory->InsertShader(other, ~0u);
    ReleaseShaderBindings(s);
    assert(!s.m_pkD3DRenderer && factory->FindShader("retire", 17) == other);
    assert(factory->FindShader("retire", ~0u) == other);
    factory->RemoveAllShaders();
    factory->InsertShader(&s, 17);
    factory->InsertShader(&s, ~0u);
    s.m_bIsBestImplementation = false;
    ReleaseShaderBindings(s);
    assert(!factory->FindShader("retire", 17) && factory->FindShader("retire", ~0u) == &s);
    factory->RemoveAllShaders();
    NiGlobalStringTable::DecRefCount(s.m_kName.m_kHandle);
    s.m_kName.m_kHandle = NiGlobalStringTable::AddString("");
    factory->InsertShader(&s, 17);
    ReleaseShaderBindings(s);
    assert(factory->FindShader("", 17) == &s);
    factory->RemoveAllShaders();
    NiGlobalStringTable::DecRefCount(s.m_kName.m_kHandle);
    s.m_kName.m_kHandle = nullptr;
    ReleaseShaderBindings(s);
    assert(groupReleases == 1 && deviceReleases == 1 && purges == 2);
    retiring = nullptr;
}

int main() {
    std::memset(&renderer.registered, 0xa5, sizeof(renderer.registered));
    renderer.tail[sizeof(renderer.tail) - 1] = 0x7d;
    FnvRendererShaders::Initialize(&renderer);
    assert(!renderer.registered.m_pkHead && !renderer.registered.m_pkTail);
    assert(!renderer.registered.m_kItemCount.m_uiCount);
    assert(renderer.tail[sizeof(renderer.tail) - 1] == 0x7d);
    NiGlobalStringTable__SDMInit();
    assert(!NiShaderFactory::GetInstance() && !NiD3DShaderFactory_GetD3DShaderFactory());
    assert(!NiShaderFactory_ReportError(1, 0, nullptr));
    NiShaderFactory_ReleaseAllShaders();
    NiD3DShaderFactory__SDMShutdown();
    fail = true;
    NiD3DShaderFactory::_SDMInit();
    assert(allocations == 1 && !maps && !NiShaderFactory::GetInstance());
    fail = false;
    NiD3DShaderFactory::_SDMInit();
    NiD3DShaderFactory::_SDMInit();
    factory = FnvShaderFactory::d3d;
    assert(factory && factory == NiD3DShaderFactory_GetD3DShaderFactory() && allocations == 2);
    exercise();
    cleanup();
    NiD3DShaderFactory__SDMShutdown();
    NiD3DShaderFactory__SDMShutdown();
    assert(!FnvShaderFactory::d3d && !NiShaderFactory::GetInstance() && deletions == 1);
    NiD3DShaderFactory::_SDMInit();
    {
        // A replacement base slot must not be overwritten by repeated SDM
        // init or cleared by the old D3D factory's deleting destructor.
        NiD3DShaderFactory replacement;
        ShaderFactorySlot::Get() = &replacement;
        NiD3DShaderFactory::_SDMInit();
        assert(NiShaderFactory::GetInstance() == &replacement && allocations == 3);
        NiD3DShaderFactory__SDMShutdown();
        assert(!FnvShaderFactory::d3d && NiShaderFactory::GetInstance() == &replacement);
    }
    assert(!NiShaderFactory::GetInstance() && deletions == 2 && !NiRefObject::ms_lObjectCount);
    NiGlobalStringTable__SDMShutdown();
    assert(!raw && !maps);
}
'''


if __name__ == '__main__':
    run()
