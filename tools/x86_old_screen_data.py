"""Win32 legacy screen geometry data, distinct from NiScreenElementsData."""
from x86_doors import block, edit
from x86_screen_pool import MAIN, RETURN, SCREEN, TEXTURE

_FIELDS = '''struct Element91950;
class NiScreenGeometryData : public NiTriShapeData
{
  public:
    NiScreenGeometryData();
    ~NiScreenGeometryData() override;
    static const NiRTTI ms_kRTTI;
    const NiRTTI* GetRTTI() const override;
    void LoadBinary(NiStream&) override;
    void SaveBinary(NiStream&) override;
    bool IsEqual(NiObject*) const override;
    void GetViewerStrings(NiViewerStringsArray*) override;

    bool m_bPixelAccurate;
    bool m_flag59;
    unsigned m_word5c;
    NiTPrimitiveArray<Element91950*> m_kEntries;
};
static_assert(sizeof(NiScreenGeometryData) == 0x70);
static_assert(offsetof(NiScreenGeometryData, m_bPixelAccurate) == 0x58);
static_assert(offsetof(NiScreenGeometryData, m_flag59) == 0x59);
static_assert(offsetof(NiScreenGeometryData, m_word5c) == 0x5c);
static_assert(offsetof(NiScreenGeometryData, m_kEntries) == 0x60);
'''

_ARRAY = '''
using OldScreenArray = NiTArray<Element91950*, NiTMallocInterface<Element91950*>>;
template<> OldScreenArray::NiTArray(unsigned capacity, unsigned grow)
{
    m_usMaxSize = static_cast<unsigned short>(capacity);
    m_usSize = m_usESize = 0;
    m_usGrowBy = static_cast<unsigned short>(grow);
    m_pBase = static_cast<Element91950**>(_NiMalloc_00aa1070(m_usMaxSize * sizeof(*m_pBase)));
}
template<> OldScreenArray::~NiTArray() { _NiFree_00aa10f0(m_pBase); }
template<> NiTPrimitiveArray<Element91950*>::NiTPrimitiveArray(unsigned capacity, unsigned grow)
    : OldScreenArray(capacity, grow) {}

// A90180: truncate occupied entries before reallocating; zero unused new slots.
template<> void OldScreenArray::SetSize(unsigned capacity)
{
    if (capacity == m_usMaxSize)
        return;
    if (capacity < m_usSize) {
        for (unsigned i = capacity; i < m_usSize; ++i) {
            if (m_pBase[i]) {
                m_pBase[i] = nullptr;
                --m_usESize;
            }
        }
        m_usSize = static_cast<unsigned short>(capacity);
    }
    auto* old = m_pBase;
    m_usMaxSize = static_cast<unsigned short>(capacity);
    m_pBase = capacity ? static_cast<Element91950**>(_NiMalloc_00aa1070(m_usMaxSize * sizeof(*m_pBase))) : nullptr;
    for (unsigned i = 0; i < m_usSize; ++i)
        m_pBase[i] = old[i];
    for (unsigned i = m_usSize; i < m_usMaxSize; ++i)
        m_pBase[i] = nullptr;
    _NiFree_00aa10f0(old);
}

// A90A50 / A90AB0
NiScreenGeometryData::NiScreenGeometryData()
    : m_bPixelAccurate(false), m_flag59(false), m_word5c(0), m_kEntries(4, 4) {}

const NiRTTI* NiScreenGeometryData::GetRTTI() const
{
    return &ms_kRTTI;
}

// A912D0 calls NiGeometryData directly, skipping the triangle-specific viewers.
void NiScreenGeometryData::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiGeometryData::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_kRTTI.m_pcName));
    AppendViewerString(*strings, NiGetViewerString("m_bPixelAccurate", m_bPixelAccurate));
    AppendViewerString(*strings, NiGetViewerString_00a7d510("Num Elements", m_kEntries.m_usESize));
}

'''

_EQUAL = '''
// A903A0 compares the occupied prefix, not the full high-water span.
bool NiScreenGeometryData::IsEqual(NiObject* other) const
{
    if (!NiTriShapeData::IsEqual(other))
        return false;
    auto* that = static_cast<const NiScreenGeometryData*>(other);
    if (m_bPixelAccurate != that->m_bPixelAccurate ||
        m_kEntries.m_usESize != that->m_kEntries.m_usESize ||
        m_kEntries.m_usSize != that->m_kEntries.m_usSize)
        return false;
    for (unsigned i = 0; i < m_kEntries.m_usESize; ++i) {
        auto* a = that->m_kEntries.m_pBase[i];
        auto* b = m_kEntries.m_pBase[i];
        if (!a || !b) {
            if (a != b)
                return false;
            continue;
        }
        if (a->vertices != b->vertices || a->sets != b->sets)
            return false;
        for (unsigned j = 0; j < a->vertices; ++j) {
            if (a->points[j].ForwardCall_0051c330(b->points[j]) || a->colors[j] != b->colors[j])
                return false;
            for (unsigned k = 0; k < a->sets; ++k) {
                unsigned index = j * a->sets + k;
                if (a->textures[index].ForwardCall_0051c330(b->textures[index]))
                    return false;
            }
        }
    }
    return true;
}

'''

_SAVE = '''
// A90B40 writes the high-water span, including zero vertex counts for gaps.
void NiScreenGeometryData::SaveBinary(NiStream& stream)
{
    NiTriShapeData::SaveBinary(stream);
    SaveRaw(stream, &m_bPixelAccurate, 1);
    unsigned count = m_kEntries.m_usSize;
    SaveRaw(stream, &count, 4);
    for (unsigned i = 0; i < count; ++i) {
        auto* entry = m_kEntries.m_pBase[i];
        unsigned short n = entry ? entry->vertices : 0;
        SaveRaw(stream, &n, 2);
        if (!n)
            continue;
        bool points = entry->points != nullptr;
        SaveRaw(stream, &points, 1);
        if (points)
            for (unsigned j = 0; j < n; ++j)
                entry->points[j].SaveBinary(&stream);
        bool colors = entry->colors != nullptr;
        SaveRaw(stream, &colors, 1);
        if (colors)
            for (unsigned j = 0; j < n; ++j)
                entry->colors[j].SaveBinary(stream);
        unsigned short sets = entry->sets;
        SaveRaw(stream, &sets, 2);
        for (unsigned j = 0; j < unsigned(n) * sets; ++j)
            entry->textures[j].SaveBinary(&stream);
    }
}

'''


def old_screen_data(text, path):
    if path == 'include/NiScreenGeometryData.h':
        if text[text.index('class NiScreenGeometryData :'):].strip() != (
                'class NiScreenGeometryData : public NiTriShapeData\n{\n  public:\n'
                '    virtual ~NiScreenGeometryData();\n};'):
            raise ValueError('unexpected legacy geometry fields')
        return '#pragma once\n#include "NiTriShapeData.h"\n#include "NiTPrimitiveArray.h"\n' + _FIELDS
    if path == MAIN + 'nimainsdm.cpp':
        text = edit(text, 'void __cdecl NiScreenGeometryData_CreateObject();',
                    'NiObject* __cdecl NiScreenGeometryData_CreateObject();')
        return edit(text, 'FUN_00a64900("NiScreenGeometryData", NiScreenGeometryData_CreateObject);',
                    'NiStream::RegisterObjectLoader("NiScreenGeometryData", NiScreenGeometryData_CreateObject);')
    if path == 'src/generated/global_object_initializers_o2.cpp':
        return '#include "NiScreenGeometryData.h"\n' + text + (
            '\nconst NiRTTI NiScreenGeometryData::ms_kRTTI("NiScreenGeometryData", &NiTriShapeData::ms_kRTTI);\n')
    if path == MAIN + 'nicullingproperty.cpp':
        # The old A90A50 construction fragment is the last routine in this unit.
        start = text.index('struct FUN_00a7b690\n')
        if not text.rstrip().endswith('unk5c(0)\n{}') or text[start:].count('@fnv') != 1:
            raise ValueError('unexpected legacy constructor range')
        return text[:start]
    if path == TEXTURE:
        return block(text, 'namespace sa912d0 {', '#include "fnv_native_nitexture.inl"', '')
    if path == RETURN:
        text = block(text, 'class S911d0_Base', '// @fnv 0x00a911d0',
                     'template<> NiTArray<Element91950*, NiTMallocInterface<Element91950*>>::~NiTArray();\n'
                     '#include "NiScreenGeometryData.h"\n')
        text = edit(text, 'FUN_00a911d0::~FUN_00a911d0()', 'NiScreenGeometryData::~NiScreenGeometryData()')
        return block(text, '    // A90180(0) after all entries were cleared above.',
                     '#include "NiBMPReader.h"', '    m_kEntries.SetSize(0);\n}\n\n')
    if path != SCREEN:
        return text
    text = block(text, 'extern "C" void* NiScreenGeometryData_ms_RTTI;',
                 'static const NiRTTI NiScreenSpaceCamera_ms_RTTI', '#include "fnv_win32_screen_pool.h"\n'
                 '#include "fnv_native_allocator.h"\n' + _ARRAY)
    text = block(text, '// Destroys the geometry data, frees it when flags has bit 0 set,',
                 '// @fnv 0x00a91ee0', '')
    text = block(text, 'NiScreenGeometryData* __fastcall ConstructScreenGeometryData(',
                 'extern "C" void* __cdecl Object_DispatchCommandFour(unsigned int size);', '''
// A90B20
NiObject* __cdecl NiScreenGeometryData_CreateObject()
{
    return new NiScreenGeometryData;
}

''')
    text = block(text, 'struct ScrElement\n{',
                 'void* __cdecl Object_DispatchCommandFour(unsigned int size);\nextern int DAT_0109f914;', _EQUAL)
    text = block(text, 'struct ElemA90\n{', '// @fnv 0x00a90000', _SAVE)
    text = block(text, "// This loader uses the game's out-of-line color constructor;",
                 'void* __cdecl _NiMalloc_00aa1070(unsigned int);', '')
    text = block(text, '                    unsigned int colorCount = vertices;',
                 '                    Read91950(Input91950(stream), colors, vertices);', '''
                    colors = static_cast<NiColorA*>(FnvMemory::Allocate(sizeof(NiColorA) * vertices));
                    if (colors)
                        for (unsigned n = 0; n < vertices; ++n)
                            ::new (colors + n) NiColorA();
''')
    text = edit(text, 'void __fastcall LoadScreenGeometryData(NiScreenGeometryData* self, void*, NiStream& stream)\n{',
                'void NiScreenGeometryData::LoadBinary(NiStream& stream)\n{\n    auto* self = this;')
    text = edit(text, 'ScreenGeometryField<bool>(self, 0x58) = flag != 0;', 'm_bPixelAccurate = flag != 0;')
    return edit(text, 'ScreenGeometryField<NiTPrimitiveArray<Element91950*>>(self, 0x60).', 'm_kEntries.', 2)
