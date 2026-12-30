"""Win32 blend construction and scalar loaders, after normalization bindings."""
import re
from x86_doors import block, edit
from x86_blend_weights import ANIM, BLEND, EMITTER, HEADER
from x86_float_interp import SDM, MORPH_VIEW, RATE

ITEM = 'niblendinterpolator_types_NiBlendInterpolator__InterpArrayItem.h'
CTOR = ANIM + 'niblendinterpolator_ehsc_noehsc_variant.cpp'
COPY = ANIM + 'niblendinterpolator_noehsc_variant.cpp'
MANAGER = ANIM + 'nicontrollermanager.cpp'
FLOAT = ANIM + 'niblendfloatinterpolator.cpp'
BOOL = ANIM + 'niblendboolinterpolator.cpp'
FLOAT_HEADER = 'include/NiBlendFloatInterpolator.h'
BOOL_HEADER = 'include/NiBlendBoolInterpolator.h'
CLASSES = (
    ('Float', '04', 'CreateNiBlendFloatInterpolator', 'm_fFloatValue', '-FLT_MAX', '550'),
    ('Bool', '02', 'NiBlendBoolInterpolator_CreateObject', 'm_bBoolValue', '2', '410'),
)


def check_functions(text, expected):
    if re.findall(r'^// @fnv 0x00(\w+)', text, re.M) != expected.split():
        raise ValueError('Review blend interpolator unit before replacing PC methods')


def blend_loaders(text, path):
    # Slot 57 is a channel query, not an additional derived virtual.
    if path in ('include/NiBlendColorInterpolator.h', 'include/NiBlendPoint3Interpolator.h',
                'include/NiBlendQuaternionInterpolator.h'):
        channel = path[len('include/NiBlend'):-len('Interpolator.h')]
        query = 'ColorA' if channel == 'Color' else channel
        return edit(text, 'virtual bool ControlsTransform(NiInterpolator* interpolator);',
                    f'bool InterpolatorIsCorrectType(NiInterpolator* input) override '
                    f'{{ return input->Is{query}ValueSupported(); }}')
    if path in ('include/NiBlendTransformInterpolator.h', 'include/NiBlendAccumTransformInterpolator.h',
                'include/BSBlendTreadTransfInterpolator.h'):
        return edit(text, 'public:\n', '''public:
    bool InterpolatorIsCorrectType(NiInterpolator* input) override { return input->IsTransformValueSupported(); }
''')
    if path == HEADER:
        text = edit(text, '    NiBlendInterpolator(bool onlyUseHighestWeight,', '''    static const NiRTTI ms_RTTI;
    static unsigned char ms_ucArrayGrowBy;
    const NiRTTI* GetRTTI() const override;
    bool RegisterStreamables(NiStream&) override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    void Collapse() override;
    void SetActiveTimeRange(float, float) override;
    NiBlendInterpolator();
    NiBlendInterpolator(bool managerControlled,''')
        text = edit(text, '    virtual bool ControlsTransform(NiInterpolator* interpolator);',
                    '    virtual bool InterpolatorIsCorrectType(NiInterpolator*) = 0;')
        return edit(text, 'void CopyMembers(void* pkDest, void* kCloning);',
                    'void CopyMembers(NiBlendInterpolator* dest, CloningProcess& process);')
    if path == ANIM + ITEM:
        return edit(text, '    NiPointer<NiInterpolator> m_spControllerInterpolator;', '''    static void* operator new[](size_t bytes);
    static void operator delete[](void* memory) noexcept;
    NiPointer<NiInterpolator> m_spControllerInterpolator;''')
    if path == CTOR:
        check_functions(text, 'a370b0')
        return '''#include "niblendinterpolator_types_NiBlendInterpolator.h"
#include "niblendinterpolator_types_NiBlendInterpolator__InterpArrayItem.h"
#include "fnv_win32_blend_storage.inl"
'''
    if path == COPY:
        check_functions(text, 'a37510 a37690 a37980')
        return block(text, 'struct CloneInterpItem', 'void LoadBlendInterpolatorItem(',
                     '#include "fnv_win32_blend_copy.inl"\n\n')
    if path == BLEND:
        check_functions(text, 'a371f0 a36bd0 a36970 a36a90 a36e80 a37170 a37260 a36960 a36dc0 a36e10 '
                              'a36f80 a36fd0 a370a0 a36f10 a378d0 a377b0 a38080 a37ec0 a37670')
        text = block(text, 'extern int DAT_0109697c;', '#include <cfloat>', '')
        text = block(text, 'extern const char* const g_011f371c_arg1;', '// @fnv 0x00a378d0',
                     '#include "fnv_win32_blend_base.inl"\n\n')
        text = block(text, 'struct InterpolatorRegistry;', '// @fnv 0x00a37ec0', '')
        return text[:text.index('// The engine replaces the global deallocation function')]
    if path == ANIM + 'bsblendtreadtransfinterpolator.cpp':
        return edit(text, 'CopyMembers(pkObject, &kCloning);', 'CopyMembers(pkObject, kCloning);')
    if path == ANIM + 'niblendquaternioninterpolator.cpp':
        return edit(text, 'NiBlendInterpolator::CopyMembers(pkObject, kCloning);',
                    'NiBlendInterpolator::CopyMembers(static_cast<NiBlendInterpolator*>(pkObject), '
                    '*static_cast<CloningProcess*>(kCloning));')
    if path == SDM:
        for kind, index, factory, *_ in CLASSES:
            if f'static const char s_sz{index}[] = "NiBlend{kind}Interpolator";' not in text:
                raise ValueError('Review blend loader association')
            text = edit(text, f'void {factory}();', f'NiObject* __cdecl {factory}();')
            text = edit(text, f'FUN_00a64900(s_sz{index}, {factory});',
                        f'NiStream::RegisterObjectLoader(s_sz{index}, {factory});')
        return text
    if path in (FLOAT_HEADER, BOOL_HEADER, FLOAT, BOOL):
        info = CLASSES[int(path in (BOOL_HEADER, BOOL))]
        if path.startswith('include/'):
            return scalar_header(text, info[0])
        return scalar(text, *info)
    return consumers(text, path)


def scalar_header(text, kind):
    cls = f'NiBlend{kind}Interpolator'
    text = edit(text, 'public:\n', f'''public:
    static const NiRTTI ms_RTTI;
    {cls}();
    const NiRTTI* GetRTTI() const override;
    NiObject* MakeClone(CloningProcess&) override;
    void SaveBinary(NiStream&) override;
    bool IsEqual(NiObject*) const override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    bool Is{kind}ValueSupported() const override;
    bool InterpolatorIsCorrectType(NiInterpolator*) override;
''')
    text = block(text, '    bool Update(float', '    bool '+('StoreSingleValue' if kind == 'Bool' else 'UpdateAccumulatedTransform'), '')
    if kind == 'Bool':
        text = block(text, '    unsigned char FindHighestWeightIndex();', '    unsigned char m_bBoolValue;', '')
    return text


def scalar(text, kind, index, factory, field, invalid, fmt):
    cls = f'NiBlend{kind}Interpolator'
    common = f'''#include "NiRTTI.h"
#include "NiViewerStrings.h"
#include "NiBinaryStream.h"
#include "{ITEM}"
#include <cfloat>
static_assert(sizeof({cls}) == 0x34 && offsetof({cls}, {field}) == 0x30);
const NiRTTI {cls}::ms_RTTI("{cls}", &NiBlendInterpolator::ms_RTTI);
const NiRTTI* {cls}::GetRTTI() const {{ return &ms_RTTI; }}
{cls}::{cls}() : {field}({invalid}) {{}}
{cls}::{cls}(bool managed, float threshold, unsigned char count)
    : NiBlendInterpolator(managed, threshold, count), {field}({invalid}) {{}}

NiObject* __cdecl {factory}() {{ return new {cls}; }}
bool {cls}::Is{kind}ValueSupported() const {{ return true; }}
bool {cls}::InterpolatorIsCorrectType(NiInterpolator* input)
{{
    return input->Is{kind}ValueSupported();
}}

NiObject* {cls}::MakeClone(CloningProcess& process)
{{
    auto* dest = new {cls};
    NiBlendInterpolator::CopyMembers(dest, process);
    dest->{field} = {field};
    return dest;
}}

bool {cls}::IsEqual(NiObject* other) const
{{
    return NiBlendInterpolator::IsEqual(other) && {field} == static_cast<{cls}*>(other)->{field};
}}

void {cls}::LoadBinary(NiStream& stream)
{{
    NiBlendInterpolator::LoadBinary(stream);
    auto* in = stream.m_pkIstr;
    unsigned width = sizeof({field});
    in->m_uiAbsoluteCurrentPos += in->m_pfnRead(in, &{field}, width, &width, 1);
}}
void {cls}::SaveBinary(NiStream& stream)
{{
    NiBlendInterpolator::SaveBinary(stream);
    auto* out = stream.m_pkOstr;
    unsigned width = sizeof({field});
    out->m_uiAbsoluteCurrentPos += out->m_pfnWrite(out, &{field}, width, &width, 1);
}}
void {cls}::GetViewerStrings(NiViewerStringsArray* strings)
{{
    NiBlendInterpolator::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    AppendViewerString(*strings, NiGetViewerString_00a7d{fmt}("{field}", {field}));
}}
'''
    if kind == 'Float':
        check_functions(text, 'a40810 a40870 a40640 a406c0 a40560 a40520 a40580 a405b0 a405e0 a408b0 a408f0 a405f0')
        text = block(text, '#include "niblendfloatinterpolator_types_', '// Updates the blend interpolator', common + '\n')
        text = block(text, '__forceinline void ReadFloat(', '// @fnv 0x00a40640', '')
        text = text[:text.index('// Returns whether the source interpolator')]
        text = edit(text, 'if (!item.m_spControllerInterpolator ||', 'if (!item.m_spControllerInterpolator.m_pObject ||')
        text = edit(text, ' = m_pkInterpArray[i].m_spControllerInterpolator;',
                    ' = m_pkInterpArray[i].m_spControllerInterpolator.m_pObject;')
        text = edit(text, 'DAT_0109a918', '-FLT_MAX', 4)
    else:
        check_functions(text, 'a56880 a565a0 a565c0 a568e0 a56560 a565f0 a56620 a56630 a56650 a566a0 a56920 a56960 a56710')
        text = block(text, 'extern float DAT_0109696c;', '// @fnv 0x00a56880', common + '\n')
        text = block(text, '// @fnv 0x00a565a0', '// @fnv 0x00a566a0', '')
        text = block(text, '// @fnv 0x00a56920', 'inline bool GetUpdateTimeForItem(', '')
        text = edit(text, ' = item.m_spControllerInterpolator;', ' = item.m_spControllerInterpolator.m_pObject;')
        text = edit(text, 'kItem.m_spControllerInterpolator &&', 'kItem.m_spControllerInterpolator.m_pObject &&')
        text = edit(text, 'kItem.m_spControllerInterpolator->', 'kItem.m_spControllerInterpolator.m_pObject->')
        text = edit(text, 'DAT_0109a914', '2', 2)
    text = edit(text, 'DAT_0109696c', '-FLT_MAX', 2)
    return edit(text, f'{cls}::Update(', f'{cls}::Update{kind}(')


def consumers(text, path):
    if path == MANAGER:
        # A2E570 matches an active sequence by the first word of each 16-byte
        # controlled block. The existing helper calls this a binding ID.
        return text + '''
#include "fnv_win32_blend_view.h"
namespace FnvBlendView {
NiObject* current = nullptr;
NiObject* previous = nullptr;
bool FindName(NiInterpolator* child, const char*& name)
{
    static_assert(offsetof(NiControllerSequence, m_kName) == 8);
    if (!current)
        return false;
    auto* seq = FindItemByBindingId(static_cast<NiControllerManager*>(current), 0, reinterpret_cast<int>(child), true);
    if (!seq && previous)
        seq = FindItemByBindingId(static_cast<NiControllerManager*>(previous), 0, reinterpret_cast<int>(child), true);
    if (!seq)
        return false;
    name = seq->m_kName.m_kHandle;
    return true;
}
}
'''
    if path in ('src/staging/blk_004c0000_od.cpp', 'src/staging/blk_004c0000_od_ctx_variant.cpp'):
        for key, member in [('011f36f4', 'current'), ('011f36f8', 'previous')]:
            text = edit(text, f'extern int DAT_{key};', '')
            if 'ctx_variant' in path:
                text = edit(text, f'extern NiObject* DAT_{key};', '')
            text = text.replace('DAT_' + key, 'FnvBlendView::' + member)
        return '#include "fnv_win32_blend_view.h"\n' + text
    if path == 'src/fallout_shared/animation.cpp':
        text = edit(text, 'extern GlobalObjectO2_00a7b610 g_011f36fc;', '')
        text = edit(text, '(const NiRTTI*)&g_011f36fc', '&NiBlendInterpolator::ms_RTTI')
        return '#include "NiBlendInterpolator.h"\n' + text
    if path == ANIM + 'nicontrollersequence.cpp':
        text = edit(text, 'extern const int DAT_011f36fc;', '')
        text = edit(text, 'blend = blend->FUN_00653290(&DAT_011f36fc);',
                    'blend = reinterpret_cast<Blend*>(reinterpret_cast<NiObject*>(blend)->DynamicCast(&NiBlendInterpolator::ms_RTTI));')
        return '#include "NiBlendInterpolator.h"\n' + text
    if path == 'src/fallout/ai/actor.cpp':
        text = edit(text, ', DAT_011f3e58;', ';', 2)
        text = edit(text, ', g_011f3e58;', ';')
        for var in ('channel', 'value', 'pSequence'):
            key = 'g' if var == 'pSequence' else 'DAT'
            text = edit(text, f'NiObject_IsExactKindOf(&{key}_011f3e58, {var})',
                        f'{var} && reinterpret_cast<NiObject*>({var})->GetRTTI() == &NiBlendFloatInterpolator::ms_RTTI')
        return '#include "NiBlendFloatInterpolator.h"\n' + text
    if path == MORPH_VIEW:
        text = edit(text, 'extern NiRTTI DAT_011f3e58;', '')
        return '#include "NiBlendFloatInterpolator.h"\n' + edit(text, '&DAT_011f3e58', '&NiBlendFloatInterpolator::ms_RTTI')
    if path == RATE:
        return edit(text, 'extern GlobalObjectO2_00a7b610 g_011f3e58;', '#include "NiBlendFloatInterpolator.h"')
    if path == EMITTER:
        return emitter(text)
    return text


def emitter(text):
    text = block(text, 'struct NiBlendInterpolator;\nstruct FUN_00a40520', 'char* __cdecl _FUN_00a7d330(', '''// C1BB20 passes the first Boolean through to both constructors.
NiBlendInterpolator* __stdcall NiPSysEmitterCtlr_CreateBlendInterpolator(
    unsigned short index, bool managed, bool, float threshold, unsigned char size)
{
    if (index == 0)
        return new NiBlendFloatInterpolator(managed, threshold, size);
    if (index == 1)
        return new NiBlendBoolInterpolator(managed, threshold, size);
    return nullptr;
}

''')
    text = edit(text, 'extern GlobalObjectO2_00a7b610 DAT_011f407c;', '', 2)
    text = edit(text, 'extern char DAT_011f3e58;', '', 2)
    text = edit(text, 'reinterpret_cast<const NiRTTI*>(&DAT_011f407c)', '&NiBlendBoolInterpolator::ms_RTTI')
    text = edit(text, 'C040Has(pkInterp, &DAT_011f3e58)', 'C040Has(pkInterp, &NiBlendFloatInterpolator::ms_RTTI)')
    text = edit(text, 'NiObject_IsKindOf(&DAT_011f407c, pkInterp)', 'pkInterp && C040Has(pkInterp, &NiBlendBoolInterpolator::ms_RTTI)')
    for key, slot, kind in [('011f407c','Visibility','Bool'), ('011f3e58','Controller','Float')]:
        text = edit(text, f'NiObject_IsKindOf(&DAT_{key}, m_sp{slot}Interpolator)',
                    f'm_sp{slot}Interpolator.m_pObject->IsKindOfType(&NiBlend{kind}Interpolator::ms_RTTI)')
    return '#include "NiBlendFloatInterpolator.h"\n#include "NiBlendBoolInterpolator.h"\n' + text
