"""Exercise the two shader factory slots with recording Win32 vtables."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_shader_factory import BASE, FACTORY, REPORT, RELEASE, SHUTDOWN


def run():
    base, factory = source(BASE), source(FACTORY)
    storage = [line for text in (base, factory) for line in text.splitlines() if line.startswith(
        ('NiShaderFactory* NiShaderFactory::ms_pShaderFactory =', 'NiD3DShaderFactory* FnvShaderFactory::d3d =',
         'const char kFailedShaderFactoryMessage[] ='))]
    assert len(storage) == 3
    check('shader_factory_slots', '\n'.join([
        SETUP, *storage,
        method(base, 'NiShaderFactory* __cdecl NiShaderFactory::GetInstance()'),
        method(factory, 'void* __cdecl NiD3DShaderFactory_GetD3DShaderFactory()'),
        method(factory, 'void NiD3DShaderFactory::_SDMInit()'),
        method(source(REPORT), 'int __cdecl NiShaderFactory_ReportError('),
        method(source(RELEASE), 'void NiShaderFactory_ReleaseAllShaders()'),
        method(source(SHUTDOWN), 'void NiD3DShaderFactory__SDMShutdown()'),
        TEST,
    ]), headers=('include/NiShaderFactory.h', 'include/NiD3DShaderFactory.h'))


SETUP = r'''
#include <cassert>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include "fnv_win32_shader_factory.h"
#include "fnv_win32_shader_slot.h"
#include "NiD3DShaderFactory.h"
#include "fnv_win32_renderer_diagnostics.h"

alignas(16) static unsigned char storage[0x100], replacement[0x100];
static unsigned allocations, creations, deletions, releases, reports;
static bool fail;

void* NiMemObject::operator new(size_t n) {
    assert(n == sizeof(storage));
    ++allocations;
    return fail ? nullptr : storage;
}

static void __fastcall release(NiShaderFactory* self, void*) {
    assert(self == NiShaderFactory::GetInstance());
    ++releases;
}
static void* __fastcall destroy(NiD3DShaderFactory* self, void*, unsigned flags) {
    assert(self == FnvShaderFactory::d3d && flags == 1);
    ++deletions;
    if (self == ShaderFactorySlot::Get())
        ShaderFactorySlot::Get() = nullptr;
    return self;
}
NiShaderFactory* NiD3DShaderFactory::Create() {
    assert(this == reinterpret_cast<NiD3DShaderFactory*>(storage));
    static void* slots[9];
    slots[0] = reinterpret_cast<void*>(destroy);
    slots[8] = reinterpret_cast<void*>(release);
    *reinterpret_cast<void***>(this) = slots;
    m_pfnErrorCallback = nullptr;
    ++creations;
    return this;
}
static unsigned __cdecl record(const char* message, unsigned error, bool recoverable) {
    assert(error == 1);
    assert(recoverable == (reports == 1));
    const char* expected[] = {"Invalid shader buffer\n", "a.vso in fx", "Error 0x8007000e"};
    assert(reports < 3 && !strcmp(message, expected[reports]));
    return ++reports;
}
'''

TEST = r'''
int main() {
    assert(!NiShaderFactory::GetInstance() && !NiD3DShaderFactory_GetD3DShaderFactory());
    assert(!NiShaderFactory_ReportError(1, 0, nullptr));
    NiShaderFactory_ReleaseAllShaders();
    NiD3DShaderFactory__SDMShutdown();
    auto* other = reinterpret_cast<NiShaderFactory*>(replacement);
    ShaderFactorySlot::Get() = other;
    fail = true;
    NiD3DShaderFactory::_SDMInit();
    assert(allocations == 1 && !creations && !NiShaderFactory::GetInstance());
    fail = false;
    NiD3DShaderFactory::_SDMInit();
    NiD3DShaderFactory::_SDMInit();
    assert(allocations == 2 && creations == 1);
    auto* current = NiShaderFactory::GetInstance();
    assert(current && current == NiD3DShaderFactory_GetD3DShaderFactory());
    assert(!NiShaderFactory_ReportError(1, 0, "silent %s", "test"));
    current->m_pfnErrorCallback = record;
    assert(NiShaderFactory_ReportError(1, 0, "Invalid shader buffer\n") == 1);
    assert(NiShaderFactory_ReportError(1, 1, "%s in %s", "a.vso", "fx") == 2);
    assert(NiShaderFactory_ReportError(1, 0, "Error 0x%08x", 0x8007000eU) == 3);
    NiShaderFactory_ReleaseAllShaders();
    assert(releases == 1);
    ShaderFactorySlot::Get() = other;
    NiD3DShaderFactory::_SDMInit();
    assert(NiShaderFactory::GetInstance() == other && allocations == 2);
    NiD3DShaderFactory__SDMShutdown();
    NiD3DShaderFactory__SDMShutdown();
    assert(!FnvShaderFactory::d3d && NiShaderFactory::GetInstance() == other && deletions == 1);
    NiD3DShaderFactory::_SDMInit();
    NiD3DShaderFactory__SDMShutdown();
    assert(!FnvShaderFactory::d3d && !NiShaderFactory::GetInstance() && deletions == 2);
}
'''


if __name__ == '__main__':
    run()
