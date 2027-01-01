"""Win32 shader-library registration, descriptor iteration and two-stage shutdown."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_material_library import START, BASE, SINGLE, DESC, STAGE, HEADER


def run():
    start, single = source(START), source(SINGLE)
    check('material_library', '\n'.join([
        SETUP, method(source('src/fallout_shared/tesmodeltextureswap.cpp'),
                      'NiFixedString::NiFixedString(const NiFixedString& other)'),
        source('src/unmapped/nitset.cpp'), source(BASE), source(DESC),
        start[start.index(HEADER):start.index('#include "fnv_win32_scene_defaults.h"')],
        single[single.index(HEADER):],
        method(source(STAGE), 'void NiMaterialLibrary__SDMShutdown()'), TEST,
    ]), headers=('include/NiMaterialLibrary.h', 'include/NiSingleShaderMaterialLibrary.h',
                 'include/NiMaterial.h', 'include/NiSingleShaderMaterial.h', 'include/NiFixedString.h'),
          native_allocator=True)


SETUP = r'''
#include <cassert>
#include <cstdlib>
#include <cstring>
#define FNV_X86_EXTERNAL_FIXED_COPY
#include <intrin.h>
#include "fnv_native_string_table.inl"
#include "fnv_native_nirefobject.inl"
#include "NiSingleShaderMaterialLibrary.h"
#include "fnv_win32_material_library.h"

// Model the factory boundary only. The library and descriptor methods above
// the renderer boundary are the actual Win32 generated implementations.
struct RefCountedNamedObject;
class NiShaderFactory {
public:
    RefCountedNamedObject* libs[4]{};
    unsigned cursor = 0;
    static NiShaderFactory* GetInstance() { static NiShaderFactory f; return &f; }
    RefCountedNamedObject* GetFirstLibrary() { return libs[cursor = 0]; }
    RefCountedNamedObject* GetNextLibrary() { return libs[++cursor]; }
};
'''

TEST = r'''
static const char* requested;
NiSingleShaderMaterial* __cdecl FindOrCreateShaderEntry(const char* name, bool create) {
    assert(create);
    requested = name;
    return nullptr;
}

void RefCountedNamedObject::w0() { std::abort(); }
void RefCountedNamedObject::w1() { std::abort(); }
void RefCountedNamedObject::w2() { std::abort(); }
void RefCountedNamedObject::w3() { std::abort(); }
void RefCountedNamedObject::w4() { std::abort(); }
NiShaderLibraryDesc* RefCountedNamedObject::w5() { std::abort(); }
struct Package : RefCountedNamedObject {
    NiShaderLibraryDesc desc{};
    NiShaderLibraryDesc* w5() override { return &desc; }
};

void NameProvider::w0() { std::abort(); }
void NameProvider::w1() { std::abort(); }
const char* NameProvider::GetName() { std::abort(); }
struct TestName : NameProvider {
    const char* name;
    explicit TestName(const char* str) : name(str) {}
    const char* GetName() override { return name; }
};

int main() {
    using namespace FnvMaterials;
    NiGlobalStringTable__SDMInit();
    assert(!libraries.size && !single);
    NiSingleShaderMaterialLibrary__SDMInit();
    assert(single && !single->m_uiRefCount && !single->m_pkLastLibrary && !single->m_uiLastDesc);
    assert(!strcmp(single->m_kName.m_kHandle, "NiSingleShaderMaterialLibrary"));
    assert(libraries.items[0] == single && libraries.size == 1 && libraries.capacity == 1);
    auto* middle = new NiSingleShaderMaterialLibrary();
    assert(libraries.capacity == 2);
    auto* last = new NiSingleShaderMaterialLibrary();
    assert(libraries.capacity == 4 && libraries.size == 3);
    auto* record = StringRecord(single->m_kName.m_kHandle);
    assert(record->refs == 3);
    delete middle;
    assert(record->refs == 2 && libraries.items[1] == last && libraries.size == 2);
    delete last;
    assert(libraries.size == 1 && libraries.capacity == 4 && record->refs == 1);

    NiMaterialLibrary* api = single;
    assert(!api->vf02(&single->m_kName) && requested == single->m_kName.m_kHandle);
    assert(!api->vf04());

    Package empty, first, second;
    TestName one("one"), two("two"), three("three");
    void* a[] = { &one, &two };
    void* b[] = { &three };
    first.desc.entries = a;
    first.desc.count = 2;
    first.desc.unknown46 = 0xffff;
    second.desc.entries = b;
    second.desc.count = 1;
    auto factory = NiShaderFactory::GetInstance();
    factory->libs[0] = &empty;
    factory->libs[1] = &first;
    factory->libs[2] = &second;
    assert(api->vf04() == 3);
    assert(!strcmp(api->GetShaderNameByIndex(1), "two"));
    assert(!strcmp(api->GetShaderNameByIndex(2), "three"));
    assert(!api->GetShaderNameByIndex(3));
    assert(api->vf05() == &one && api->vf06() == &two);
    assert(api->vf06() == &three && !api->vf06());

    NiSingleShaderMaterialLibrary__SDMShutdown();
    assert(!single && !libraries.size && libraries.capacity == 4 && !record->refs);
    NiSingleShaderMaterialLibrary__SDMShutdown();
    NiMaterialLibrary__SDMShutdown();
    NiMaterialLibrary__SDMShutdown();
    assert(!libraries.capacity && !libraries.items && !NiRefObject::ms_lObjectCount);
    NiGlobalStringTable__SDMShutdown();
}
'''


if __name__ == '__main__':
    run()
