"""Use real Win32 program wrappers, typed maps and the directory node pool."""
from test_x86_actor_stop import ROOT, method, source
from test_x86_pair_map import check
from x86_program_factory import DX


def run():
    factory = source(DX + 'nid3dshaderprogramfactory.cpp')
    assert '#include "fnv_win32_program_factory.inl"' in factory
    assert 'VertexCache::Insert(' in factory and 'PixelCache::Insert(' in factory
    specializations = source('src/gamebryo2.2/corelibs/nimain/nitpointerlistbase.inl')
    tail = source(DX + 'niconsolerenderer_noehsc_variant.cpp')
    prefix = 'NiTPointerListBase<NiTPointerAllocator<unsigned int>, char*>::'
    definitions = ['template<> ' + method(specializations, 'inline void ' + prefix + 'DeleteItem('),
                   'template<> ' + method(tail, 'char* ' + prefix + 'RemoveTail(')]
    for op in ('RemoveAll', 'RemoveHead', 'RemovePos', 'Remove'):
        definitions.append('template<> ' + method(specializations,
                           ('void ' if op == 'RemoveAll' else 'char* ') + prefix + op + '('))
    code = '\n'.join([
        SETUP, *definitions,
        method(source('src/gamebryo2.2/corelibs/nisystem/console/nisystem.cpp'), 'int NiStricmp('),
        '#include "fnv_win32_program_factory.inl"', TEST,
    ])
    caches = []
    for stage in ('Vertex', 'Pixel'):
        unit = source(DX + 'nid3d' + stage.lower() + 'shader.cpp')
        caches.append(f'#include "NiD3D{stage}Shader.h"\n' + unit[unit.index('using FnvPooledValueType ='):])
    check('program_factory', code, headers=tuple('include/' + f for f in (
        'NiD3DShaderProgramFactory.h', 'NiD3DShaderProgram.h', 'NiD3DPixelShader.h',
        'NiD3DVertexShader.h', 'NiTMapStorage.inl', 'NiTMapIteration.inl',
        'NiShaderConstantMapEntry.h', 'NiFixedString.h', 'NiGlobalStringTable.h')),
        native_allocator=True, companions=(*caches, (ROOT / 'tools/x64/fnv_native_global_new.cpp').read_text()))


SETUP = r'''
#include <cassert>
#include <cctype>
#include <cstdlib>
#include "fnv_x64.h"
#include "fnv_native_dx9_programs.inl"
#include "fnv_native_nirtti.inl"
#include "fnv_native_nirefobject.inl"
#include "fnv_native_pointer_pool.inl"
#include "fnv_native_allocator.h"
#include "NiD3DShaderProgramFactory.h"
#include "NiTListItem.h"
#include "NiTStringPointerMap.h"
IDirect3DDevice9* FnvStartup::ActiveProgramDevice() noexcept { std::abort(); }
void FnvStartup::FreeLegacyShaderCode(void* p) noexcept { if (p) std::abort(); }
'''

TEST = r'''
static void directories(NiD3DShaderProgramFactory& f)
{
    auto& list = f.m_kProgramDirectories;
    assert(!list.m_pkHead && !list.m_pkTail && !list.m_kItemCount.m_uiCount);
    void* pos = &list;
    assert(!f.GetFirstName(pos) && !pos && !f.GetNextName(pos));
    f.AddProgramDirectory(nullptr);
    f.AddProgramDirectory("");
    f.AddProgramDirectory("A/B");
    f.AddProgramDirectory("a\\b");
    f.AddProgramDirectory("A//B");
    f.AddProgramDirectory("a/b/");
    assert(list.m_kItemCount.m_uiCount == 3);
    auto* head = list.m_pkHead;
    auto* middle = head->m_pkNext;
    auto* tail = list.m_pkTail;
    assert(!head->m_pkPrev && middle->m_pkPrev == head && tail->m_pkPrev == middle);
    assert(!strcmp(f.GetFirstName(pos), "a\\b\\") && pos == middle);
    assert(!strcmp(f.GetNextName(pos), "A\\\\B") && pos == tail);
    assert(!strcmp(f.GetNextName(pos), "A\\B") && !pos);
    char* first = head->m_element;
    char* second = middle->m_element;
    char* third = tail->m_element;
    f.RemoveProgramDirectory("bad");
    f.RemoveProgramDirectory("a//B");
    assert(head->m_pkNext == tail && tail->m_pkPrev == head);
    f.RemoveProgramDirectory("A\\B");
    assert(list.m_pkTail == head && !head->m_pkNext);
    f.RemoveProgramDirectory("a/b/");
    assert(!list.m_pkHead && !list.m_pkTail && !list.m_kItemCount.m_uiCount);
    for (char* key : {first, second, third}) {
        assert(FnvMemory::Size(key));
        _NiFree_00aa10f0(key); // Single removes only return nodes to the pool.
    }
    f.AddProgramDirectory("one");
    f.AddProgramDirectory("two");
    first = list.m_pkHead->m_element;
    second = list.m_pkTail->m_element;
    f.RemoveAllProgramDirectories();
    assert(!list.m_pkHead && !list.m_pkTail && !list.m_kItemCount.m_uiCount);
    assert(!FnvMemory::Size(first) && !FnvMemory::Size(second));
    f.AddProgramDirectory("owned");
}

int main()
{
    assert(!NiD3DShaderProgramFactory_GetInstance());
    DestroyProgram();
    for (unsigned pass = 0; pass < 2; ++pass) {
        auto* f = new NiD3DShaderProgramFactory;
        assert(!f->m_uiRefCount && NiRefObject::ms_lObjectCount == 1);
        FnvProgramCache::instance = f;
        directories(*f);
        char* path = f->m_kProgramDirectories.m_pkHead->m_element;
        auto* v = f->m_pkVertexShaderMap;
        auto* p = f->m_pkPixelShaderMap;
        assert(!v->m_bCopy && !p->m_bCopy && v->m_uiHashSize == 59 && p->m_uiHashSize == 59);
        auto** vb = v->m_ppkHashTable;
        auto** pb = p->m_ppkHashTable;
        for (unsigned i = 0; i < 59; ++i) assert(!vb[i] && !pb[i]);
        auto* device = static_cast<IDirect3DDevice9*>(nullptr);
        NiD3DPixelShader pixel(device);
        char key[] = "Common";
        pixel.SetName(key);
        assert(!pixel.GetVariableName(0));
        PixelCache::Insert(p, &pixel);
        {
            NiD3DVertexShader vertex(device);
            vertex.SetName(key);
            VertexCache::Insert(v, &vertex);
            assert(!pixel.m_uiRefCount && !vertex.m_uiRefCount);
            assert(VertexCache::Find(v, key) == &vertex && PixelCache::Find(p, key) == &pixel);
            assert(vb[v->KeyToHashIndex(key)]->m_key == vertex.GetName());
        }
        assert(!VertexCache::Find(v, key) && PixelCache::Find(p, key) == &pixel);
        assert(pb[p->KeyToHashIndex(key)]->m_key == pixel.GetName());
        DestroyProgram();
        assert(!NiD3DShaderProgramFactory_GetInstance());
        assert(!FnvMemory::Size(v) && !FnvMemory::Size(p) && !FnvMemory::Size(path));
        assert(!FnvMemory::Size(vb) && !FnvMemory::Size(pb) && !FnvMemory::Size(f));
        assert(!strcmp(pixel.GetName(), key) && !pixel.m_uiRefCount);
        DestroyProgram();
    }
    assert(!NiRefObject::ms_lObjectCount);
}
'''


if __name__ == '__main__':
    run()
