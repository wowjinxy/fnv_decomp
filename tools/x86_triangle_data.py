"""Win32 triangle indices, shared-normal storage and screen-data lifetimes."""
from x86_doors import block, edit
from x86_screen_geometry import MAIN, SCREEN

SHAPE = MAIN + 'nitrishapedata.cpp'
STORAGE = MAIN + 'nitrishapedata.inl'
NORMALS = MAIN + 'console/nitrishapedata_console.cpp'
UNIT = MAIN + 'nitrishapedata_h_unit.cpp'


def triangle_data(text, path):
    if path == STORAGE:
        # 00401050 iterates over rows at load time, not two global blocks at startup.
        return STORAGE_TYPES
    if path == UNIT:
        return text + STORAGE_METHODS
    if path == NORMALS:
        return block(text, 'class NiTriShapeData__SharedNormalArray\n', '// @fnv 0x00a8ed40',
                     '#include "../nitrishapedata.inl"\n\n')
    if path == SHAPE:
        text = shape_storage(text)
    return triangle_loaders(text, path)


STORAGE_TYPES = r'''
#pragma once
#include <stddef.h>

class NiTriShapeData__SharedNormalArray {
public:
    unsigned short m_usNormalCount;
    unsigned short* m_pusNormalIndices;
    NiTriShapeData__SharedNormalArray() noexcept;
    void SetArray(unsigned short count, unsigned short* indices) {
        m_usNormalCount = indices ? count : 0;
        m_pusNormalIndices = count ? indices : nullptr;
    }
    static void* operator new[](size_t bytes) noexcept;
};

class NiTriShapeData__SNAMemBlock {
public:
    unsigned short* m_pIndices;
    unsigned short* m_pCurrentIndex;
    unsigned int m_uiIndexCapacity;
    unsigned int m_uiUsedIndexCount; // remaining, decremented on each reservation
    NiTriShapeData__SNAMemBlock* m_pkNext;
    explicit NiTriShapeData__SNAMemBlock(unsigned capacity) noexcept;
    ~NiTriShapeData__SNAMemBlock();
    static void* operator new(size_t bytes) noexcept;
    static void operator delete(void* block) noexcept;
};
static_assert(sizeof(NiTriShapeData__SharedNormalArray) == 8);
static_assert(sizeof(NiTriShapeData__SNAMemBlock) == 0x14);
static_assert(offsetof(NiTriShapeData__SNAMemBlock, m_pkNext) == 0x10);
'''

STORAGE_METHODS = r'''
#include "MemoryManagerGlobals.h"
#include "fnv_native_allocator.h"

// @fnv 0x00a7b870
NiTriShapeData__SharedNormalArray::NiTriShapeData__SharedNormalArray() noexcept
    : m_usNormalCount(0), m_pusNormalIndices(nullptr) {}

void* NiTriShapeData__SharedNormalArray::operator new[](size_t bytes) noexcept
{
    return g_memoryManager.Allocate(bytes);
}

void* NiTriShapeData__SNAMemBlock::operator new(size_t bytes) noexcept
{
    return g_memoryManager.Allocate(bytes);
}
void NiTriShapeData__SNAMemBlock::operator delete(void* block) noexcept
{
    g_memoryManager.Deallocate(block);
}

// 00A7BA7C and 00A7BB20: only the index payload is NiMalloc storage.
NiTriShapeData__SNAMemBlock::NiTriShapeData__SNAMemBlock(unsigned capacity) noexcept
    : m_pIndices(static_cast<unsigned short*>(_NiMalloc_00aa1070(capacity * 2))),
      m_pCurrentIndex(m_pIndices), m_uiIndexCapacity(capacity),
      m_uiUsedIndexCount(capacity), m_pkNext(nullptr) {}

// @fnv 0x00a7b880
NiTriShapeData__SNAMemBlock::~NiTriShapeData__SNAMemBlock()
{
    _NiFree_00aa10f0(m_pIndices);
    delete m_pkNext;
}
'''

TEARDOWN = r'''
static_assert(sizeof(NiTriShapeData) == 0x58);
static_assert(offsetof(NiTriShapeData, m_pusTriList) == 0x48);
static_assert(offsetof(NiTriShapeData, m_pkSharedNormals) == 0x4c);
static_assert(offsetof(NiTriShapeData, m_pkSNAMemoryBlocks) == 0x54);

// @fnv 0x00a7b8c0
NiTriShapeData::~NiTriShapeData()
{
    if (m_pusTriList)
        _NiFree_00aa10f0(m_pusTriList);
    delete m_pkSNAMemoryBlocks;
    g_memoryManager.Deallocate(m_pkSharedNormals);
}

// Non-deleting base teardown for the remaining derived deleting destructors.
void __fastcall FUN_00a7b8c0(void* data)
{
    static_cast<NiTriShapeData*>(data)->NiTriShapeData::~NiTriShapeData();
}

'''


def shape_storage(text):
    text = '#include "nitrishapedata.inl"\n#include "MemoryManagerGlobals.h"\n#include "fnv_native_allocator.h"\n' + text
    text = block(text, 'struct FUN_00a7b870_T\n', '}  // namespace fnv_00a7b8c0', TEARDOWN)
    text = edit(text, '}  // namespace fnv_00a7b8c0', '')
    text = edit(text, 'void __cdecl _NiFreeAlias(void*);', '')
    text = edit(text, '_NiFreeAlias(self->m_pusTriList);', '_NiFree_00aa10f0(self->m_pusTriList);')
    text = edit(text, 'struct SharedNormalArrayS\n{\n    unsigned short m_usSize;\n    unsigned short* m_pusArray;\n};', '')
    text = edit(text, '    SharedNormalArrayS*& pkSharedNormals = reinterpret_cast<SharedNormalArrayS*&>(m_pkSharedNormals);',
                '    const auto* pkSharedNormals = m_pkSharedNormals;')
    text = edit(text, 'pkSharedNormals[usI].m_usSize', 'pkSharedNormals[usI].m_usNormalCount')
    text = edit(text, 'pkSharedNormals[usI].m_pusArray', 'pkSharedNormals[usI].m_pusNormalIndices')
    text = block(text, 'namespace fnv_00a7b940 {', 'static inline NiBinaryStream* GetIstr', 'namespace fnv_00a7b940 {\n')
    text = edit(text, 'fnv_00a7b940::NiMalloc(', '_NiMalloc_00aa1070(')
    text = edit(text, 'reinterpret_cast<fnv_00a7b940::FUN_00a7b870*&>(m_pkSharedNormals)', 'm_pkSharedNormals', 2)
    text = edit(text, 'new fnv_00a7b940::FUN_00a7b870[', 'new NiTriShapeData__SharedNormalArray[')
    text = edit(text, 'reinterpret_cast<IndexBufferBlock*&>(m_pkSNAMemoryBlocks)', 'm_pkSNAMemoryBlocks', 5)
    return edit(text, 'IndexBufferBlock', 'NiTriShapeData__SNAMemBlock', 3)


BASE = MAIN + 'nitribasedgeomdata.cpp'
STRIPS = MAIN + 'nitristripsdata_o2_variant.cpp'
DISPATCH = '''
    void GetTriangleIndices(unsigned short, unsigned short*, unsigned short*, unsigned short*) override;
    void GetStripData(unsigned short*, const unsigned short**, const unsigned short**, unsigned int*) override;
'''


def triangle_loaders(text, path):
    callers = {
        'src/fallout_shared/bgsdecalmanager.cpp': ('p4',),
        'src/fallout_shared/bgssceneinfo.cpp': ('data',),
        'src/fallout_shared/tempeffects/bstempeffectsimpledecal.cpp': ('aMesh', 'data'),
    }
    if path in callers:
        if path.endswith('/bgsdecalmanager.cpp'):
            text = block(text, '// Distinct original implementations share reconstructed identifiers.\n',
                         '// fallout_shared/bgsdecalmanager.cpp:', '')
            text = block(text, '// Calls GetModelData and invokes the triangle data normal operation.',
                         'namespace fnv_004a2c00 {', '''// @fnv 0x004a1ff0
// GetModelData (005495F0) then slot A8; all four callers zero-extend AX.
unsigned short NiTriBasedGeom::GetActiveTriangleCount()
{
    return static_cast<NiTriBasedGeomData*>(GetModelData())->GetNumTriangles();
}

''')
        text = edit(text, '    unsigned short FUN_004a1ff0();\n', '', len(callers[path]))
        for receiver in callers[path]:
            text = edit(text, receiver + '->FUN_004a1ff0()',
                        f'reinterpret_cast<NiTriBasedGeom*>({receiver})->GetActiveTriangleCount()')
        if path.endswith('/bgssceneinfo.cpp'):
            # Keep the unit's existing NiNode tag (and thus its Win32 symbols).
            return edit(text, 'struct NiNode;\n', 'struct NiNode;\n#include "NiTriBasedGeom.h"\n')
        return '#include "NiTriBasedGeom.h"\n' + text
    if path == 'include/NiTriBasedGeom.h':
        return edit(text, '    unsigned short GetTriangleCount();',
                    '    unsigned short GetTriangleCount();\n    unsigned short GetActiveTriangleCount();')
    if path == 'src/generated/global_object_initializers_o2.cpp':
        return ('#include "NiTriShapeData.h"\n#include "NiTriStripsData.h"\n'
                '#include "NiScreenElementsData.h"\n' + text + '''
// 00FB6050 / 00FB5C70 / 00FB5C20 / 00FB5F00: these are parent pointers.
const NiRTTI NiTriBasedGeomData::ms_kRTTI("NiTriBasedGeomData", &FnvParticleTypes::geometryData);
const NiRTTI NiTriShapeData::ms_kRTTI("NiTriShapeData", &NiTriBasedGeomData::ms_kRTTI);
const NiRTTI NiTriStripsData::ms_kRTTI("NiTriStripsData", &NiTriBasedGeomData::ms_kRTTI);
const NiRTTI NiScreenElementsData::ms_kRTTI("NiScreenElementsData", &NiTriShapeData::ms_kRTTI);
''')
    if path == MAIN + 'nimainsdm.cpp':
        text = edit(text, 'void __cdecl CreateBA87920Object();',
                    'NiObject* __cdecl NiScreenElementsData_CreateObject();')
        text = edit(text, 'FUN_00a64900("NiScreenElementsData", CreateBA87920Object);',
                    'NiStream::RegisterObjectLoader("NiScreenElementsData", NiScreenElementsData_CreateObject);')
        for typ in ('NiTriShapeData', 'NiTriStripsData', 'NiTriShapeDynamicData', 'NiTriStripsDynamicData'):
            factory = typ + '_CreateObject'
            text = edit(text, f'void __cdecl {factory}();', f'NiObject* __cdecl {factory}();')
            text = edit(text, f'FUN_00a64900("{typ}", {factory});',
                        f'NiStream::RegisterObjectLoader("{typ}", {factory});')
        return text
    if path == 'src/staging/blk_00a80000_o2.cpp':
        return block(text, 'class BA87920Base {', 'extern float g_fRadiansPerRevolution;', '')
    if path == 'src/staging/blk_00a60000_o2.cpp':
        return block(text, 'struct NiTriBasedGeomData;\nNiTriBasedGeomData* __fastcall InitializeTriBasedGeomData',
                     'extern "C" int __cdecl tolower(int);', '')
    if path == 'include/NiTriBasedGeomData.h':
        text = edit(text, '    NiTriBasedGeomData(unsigned short,', '''    NiTriBasedGeomData();
    static const NiRTTI ms_kRTTI;
    const NiRTTI* GetRTTI() const override;
    NiTriBasedGeomData(unsigned short,''')
        text = edit(text, '    unsigned short GetNumTriangles();\n', '')
        return edit(text, 'virtual void vf42();', 'virtual unsigned short GetNumTriangles();')
    if path == 'include/NiTriShapeData.h':
        return edit(text, '    virtual ~NiTriShapeData();', '''    virtual ~NiTriShapeData();
    NiTriShapeData();
    static const NiRTTI ms_kRTTI;
    const NiRTTI* GetRTTI() const override;''' + DISPATCH)
    if path == 'include/NiTriStripsData.h':
        return edit(text, '    virtual ~NiTriStripsData();', '    virtual ~NiTriStripsData();' + DISPATCH)
    if path == 'include/NiScreenElementsData.h':
        # 00A817A0/B0 forward through the shape to the triangle base unchanged.
        text = edit(text, '    virtual void LinkObject(NiStream&);\n', '')
        text = edit(text, '    virtual bool RegisterStreamables(NiStream&);\n', '')
        return edit(text, '    virtual ~NiScreenElementsData();', '''    static const NiRTTI ms_kRTTI;
    NiScreenElementsData();
    virtual ~NiScreenElementsData();
    void RecalculateNormals() override;''')
    if path == BASE:
        text = block(text, 'void __fastcall FUN_00a67c00(void* pThis);', 'struct FakeBinaryStream', '''
// 00A8A970 calls the empty geometry constructor, not the vertex overload.
NiTriBasedGeomData::NiTriBasedGeomData() : m_usTriangles(0) {}

// 00A75F20 and 00D3DD00 (ret 10h without touching any outputs).
unsigned short NiTriBasedGeomData::GetNumTriangles() { return m_usTriangles; }
void NiTriBasedGeomData::GetTriangleIndices(unsigned short, unsigned short*, unsigned short*, unsigned short*) {}
void NiTriBasedGeomData::GetStripData(unsigned short*, const unsigned short**, const unsigned short**, unsigned int*) {}

''')
        text = block(text, 'char const* const* __cdecl NiTriBasedGeomData_GetRTTI()',
                     '#include "../../../../include/NiTPrimitiveArray.h"', '''const NiRTTI* NiTriBasedGeomData::GetRTTI() const
{
    return &ms_kRTTI;
}

''')
        text = edit(text, 'extern char const* const g_011f4a70_arg1;', '', 2)
        return '#include "NiRTTI.h"\n' + edit(text, '_FUN_00a7d330(g_011f4a70_arg1)',
                                                  '_FUN_00a7d330(NiTriBasedGeomData::ms_kRTTI.m_pcName)')
    if path == SHAPE:
        text = block(text, '// The shared headers omit the default constructors;', 'bool __cdecl MatchesTriangleCount();', '''
// 00A7B690 / 00A7B790. The loader leaves all arrays absent.
NiTriShapeData::NiTriShapeData()
    : m_uiTriListLength(0), m_pusTriList(nullptr), m_pkSharedNormals(nullptr),
      m_usSharedNormalsArraySize(0), m_pkSNAMemoryBlocks(nullptr) {}

NiObject* __cdecl NiTriShapeData_CreateObject()
{
    return new NiTriShapeData;
}

''')
        text = block(text, 'const char* const* __fastcall NiTriShapeData_GetRTTI', 'static_assert(sizeof(NiTriShapeData)', '''
const NiRTTI* NiTriShapeData::GetRTTI() const
{
    return &ms_kRTTI;
}

''')
        text = edit(text, 'extern const char* const g_011f5af4_arg1;', '', 2)
        text = edit(text, 'Title(g_011f5af4_arg1)', 'Title(NiTriShapeData::ms_kRTTI.m_pcName)')
        return '#include "NiRTTI.h"\n' + text + '''
void NiTriShapeData::GetTriangleIndices(unsigned short i, unsigned short* a, unsigned short* b, unsigned short* c)
{
    NiTriShapeData_GetTriangleIndices(this, 0, i, a, b, c);
}

void NiTriShapeData::GetStripData(unsigned short* count, const unsigned short** lengths,
                                 const unsigned short** indices, unsigned* total)
{
    *count = m_usTriangles;
    *lengths = nullptr;
    *indices = m_pusTriList;
    *total = 3u * m_usTriangles;
}
'''
    if path == STRIPS:
        text = block(text, 'extern const void* DAT_0109d8ac;', 'void _delete(void*, unsigned int);', '''
// 00A75E20
NiTriStripsData::NiTriStripsData()
    : m_usStrips(0), m_pusStripLengths(nullptr), m_pusStripLists(nullptr) {}

''')
        text = block(text, 'NiTriBasedGeomData* __fastcall NiTriStripsData_CreateObject(', '\n}', '''NiObject* __cdecl NiTriStripsData_CreateObject()
{
    return new NiTriStripsData;''')
        text = edit(text, 'extern "C" const NiRTTI DAT_011f4a70;', '#include "NiRTTI.h"')
        text = edit(text, 'unsigned int NiViewerStrings_NiGetViewerString_Title(const NiRTTI*);',
                    'char* NiViewerStrings_NiGetViewerString_Title(const char*);')
        text = edit(text, 'NiViewerStrings_NiGetViewerString_Title(*reinterpret_cast<const NiRTTI* const*>(&DAT_011f4a70))',
                    'reinterpret_cast<unsigned int>(NiViewerStrings_NiGetViewerString_Title(NiTriStripsData::ms_kRTTI.m_pcName))')
        return text + '''
static_assert(sizeof(NiTriStripsData) == 0x50);
void NiTriStripsData::GetTriangleIndices(unsigned short i, unsigned short* a, unsigned short* b, unsigned short* c)
{
    GetTriangleStripIndices(this, nullptr, i, *a, *b, *c);
}

void NiTriStripsData::GetStripData(unsigned short* count, const unsigned short** lengths,
                                  const unsigned short** indices, unsigned* total)
{
    GetTriangleStripData(*count, *lengths, *indices, *total);
}
'''
    if path == SCREEN:
        text = block(text, 'struct GlobalObjectO2_00a7b610;', 'void __fastcall FUN_00a7b8c0(void*);', '''
// 00A87A90
const NiRTTI* NiScreenElementsData::GetRTTI() const
{
    return &ms_kRTTI;
}

''')
        text = edit(text, 'char* __cdecl _FUN_00a7d330(void*);', '#include "NiViewerStrings.h"')
        text = edit(text, '_FUN_00a7d330(*reinterpret_cast<void**>(&NiScreenElementsData_ms_RTTI))',
                    'NiViewerStrings_NiGetViewerString_Title(ms_kRTTI.m_pcName)')
        return screen_constructors(text)
    return text


def screen_constructors(text):
    text = block(text, 'void __fastcall FUN_00a7b8c0(void*);',
                 '// The shared NiTriShapeData declaration', SCREEN_LIFETIME)
    text = block(text, '// The shared base declares no default constructor;',
                 'bool bWantNormals, bool bWantColors, unsigned short usNumTextureSets,',
                 '// 00A881E0: creates preallocated storage, unlike the stream loader.\n'
                 'NiScreenElementsData::NiScreenElementsData(\n    ')
    text = block(text, '    NiTriShapeData_ctor(data);', '    data->m_usMaxPQuantity =', '')
    text = edit(text, '    return data;\n}', '}')
    return '#include "NiRTTI.h"\n#include "fnv_native_allocator.h"\n' + edit(text, 'data->', '', 33)


SCREEN_LIFETIME = r'''
static_assert(sizeof(NiScreenElementsData) == 0x70);

// 00A87920 allocates an empty object. No polygon or vertex buffers until load.
NiScreenElementsData::NiScreenElementsData()
    : m_akPolygon(nullptr), m_ausPIndexer(nullptr), m_usMaxPQuantity(0), m_usPGrowBy(0),
      m_usPQuantity(0), m_usMaxVQuantity(0), m_usVGrowBy(0), m_usMaxIQuantity(0),
      m_usIGrowBy(0), m_bBoundNeedsUpdate(false)
{
}

NiObject* __cdecl NiScreenElementsData_CreateObject()
{
    return new NiScreenElementsData;
}

// 00A87AA0, followed by the automatic triangle base destructor.
NiScreenElementsData::~NiScreenElementsData()
{
    _NiFree_00aa10f0(m_akPolygon);
    _NiFree_00aa10f0(m_ausPIndexer);
}

// 0109EA94 slot 40 explicitly overrides normal generation with 00A29680 (ret).
void NiScreenElementsData::RecalculateNormals() {}

'''
