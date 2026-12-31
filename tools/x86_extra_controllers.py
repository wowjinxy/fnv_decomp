"""Win32: bind the four PC extra-data controllers and their real shared base."""
from x86_blend_loaders import ANIM, SDM, check_functions
from x86_doors import block, edit

TYPES = {
    'NiColorExtraDataController': ('23', 'Color', 'a4fb00 a4fb10 a4fac0 a4fa70 a4fb30 a4fc90 a4fd90 a4faa0 a4fb80 a4fce0 a4faf0'),
    'NiFloatExtraDataController': ('29', 'Float', 'a41300 a4fbd0 a572a0 a41230 a41240 a41280 a41380 a4fc00 a412d0'),
    'NiFloatsExtraDataController': ('31', 'Float', 'a4ef60 a4f000 a4ef70 a4efb0 a4f1a0 a4f080 a4f150 a4f1e0 a4ebd0 a4f0c0 c312f0 a4f040'),
    'NiFloatsExtraDataPoint3Controller': ('32', 'Point3', 'a4ecd0 a4ec80 a4ee90 a4ed50 a4eed0 a4eb50 a4ed10 a4edd0 e8c820'),
}

BASE_DECL = '''public:
    static const NiRTTI ms_RTTI;
    const NiRTTI* GetRTTI() const override;
    void GetExtraDataPointerFromName();
    void CopyMemberData(NiExtraDataController*, CloningProcess&);
    void SetTarget(NiObjectNET*) override;
    bool TargetIsRequired(NiObjectNET*) const override;
    bool IsEqual(NiObject*) const override;
    void LoadBinary(NiStream&) override;
    void PostLinkObject(NiStream&) override;
    bool RegisterStreamables(NiStream&) override;
    void SaveBinary(NiStream&) override;
    void ProcessClone(CloningProcess&) override;
    void GetViewerStrings(NiViewerStringsArray*) override;

    // 0109AA14 slots 37, 53, 54, 55 and 57 are pure.
    void Update(NiUpdateData&) override = 0;
    NiInterpolator* GetInterpolatorAtIndex(unsigned short) override = 0;
    void SetInterpolatorForTarget(NiInterpolator*, unsigned short) override = 0;
    NiBlendInterpolator* GetBlendInterpolator(unsigned short, bool, bool, float, unsigned char) override = 0;
    bool ControlsTransform(NiInterpolator*, unsigned short) const override = 0;

'''

COMMON_DECL = '''public:
    static const NiRTTI ms_RTTI;
    const NiRTTI* GetRTTI() const override;
    NiObject* MakeClone(CloningProcess&) override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    void LoadBinary(NiStream&) override;
    void Update(NiUpdateData&) override;
    NiInterpolator* GetInterpolatorAtIndex(unsigned short) override;
    void SetInterpolatorForTarget(NiInterpolator*, unsigned short) override;
    NiBlendInterpolator* GetBlendInterpolator(unsigned short, bool, bool, float, unsigned char) override;
    bool ControlsTransform(NiInterpolator*, unsigned short) const override;
'''

INDEX_DECL = '''    void SaveBinary(NiStream&) override;
    bool IsEqual(NiObject*) const override;
    const char* GetControllerID() const override;

    int m_iFloatsExtraDataIndex = -1;
    mutable NiFixedString m_kCtlrID;
'''

# The two indexed tables share A4EBD0 and A4F1A0; neither serializes the ID.
INDEX_METHODS = '''
void @Class::SaveBinary(NiStream& stream)
{
    NiExtraDataController::SaveBinary(stream);
    FnvStartup::WriteStreamValue(stream, m_iFloatsExtraDataIndex);
}

bool @Class::IsEqual(NiObject* object) const
{
    return NiExtraDataController::IsEqual(object) &&
        m_iFloatsExtraDataIndex == static_cast<@Class*>(object)->m_iFloatsExtraDataIndex;
}

const char* @Class::GetControllerID() const
{
    if (m_kCtlrID.m_kHandle == NiGlobalStringTable::ms_pcEmptyString)
    {
        const char* name = m_kExtraDataName.m_kHandle;
        if (name)
        {
            unsigned size = static_cast<unsigned>(std::strlen(name)) + 15;
            char* text = static_cast<char*>(_NiMalloc_00aa1070(size));
            std::snprintf(text, size, "%s[%d]", name, m_iFloatsExtraDataIndex);
            FnvAssignFixedString(m_kCtlrID, text);
            _NiFree_00aa10f0(text);
        }
    }
    return m_kCtlrID.m_kHandle;
}
'''

LEGACY_LINK = '''
void @Class::LinkObject(NiStream& stream)
{
    NiSingleInterpController::LinkObject(stream);
    if (stream.m_uiNifFileVersion < 0x0a010068)
    {
        auto* data = static_cast<Ni@KindData*>(stream.GetLoadedObject());
        m_spInterpolator = new Ni@KindInterpolator(data);
        m_spInterpolator.m_pObject->Collapse();
    }
}
'''

BODY = '''#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiRefObject_inline.h"
#include "NiPointer.h"
#include "@Class.h"
#include "@Data.h"
#include "../../../../include/Ni@KindInterpolator.h"
#include "NiRTTI.h"
#include "NiBlend@KindInterpolator.h"
#include "NiUpdateData.h"
#include "NiViewerStrings.h"
#include "fnv_native_stream_bytes.h"
#include <cstddef>
#include <new>
@Additional
extern const float NiInterpController_INVALID_TIME;
static_assert(sizeof(@Class) == @Size);
static_assert(sizeof(Ni@KindInterpolator) == @InterpBytes);
static_assert(sizeof(NiBlend@KindInterpolator) == @BlendSize);

const NiRTTI @Class::ms_RTTI("@Class", &NiExtraDataController::ms_RTTI);
const NiRTTI* @Class::GetRTTI() const { return &ms_RTTI; }

NiObject* __cdecl @Class_CreateObject()
{
    void* p = NiMemObject::operator new(sizeof(@Class));
    return p ? ::new (p) @Class : nullptr;
}

NiObject* @Class::MakeClone(CloningProcess& process)
{
    auto* copy = static_cast<@Class*>(@Class_CreateObject());
    NiExtraDataController::CopyMemberData(copy, process);
@CopyIndex    return copy;
}

void @Class::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiExtraDataController::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
@ShowIndex}

void @Class::LoadBinary(NiStream& stream)
{
    NiExtraDataController::LoadBinary(stream);
@LoadIndex@LegacyID}
@Link@Indexed
NiInterpolator* @Class::GetInterpolatorAtIndex(unsigned short)
{
@Pose}

void @Class::SetInterpolatorForTarget(NiInterpolator* interp, unsigned short)
{
    auto* pose = interp ? static_cast<Ni@KindInterpolator*>(interp->DynamicCast(&Ni@KindInterpolator::ms_RTTI)) : nullptr;
@SetPose}

NiBlendInterpolator* @Class::GetBlendInterpolator(
    unsigned short, bool manager, bool, float threshold, unsigned char size)
{
    return new NiBlend@KindInterpolator(manager, threshold, size);
}

bool @Class::ControlsTransform(NiInterpolator* interp, unsigned short) const
{
    return interp->Is@ValueValueSupported();
}

void @Class::Update(NiUpdateData& update)
{
    if (m_uiObjectFlags & 0x20)
        m_fScaledTime = NiInterpController_INVALID_TIME;
    else if (DontDoUpdate(update.fTime) &&
             (!m_spInterpolator.m_pObject || !m_spInterpolator.m_pObject->AlwaysUpdate()))
        return;

    @Result value;
    if (!m_spInterpolator.m_pObject ||
        !m_spInterpolator.m_pObject->Update@Value(m_fScaledTime, m_pkTarget, value))
        return;
    auto* data = static_cast<@Data*>(m_spExtraData.m_pObject);
    if (!data)
        return;
@Write}
'''

# A4EB50 and A4ED50 read X, Y and Z before allocating or updating a pose.
POINT = '''    auto* data = static_cast<NiFloatsExtraData*>(m_spExtraData.m_pObject);
    NiPoint3 value;
    value.x = data->GetValueAt(static_cast<unsigned>(m_iFloatsExtraDataIndex));
    value.y = data->GetValueAt(static_cast<unsigned>(m_iFloatsExtraDataIndex) + 1);
    value.z = data->GetValueAt(static_cast<unsigned>(m_iFloatsExtraDataIndex) + 2);
'''


def concrete(cls, kind, indexed):
    point = kind == 'Point3'
    data = 'NiFloatsExtraData' if indexed else 'Ni' + kind + 'ExtraData'
    pose_size, blend_size = {'Float': ('0x18', '0x34'), 'Color': ('0x24', '0x44'),
                             'Point3': ('0x20', '0x40')}[kind]
    parts = dict(Class=cls, Kind=kind, Data=data, Size='0x48' if indexed else '0x40',
                 InterpBytes=pose_size, BlendSize=blend_size, Value='ColorA' if kind == 'Color' else kind,
                 Result={'Point3': 'NiPoint3', 'Color': 'NiColorA', 'Float': 'float'}[kind],
                 Link='' if point else LEGACY_LINK, Indexed=INDEX_METHODS if indexed else '',
                 LegacyID='' if point else '''    if (stream.m_uiNifFileVersion < 0x0a010068)
        stream.ReadLinkID();
''', CopyIndex='', ShowIndex='', LoadIndex='', Additional='')
    if indexed:
        parts.update(Additional='''
#include <cstdio>
#include <cstring>
void* __cdecl _NiMalloc_00aa1070(unsigned);
void __cdecl _NiFree_00aa10f0(void*);
static_assert(offsetof(@Class, m_iFloatsExtraDataIndex) == 0x40);
static_assert(offsetof(@Class, m_kCtlrID) == 0x44);
''', CopyIndex='    copy->m_iFloatsExtraDataIndex = m_iFloatsExtraDataIndex;\n',
                     LoadIndex='    FnvStartup::ReadStreamValue(stream, m_iFloatsExtraDataIndex);\n',
                     ShowIndex='''    AppendViewerString(*strings, NiGetViewerString_00a7d4d0("m_iFloatsExtraDataIndex", m_iFloatsExtraDataIndex));
''')
    if point:
        parts.update(Pose=POINT + '    return new NiPoint3Interpolator(value);\n',
                     SetPose=POINT + '    pose->SetPoseValue(value);\n',
                     Write='''    data->SetValue(static_cast<unsigned>(m_iFloatsExtraDataIndex), value.x);
    data->SetValue(static_cast<unsigned>(m_iFloatsExtraDataIndex) + 1, value.y);
    data->SetValue(static_cast<unsigned>(m_iFloatsExtraDataIndex) + 2, value.z);
''')
    else:
        if indexed:
            field = 'GetValueAt(static_cast<unsigned>(m_iFloatsExtraDataIndex))'
            parts['Write'] = '    data->SetValue(static_cast<unsigned>(m_iFloatsExtraDataIndex), value);\n'
        else:
            field = 'm_kColorA' if kind == 'Color' else 'm_fValue'
            parts['Additional'] = 'static_assert(offsetof(@Data, ' + field + ') == 0xc);\n'
            parts['Write'] = '    data->SetColor(value);\n' if kind == 'Color' else '    data->m_fValue = value;\n'
        read = 'static_cast<@Data*>(m_spExtraData.m_pObject)->' + field
        parts['Pose'] = '''    void* p = NiMemObject::operator new(sizeof(Ni@KindInterpolator));
    return p ? ::new (p) Ni@KindInterpolator(''' + read + ''') : nullptr;
'''
        parts['SetPose'] = '    pose->Set@KindValue(' + read + ');\n'
    if kind == 'Color':
        parts['Additional'] = '#include "NiColorData.h"\n' + parts['Additional']
    result = BODY
    for key, value in reversed(list(parts.items())):
        result = result.replace('@' + key, value)
    if '@' in result:
        raise ValueError('Incomplete extra data controller ' + cls)
    return result


def extra_controllers(text, path):
    if path == ANIM + 'niextradatacontroller.cpp':
        check_functions(text, 'a571a0 a57400 a57100 a57330 a57420 a57150 a571e0 a57380')
        return '#include "fnv_win32_extra_controller.inl"\n'
    if path == 'include/NiExtraDataController.h':
        return block(text, 'public:\n', '    NiFixedString m_kExtraDataName;', BASE_DECL)
    if path == 'include/NiObjectNET.h':
        return edit(text, '    void RefreshExtraData();\n', '')
    if path == 'src/gamebryo2.2/corelibs/nimain/niobjectnet.cpp':
        text = block(text, '// Looks up extra data by name on the target NiAVObject',
                     '// @fnv 0x00a5b950', '')
        return block(text, 'extern char const* const g_011f3e6c_arg1;', 'struct VStream\n', '')
    if path == 'src/staging/blk_00a40000_o2.cpp':
        text = block(text, 'namespace fnv_00a411f0 {', '// @fnv 0x00a42050', '')
        text = block(text, 'class NiObjectBase572\n', '#include "fnv_ni_stream_reads.h"', '')
        return block(text, 'void __cdecl FUN_00a57130(int a1);', '// @fnv 0x00a420e0', '')
    if path == ANIM + 'nitransformdata.cpp':
        # Only the six controller entries following the native transform data.
        split = text.index('// @fnv 0x00a4ead0')
        check_functions(text[split:], 'a4ead0 a4eb10 a4eb40 a4eaa0 a4eaf0 a4eb00')
        return text[:split]
    for cls, (index, kind, entries) in TYPES.items():
        indexed = cls.startswith('NiFloats')
        if path == SDM:
            factory = cls + '_CreateObject'
            text = edit(text, f'void {factory}();', f'NiObject* __cdecl {factory}();')
            text = edit(text, f'FUN_00a64900(s_sz{index}, {factory});',
                        f'NiStream::RegisterObjectLoader(s_sz{index}, {factory});')
            text = edit(text, f'NiStream_UnregisterLoader(s_sz{index});',
                        f'NiStream::UnregisterObjectLoader(s_sz{index});')
        if path == 'include/' + cls + '.h':
            decl = COMMON_DECL
            if kind != 'Point3':
                decl += '    void LinkObject(NiStream&) override;\n'
            return block(text, '{\npublic:\n', '};', '{\n' + decl + (INDEX_DECL if indexed else ''))
        if path == ANIM + cls.lower() + '.cpp':
            check_functions(text, entries)
            # E8C820 is a separate renderer implementation in the same unit.
            tail = ''
            if kind == 'Point3':
                vec = text.index('struct Vec12 {')
                tail = text[vec:text.index('};', vec) + 2] + '\n' + text[text.index('#include "fnv_asm_helpers.h"'):]
            return concrete(cls, kind, indexed) + '\n' + tail
    return text
