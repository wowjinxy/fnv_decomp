"""Exercise both E92CF0 factory maps with the actual Win32 pool and heap."""
from test_x86_actor_stop import ROOT, method, source
from test_x86_pair_map import check
from x86_pool_locks import FACTORY


def run():
    factory = source(FACTORY)
    shader = source('src/gamebryo2.2/corelibs/nimain/nitstringmap.inl')
    base = source('src/gamebryo2.2/corelibs/nimain/nitmapbase.inl')
    assert 'CreateFactoryMap<ShaderStringMap>(59, true)' in factory
    assert 'CreateFactoryMap<ShaderLibraryStringMap>(37, false)' in factory
    assert 'DAT_010f0' not in factory
    code = '\n'.join([
        r'''
#include <cassert>
#include <cctype>
#include "fnv_x64.h"
#include "MemoryManagerGlobals.h"
#include "fnv_native_pointer_pool.inl"
#include "fnv_native_nirefobject.inl"
#include "NiPointer.h"
#include "NiTStringPointerMap.h"
class NiShader { public: int id; };
''',
        factory[factory.index('class NiShaderLibrary;'):factory.index('#include "NiProperty.h"')],
        factory[factory.index('template <>\ninline NiPointer<NiShaderLibrary>::~NiPointer()'):
                factory.index('const char kFailedShaderFactoryMessage[]')],
        method(factory, 'template <>\nvoid ShaderLibraryStringTemplateMap::SetValue('),
        method(factory, 'template <>\nNiTStringTemplateMap<NiTPointerMap<const char*, NiPointer<NiShaderLibrary> >,'),
        method(factory, 'template <>\nvoid ShaderLibraryMapBase::GetNext('),
        method(shader, 'template <>'),
        method(base, 'template<>\n// @fnv 0x00a53c30'),
        method(base, 'template<>\n// @fnv 0x00e91fd0'),
        method(source('src/gamebryo2.2/corelibs/nisystem/console/nisystem.cpp'), 'int NiStricmp('),
        r'''
class NiShaderLibrary : public NiRefObject {
public:
    unsigned releases = 0;
    void DeleteThis() override { assert(!m_uiRefCount); ++releases; }
};

int main()
{
    auto* shaders = CreateFactoryMap<ShaderStringMap>(59, true);
    auto* libraries = CreateFactoryMap<ShaderLibraryStringMap>(37, false);
    assert(shaders->m_bCopy && !libraries->m_bCopy);
    auto** a = shaders->m_ppkHashTable;
    auto** b = libraries->m_ppkHashTable;
    assert(FnvMemory::Size(a) >= 236 && FnvMemory::Size(b) >= 148);
    for (unsigned i = 0; i < 59; ++i) assert(!a[i]);
    for (unsigned i = 0; i < 37; ++i) assert(!b[i]);
    assert(shaders->KeyToHashIndex("\xff") == ~0u % 59);
    assert(libraries->KeyToHashIndex("ab") == (97u * 33 + 98) % 37);

    NiShader first{17}, second{21};
    char name[] = "glass";
    shaders->SetAt(name, &first);
    auto* item = a[shaders->KeyToHashIndex(name)];
    const char* key = item->m_key;
    name[0] = 'X';
    NiShader* out = nullptr;
    assert(key != name && shaders->GetAt("glass", out) && out == &first);
    shaders->SetAt("glass", &second);
    assert(item->m_key == key && item->m_val == &second && shaders->m_kItemCount.m_uiCount == 1);
    assert(shaders->RemoveAt("glass") && !FnvMemory::Size(key));
    assert(!shaders->RemoveAt("glass") && !shaders->GetAt("glass", out) && out == &first);
    shaders->SetAt("glass", &first);
    key = a[shaders->KeyToHashIndex("glass")]->m_key;
    DestroyFactoryMap<ShaderStringMap>(shaders);
    assert(first.id == 17 && second.id == 21 && !FnvMemory::Size(key));
    assert(!FnvMemory::Size(a) && !FnvMemory::Size(shaders));

    NiShaderLibrary old, replacement, other;
    char oldName[] = "a", newName[] = "a";
    libraries->SetAt(oldName, &old);
    auto* entry = b[23];
    assert(entry && entry->m_key == oldName && old.GetRefCount() == 1);
    libraries->SetAt(oldName, &old);
    assert(old.GetRefCount() == 1 && !old.releases);
    libraries->SetAt(newName, &replacement);
    assert(entry->m_key == newName && replacement.GetRefCount() == 1 && old.releases == 1);
    libraries->SetAt("as", &other);
    assert(b[23]->m_pkNext == entry && libraries->m_kItemCount.m_uiCount == 2);
    {
        ShaderLibraryValue found;
        auto* pos = libraries->GetFirstPos();
        libraries->GetNext(pos, key, found);
        assert(pos == entry && !strcmp(key, "as") && other.GetRefCount() == 2);
        assert(libraries->GetAt("a", found) && found.m_pObject == &replacement);
        assert(other.GetRefCount() == 1 && replacement.GetRefCount() == 2);
        assert(libraries->RemoveAt("a") && !b[23]->m_pkNext && !replacement.releases);
        assert(!libraries->GetAt("a", found) && found.m_pObject == &replacement);
    }
    assert(replacement.releases == 1 && !other.releases);
    DestroyFactoryMap<ShaderLibraryStringMap>(libraries);
    assert(!FnvMemory::Size(b) && !FnvMemory::Size(libraries) && other.releases == 1);
    DestroyFactoryMap<ShaderLibraryStringMap>(nullptr);
    ShaderStringMap collision(1, false);
    collision.SetAt("A", &first);
    collision.SetAt("a", &second);
    assert(collision.m_kItemCount.m_uiCount == 1 && collision.GetAt("A", out) && out == &second);
}
'''])
    check('factory_maps', code, headers=('include/NiTMapStorage.inl', 'include/NiTMapIteration.inl'),
          native_allocator=True, companions=((ROOT / 'tools/x64/fnv_native_global_new.cpp').read_text(),))


if __name__ == '__main__':
    run()
