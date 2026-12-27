"""Recover the Win32 path-request save slots and their typed avoidance data."""
from x86_destination import SHARED, AI
from x86_doors import edit


def port_path_save(s, path):
    if path == SHARED + 'pathingrequest.cpp':
        start = s.index('// Exe 0x006e3230: local storage view;')
        end = s.index("// Serializes this object's fields", start)
        s = s[:start] + '''static_assert(sizeof(PathingRequest) == 0xb0);
static_assert(offsetof(PathingRequest, Origin) == 0xc);
static_assert(offsetof(PathingRequest, Destination) == 0x34);
static_assert(offsetof(PathingAvoidNodeArray, pBuffer) == 4);
static_assert(offsetof(PathingAvoidNodeArray, iSize) == 8);
static_assert(sizeof(PathingAvoidNode) == 0x24);

// 006A1400 -> 006A1490: borrow one element. Neither routine resizes.
PathingAvoidNode* PathingAvoidNodeArray::BSSimpleArray_PathingAvoidNode_1024_GetAt(unsigned int index)
{
    return pBuffer + index;
}

''' + s[end:]
        s = edit(s, 'void FUN_006e3230_shell::PathingRequest_SaveGame(', 'void PathingRequest::SaveGame(')
        # Retain both virtual location saves, the 24 individually delimited
        # writes, and their non-monotonic order (especially 99 before 98).
        start = s.index('    i = reinterpret_cast<PathingAvoidPointerView*>', s.index('void PathingRequest::SaveGame('))
        end = s.index('\n}', start)
        s = s[:start] + '''    i = spAvoidNodeArray.m_pObject ? spAvoidNodeArray->iSize : 0;
    apSaveGameBuffer->SaveVariableSizedValue(i);
    for (isaveGameCount = 0; isaveGameCount < i; ++isaveGameCount)
    {
        avoidNode = spAvoidNodeArray->BSSimpleArray_PathingAvoidNode_1024_GetAt(isaveGameCount);
        avoidNode->SaveGame(apSaveGameBuffer);
    }''' + s[end:]
    if path == 'src/staging/blk_006c0000_od.cpp':
        start = s.index('struct FUN_006dc890_Class\n')
        end = s.index('struct FUN_00438690\n', start)
        if s[start:end].count('// @fnv ') != 1 or '// @fnv 0x006dc890' not in s[start:end]:
            raise ValueError('Unexpected avoidance record boundary')
        s = '#include "PathingAvoidNode.h"\n' + s[:start] + '''static_assert(offsetof(PathingAvoidNode, m_kLocation) == 0);
static_assert(offsetof(PathingAvoidNode, TwoComponentVector) == 0xc);
static_assert(offsetof(PathingAvoidNode, fRadius) == 0x18);
static_assert(offsetof(PathingAvoidNode, m_fPathingCostCur) == 0x1c);
static_assert(offsetof(PathingAvoidNode, eType) == 0x20);

// @fnv 0x006dc890
void PathingAvoidNode::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    unsigned char flag = static_cast<unsigned char>(eType);
    apSaveGameBuffer->SaveData(&flag, 1, 0);
    apSaveGameBuffer->SaveData(&fRadius, 4, 0);
    apSaveGameBuffer->SaveData(&m_fPathingCostCur, 4, 0);
    apSaveGameBuffer->SaveData(&m_kLocation, 12, 0);
    if (eType == 1)
        apSaveGameBuffer->SaveData(&TwoComponentVector, 12, 0);
}

''' + s[end:]
    if path == AI + 'highprocess.cpp':
        start = s.index('struct FUN_006dc890_Class\n', s.index('namespace fnv_008d73b0 {'))
        end = s.index('\n{', s.index('struct FUN_008d73b0_Class : FUN_006dc890_Class', start))
        s = '#include "PathingAvoidNode.h"\n' + s[:start] + 'struct FUN_008d73b0_Class : ::PathingAvoidNode' + s[end:]
        s = edit(s, '    PathingAvoidNode_SaveGame(buffer);', '    PathingAvoidNode::SaveGame(buffer);')
    if path in {SHARED + 'pathingrequest' + suffix + '.cpp' for suffix in ('closepoint', 'hide', 'los')}:
        s = edit(s, 'PathingRequest::PathingRequest_SaveGame(apSaveGameBuffer);',
                 'PathingRequest::SaveGame(apSaveGameBuffer);')
    if path == SHARED + 'pathingrequestcoveredmove.cpp':
        s = '#include "PathingRequest.h"\n#include "BSSimpleArray.h"\n#include "BGSSaveFormBuffer.h"\n' + s
        s = edit(s, '    FUN_006e34f0(apLoadGameBuffer);',
                 '    reinterpret_cast<PathingRequest*>(this)->PathingRequest::LoadGame(\n'
                 '        reinterpret_cast<BGSLoadFormBuffer*>(apLoadGameBuffer));')
        # Retain the unit's external entry. The two arrays are embedded, not
        # optional pointers. 006A7AD0 and 006A7AF0 index by 4 and 12.
        start = s.index('struct SaveBuffer6e4\n')
        end = s.index('    int m_iB0;', start)
        s = s[:start] + '''struct SaveBuffer6e4;
struct Saver6e4 : PathingRequest
{
''' + s[end:]
        s = edit(s, '    Elements4Ex m_kList4;\n    Elements12Ex m_kList12;',
                 '    BSSimpleArray<unsigned int, 1024> m_kList4;\n'
                 '    BSSimpleArray<NiPoint3, 1024> m_kList12;')
        s = edit(s, 'void Saver6e4::SaveToBuffer(SaveBuffer6e4* apSaveGameBuffer)\n'
                 '{\n    PathingRequest_SaveGame(apSaveGameBuffer);',
                 '''void Saver6e4::SaveToBuffer(SaveBuffer6e4* buffer)
{
    static_assert(offsetof(Saver6e4, m_iB0) == 0xb0);
    static_assert(offsetof(Saver6e4, m_bE0) == 0xe0);
    static_assert(offsetof(Saver6e4, m_kList4) == 0xe4);
    static_assert(offsetof(Saver6e4, m_kList12) == 0xf4);
    BGSSaveFormBuffer* apSaveGameBuffer = reinterpret_cast<BGSSaveFormBuffer*>(buffer);
    PathingRequest::SaveGame(apSaveGameBuffer);''')
        s = edit(s, 'apSaveGameBuffer->FUN_00865e50(', 'apSaveGameBuffer->SaveData(', 11)
        for width, old in ((4, 'NiAVObject'), (12, 'NiPoint3')):
            field = 'm_kList' + str(width)
            s = edit(s, f'&{field} ? {field}.FUN_0044ddc0() : 0', field + '.iSize')
            s = edit(s, f'{field}.BSSimpleArray_{old}_1024_GetAt(i)', field + '.pBuffer + i')
    return s
