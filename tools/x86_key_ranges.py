"""Bind A3D930 and A3D630 to the two verified Win32 data tracks."""
from x86_bool_interp import ANIM, BOOL
from x86_doors import block, edit
from x86_key_release import CRT, OWNER

KEY = ANIM + 'nianimationkey.cpp'
BOOL_DATA = ANIM + 'nibooldata.cpp'
FLOAT_DATA = ANIM + 'nifloatdata.cpp'
PATH = ANIM + 'nipathinterpolator.cpp'
PATH_RANGE = ANIM + 'nipathinterpolator_noehsc_variant.cpp'
BOOL_RANGE = ANIM + 'niboolinterpolator_noehsc_variant.cpp'
STREAM_COPY = 'src/staging/blk_00a40000_o2_noehsc_variant.cpp'
HEADER = '#include "fnv_win32_key_ranges.h"\n'


def key_ranges(text, path):
    if path == CRT:
        # 011F39C0: linear/step rotation and color. All four arrays
        # have a 20-byte stride and the same PC copy routine.
        text = edit(text, 'void __cdecl Runtime_CopyFloatAndTail();\n', '', 3)
        text = edit(text, 'void Runtime_CopyFloatAndTail();\n', '')
        for slot in (13, 17, 19, 23):
            prefix = f'FnvKeys::registry.functions[FnvKeys::Copy][{slot}] = reinterpret_cast<FnvKeys::Callback>'
            text = edit(text, prefix + '(&Runtime_CopyFloatAndTail);', prefix + '(&::Runtime_CopyFloatAndTail);')
        return HEADER + text
    if path == OWNER:
        return HEADER + block(text, 'struct FUN_00a2ab10_Tail {', '// Scans the keys for the first', COPY_KEY)
    if path == ANIM + 'nieulerrotkey.cpp':
        if text.count('// @fnv 0x') != 1 or '// @fnv 0x00a3d540' not in text:
            raise ValueError('Review Euler key channel owner')
        return HEADER + EULER
    if path == KEY:
        text = edit(text, 'typedef void(__cdecl* SlotCallback)(float, void**, int*);',
                    'typedef bool(__cdecl* SlotCallback)(float, void**, unsigned*);')
        text = edit(text, 'typedef void* (*AllocCallback)(int count);', 'typedef void* (*AllocCallback)(unsigned count);')
        text = edit(text, 'typedef void (*CopyCallback)(void* dst, void* src);',
                    'typedef void (*CopyCallback)(void* dst, const void* src);')
        text = edit(text, 'int* uiNumKeys, float fStartTime', 'unsigned* uiNumKeys, float fStartTime')
        text = edit(text, 'int uiOrigNumKeys, float fStartTime', 'unsigned uiOrigNumKeys, float fStartTime')
        text = edit(text, 'int* uiNewNumKeys)', 'unsigned* uiNewNumKeys)')
        text = edit(text, 'int local_counts[3];', 'unsigned local_counts[3];')
        text = edit(text, 'void* m14[3];', 'unsigned m14[3];')
        text = block(text, '            void* pSlotData =', '            pSlot->m3c[idx] = 0;', '''            unsigned count = pSlot->m14[idx];
            int iSlotIndex = pSlot->m20[idx];
            void* keys = pSlot->m30[idx];
            if (count)
                NiAnimationKey_GuaranteeKeyAtStartAndEnd(0, iSlotIndex, &keys, &count, fStartTime, fEndTime);
            pSlot->m30[idx] = keys;
            pSlot->m14[idx] = count;
            pSlot->m20[idx] = iSlotIndex;
''')
        text = block(text, 'struct SlotState\n', '// For each of three slots,', 'using SlotState = FnvKeys::EulerKey;\n\n')
        text = block(text, 'extern MemoryManager _g_memoryManager;', 'typedef void* (*AllocCallback)',
                     'extern MemoryManager g_memoryManager;\n\n')
        text = block(text, '        SlotState* pNewState;', '            ->SetChannelValues(', NEW_EULER)
        for field, name in (('m14', 'counts'), ('m20', 'types'), ('m2c', 'strides'),
                            ('m30', 'keys'), ('m3c', 'last')):
            text = text.replace('->' + field, '->' + name)
        return HEADER + '#include <new>\n' + text
    if path in ('include/NiFloatData.h', 'include/NiBoolData.h'):
        name = path[8:-2]
        marker = '    unsigned int m_uiNumKeys;'
        return edit(text, marker, f'''    void GuaranteeKeysAtStartAndEnd(float start, float end);
    void GetSequenceData(float start, float end, NiPointer<{name}>& output);

''' + marker)
    if path == BOOL_DATA:
        text = block(text, 'void __cdecl NiAnimationKey_GuaranteeKeyAtStartAndEnd(', 'typedef bool(__cdecl* FUN_00a53830_elemcmp)',
                     guarantee('NiBoolData', 'BooleanKey', 5))
        text = block(text, 'void __cdecl NiAnimationKey_CopySequence(', '// Clones this NiBoolData', '')
        text = edit(text, 'void __fastcall CloneBoolDataForTimeRange(NiBoolData* data, void*, float startTime, float endTime, NiPointer<NiBoolData>& output)\n{',
                    'void NiBoolData::GetSequenceData(float startTime, float endTime, NiPointer<NiBoolData>& output)\n{\n    auto* data = this;')
        text = edit(text, 'BooleanKey* keys = 0;', 'void* keys = nullptr;')
        return HEADER + edit(text, 'copy->SetColorKeys(keys, count, data->m_eType);',
                             'copy->SetColorKeys(static_cast<BooleanKey*>(keys), count, data->m_eType);')
    if path == BOOL:
        return block(text, 'void __cdecl FUN_00a537a0(', 'inline NiPointer<NiBoolData>::~NiPointer()', '''void NiBoolInterpolator::SetActiveTimeRange(float start, float end)
{
    if (m_spBoolData.m_pObject)
        m_spBoolData.m_pObject->GuaranteeKeysAtStartAndEnd(start, end);
}

''')
    if path == BOOL_RANGE:
        text = block(text, "// NiBoolData's range-cloning operation", '// @fnv 0x00a53300', '')
        return block(text, '        typedef void (__thiscall* CloneRangeFunction)', '        pkCopy->m_spBoolData =',
                     '        m_spBoolData.m_pObject->GetSequenceData(fStartTime, fEndTime, spData);\n')
    if path == FLOAT_DATA:
        text = block(text, 'void __cdecl NiAnimationKey_GuaranteeKeyAtStartAndEnd(', 'static auto* const DAT_41890871',
                     guarantee('NiFloatData', 'TimedAnimationKey', 0))
        text = block(text, 'extern void __cdecl NiAnimationKey_CopySequence(', '// @fnv 0x00a3ce20', '')
        text = edit(text, 'void __fastcall NiFloatData_GetSequenceData(NiFloatData* self, void*, float m_fStartTime, float m_fMaximumDistance, NiFloatData** ppResult)\n{',
                    '''void NiFloatData::GetSequenceData(float start, float end, NiPointer<NiFloatData>& output)
{
    auto* self = this;
    auto** ppResult = &output.m_pObject;''')
        text = block(text, '        TimedAnimationKey* pKeys = 0;', '    NiFloatData* pOld = *ppResult;', '''        void* keys = nullptr;
        unsigned count = 0;
        NiAnimationKey_CopySequence(0, m_eType, m_pkKeys, m_uiNumKeys, start, end, &keys, &count);
        pCur->ReplaceAnim(static_cast<TimedAnimationKey*>(keys), count, m_eType);
    }
''')
        return HEADER + text
    if path == PATH:
        return block(text, '// NiFloatData.h lacks the time-range method', '// Maps channel 0 to 1', '''// A3DC50 uses only the percentage data at +1c.
void NiPathInterpolator::SetActiveTimeRange(float first, float last)
{
    if (m_spPctData)
        static_cast<NiFloatData*>(m_spPctData)->GuaranteeKeysAtStartAndEnd(first, last);
}

''')
    if path == PATH_RANGE:
        text = block(text, '// 0x00a3ce20 is', '// @fnv 0x00a3e6f0', '')
        return edit(text, 'static_cast<FloatDataRangeOps*>(m_spPctData)->NiFloatData_GetSequenceData',
                    'static_cast<NiFloatData*>(m_spPctData)->GetSequenceData')
    if path == STREAM_COPY:
        text = edit(text, 'void __cdecl NiFreeD510(void* pvMem);', '')
        return edit(text, 'NiFreeD510(pcBuffer);', '_NiFree_00aa10f0(static_cast<void*>(pcBuffer));')
    return text


def guarantee(cls, key, content):
    return f'''void {cls}::GuaranteeKeysAtStartAndEnd(float first, float last)
{{
    void* keys = m_pkKeys;
    NiAnimationKey_GuaranteeKeyAtStartAndEnd({content}, m_eType, &keys, &m_uiNumKeys, first, last);
    m_pkKeys = static_cast<{key}*>(keys);
}}

'''


COPY_KEY = '''// @fnv 0x00a2ab10
void __cdecl Runtime_CopyFloatAndTail(void* dst, const void* src)
{
    if (dst != src)
        memcpy(dst, src, 20);
}

'''

NEW_EULER = '''        // PC allocates a four-byte array count, then 72 bytes of key.
        // 00A6DB50 clears the quaternion only. Time remains untouched.
        auto* block = static_cast<unsigned*>(g_memoryManager.Allocate(4 + sizeof(SlotState)));
        if (!block)
            throw std::bad_alloc();
        *block = 1;
        auto* result = ::new (block + 1) SlotState;
        for (float& c : result->rotation)
            c = 0.f;
        for (auto& ptr : result->keys)
            ptr = nullptr;
        *pkNewKeys = result;
        *uiNewNumKeys = 1;
        result
'''

EULER = '''static_assert(offsetof(FnvKeys::EulerKey, counts) == 0x14 &&
              offsetof(FnvKeys::EulerKey, types) == 0x20 &&
              offsetof(FnvKeys::EulerKey, strides) == 0x2c &&
              offsetof(FnvKeys::EulerKey, last) == 0x3c);

// 00A29AD0
void FnvKeys::EulerKey::ClearFloatKeys()
{
    constexpr View<void(__cdecl*)(void*)> release{Delete, 0};
    for (unsigned i = 0; i < 3; ++i)
    {
        if (keys[i])
            release[types[i]](keys[i]);
        keys[i] = nullptr;
        counts[i] = types[i] = 0;
    }
}

// @fnv 0x00a3d540
void FnvKeys::EulerKey::SetChannelValues(void* x, unsigned nx, unsigned tx, void* y, unsigned ny,
                                        unsigned ty, void* z, unsigned nz, unsigned tz)
{
    ClearFloatKeys();
    keys[0] = x; counts[0] = nx; types[0] = tx;
    keys[1] = y; counts[1] = ny; types[1] = ty;
    keys[2] = z; counts[2] = nz; types[2] = tz;
    for (unsigned i = 0; i < 3; ++i)
    {
        last[i] = 0;
        strides[i] = counts[i] ? registry.sizes[types[i]] : 0;
    }
}
'''
