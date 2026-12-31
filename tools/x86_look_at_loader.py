"""Win32 look-at loader, RTTI and interpolator dispatch."""
from x86_doors import block, edit
from x86_interpolator import LOOK, ANIM

SDM = ANIM + 'nianimationsdm.cpp'
DTOR = ANIM + 'nilookatinterpolator_noehsc_variant.cpp'
LEGACY = 'src/staging/blk_00a40000_o2.cpp'


def look_at_loader(text, path):
    if path == SDM:
        text = edit(text, 'void NiLookAtInterpolator_CreateObject();',
                    'NiObject* __cdecl NiLookAtInterpolator_CreateObject();')
        return edit(text, 'FUN_00a64900(s_sz40, NiLookAtInterpolator_CreateObject);',
                    'NiStream::RegisterObjectLoader(s_sz40, NiLookAtInterpolator_CreateObject);')
    if path == 'include/NiLookAtInterpolator.h':
        text = edit(text, '    void* __thiscall FUN_00a4c5c0(unsigned int flags);',
                    '    static const NiRTTI ms_RTTI;')
        return edit(text, '    void __thiscall GetItemsRange(float* fBeginKeyTime, float* fEndKeyTime);', '')
    if path == LEGACY:
        text = edit(text, 'extern const NiRTTI DAT_011f3f90;', '')
        return '#include "NiLookAtInterpolator.h"\n' + edit(
            text, '&DAT_011f3f90, track', '&NiLookAtInterpolator::ms_RTTI, track')
    if path == DTOR:
        text = edit(text, 'extern "C" char* g_StaticFixedString_011f49e0;', '')
        return edit(text, 'm_kLookAtName = *(NiFixedString*)&g_StaticFixedString_011f49e0;',
                    'm_kLookAtName = NiFixedString();')
    if path != LOOK:
        return text
    text = block(text, 'extern "C" void* g_011f3f90;\n\n// @fnv 0x00a4be10', '// @fnv 0x00a4b8d0', TYPE)
    text = edit(text, 'void* __cdecl NiLookAtInterpolator_CreateObject()',
                'NiObject* __cdecl NiLookAtInterpolator_CreateObject()')
    text = block(text, 'extern "C" const float g_01098b04;', 'struct A4BC40Transform\n', RANGE)
    text = block(text, 'struct Arg_b9286\n', '// LoadBinary: base interpolator data', VIEW)
    text = edit(text, 'extern char* DAT_011f49e0;\nextern char* DAT_0109b220;', '')
    return block(text, '    char* s = fnv_00a4c4b0::DAT_011f49e0;', '    (S_00a4c4b0_Xform&)',
                 '    pkDest->m_kLookAtName = NiFixedString();\n')


TYPE = '''
#include "NiAVObject.h"
#include "NiRTTI.h"
#include "NiViewerStrings.h"
#include <cfloat>
static_assert(sizeof(NiLookAtInterpolator) == 0x44);
static_assert(offsetof(NiLookAtInterpolator, m_pkLookAt) == 0x10);
static_assert(offsetof(NiLookAtInterpolator, m_kLookAtName) == 0x14);
static_assert(offsetof(NiLookAtInterpolator, m_aspInterpolators) == 0x38);
// 00FB5080: 011F3F90 -> NiInterpolator at 011F4200.
const NiRTTI NiLookAtInterpolator::ms_RTTI("NiLookAtInterpolator", &NiInterpolator::ms_RTTI);
const NiRTTI* NiLookAtInterpolator::GetRTTI() const { return &ms_RTTI; }

// Table 01098B0C, slot 46 -> 00B606E0.
bool NiLookAtInterpolator::IsTransformValueSupported() const
{
    return true;
}

'''


RANGE = '''
// 00A4B930: ignore constant children. Only a completely unchanged
// sentinel pair is normalized to the empty range.
void NiLookAtInterpolator::GetInterpolatorTimeRange(float& first, float& last) const
{
    first = FLT_MAX;
    last = -FLT_MAX;
    for (auto* item : m_aspInterpolators) {
        if (!item)
            continue;
        float a, b;
        item->GetInterpolatorTimeRange(a, b);
        if (a != b) {
            if (first > a) first = a;
            if (last < b) last = b;
        }
    }
    if (first == FLT_MAX && last == -FLT_MAX)
        first = last = 0.0f;
}

// 00A4BAE0 expects a target. It drops that target only on success.
bool NiLookAtInterpolator::PrepareForSequence()
{
    const char* name = m_pkLookAt->m_kName.m_kHandle;
    if (name) {
        m_kLookAtName = NiFixedString(name);
        m_pkLookAt = nullptr;
        return true;
    }
    m_kLookAtName = NiFixedString();
    return false;
}

'''

VIEW = '''
// 00A4C780: the parent and transform both contribute their own lines.
void NiLookAtInterpolator::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiInterpolator::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    AppendViewerString(*strings, NiGetViewerString_00a7d5a0("m_pkLookAt", m_pkLookAt));
    m_kTransformValue.GetViewerStrings(strings);
    for (auto* item : m_aspInterpolators)
        if (item)
            item->GetViewerStrings(strings);
}

void NiLookAtInterpolator::SetLookAtName(const NiFixedString& name)
{
    m_kLookAtName = name;
}

'''
