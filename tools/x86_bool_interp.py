"""PC NiBoolInterpolator / NiBoolTimelineInterpolator native stream ownership."""
from x86_bool_data import ANIM, EMITTER, SDM
from x86_doors import block, edit

BOOL = ANIM + 'niboolinterpolator.cpp'
TIMELINE = ANIM + 'nibooltimelineinterpolator.cpp'
MODIFIER = 'src/gamebryo2.2/corelibs/niparticle/nipsysmodifierboolctlr_o2_variant.cpp'


def bool_interp(text, path):
    if path == SDM:
        for tag, name, fn in (('10', 'NiBoolInterpolator', 'NiBoolInterpolator_CreateObject'),
                              ('11', 'NiBoolTimelineInterpolator', 'CreateBoolInterpolator')):
            if f'static const char s_sz{tag}[] = "{name}";' not in text:
                raise ValueError('Review Boolean interpolator loader')
            text = edit(text, f'void {fn}();', f'NiObject* __cdecl {name}_CreateObject();')
            text = edit(text, f'FUN_00a64900(s_sz{tag}, {fn});',
                        f'NiStream::RegisterObjectLoader(s_sz{tag}, {name}_CreateObject);')
        return text
    if path == 'include/NiBoolInterpolator.h':
        text = edit(text, '    bool m_bBoolValue;', '    unsigned char m_bBoolValue; // 2: invalid')
        text = edit(text, '    NiBoolInterpolator() throw();',
                    '    static const NiRTTI ms_RTTI;\n    NiBoolInterpolator() throw();')
        for decl in ('virtual void GetInterpolatorTimeRange(float& arBeginKeyTime, float& arEndKeyTime) const;',
                     'virtual void LinkObject(NiStream& arStream);', 'NiStream* LinkObject(NiStream*);',
                     'bool __thiscall RegisterStreamables_00a3c5b0(NiStream*);'):
            text = edit(text, '    ' + decl + '\n', '')
        return text
    if path == 'include/NiBoolTimelineInterpolator.h':
        text = block(text, '    virtual ~NiBoolTimelineInterpolator()', '    unsigned int m_uiPreviousIdx', '''    ~NiBoolTimelineInterpolator() throw() override;
    static const NiRTTI ms_RTTI;
    const NiRTTI* GetRTTI() const override;
    NiObject* MakeClone(CloningProcess&) override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    bool UpdateBool(float, NiObjectNET*, bool&) override;

''')
        return edit(text, 'bool m_bPreviousValue;', 'unsigned char m_bPreviousValue;')
    if path in (EMITTER, MODIFIER, ANIM + 'niboolinterpcontroller.cpp'):
        kind = 'char' if path == EMITTER else 'unsigned int'
        text = edit(text, f'extern {kind} DAT_011f404c;', '')
        if path == EMITTER:
            text = edit(text, 'C040Has(C040Owner* o, void* p)', 'C040Has(C040Owner* o, const void* p)')
        return edit(text, '&DAT_011f404c', '&NiBoolInterpolator::ms_RTTI')
    if path == ANIM + 'nipoint3interpcontroller.cpp':
        if not text.rstrip().endswith('unk14 = 0;\n    return this;\n}'):
            raise ValueError('Review A53280 tail')
        return text[:text.index('extern unsigned int DAT_011f404c;')]
    if path == TIMELINE:
        if not text.rstrip().endswith('NiBoolInterpolator::CopyMembers(p, cloning);\n    return p;\n}'):
            raise ValueError('Review timeline clone tail')
        text = text[:text.index('void __cdecl j_j_j_nullsub_3();')]
        text = block(text, 'extern "C" void* NiBoolTimelineInterpolator_ms_RTTI;', 'struct BoolKey',
                     '#include "fnv_win32_bool_timeline.inl"\n\n')
        text = edit(text, 'NiBoolTimelineInterpolator::EvaluateBoolAtTime(float time, void*, bool& out)',
                    'NiBoolTimelineInterpolator::UpdateBool(float time, NiObjectNET*, bool& out)')
        text = text.replace('reinterpret_cast<unsigned char&>(m_bPreviousValue)', 'm_bPreviousValue')
        text = edit(text, 'reinterpret_cast<unsigned char&>(NiBoolInterpolator::m_bBoolValue)', 'm_bBoolValue')
        return edit(text, 'DAT_0109a914', '2', 2)
    if path != BOOL:
        return text
    text = block(text, '// @fnv 0x00a53070', '// @fnv 0x00a53080', '')
    text = block(text, '// These base overrides', 'inline void NiBoolData::DecrementRefCount()', '')
    text = block(text, '// The shared class inherits IsPoseValue', '// @fnv 0x00a53220',
                 '''inline NiPointer<NiBoolData>::~NiPointer()
{
    if (m_pObject)
        m_pObject->DecrementRefCount();
}

#include "fnv_win32_bool_interp.inl"

''')
    text = edit(text, 'reinterpret_cast<bool (__thiscall*)(const NiKeyBasedInterpolator*, NiObject*)>'
                '(&bhkCharacterProxy_IsEqual)(this, pkObject)', 'NiObject::IsEqual(pkObject)')
    text = block(text, 'void __cdecl NiCollisionObject_CopyMembers();', '// @fnv 0x00a53590', '')
    text = block(text, '// Supply the existing Read template', 'struct BKey', '')
    text = text.replace('extern unsigned char DAT_0109a914;', '')
    text = text.replace('reinterpret_cast<unsigned char&>(m_bBoolValue)', 'm_bBoolValue')
    return edit(text, 'DAT_0109a914', '2', 3)
