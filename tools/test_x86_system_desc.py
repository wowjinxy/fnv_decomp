"""Exercise generated Win32 descriptor creation, both borrowers and sparse cleanup."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_system_desc import GETTER, LOADER, RENDERER, TES


def run():
    loader, renderer, tes = source(LOADER), source(RENDERER), source(TES)
    code = '\n'.join([
        r'''
#include <cassert>
#include <cstdlib>
#include "fnv_win32_system_desc.inl"
#include "fnv_native_pointer_pool.inl"
#include "fnv_win32_adapter_formats.inl"
#include "fnv_win32_render_formats.inl"
#include "fnv_win32_d3d9_loader.inl"
static int live, raw, created, released;
void* NiMemObject::operator new(size_t bytes) {
    ++live;
    return malloc(bytes);
}
void NiMemObject::operator delete(void* p, size_t bytes) {
    assert(live && p);
    --live;
    free(p);
}
void* _NiMalloc_00aa1070(unsigned bytes) {
    ++raw;
    return malloc(bytes);
}
void _NiFree_00aa10f0(void* p) {
    if (p) --raw;
    free(p);
}
namespace fnv_00e7acb0::texture_format_entry {
''',
        method(loader, 'int __cdecl NiDX9SystemDesc_GetBPPFromFormat(int aiFormat)\n{'),
        '}',
        method(source(GETTER), 'unsigned int __cdecl MapIndexToValue(unsigned int uiIndex)\n{'),
        loader[loader.index('typedef int D3DFORMAT;'):loader.index('// Queries device caps, builds items')],
        method(loader, 'struct D3DProbe\n{') + ';',
        method(loader, 'FnvDisplayFormat::FnvDisplayFormat('),
        method(loader, 'FnvDeviceDesc::FnvDeviceDesc('),
        loader[loader.index('struct DisplayMode\n{'):loader.index('struct S00e60650\n{')],
        method(renderer, 'struct FUN_00e69a60_obj20 {') + ';',
        method(renderer, 'void* __cdecl NiDX9SystemDesc_Get()\n{'),
        method(renderer, 'class E6EC20Device {') + ';',
        method(renderer, 'void ShutdownE6EC20()\n{'),
        'static FnvSystemDesc* rendererSystem;',
        method(tes, 'void* __cdecl TESRenderer_GetSystemDesc()\n{'),
        method(tes, 'FnvAdapterDesc* __cdecl TESRenderer_GetAdapter('),
        r'''
using Slot = void(*)();
static Slot table[15];
static Slot* api = table;
static IDirect3D9* __stdcall make(unsigned sdk) {
    assert(sdk == 32);
    if (!created++) return nullptr;
    return reinterpret_cast<IDirect3D9*>(&api);
}
static unsigned __stdcall release(void*) {
    assert(FnvD3D9::system);
    return ++released;
}
static unsigned __stdcall adapterCount(void*) { return 2; }
static int __stdcall desc(void*, unsigned a, unsigned flags, void* dst) {
    assert(a < 2 && !flags);
    memset(dst, a + 1, 0x44c);
    return 0;
}
static unsigned __stdcall count(void*, unsigned a, unsigned f) {
    assert(f == 22);
    return a ? 0 : 35;
}
static int __stdcall mode(void*, unsigned a, unsigned f, unsigned i, DisplayMode* d) {
    assert(!a && i < 35);
    *d = {800 + (i < 33 ? i : 0), 600, i == 33 ? 75u : 60u, int(f)};
    return 0;
}
static int __stdcall current(void*, unsigned, CurrentMode* m) {
    m->unk0C = 22;
    return 0;
}
static int __stdcall type(void*, unsigned, int, int, int, int) { return 0; }
static int __stdcall format(void*, unsigned, int, int, unsigned, int, int) { return -1; }
static int __stdcall caps(void*, unsigned a, int t, S00e7b590_Caps* c) {
    c->DeviceType = t;
    return t == 1 ? 0 : -1;
}
int main() {
    table[2] = Slot(release); table[4] = Slot(adapterCount);
    table[5] = Slot(desc); table[6] = Slot(count); table[7] = Slot(mode);
    table[8] = Slot(current); table[9] = Slot(type);
    table[10] = Slot(format); table[14] = Slot(caps);
    FnvD3D9::create = make;
    AddKeyToList(22);
    assert(!TESRenderer_GetSystemDesc() && !rendererSystem && !FnvD3D9::system && !released);
    auto* adapter = TESRenderer_GetAdapter(0);
    auto* owner = FnvD3D9::system;
    assert(owner && rendererSystem == owner && NiDX9SystemDesc_Get() == owner);
    assert(created == 2 && released == 1 && owner->adapterCount == 2);
    assert(adapter && adapter == owner->GetAt(0) && adapter->identifier[0x44b] == 1);
    assert(!TESRenderer_GetAdapter(2) && !TESRenderer_GetAdapter(~0u));
    assert(adapter->ModeCount() == 33 && adapter->modes.m_usMaxSize == 48);
    auto* first = adapter->GetMode(0);
    assert(first->bitsPerPixel == 32 && first->Format == 22 && first->Width == 800);
    auto& rates = first->rates;
    assert(rates.m_kItemCount.m_uiCount == 3 && rates.m_pkHead->m_element == 60);
    assert(rates.m_pkTail->m_element == 60 && rates.m_pkTail->m_pkPrev->m_element == 75);
    assert(adapter->GetMode(32)->Width == 832 && !adapter->modes.m_pBase[33]);
    assert(adapter->GetDevice(1) == adapter->hardware && !adapter->GetDevice(2));
    assert(adapter->CanRenderWindowed(1) && !adapter->CanRenderWindowed(2));
    assert(adapter->GetDeviceCaps(1) == &adapter->hardware->caps);
    assert(TESRenderer_GetAdapter(1)->GetDevice(1) && !TESRenderer_GetAdapter(1)->CanRenderWindowed(1));
    owner->adapterCount = 1;
    assert(!TESRenderer_GetAdapter(1));
    owner->adapterCount = 3;
    assert(!TESRenderer_GetAdapter(2));
    // Move the first mode and adapter into holes after the effective counts.
    adapter->modes.SetAt(34, first);
    adapter->modes.SetAt(0, nullptr);
    owner->adapters.SetAt(0, nullptr);
    delete adapter;
    owner->adapterCount = 0;
    ShutdownE6EC20();
    assert(!FnvD3D9::system && !live && !raw && !g_adapterFormats.m_pkHead);
    assert(released == 1 && !FnvD3D9::create);
}
'''])
    check('system_desc', code, headers=('include/NiTMapStorage.inl', 'include/NiTMapIteration.inl'))


if __name__ == '__main__':
    run()
