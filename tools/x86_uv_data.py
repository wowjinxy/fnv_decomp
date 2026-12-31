"""Wire the Win32 NiUVData loader and its four scalar animation tracks."""
from x86_controller_targets import ANIM
from x86_doors import block, edit

UV_DATA = ANIM + 'niuvdata.cpp'

LIFETIME = '''#include "NiRTTI.h"
#include "NiViewerStrings.h"
#include <cstddef>
#include <new>

static_assert(sizeof(NiUVData) == 0x4c && sizeof(NiUVKeyType) == 4);
static_assert(offsetof(NiUVData, m_pkUOffsetKeys) == 0x0c);
static_assert(offsetof(NiUVData, m_pkVOffsetKeys) == 0x18);
static_assert(offsetof(NiUVData, m_pkUTilingKeys) == 0x24);
static_assert(offsetof(NiUVData, m_pkVTilingKeys) == 0x30);
static_assert(offsetof(NiUVData, m_fLastUOffset) == 0x38);
static_assert(offsetof(NiUVData, m_fLastUTiling) == 0x40);
static_assert(offsetof(NiUVData, m_ucUOffsetSize) == 0x48);
static_assert(offsetof(NiUVData, m_ucVTilingSize) == 0x4b);

// 00FB4EC0: 011F3F10 derives from NiObject, not the UV controller.
const NiRTTI NiUVData::ms_RTTI("NiUVData", &NiObject::ms_RTTI);
const NiRTTI* NiUVData::GetRTTI() const
{
    return &ms_RTTI;
}

// 00A44F90. Empty tracks, identity texture transform.
NiUVData::NiUVData()
    : m_uiNumUOffsetKeys(0), m_pkUOffsetKeys(nullptr), m_eUOffsetType(0),
      m_uiNumVOffsetKeys(0), m_pkVOffsetKeys(nullptr), m_eVOffsetType(0),
      m_uiNumUTilingKeys(0), m_pkUTilingKeys(nullptr), m_eUTilingType(0),
      m_uiNumVTilingKeys(0), m_pkVTilingKeys(nullptr), m_eVTilingType(0),
      m_fLastUOffset(0.0f), m_fLastVOffset(0.0f), m_fLastUTiling(1.0f), m_fLastVTiling(1.0f),
      m_ucUOffsetSize(0), m_ucVOffsetSize(0), m_ucUTilingSize(0), m_ucVTilingSize(0)
{
}

// 00A44FF0, registered at 00A2DC4D.
NiObject* __cdecl NiUVData_CreateObject()
{
    void* p = NiMemObject::operator new(sizeof(NiUVData));
    return p ? ::new (p) NiUVData : nullptr;
}

'''

VIEW = '''// 00A457D0: viewer order differs from the stream and destructor order.
void NiUVData::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiObject::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    AppendViewerString(*strings, NiGetViewerString_00a7d510("m_uiNumUOffsetKeys", m_uiNumUOffsetKeys));
    AppendViewerString(*strings, NiGetViewerString_00a7d510("m_uiNumUTilingKeys", m_uiNumUTilingKeys));
    AppendViewerString(*strings, NiGetViewerString_00a7d510("m_uiNumVOffsetKeys", m_uiNumVOffsetKeys));
    AppendViewerString(*strings, NiGetViewerString_00a7d510("m_uiNumVTilingKeys", m_uiNumVTilingKeys));
}

'''


def uv_data(text, path):
    if path == ANIM + 'nianimationsdm.cpp':
        text = edit(text, 'void CreateControllerAllocation();', 'NiObject* __cdecl NiUVData_CreateObject();')
        text = edit(text, 'FUN_00a64900(s_sz60, CreateControllerAllocation);',
                    'NiStream::RegisterObjectLoader(s_sz60, NiUVData_CreateObject);')
        return edit(text, 'NiStream_UnregisterLoader(s_sz60);', 'NiStream::UnregisterObjectLoader(s_sz60);')
    if path == 'src/staging/blk_00a40000_o2.cpp':
        text = edit(text, 'void __fastcall _Call_a5d3a0(void*);', '')
        text = block(text, 'struct FUN_00a44f90_class', 'void __cdecl _NiFree(void*);', '')
        return block(text, 'namespace fnv_00a44ff0 {', 'extern int DAT_0109893c;', '')
    if path == 'include/NiUVData.h':
        text = block(text, '#include "StrArr.h"', 'enum NiUVKeyType', '\n')
        text = block(text, '    void Destructor();', '    void ReplaceUOffsetKeys(', '')
        text = edit(text, '    virtual ~NiUVData();', '''    static const NiRTTI ms_RTTI;
    NiUVData();
    ~NiUVData() override;''')
        text = edit(text, 'NiUVKey* pkKeys', 'void* pkKeys', 4)
        return edit(text, 'int m_fLast', 'float m_fLast', 4)
    if path != UV_DATA:
        return text
    text = block(text, '#include "../../../../include/StrArr.h"', 'static constexpr FnvKeys::View<', LIFETIME)
    # 00A45446, 00A454D9, 00A4556C, 00A455F9: same four methods as
    # 00A45220 / 280 / 2E0 / 340. Each dispatches using its own old type.
    for track, pointer, key_type in (
            ('UOffset', 'TimedAnimationKey*', 'unsigned int'), ('VOffset', 'void*', 'int'),
            ('UTiling', 'void*', 'unsigned int'), ('VTiling', 'void*', 'unsigned int')):
        text = edit(text, f'void NiUVData::Replace{track}Anim({pointer} pkKeys, unsigned int uiNumKeys, {key_type} eType)',
                    f'void NiUVData::Replace{track}Keys(void* pkKeys, unsigned int uiNumKeys, NiUVKeyType eType)')
    # 00A45020 / 00A45200: compiler owns the base destructor and sized delete.
    text = block(text, 'extern int DAT_01097f84;', '    void* p;\n    p = m_pkUOffsetKeys;',
                 'NiUVData::~NiUVData()\n{\n')
    text = block(text, '    ((NiRefObject*)this)->NiRefObject::~NiRefObject();',
                 'static constexpr FnvKeys::View<bool', '}\n\n' + VIEW)
    text = block(text, 'bool NiUVData::IsEqual_00a45090(NiUVData* pkOther)',
                 '    if (m_uiNumUOffsetKeys !=', '''bool NiUVData::IsEqual(NiObject* other) const
{
    if (!NiObject::IsEqual(other))
        return false;
    const auto* pkOther = static_cast<const NiUVData*>(other);
''')
    # Keep the private stream adapters local: other units instantiate
    # ReadBinaryValue<unsigned> with the same name but different bodies.
    text = edit(text, 'template <class T> inline ', 'template <class T> static inline ', 5)
    # The scalar registry stores type-erased key arrays, not a NiUVKey class.
    text = edit(text, 'NiUVKey*', 'void*', 6)
    text = edit(text, 'bool(__cdecl*)(void*, void*)', 'bool(__cdecl*)(const void*, const void*)')
    text = edit(text, 'bool(__cdecl * pfnKeyEqual)(void*, void*);',
                'bool(__cdecl * pfnKeyEqual)(const void*, const void*);')
    return edit(text, 'NiStream& kStream, void* pkKeys, unsigned int uiNumKeys',
                'NiStream& kStream, const void* pkKeys, unsigned int uiNumKeys')
