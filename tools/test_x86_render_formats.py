"""Exercise generated Win32 DX9 probing, selection, and lifetime with a recording COM table."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_d3d9_interface import GETTER
from x86_render_formats import LOADER, RENDERER


def run():
    loader, renderer = source(LOADER), source(RENDERER)
    code = '\n'.join([
        r'''
#include <cassert>
#include <cstdlib>
#include "fnv_native_pointer_pool.inl"
#include "fnv_win32_render_formats.inl"

static int allocated, freed, tables, totalAllocated, discarded;
static void* live[32];
void* NiMemObject::operator new(size_t bytes) {
    assert(bytes == 0x18 || bytes == 0x48 || bytes == 0x144);
    void* p = malloc(bytes);
    memset(p, 0xfd, bytes);
    assert(allocated < 32);
    live[allocated++] = p;
    ++totalAllocated;
    return p;
}
void NiMemObject::operator delete(void* p, size_t bytes) {
    int i = 0;
    while (i < allocated && live[i] != p) ++i;
    assert(i != allocated);
    live[i] = live[--allocated];
    if (bytes == 0x48) ++discarded;
    else if (bytes == 0x144) assert(!allocated && !tables);
    else assert(bytes == 0x18);
    ++freed;
    free(p);
}
void* _NiMalloc_00aa1070(unsigned bytes) {
    assert(bytes == 37 * 4);
    ++tables;
    return malloc(bytes);
}
void _NiFree_00aa10f0(void* p) {
    assert(tables > 0 && p);
    for (int i = 0; i < 37; ++i) assert(!static_cast<void**>(p)[i]);
    --tables;
    free(p);
}
''',
        method(source(GETTER), 'unsigned int __cdecl MapIndexToValue(unsigned int uiIndex)\n{'),
        method(renderer, 'void NiDX9DeviceDesc_DisplayFormatInfo_GetDepthStencilBPPFromFormat(int key, int* outA, int* outB)\n{'),
        loader[loader.index('typedef int D3DFORMAT;'):loader.index('void* __cdecl Object_DispatchCommandFour(')],
        method(loader, 'struct D3DProbe\n{') + ';',
        method(loader, 'FnvDisplayFormat::FnvDisplayFormat('),
        method(loader, 'int FnvDisplayFormat::FindBestFullscreenFormat('),
        method(loader, 'FnvDeviceDesc::FnvDeviceDesc('),
        method(renderer, 'unsigned FnvDeviceDesc::NiDX9SystemDesc_GetNearestDepthStencilFormat('),
        r'''
static int calls, counts[2], samples[2], probes, matched;
static bool reject;
static int __stdcall caps(void*, unsigned a, int type, S00e7b590_Caps* out) {
    assert(a == 2 && type == 1);
    out->DeviceType = 1;
    return reject ? -1 : 0;
}
static unsigned __stdcall count(void*, unsigned a, int f) {
    assert(a == 2 && f == 22);
    return 3;
}
static int __stdcall mode(void*, unsigned a, int f, unsigned i, S00e7b590_Mode* m) {
    assert(a == 2 && f == 22 && i < 3);
    m->Format = i == 2 ? 23 : 22;
    return 0;
}
static int __stdcall type(void*, unsigned, int, int f, int b, int win) {
    assert(f == 22);
    ++calls;
    return win && b == 22 ? 0 : -1;
}
static int __stdcall format(void*, unsigned a, int t, int f, unsigned usage, int resource, int candidate) {
    assert(a == 2 && t == 1 && resource == 1 && (f == 22 || f == 23));
    if (usage == 1) {
        ++probes;
        return candidate == 20 || candidate == 21 ? 0 : -1;
    }
    assert(usage == 2);
    return candidate == 70 || candidate == 75 || candidate == 80 ? 0 : -1;
}
static int __stdcall match(void*, unsigned, int, int, int target, int depth) {
    ++matched;
    return target == 20 ? 0 : -1;
}
static int __stdcall sample(void*, unsigned, int, int f, int win, int s, unsigned* q) {
    assert(s >= 1 && s <= 16);
    if (f < 70) {
        ++counts[win];
        return -1;
    }
    ++samples[win];
    *q = s == 1 ? 0x123u + win : 0xeeu;
    return s == 1 || s == 16 ? 0 : -1;
}

int main() {
    using P = void(*)();
    P slots[15]{};
    slots[6] = P(count); slots[7] = P(mode); slots[9] = P(type);
    slots[10] = P(format); slots[11] = P(sample); slots[12] = P(match);
    slots[14] = P(caps);
    P* vt = slots;
    auto* api = reinterpret_cast<S00e7b590_D3D*>(&vt);
    OuterNode input{nullptr, 0, 22};
    OuterNode zero{&input, 0, 0};
    auto* head = &zero;
    auto* device = new FnvDeviceDesc(api, 2, 1, 22, &head);
    auto& items = device->items;
    assert(calls == 6 && probes == 36 && matched == 12 && discarded == 2);
    assert(counts[0] == 64 && counts[1] == 32);
    assert(samples[0] == 96 && samples[1] == 96);
    assert(items.m_kItemCount.m_uiCount == 2 && device->m_flag140);
    assert(items.m_pkTail->m_pkPrev == items.m_pkHead && !items.m_pkTail->m_pkNext);
    auto* first = items.m_pkHead->m_element;
    auto* last = items.m_pkTail->m_element;
    assert(first->key == 22 && first->windowedSupported && first->fullscreenSupported);
    assert(last->key == 23 && !last->windowedSupported && last->fullscreenSupported);
    auto& map = first->modes;
    NiDX9RenderTargetInfo* target = nullptr;
    assert(map.m_uiHashSize == 37 && map.m_kItemCount.m_uiCount == 1);
    assert(map.GetAt(_D3DFORMAT(20), target) && target);
    assert(target->m_akWindowed[0].m_ucQuality == 0x24 && target->m_akFullscreen[3].m_ucQuality == 0x23);
    assert(target->m_akWindowed[8].m_usMultiSampleMask == 0x8001 && !target->m_akFullscreen[2].m_usMultiSampleMask);
    assert(device->NiDX9SystemDesc_GetNearestDepthStencilFormat(22, 20, 32, 4) == 75);
    assert(device->NiDX9SystemDesc_GetNearestDepthStencilFormat(23, 20, 16, 0) == 80);
    assert(!device->NiDX9SystemDesc_GetNearestDepthStencilFormat(24, 20, 16, 0));
    assert(!first->FindBestFullscreenFormat(21, 24, 8));
    auto* more = ::new (NiMemObject::operator new(0x48)) NiDX9RenderTargetInfo{};
    map.SetAt(_D3DFORMAT(57), target);
    map.SetAt(_D3DFORMAT(57), more);
    assert(map.m_kItemCount.m_uiCount == 2 && map.m_ppkHashTable[20]->m_val == more);
    auto* sentinel = target;
    assert(!map.GetAt(_D3DFORMAT(94), sentinel) && sentinel == target);
    assert(map.GetAt(_D3DFORMAT(20), sentinel) && sentinel == target);
    assert(discarded == 2 && tables == 2);
    auto* tail = items.m_pkTail;
    delete device;
    assert(!tables && !allocated && freed == totalAllocated && discarded == 5);
    assert(static_cast<void*>(FormPointerPool().free) == tail);
    reject = true;
    FnvDeviceDesc empty(api, 2, 1, 22, &head);
    assert(!empty.m_flag140 && !empty.caps.DeviceType && !empty.items.m_pkHead);
}
'''])
    check('render_formats', code, headers=('include/NiTMapStorage.inl', 'include/NiTMapIteration.inl'))


if __name__ == '__main__':
    run()
