"""Win32 reflection records and recursive class layout."""
from x64_hk_platform import LAYOUT
from x64_hk_text import REFLECTION

MEMBERS = 'src/havok/common/base/reflection/hkclassmember.cpp'
DATA_OBJECT = 'src/havok/common/serialize/data/hkdataobject.cpp'
DATA_UTIL = 'src/havok/common/serialize/data/util/hkdataobjectutil.cpp'
DATA_DICT = 'src/havok/common/serialize/data/dict/hkdataobjectdict.cpp'
TAG_FILES = 'src/havok/common/serialize/tagfile/binary/hkbinarytagfile'
STAT_UTIL = 'src/havok/common/base/debugutil/statisticscollector/util/hkstatisticscollectorutil.cpp'
DATA_NATIVE = 'src/havok/common/serialize/data/native/hkdataobjectnative.cpp'


def port_hk_members(source, path):
    def change(old, new, count=1):
        nonlocal source
        if source.count(old) != count:
            raise ValueError(f'{path}: expected {count} {old!r}')
        source = source.replace(old, new)

    def span(first, last, replacement=''):
        begin = source.index(first)
        change(source[begin:source.index(last, begin)], replacement)

    if path == 'include/hkClassMember.h':
        change('    int __thiscall GetTagValue() const;', '''    int __thiscall GetTagValue() const;
    void setEnumValue(void* destination, int value) const;''')
    if path in (DATA_OBJECT, DATA_OBJECT.replace('.cpp', '_rtm_variant.cpp')):
        span('struct FUN_00dbaab0_cls\n', 'struct Inner\n')
        span('struct AudioInterface\n', 'struct FUN_00dbab70_obj\n')
        span('struct SpawnedDispatcher\n', 'struct FUN_00dbaad0_target\n')
        if path == DATA_OBJECT:
            span('namespace fnv_00dba9a0 {', 'namespace fnv_00dbaa00 {',
                 '#include "fnv_win32_hk_data_value.h"\n#include "fnv_win32_hk_value.inl"\n')
        else:
            span('struct FUN_00dba9c0_target\n', 'struct Inner2\n')
        end = '// @fnv 0x00dba990' if path == DATA_OBJECT else 'struct InnerObj\n'
        span('struct S_00dba990_Target\n', end, '#include "fnv_win32_hk_data_value.h"\n')
        span('struct FUN_00dbaa30_target\n', '// DispatchToObject:',
             '''// @fnv 0x00dbaa30
void S_00dba990::setInt(int value)
{
    m_pFlagTarget->v16(m_arg, static_cast<__int64>(value));
}

''' if path == DATA_OBJECT else '')
    if path == DATA_OBJECT:
        span('namespace fnv_00dbaa00 {', 'struct Inner2\n', '''#include "fnv_win32_hk_data_value.h"
// @fnv 0x00dbaa00
float S_00dba990::asReal() const
{
    return m_pFlagTarget->v15(m_arg);
}

''')
        change('int S_00dba990::ForwardCall_00dba990()', 'int S_00dba990::asInt() const')
    if path == MEMBERS:
        span('int __cdecl FUN_00d86980();', '// @fnv 0x00d868b0', '''#include "fnv_win32_hk_native_copier.h"
#include <cstring>

// @fnv 0x00d86bc0
void hkClassMember::setEnumValue(void* destination, int value) const
{
    const int width = GetMemberSize(this);
    if (width == 1 || width == 2 || width == 4)
        std::memcpy(destination, &value, width);
}

''')
        span('struct FUN_00dba990_Obj\n', 'struct NativeTypePropertyD86A\n', '''// @fnv 0x00dc1bf0
int NativeObjectCopier::fillNativeEnumMember(void* destination, const hkClassMember* member,
                                             S_00dba990* value, Class355*) throw()
{
    if (member->m_type != hkClassMember::TYPE_ENUM && member->m_type != hkClassMember::TYPE_FLAGS)
        return 1;
    if (member->m_enum)
        member->setEnumValue(destination, value->asInt());
    return 0;
}

''')
        change('extern char DAT_011b6ab0;', '#define FNV_DEFINE_HK_MEMBER_TYPES\n#include "fnv_win32_hk_type_info.h"')
        change('char* __cdecl hkClassMember_getClassMemberTypeProperties(int index)',
               'const FnvHkMemberType* __cdecl hkClassMember_getClassMemberTypeProperties(int index)')
        change('return &DAT_011b6ab0 + index * 12;', 'return fnvHkMemberTypes + index;')
        span('struct NativeTypePropertyD86A\n', '// Returns the memory alignment')
        change('((const NativeTypePropertyD86A*)&DAT_011b6ab0)[type].m_usFlags', 'fnvHkMemberTypes[type].alignment')
        change('i < GetNumMembers(member->m_class)', 'i < int(GetNumMembers(member->m_class))')
        span('struct TypeDescription\n', 'extern const char str_010d3a74[];')
        change('DAT_011b6ab4[ret].name', 'fnvHkMemberTypes[ret].name', 2)
        span('struct TypeProps_d869\n', '// For handled types,')
        for key in ('m_type', 'm_subtype'):
            change(f'typeProps_d869()[member->{key}].m_iElementCount', f'fnvHkMemberTypes[member->{key}].size')
    if path == DATA_UTIL:
        span('struct NativeObjectCopier\n', '// Deserializes an Object355',
             '#include "fnv_win32_hk_native_copier.h"\n')
        change('struct Value355\n{\n    void* impl;\n    int index;',
               '#include "fnv_win32_hk_data_value.h"\nstruct Value355 : S_00dba990\n{')
        change('    int getCstyleArraySize() throw();\n    int FUN_00d86980() throw();\n', '')
        change('            int count = member->getCstyleArraySize();',
               '''            auto* descriptor = reinterpret_cast<const hkClassMember*>(member);
            int count = descriptor->getCstyleArraySize();''')
        change('member->FUN_00d86980() / count', 'GetMemberSize(descriptor) / count')
        change('hkClassMember_UpdateState_00dc1bf0(output, member, &value, type)',
               'fillNativeEnumMember(output, descriptor, &value, type)')
    if path in (DATA_DICT, DATA_UTIL, TAG_FILES + 'reader.cpp', TAG_FILES + 'writer.cpp'):
        source = '#include "fnv_win32_hk_data_value.h"\n' + source
        if path == DATA_DICT:
            change('    int DispatchToInterface(int sz) const throw();\n', '')
            change('    int hkDataObject_Value_asString() const throw();\n', '')
            change('Set24(int idx, int v)', 'Set24(int idx, const float* v)')
            change('Set2c(int idx, int v)', 'Set2c(int idx, const char* v)')
            change('val.DispatchToInterface(', 'val.asVector(')
            change('val.hkDataObject_Value_asString()', 'val.asString()')
            span('class AF70Variant\n', '    FUN_00dbab70* GetResult(',
                 'class AF70Variant : public S_00dba990\n{\n  public:\n')
        elif path == DATA_UTIL:
            for decl in ('const float* DispatchToInterface(int n) const',
                         'const char* hkDataObject_Value_asString() const',
                         'void DispatchFloatToVtbl(float r)', 'void Apply_Thunk(const float* v, int n)',
                         'void ForwardCall_00dbab30(const char* s)',
                         'void* __thiscall DispatchToInterface(int count)',
                         'const char* __thiscall hkDataObject_Value_asString()'):
                change('    ' + decl + ' throw();\n', '')
            change('dst.DispatchFloatToVtbl(src.InvokeVirtualMethod_00dbaa00());', 'dst.setReal(src.asReal());')
            change('dst.Apply_Thunk(src.DispatchToInterface(n), n);', 'dst.setVector(src.asVector(n), n);')
            change('dst.ForwardCall_00dbab30(src.hkDataObject_Value_asString());', 'dst.setString(src.asString());')
            change('value->hkDataObject_Value_asString()', 'value->asString()', 4)
            change('value->DispatchToInterface(', 'value->asVector(', 7)
            change('*(LocalM128*)value->asVector(4)', '_mm_load_ps(value->asVector(4))', 2)
            # DC1D30, DC4A80 and DC4FA0 call the same four aligned copies.
            # Only the last uses a member handle instead of an array index.
            first = source.index('__forceinline void Vec4::operator=')
            columns = source[first:source.index('struct S_00dc4a80_Reader\n', first)]
            change(columns, '')
            span('struct Mat3a\n', 'struct DKlass\n', '''#include "hkMatrix4.h"
hkMatrix4& __fastcall AssignMatrix(hkMatrix4*, void*, const hkMatrix4&);
''' + columns + '#include "fnv_win32_hk_columns.inl"\n')
            span('struct S_00dc4a80_M3\n', '__forceinline void constructStrings(')
            span('struct S_00dc4fa0_M3\n', 'typedef hkArray<char*> StringArray;')
            for tag, name, method, width, dest, copy in (
                ('M3', 'Mat3a', 'CopyThreeVectors', 12, 'FUN_00c6cd00_cls', 'copyMatrix3'),
                ('Rot', 'Mat3b', 'CopyFromFloatArray', 12, 'S48', 'copyRotationColumns'),
                ('QsTr', None, 'CopyFromFloatArray', 12, 'S48', 'copyRotationColumns'),
                ('M4', 'Mat4a', 'InitializeFields_00dc3710', 16, 'DC3710Transform', 'copyMatrix4'),
                ('Tr', 'Mat4b', 'FUN_00c6cd60', 16, 'hkMatrix4', 'copyTransform')):
                for code, reader in (('4a80', 'DispatchToVTableSlot8'), ('4fa0', 'asVector')):
                    arg = f'value->{reader}({width})'
                    change(f'((S_00dc{code}_{tag}*)address)->{method}({arg})', f'{copy}(address, {arg})')
                if name:
                    uses = 2 if name == 'Mat3b' else 1
                    change(f'AllocElems<{name}>', f'AllocElems<{dest}>', uses)
                    arg = f'srcArray->CreateResultPair(i).asVector<{width}>()'
                    change(f'(({name}*)address->unk00)[i].{method}({arg})',
                           f'{copy}(static_cast<{dest}*>(address->unk00) + i, {arg})', uses)
            span('struct ValueQ\n', '    int QueryAndWriteResult() const throw();',
                 'struct ValueQ : S_00dba990\n{\n')
            change('struct S_00dc4fa0_Reader\n', 'struct S_00dc4fa0_Reader : S_00dba990\n')
            change('    void ForwardCall_00dbaa30(int i) throw();\n', '')
            change('dst.ForwardCall_00dbaa30(', 'dst.setInt(')
        elif path.endswith('reader.cpp'):
            for decl in ('ForwardCall_00dbaa90(int, int)', 'DispatchFloatToVtbl(float)',
                         'Apply_Thunk(float*, int)', 'ForwardCall_00dbab30(const char*)'):
                change('    void ' + decl + ';\n', '')
            change('value.ForwardCall_00dbaa90((int)scalar, (int)(scalar >> 32));', 'value.setInt64(static_cast<__int64>(scalar));')
            change('value.DispatchFloatToVtbl(scalar);', 'value.setReal(scalar);')
            change('value.Apply_Thunk(values, count);', 'value.setVector(values, count);')
            change('value.ForwardCall_00dbab30(Reader_readString(this));', 'value.setString(Reader_readString(this));')
            span('struct ParamP\n', '    int QueryAndWriteResult();', 'struct ParamP : S_00dba990\n{\n')
            change('    void ForwardCall_00dbaa30(int);\n', '')
            change('value.ForwardCall_00dbaa30(scalar);', 'value.setInt(scalar);')
            change('owner.hkDataObject_hkDataObject(value.object);',
                   'owner.hkDataObject_hkDataObject(value.m_pFlagTarget);', 2)
        else:
            change('    int DispatchToInterface(int n);\n', '')
            change('    int hkDataObject_Value_asString();\n', '', 2)
            change('int p = node->DispatchToInterface(n);', 'const float* p = node->asVector(n);')
            span('struct S_00dbfef0_Visitor\n', '    S_00dbfef0_Sub m_sub;', '''class hkOArchive;
void __fastcall hkOArchive_WriteSwapped_Thunk_00d60b00(hkOArchive*, void*, const void*, int);
static_assert(sizeof(DBED30Writer) == 0x1c && offsetof(DBED30Writer, m_pStringFunctions) == 0x10);
struct S_00dbfef0_Visitor : DBED30Writer
{
    int unk1C;
''')
            change('    void WriteFloatArray(int p, int n);\n', '')
            change('    void WriteString(int v);\n', '')
            change('        WriteFloatArray(p, n);',
                   '        hkOArchive_WriteSwapped_Thunk_00d60b00(reinterpret_cast<hkOArchive*>(this), nullptr, p, n);')
            change('node->hkDataObject_Value_asString()', 'node->asString()', 2)
            for node in ('S_00dbfef0_Node', 'HkNodeE980'):
                change(f'struct {node}\n', f'struct {node} : S_00dba990\n')
        for ret, old, new in (('int', 'ForwardCall_00dba990', 'asInt'),
                              ('float', 'InvokeVirtualMethod_00dbaa00', 'asReal')):
            if path in (DATA_DICT, DATA_UTIL):
                change(f'    {ret} {old}() const throw();\n', '')
            if path == DATA_UTIL:
                change(f'    {ret} __thiscall {old}() throw();\n', '')
            if path.endswith('writer.cpp'):
                change(f'    {ret} {old}();\n', '', 2)
            source = source.replace(old + '()', new + '()')
    if path == STAT_UTIL:
        span('struct TypeInfo\n', '// @fnv 0x00cf61c0', '#include "fnv_win32_hk_type_info.h"\n')
        change('TypeInfo* pInfo = hkClassMember_', 'const auto* pInfo = hkClassMember_')
        change('pInfo->m_sValue', 'pInfo->size')
        change('pInfo->m_ucKind', 'static_cast<unsigned char>(pInfo->id)')
    if path == REFLECTION:
        span('struct NativeTypeProperties\n', 'int __cdecl hkString_strLen(const char* str);',
             '#include "fnv_win32_hk_type_info.h"\n')
        change('hkClassMember_getClassMemberTypeProperties(info.m_subtype)->m_size',
               'hkClassMember_getClassMemberTypeProperties(info.m_subtype)->size')
        change('NativeTypeProperties* info = hkClassMember_', 'const auto* info = hkClassMember_')
        change('info->m_size', 'info->size', 2)
        change('void __cdecl hkString_memCpy(void* dst, const void* src, int n);', '#include "fnv_win32_hk_pack.h"')
        change('// Looks up the type info for type,',
               'static_assert(offsetof(ReflectionValueStorage, m_data) == 16 && sizeof(ReflectionValueStorage) == 80);\n'
               '// Looks up the type info for type,')
    if path == DATA_NATIVE:
        span('struct hkClassMemberTypeDBBD\n', 'struct hkArrayBaseDBBD\n', '#include "fnv_win32_hk_type_info.h"\n')
        change('hkClassMemberTypeDBBD* pTypeInfo = hkClassMember_', 'const auto* pTypeInfo = hkClassMember_')
        change('pTypeInfo->m_iElementCount', 'pTypeInfo->size')
        for tag in ('m_nativeType', 'subType'):
            change(f'hkClassMember_getClassMemberTypeProperties({tag})->m_iElementCount',
                   f'hkClassMember_getClassMemberTypeProperties({tag})->size')
    if path == LAYOUT:
        span('struct DataBufferInfo\n', '__declspec(noinline) int Owner::FUN_00d86b30()', '''#include "fnv_win32_hk_type_info.h"
#include "fnv_native_havok_base.h"
#include "hkError.h"
#include "hkErrStream.h"
#include "hkArray.h"
#include "hkMemoryRouter.h"
#include <cstring>
#include <intrin.h>

''')
        change('g_011b6ab8[FUN_00d86b30()].value', 'fnvHkMemberTypes[FUN_00d86b30()].size')
        span('struct SizeNode;\n', '// Returns a value for the node')
        change('SizeNode* member', 'const hkClassMember* member')
        change('member->GetAlignment()', 'GetMemberAlignment(member)')
        change('member->unk0D', 'member->m_subtype')
        change('SizeNodeList* list = member->FUN_00d86910();', 'const hkClass* list = member->GetClass();')
        change('list->FUN_00d46f00()', 'int(GetNumMembers(list))')
        change('SizeNode* child = list->getMember(iIndex);', 'const hkClassMember* child = &list->getMember(iIndex);')
        change('child->unk0C', 'child->m_type')
        change('member->unk10', 'member->m_flags')
        span('struct Log_cls\n', '// @fnv 0x00dc1690')
        change('int computeMemberSize(Lay_cls* member, unsigned char* rules, int type)',
               'int computeMemberSize(const hkClassMember* member, const unsigned char* rules, int type)')
        change('member->F86980()', 'GetMemberSize(member)')
        change('member->F86940()', 'member->getCstyleArraySize()', 4)
        change('((Mem_cls*)(member->F86910()))->F470d0()', 'GetObjectSize(member->GetClass())')
        change('int t = member->m_type;', 'int t = member->m_subtype;')
        change('        StrBuf_cls s;\n        s.Init(buf, 0x200);\n        s.Assign("Unknown class member type in structureLayout::getMemberSize().");',
               '''        hkErrStream s(buf, sizeof(buf));
        s << "Unknown class member type in structureLayout::getMemberSize().";''')
        change('DAT_01268360->v3(', 'DAT_01268360->message(')
        change('        s.Free();\n', '')
        span('enum MemberKind\n', '// Recursively visits child')
        change('NodeListEx& topLevelClass', 'hkClass& topLevelClass')
        span('    Manager* i = hkMemoryRouter_getInstance();', '    int iPointerSize;', '''    classesDone.insert(hkMemoryRouter::getInstance().heap(), reinterpret_cast<int>(&topLevelClass), 0);
    if (recurse)
    {
        const int count = GetNumMembers(&topLevelClass);
        for (int i = 0; i < count; ++i)
        {
            hkClass* nested = topLevelClass.getMember(i).m_class;
            if (nested && classesDone.FindSlot(reinterpret_cast<int>(nested)) > classesDone.m_iPairCount)
                retargetClassInplace(*nested, rules, classesDone, recurse);
        }
    }
    // D10710 -> CD1E20 -> CD1D80 inserts one pointer at the front.
    hkArrayBase<hkClass*> nodeArray;
    for (hkClass* p = &topLevelClass; p; p = p->m_parent)
    {
        auto& temp = hkMemoryRouter::getInstance().temp();
        const int n = nodeArray.getSize();
        if (n == nodeArray.getCapacity())
            hkArrayUtil::_reserve(temp, &nodeArray, n ? 2 * n : 1, sizeof(p));
        std::memmove(nodeArray.m_data + 1, nodeArray.m_data, n * sizeof(p));
        nodeArray[0] = p;
        nodeArray.m_iElementCount = n + 1;
    }
''')
        change('NodeListEx* idx', 'hkClass* idx')
        change('idx->GetUnk0C_00d46e20()', 'idx->m_numImplementedInterfaces')
        change('idx->FUN_00d46f70()', 'idx->GetNumDeclaredMembers()')
        change('NodeEx* kIter = const_cast<NodeEx*>(&idx->FUN_00d46f80(k));',
               'auto* kIter = const_cast<hkClassMember*>(&idx->GetDeclaredMember(k));')
        change('(SizeNode*)kIter', 'kIter')
        change('kIter->ReadType()', 'kIter->m_type', 2)
        change('kIter->ReadWorldData()', 'kIter->m_offset')
        change('kIter->SetOffset(n);', 'kIter->m_offset = static_cast<unsigned short>(n);')
        change('(Lay_cls*)kIter, ((unsigned char*)&rules)', 'kIter, &rules.m_ucBytesInPointer')
        change('idx->FUN_00d470d0()', 'GetObjectSize(idx)')
        change('idx->FUN_00d470e0(c);', 'idx->m_objectSize = c;')
        change('    nodeArray.Free();', '''    auto& temp = hkMemoryRouter::getInstance().temp();
    nodeArray.m_iElementCount = 0;
    if (!(nodeArray.m_iCapacityState & 0x80000000))
        temp.bufFree(nodeArray.m_data, nodeArray.getCapacity() * sizeof(hkClass*));''')
        change('*reinterpret_cast<NodeListEx*>(klass)', '*klass')
    return source
