"""Win32 single-shader library, its independent pointer array and descriptor access."""
from x86_doors import block, edit
from x86_scene_defaults import NI

START = NI + 'nicullingproperty.cpp'
BASE = NI + 'nimateriallibrary.cpp'
SINGLE = NI + 'nisingleshadermateriallibrary.cpp'
DESC = NI + 'nishaderlibrarydesc.cpp'
STAGE = 'src/staging/blk_00a80000_o2.cpp'
HEADER = '#include "fnv_win32_material_library.h"\n'


def material_library(text, path):
    if path == 'include/NiMaterialLibrary.h':
        text = edit(text, 'class NiMaterialLibrary :', 'class NiMaterial;\nclass NiMaterialLibrary :')
        return edit(text, '    NiFixedString m_kName;', '''    // 0109F7F4: A38DE0 returns zero popping one argument, E7CD40 pops none.
    virtual NiMaterial* vf02(const NiFixedString*) { return nullptr; }
    virtual const char* GetShaderNameByIndex(unsigned) { return nullptr; }
    virtual unsigned vf04() { return 0; }
    virtual void* vf05() = 0;
    virtual void* vf06() = 0;
    NiFixedString m_kName;''')
    if path == 'include/NiSingleShaderMaterialLibrary.h':
        return edit(text, '    void* Destroy(unsigned int auiFlags);', '') + '''
static_assert(sizeof(NiMaterialLibrary) == 12 && offsetof(NiMaterialLibrary, m_kName) == 8);
static_assert(sizeof(NiSingleShaderMaterialLibrary) == 20);
static_assert(offsetof(NiSingleShaderMaterialLibrary, m_pkLastLibrary) == 12);
static_assert(offsetof(NiSingleShaderMaterialLibrary, m_uiLastDesc) == 16);
'''
    if path == START:
        return block(text, 'struct FUN_00a8fce0_shell', '#include "fnv_win32_scene_defaults.h"', HEADER + '''
#include "NiSingleShaderMaterialLibrary.h"
#include <new>
NiSingleShaderMaterialLibrary* FnvMaterials::single;

// @fnv 0x00a8fd80
void __cdecl NiSingleShaderMaterialLibrary__SDMInit()
{
    void* storage = NiMemObject::operator new(sizeof(NiSingleShaderMaterialLibrary));
    FnvMaterials::single = storage ? ::new (storage) NiSingleShaderMaterialLibrary() : nullptr;
}

''')
    if path == BASE:
        if text.count('// @fnv') != 1 or 'FUN_00a8ff10_shell::FUN_00a8ff10' not in text:
            raise ValueError('Unexpected material library deleting destructor')
        # A8FF10 is the compiler-generated deleting form of A8FDB0.
        # The out-of-line NiFixedString copy lives in tesmodeltextureswap.
        return '#define FNV_X86_EXTERNAL_FIXED_COPY\n' + HEADER + '''
#include "NiMaterialLibrary.h"
#include "fnv_native_allocator.h"
FnvMaterials::LibraryList FnvMaterials::libraries{};

// @fnv 0x00fdb100
FnvMaterials::LibraryList::~LibraryList()
{
    _NiFree_00aa10f0(items);
}

// @fnv 0x00a8fe70
NiMaterialLibrary::NiMaterialLibrary(const NiFixedString& key) : m_kName(key)
{
    auto& list = FnvMaterials::libraries;
    if (list.size == list.capacity)
        list.Reserve(list.capacity ? 2 * list.capacity : 1);
    list.items[list.size++] = this;
}

// @fnv 0x00a8fdb0
NiMaterialLibrary::~NiMaterialLibrary()
{
    auto& list = FnvMaterials::libraries;
    for (unsigned i = 0; i < list.size; ++i) {
        if (list.items[i] == this) {
            if (static_cast<int>(i) >= 0)
                list.items[i] = list.items[--list.size];
            break;
        }
    }
}
'''
    if path == STAGE:
        # Remove the stale lifetime views after the registry and skinning edits.
        if not text.rstrip().endswith('fn((void*)&DAT_011f4400);\n}'):
            raise ValueError('Unexpected end of material library cleanup')
        text = text[:text.index('extern int DAT_011f5e44;', text.index('} // namespace skinning'))]
        text = block(text, 'extern const void* DAT_0109f7f4;', 'extern "C" void* DAT_0109b220;', '')
        return block(text, 'extern int DAT_011f5e44;', '#include "fnv_win32_screen_pool.h"', HEADER + '''
// @fnv 0x00a8ff30
void NiMaterialLibrary__SDMShutdown()
{
    FnvMaterials::libraries.size = 0;
    FnvMaterials::libraries.Reserve(0);
}

''')
    if path == DESC:
        text = block(text, 'struct IndexedObjectCollection', '// @fnv 0x00a9ffe0', HEADER)
        text = block(text, 'struct MyDesc', '// @fnv 0x00a9ffd0', '')
        text = edit(text, 'IndexedObjectCollection::', 'NiShaderLibraryDesc::')
        text = edit(text, 'MyDesc::', 'NiShaderLibraryDesc::')
        text = edit(text, 'return (*(void***)((char*)this + 0x3C))[idx];', 'return entries[idx];')
        return edit(text, 'return unk44;', 'return count;')
    if path == SINGLE:
        text = block(text, 'extern NiMaterial* __cdecl FindOrCreateShaderEntry', 'struct RefCountedNamedObject', HEADER + '''
#include "NiSingleShaderMaterial.h"
NiSingleShaderMaterial* __cdecl FindOrCreateShaderEntry(const char*, bool);

// @fnv 0x00a8fd60
NiMaterial* NiSingleShaderMaterialLibrary::vf02(const NiFixedString* name)
{
    return FindOrCreateShaderEntry(name->m_kHandle, true);
}

// @fnv 0x00a8fcc0
void __cdecl NiSingleShaderMaterialLibrary__SDMShutdown()
{
    delete FnvMaterials::single;
    FnvMaterials::single = nullptr;
}

''')
        return block(text, 'extern int DAT_0109f7b4;', '// @fnv 0x00a8fac0', '''
// @fnv 0x00a8fd30
NiSingleShaderMaterialLibrary::~NiSingleShaderMaterialLibrary()
{
    m_pkLastLibrary = 0;
    m_uiLastDesc = 0;
}

''')
    return text
