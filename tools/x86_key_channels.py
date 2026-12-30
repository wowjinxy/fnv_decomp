"""Win32 key-based interpolator slots 57, 58 and 61 take a channel (ret 4)."""
import re

from x86_bool_data import ANIM
from x86_doors import block, edit

# Return KeyType, KeyContent and posed status separately. A channel with no
# data isn't necessarily posed: the invalid constant depends on the value type.
QUERIES = {
    'BSTreadTransfInterpolator': (
        '''const auto* data = static_cast<const NiFloatData*>(spLerpData.m_pObject);
    return !channel && data ? unsigned(data->m_eType) : 0;''',
        'return channel ? 6 : 0;',
        '''if (spLerpData.m_pObject)
        GetColorKeyCount(channel);
    return false;'''),
    'NiBoolInterpolator': (
        'return m_spBoolData.m_pObject ? unsigned(m_spBoolData.m_pObject->m_eType) : 0;',
        'return 5;',
        'return !m_spBoolData.m_pObject && m_bBoolValue != 2;'),
    'NiFloatInterpolator': (
        'return m_spFloatData.m_pObject ? unsigned(m_spFloatData.m_pObject->m_eType) : 0;',
        'return 0;',
        'return !m_spFloatData.m_pObject && m_fFloatValue != -FLT_MAX;'),
    'NiColorInterpolator': (
        'return m_spColorData.m_pObject ? unsigned(m_spColorData.m_pObject->m_eType) : 0;',
        'return 3;',
        '''const auto& c = m_kColorValue;
    return !m_spColorData.m_pObject &&
           (c.r != -FLT_MAX || c.g != -FLT_MAX || c.b != -FLT_MAX || c.a != -FLT_MAX);'''),
    'NiPoint3Interpolator': (
        'return m_spPosData ? unsigned(m_spPosData->m_eType) : 0;',
        'return 1;',
        '''return !m_spPosData &&
           (m_kValue.x != -FLT_MAX || m_kValue.y != -FLT_MAX || m_kValue.z != -FLT_MAX);'''),
    'NiPathInterpolator': (
        '''if (channel == 0 && m_spPathData)
        return unsigned(m_spPathData->m_eType);
    if (channel == 1 && m_spPctData)
        return unsigned(static_cast<const NiFloatData*>(m_spPctData)->m_eType);
    return 0;''',
        'return channel == 0 ? 1 : channel == 1 ? 0 : 6;',
        'return false;'),
    'NiTransformInterpolator': (
        '''const auto* data = m_spData.m_pObject;
    if (!data) return 0;
    switch (channel) {
    case 0: return unsigned(data->m_ePosType);
    case 1: return unsigned(data->m_eRotationKeyType);
    case 2: return unsigned(data->m_eScaleType);
    default: return 0;
    }''',
        'return channel == 0 ? 1 : channel == 1 ? 2 : channel == 2 ? 0 : 6;',
        '''if (channel > 2 || (m_spData.m_pObject && GetColorKeyCount(channel)))
        return false;
    // A3F720 samples +0x0c, +0x1c and +0x28, not the base of each subobject.
    const auto& value = m_kTransformValue;
    return (channel == 0 ? value.m_kTranslate : channel == 1 ? value.qy : value.m_fScale) != -FLT_MAX;'''),
}
HEADERS = {'include/' + name + '.h' for name in
           (*QUERIES, 'NiBoolTimelineInterpolator', 'NiQuaternionInterpolator', 'NiKeyBasedInterpolator')}
UNITS = {ANIM + name.lower() + '.cpp': name for name in QUERIES}
SIGNATURES = (('unsigned', 'ChannelType'), ('unsigned', 'ChannelContent'), ('bool', 'ChannelPosed'))


def channel_methods(name):
    header = '\n#include <cfloat>\n'
    return header + ''.join(
        f'{kind} {name}::{query}(unsigned short channel) const\n{{\n    {body}\n}}\n'
        for (kind, query), body in zip(SIGNATURES, QUERIES[name], strict=True))


def key_channels(text, path):
    if path in HEADERS:
        suffix = ' = 0;' if path == 'include/NiKeyBasedInterpolator.h' else ' override;'
        for slot, (kind, query) in zip((57, 58, 61), SIGNATURES, strict=True):
            old, = re.findall(r'virtual void vf%d\([^)]*\)(?: = 0)?;' % slot, text)
            text = edit(text, old, f'virtual {kind} {query}(unsigned short) const{suffix}')
        if path == 'include/NiFloatInterpolator.h':
            text = edit(text, '    virtual void DeleteThis();', '''    virtual void DeleteThis();
    NiObject* MakeClone(CloningProcess&) override;
    void CopyMembers(NiFloatInterpolator*, CloningProcess&);''')
        return text
    if path == 'src/staging/blk_00a20000_o2.cpp':
        text = edit(text, 'extern float DAT_0109a918;', '#include <cfloat>')
        text = edit(text, 'inline NiFloatInterpolator::NiFloatInterpolator()', 'NiFloatInterpolator::NiFloatInterpolator()')
        return edit(text, 'm_fFloatValue(DAT_0109a918)', 'm_fFloatValue(-FLT_MAX)')
    if path not in UNITS:
        return text
    name = UNITS[path]
    if name == 'NiFloatInterpolator':
        text = block(text, 'struct FUN_00a3c780_cls : NiFloatInterpolator', '// @fnv 0x00a3c780', '')
        text = edit(text, 'void FUN_00a3c780_cls::NiFloatInterpolator_CopyMembers(NiFloatInterpolator* pkDest, unsigned int kCloning)',
                    'void NiFloatInterpolator::CopyMembers(NiFloatInterpolator* pkDest, CloningProcess& kCloning)')
        text = edit(text, 'CopyBase(pkDest, kCloning);', 'NiObject::CopyMemberData(pkDest, kCloning);')
        if not text.rstrip().endswith('    return object;\n}'):
            raise ValueError('Review NiFloatInterpolator clone tail')
        text = text[:text.index('void* __cdecl Object_DispatchCommandFour(unsigned int size);')] + '''// A3C8D0: float data is at +10, the last index at +14.
NiObject* NiFloatInterpolator::MakeClone(CloningProcess& cloning)
{
    auto* object = new NiFloatInterpolator;
    CopyMembers(object, cloning);
    return object;
}
'''
    return text + channel_methods(name)
