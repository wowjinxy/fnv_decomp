"""BSMain guarded registration and borrowed NiAVObject buffer, Win32."""
from build_x64 import ROOT
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_curve_owners import definition
from x86_main_sdm import ARRAY, FURNITURE, MAIN, OWNERS


def run():
    main = source(MAIN + '.cpp')
    bs = source(MAIN + '_ob1_variant.cpp')
    attach = source(ARRAY + '_ob1_variant.cpp')
    weight = (ROOT / 'tools/x64/fnv_win32_bswarray.inl').read_text()
    assert OWNERS in main
    code = r'''
#include <cassert>
#include <intrin.h>
#include "NiFixedString.h"
#include "fnv_native_string_table.inl"
#include "fnv_native_allocator.h"
#include "fnv_win32_main_sdm.h"
#include "BSSimpleArray.h"
class NiAVObject;
using TextureObjectArray = BSSimpleArray<NiAVObject*>;
#include "fnv_win32_texture_array.inl"
struct BSWArray { static void InitSDM(); static void KillSDM(); };
NiFixedString* weightKey;
''' + OWNERS
    for unit, signature in (
        (main, 'void __cdecl BSMain_InitSDM()'),
        (main, 'void __cdecl Object_UpdateFields_00c5d520()'),
        (attach, 'void __cdecl BSAttachPoints_InitSDM()'),
        (source(MAIN + '_ehs_ob1_noehsc_variant.cpp'), 'void __cdecl BSBound_InitSDM()'),
        (source(FURNITURE), 'void __cdecl BSFurnitureMarker_InitSDM()'),
        (attach, 'void PArrayPoint_InitSDM()'),
        (bs, 'void BSTextureData_InitSDM()'),
        (weight, 'void BSWArray::InitSDM()'),
        (bs, 'void __cdecl BSXFlags_InitSDM()'),
        (attach, 'void Runtime_ReleaseStorage_00c655d0()'),
        (bs, 'void Object_UpdateFields_00c552a0()'),
        (source(FURNITURE), 'void Object_UpdateFields_00c54760()'),
        (source(ARRAY + '.cpp'), 'void __cdecl Runtime_ReleaseReference_00c61990()'),
        (bs, 'void __cdecl Object_UpdateFields_00c5f2e0()\n{'),
        (weight, 'void BSWArray::KillSDM()'),
        (bs, 'void __cdecl Object_UpdateFields_00c435a0()\n{'),
    ):
        code += definition(unit, signature) + '\n'
    check('main_sdm', code + TEST, headers=['include/NiFixedString.h', 'include/NiGlobalStringTable.h',
                                           'include/BSSimpleArray.h'], native_allocator=True)


TEST = r'''
static unsigned frees;
static void* active;
void* FormHeap_Allocate(unsigned n) {
    assert(!active && n == 8);
    return active = FnvMemory::Allocate(n);
}
void* Reallocate(void* p, unsigned n) {
    assert(p && active == p && n == 16);
    return active = FnvMemory::Reallocate(p, n);
}
void FormHeapFreeAndLog_00401030(void* p) {
    assert(p && p == active);
    ++frees;
    FnvMemory::Free(p);
    active = nullptr;
}

int main() {
    unsigned borrowed = 0x12345678;
    {
        TextureObjectArray empty, a;
        assert(!a.pBuffer && !a.iSize && !a.SimpleArrayStorage);
        a.pBuffer = a._Allocate(2);
        a.SimpleArrayStorage = 2;
        a.pBuffer[a.iSize++] = reinterpret_cast<NiAVObject*>(&borrowed);
        a.pBuffer = a._Reallocate(a.pBuffer, 4);
        a.SimpleArrayStorage = 4;
        assert(a.pBuffer[0] == reinterpret_cast<NiAVObject*>(&borrowed));
    }
    assert(!active && frees == 1 && borrowed == 0x12345678);
    NiFixedString** slots[] = {&DAT_012043ec, &DAT_012031e4, &DAT_012031c0, &DAT_012043ac,
                               &DAT_01204374, &weightKey, &DAT_01202ddc};
    const char* tags[] = {"ATP", "BBX", "FRN", "PAP", "TXD", "BSW", "BSX"};
    Object_UpdateFields_00c5d520();
    for (int n = 0; n < 7; ++n) {
        assert(!DAT_01204364);
        BSMain_InitSDM();
        NiFixedString* saved[7];
        for (int i = 0; i < 7; ++i) {
            saved[i] = *slots[i];
            assert(saved[i] && FnvMemory::Size(saved[i]) >= 4);
            assert(!strcmp(saved[i]->m_kHandle, tags[i]));
            assert(StringRecord(saved[i]->m_kHandle)->refs == 1);
        }
        NiFixedString retained(tags[n]);
        BSMain_InitSDM();
        assert(DAT_01204364);
        for (int i = 0; i < 7; ++i) assert(saved[i] == *slots[i]);
        assert(retained.m_kHandle == saved[n]->m_kHandle);
        assert(StringRecord(retained.m_kHandle)->refs == 2);
        Object_UpdateFields_00c5d520();
        Object_UpdateFields_00c5d520();
        for (auto slot : slots) assert(!*slot);
        NiGlobalStringTable_FreeUnusedStrings();
        assert(!DAT_01204364 && StringRecord(retained.m_kHandle)->refs == 1);
        assert(!strcmp(retained.m_kHandle, tags[n]));
    }
    NiGlobalStringTable__SDMShutdown();
}
'''


if __name__ == '__main__':
    run()
