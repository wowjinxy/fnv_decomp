"""Win32 transform blend: PC 0109750C, not the tread or accumulation layouts."""
from x86_doors import block, edit
from x86_blend_loaders import ANIM, SDM, check_functions

TRANSFORM = ANIM + 'niblendtransforminterpolator.cpp'
SINGLE = ANIM + 'niblendtransforminterpolator_decl_variant.cpp'
MULTI = ANIM + 'nimultitargettransformcontroller.cpp'
STORAGE = ANIM + 'nimultitargettransformcontroller_noehsc_variant.cpp'
STAGE = 'src/staging/blk_00a40000_o2'


def blend_transform(text, path):
    if path == SDM:
        factory = 'NiBlendTransformInterpolator_CreateObject'
        if 'static const char s_sz07[] = "NiBlendTransformInterpolator";' not in text:
            raise ValueError('Review transform registration')
        text = edit(text, f'void {factory}();', f'NiObject* __cdecl {factory}();')
        return edit(text, f'FUN_00a64900(s_sz07, {factory});',
                    f'NiStream::RegisterObjectLoader(s_sz07, {factory});')
    if path == 'include/NiBlendTransformInterpolator.h':
        return block(text, '    NiBlendTransformInterpolator() throw();', '    bool StoreSingleValue(', '''    static const NiRTTI ms_RTTI;
    NiBlendTransformInterpolator();
    NiBlendTransformInterpolator(bool managed, float threshold, unsigned char count);
    ~NiBlendTransformInterpolator() override = default;
    const NiRTTI* GetRTTI() const override;
    NiObject* MakeClone(CloningProcess&) override;
    void LoadBinary(NiStream&) override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    bool UpdateTransform(float, NiObjectNET*, NiQuatTransform&) override;
    bool IsTransformValueSupported() const override;
    bool BlendValues(float, NiObjectNET*, NiQuatTransform&);
''')
    if path in (STAGE + '.cpp', STAGE + '_noehsc_variant.cpp'):
        # The neighboring tread constructor still needs its own base import.
        text = edit(text, 'extern int DAT_0109750c;\n', '', 2 if path == STAGE + '.cpp' else 1)
        return block(text, 'struct FUN_00a409b0_class',
                     'namespace fnv_00a411f0 {' if path == STAGE + '.cpp' else 'float NiInterpScalar_Linear(', '')
    if path == TRANSFORM:
        check_functions(text, 'a41110 a40a40 a40a20 a40980 a40a50 a40ab0 a41170 a40aa0 a40c10')
        text = text[text.index('// @fnv 0x00a41110'):text.index('struct FUN_00a40a40_shell')]
        text = edit(text, 'NiBlendTransformInterpolator::Update(', 'NiBlendTransformInterpolator::UpdateTransform(')
        text = edit(text, 'UpdateAccumulatedTransform(', 'StoreSingleValue(')
        text = edit(text, 'UpdateSingleInterpolator(', 'BlendValues(')
        return '#include "fnv_win32_blend_transform.inl"\n\n' + text
    if path == SINGLE:
        check_functions(text, 'a40b30')
        text = '#include "fnv_win32_transform_channels.h"\n' + text[text.index('// @fnv 0x00a40b30'):]
        text = edit(text, 'DAT_0109696c', 'INVALID_TIME')
        text = edit(text, 'Invalidate850(', 'TransformChannels::Invalidate(', 2)
        text = edit(text, 'kValue.qy != DAT_010241b0', 'kValue.qy != -FLT_MAX')
        return block(text, '            NiQuaternion rotation =', '        }\n        return true;', '''            auto rotation = TransformChannels::Rotation(kValue);
            rotation.MakeUnitLength();
            TransformChannels::Store(kValue, rotation);
''')
    if path == MULTI:
        return controller(text)
    if path == STORAGE:
        return storage(text)
    return text


def controller(text):
    # A2FF70 is MSVC's vector deleting destructor, emitted by the new[] site.
    text = block(text, 'void __fastcall DestroyInterpolatorArray(', '// @fnv 0x00a30070', '''#include "fnv_native_allocator.h"
#include "niblendinterpolator_types_NiCloningProcess.h"
void __cdecl FUN_00aa1460(void*, unsigned int);
void __fastcall CopyTimeControllerMembers(NiTimeController*, int, NiTimeController*, CloningProcess&);

''')
    # A2F8A0 is a tail jump to A6CFE0. Use the compiled time controller
    # provider and the A53C30 pointer table, not a string-keyed view.
    text = edit(text, 'self->NiInterpController::CopyMemberData(pkDest, *kCloning);',
                'CopyTimeControllerMembers(self, 0, pkDest, *kCloning);')
    text = edit(text, 'class ShaderBufferRecord;', '')
    text = block(text, '    ShaderBufferRecord* pkClone = 0;', '    unsigned short m_usPassCountLocal', '''    NiObject* pkClone = nullptr;
    kCloning->m_pCloneMap->GetAt(self, pkClone);
    auto* pkDest = static_cast<NiMultiTargetTransformController*>(pkClone);

''')
    text = block(text, '            bool bFound = ((NiTStringPointerMap<ShaderBufferRecord*>*)',
                 '            pkDest->m_ppTargetObjects[us]',
                 '            bool bFound = kCloning->m_pCloneMap->GetAt(self->m_ppTargetObjects[us], pkClone);\n')
    text = block(text, '    reinterpret_cast<void (__thiscall*)(NiMultiTargetTransformController*, NiMultiTargetTransformController*,',
                 '    return clone;', '    NiMultiTargetTransformController_CopyMembers(self, 0, clone, process);\n')
    for dest in ('pkDest', 'self'):
        text = edit(text, 'reinterpret_cast<void (__thiscall*)(NiMultiTargetTransformController*, '
                    f'unsigned short)>(&ResizeTargets)({dest}, self->m_usNumInterps);',
                    f'{dest}->AllocateStorage(self->m_usNumInterps);')
    text = block(text, '        reinterpret_cast<void (__thiscall*)(NiBlendTransformInterpolator*', '\n    }',
                 '        self->m_pkBlendInterpolators[us].CopyMembers(&pkDest->m_pkBlendInterpolators[us], *kCloning);')
    text = edit(text, 'void NiFree(void*);', '')
    return edit(text, '    NiFree(self->m_ppTargetObjects);', '    _NiFree_00aa10f0(self->m_ppTargetObjects);')


def storage(text):
    check_functions(text, 'a2feb0 a30160')
    text = block(text, 'extern MemoryManager _g_memoryManager;', '// @fnv 0x00a2feb0',
                 '''#include "fnv_native_allocator.h"
#include <cstring>
static_assert(sizeof(NiMultiTargetTransformController) == 0x40);
static_assert(offsetof(NiMultiTargetTransformController, m_pkBlendInterpolators) == 0x34);
static_assert(offsetof(NiMultiTargetTransformController, m_ppTargetObjects) == 0x38);
static_assert(offsetof(NiMultiTargetTransformController, m_usNumInterps) == 0x3c);

''')
    text = block(text, '    m_pkBlendInterpolators = (NiBlendTransformInterpolator*)new BlendInterp',
                 '// @fnv 0x00a30160', '''    m_pkBlendInterpolators = new NiBlendTransformInterpolator[usCount];
    for (unsigned short i = 0; i < usCount; ++i)
        m_pkBlendInterpolators[i].NiRefObject::IncRefCount();
    const auto bytes = usCount * sizeof(*m_ppTargetObjects);
    m_ppTargetObjects = static_cast<NiAVObject**>(_NiMalloc_00aa1070(bytes));
    std::memset(m_ppTargetObjects, 0, bytes);
}

''')
    return block(text, '    delete[] (FUN_00a409b0_class*)', '\n}', '''    delete[] m_pkBlendInterpolators;
    m_pkBlendInterpolators = new NiBlendTransformInterpolator[m_usNumInterps];
    for (unsigned short i = 0; i < m_usNumInterps; ++i)
        m_pkBlendInterpolators[i].NiRefObject::IncRefCount();
    std::memset(m_ppTargetObjects, 0, m_usNumInterps * sizeof(*m_ppTargetObjects));''')
