"""Win32 hkxAttributeGroup and the eight type-specific E5C540 callers."""
import re

from x64_hk_buffered import ATTRIBUTES

GROUP = 'src/staging/blk_00e40000_o2.cpp'
HOLDER_DTOR = 'src/havok/common/scenedata/attributes/hkxattributeholder.cpp'
GROUP_DTOR = 'src/havok/common/scenedata/graph/hkxnodeclass.cpp'
ENTRY = 'src/havok/common/scenedata/attributes/hkxattribute.cpp'
VECTOR = 'src/staging/blk_00e40000_od_o2_gs_nood_nogs_noehsc_variant.cpp'
QUAT = ATTRIBUTES.replace('.cpp', '_gs_ehsc_nogs_noehsc_variant.cpp')
VARIANT = 'src/havok/common/base/types/hkrefvariant.cpp'
HOLDER = 'src/havok/common/base/object/hkreferencedobject.cpp'
ENUM = 'src/staging/blk_00e60000_o2.cpp'
SEARCH = 'src/staging/blk_00e20000_o2.cpp'
NODE = 'src/staging/blk_00de0000_od_o2_gs_nood_nogs_variant.cpp'
SHARED = '#include "fnv_win32_hk_attribute.h"\n'


def lanes(address, kind, line, count=4):
    # CA80 actually uses "Float attribute " for a missing vector.
    label = 'Float' if kind == 'Vector' else kind
    return f'''// @fnv 0x00{address}
int hkxAttributeGroup::get{kind}Value(const char* name, bool warn, float* out) const {{
    if (auto* value = find{kind}(name)) {{
        std::memcpy(out, HkAttributes::samples<float>(value), {count} * sizeof(float));
        return 0;
    }}
    if (warn) reportMissing("{label} attribute ", name, {line});
    return 1;
}}
'''


def port_hk_attributes(source, path):
    def replace(start, end, result, addresses=()):
        nonlocal source
        i = source.index(start)
        j = source.index(end, i)
        if set(re.findall(r'// @fnv 0x00([a-f0-9]{6})', source[i:j])) != set(addresses):
            raise ValueError(f'Unexpected attribute routines in {path} at {start}')
        source = source[:i] + result + source[j:]

    if path == 'include/hkxAttribute.h':
        return source.replace('    enum Hint', '    hkxAttribute();\n    enum Hint')
    if path == 'include/hkxNode.h':
        return source.replace('struct SceneMatrix;\nstruct SceneAnnotation;', '''
struct alignas(16) SceneMatrix { float values[16]; };
struct SceneAnnotation { float time; hkStringPtr description; };
struct SceneObjectRef {
    hkReferencedObject* object;
    explicit SceneObjectRef(FinishingFlag) noexcept {}
    ~SceneObjectRef() noexcept {
        if (object) object->removeReference();
        object = nullptr;
    }
};''').replace('hkReferencedObject* m_object;', 'SceneObjectRef m_object;')
    if path == NODE:
        source = source.replace('m_name(flag), m_keyFrames(flag)', 'm_name(flag), m_object(flag), m_keyFrames(flag)')
    if path == ENTRY:
        if re.findall(r'// @fnv 0x00([a-f0-9]{6})', source) != ['e3f8e0']:
            raise ValueError(f'Unexpected attribute constructor: {path}')
        return SHARED + '// @fnv 0x00e3f8e0\nhkxAttribute::hkxAttribute() {\n}\n'
    if path == 'include/hkxAttributeGroup.h':
        return source.replace('class hkxAttribute;', '#include "hkxAttribute.h"').replace(
            'public:', 'public:\n#include "fnv_win32_hk_attribute_methods.inl"')
    if path == 'include/hkxAttributeHolder.h':
        return source.replace('class SceneAttribute;', '#include "hkxAttributeGroup.h"').replace(
            'hkArray<SceneAttribute>', '~hkxAttributeHolder() noexcept override;\n'
            '    static void operator delete(void* storage) noexcept;\n'
            '    hkxAttributeHolder(const hkxAttributeHolder&);\n'
            '    const hkxAttributeGroup* findAttributeGroupByName(const char*) const;\n'
            '    hkReferencedObject* findAttributeObjectByName(const char*, const hkClass*) const;\n'
            '    hkRefVariant findAttributeVariantByName(const char*) const;\n'
            '    hkArray<hkxAttributeGroup>')
    if path in (HOLDER_DTOR, GROUP_DTOR):
        if path == HOLDER_DTOR:
            begin, end = 'struct S_00e3eaa0_Allocator\n', 'inline void* __cdecl operator new('
            cls, address = 'hkxAttributeHolder', 'e3eaa0'
        else:
            begin, end = 'struct DFD840Allocator\n', 'struct CpuAllocator\n'
            cls, address = 'hkxAttributeGroup', 'dfd840'
        replace(begin, end, '#include "fnv_win32_hk_attribute_cleanup.inl"\n'
                f'// @fnv 0x00{address}\n{cls}::~{cls}() noexcept {{\n}}\n\n', [address])
    if path == GROUP_DTOR:
        # MSVC emits DFD8D0/DFD900's two flag tests from the virtual dtors.
        replace('struct CpuAllocator\n', '}  // namespace fnv_00dfd8d0',
                '''// DFD8D0 (holder) and DFD900 (node) use the same deallocation path.
void hkxAttributeHolder::operator delete(void* storage) noexcept {
    unsigned short size;
    std::memcpy(&size, static_cast<const char*>(storage) + 4, sizeof(size));
    hkMemoryRouter::getInstance().heap().blockFree(storage, size);
}
''', ['dfd900', 'dfd8d0'])
        source = source.replace('}  // namespace fnv_00dfd8d0', '')
    if path == HOLDER_DTOR:
        replace('inline void* __cdecl operator new(', 'namespace fnv_00dfe360 {', '''#include <new>
// @fnv 0x00e3e950
hkxAttributeHolder::hkxAttributeHolder(const hkxAttributeHolder& other)
    : hkReferencedObject(other) {
    auto& heap = hkMemoryRouter::getInstance().heap();
    const int count = other.m_attributeGroups.m_iElementCount;
    if (count > 0)
        hkArrayUtil::_reserve(heap, &m_attributeGroups, count, sizeof(hkxAttributeGroup));
    for (int i = 0; i < count; ++i) {
        auto* group = ::new(m_attributeGroups.m_data + i) hkxAttributeGroup;
        *group = other.m_attributeGroups.m_data[i];
    }
    m_attributeGroups.m_iElementCount = count;
}

''', ['e3e950'])
    if path == SEARCH:
        replace('inline hkRefPtrE_blk_00e20000_o2::~', 'template <class T> __forceinline void destructAll2', '')
        replace('__forceinline void destructAll(Elem40*', 'template <class T> __forceinline void destructAll(T*', '')
        replace('struct BaseE3EAA0\n', 'struct E3F0F0Less\n',
                '#include "fnv_win32_hkx_node.inl"\n', ['e3ed80'])
        replace('struct BE3E7E0Entry\n', 'void __cdecl SetEntity();', SHARED + '''
namespace fnv_00cb0fe0 {
int CompareStringsCaseInsensitive(const char*, const char*);
}
// @fnv 0x00e3e7e0
const hkxAttributeGroup* hkxAttributeHolder::findAttributeGroupByName(const char* name) const {
    if (!name)
        return nullptr;
    for (int i = 0; i < m_attributeGroups.m_iElementCount; ++i) {
        const auto& group = m_attributeGroups.m_data[i];
        const char* label = group.m_name.cString();
        if (label && !fnv_00cb0fe0::CompareStringsCaseInsensitive(label, name))
            return &group;
    }
    return nullptr;
}
''', ['e3e7e0'])
        replace('namespace ns_e3e8 {', 'struct S_00e3f280_Entry', '''// @fnv 0x00e3e8e0
hkReferencedObject* hkxAttributeHolder::findAttributeObjectByName(
        const char* name, const hkClass* expected) const {
    if (!name)
        return nullptr;
    const hkRefVariant found = findAttributeVariantByName(name);
    if (!found.m_pRetainedObject)
        return nullptr;
    if (expected && fnv_00cb0fe0::CompareStringsCaseInsensitive(
            expected->getName(), found.hkRefVariant_getClass()->getName()))
        return nullptr;
    return found.m_pRetainedObject;
}
''', ['e3e8e0'])
    if path == HOLDER:
        replace('namespace fnv_00e3e840 {', 'extern int DAT_012681d4;',
                '#include "fnv_win32_hk_attribute_lookup.inl"\n', ['e3e840'])
        replace('struct E5C4Obj\n', 'extern "C" void _ReadWriteBarrier', '', ['e5c4d0'])
    if path == VARIANT:
        source = '#include "hkRefVariant.h"\n' + source
        replace('struct FUN_00d47770\n', 'extern hkVtableClassRegistry* DAT_01269b10;', '''// @fnv 0x00d47770
void hkRefVariant::FUN_00d47770(const void* object, const hkClass*) {
    auto* incoming = static_cast<hkReferencedObject*>(const_cast<void*>(object));
    if (incoming)
        incoming->addReference();
    if (m_pRetainedObject)
        m_pRetainedObject->removeReference();
    m_pRetainedObject = incoming;
}

''', ['d47770'])
        replace('struct ReferencedObjectHolder\n', 'extern int DAT_010cf9c8;', '''// @fnv 0x00d477a0
const hkClass* hkRefVariant::hkRefVariant_getClass() const {
    return m_pRetainedObject ? DAT_01269b10->GetClassFromVirtualInstance(m_pRetainedObject) : nullptr;
}

''', ['d477a0'])
    if path == GROUP:
        replace('// FUN_00e5cec0 - forwards', 'struct S_00e5cfb0_Object {', '''
// FUN_00e5cec0 - insert by splicing without deletion.
// @fnv 0x00e5cec0
template<> void hkArrayBase<hkxAttribute>::_insertAt(hkMemoryAllocator& heap, int index,
        const hkxAttribute* entries, int count) {
    _spliceInto(heap, index, 0, entries, count);
}

''', ['e5cec0'])
        replace('struct GlobalObjectO2_00d472a0 { int x; };', 'struct FUN_00e459c0_class',
                '#include "fnv_win32_hk_attribute_types.inl"\n',
                ['e5c5b0', 'e5c5f0', 'e5c610', 'e5c650', 'e5c670'])
        replace('extern const char* const g_0126c5f0_arg1;', 'struct FUN_00e406d0_cls', '',
                ['e5c5d0', 'e5c630', 'e5c690'])
        # CharBuffer and DiagnosticLogger also serve unrelated constraint code.
        replace('struct FUN_00e5c490_entry', 'struct CharBuffer {',
                '#include "fnv_win32_hk_attribute_values.inl"\n', ['e5c490', 'e5c6b0'])
        replace('extern const char str_010ecd20[]', '// FUN_00e5cec0', '', ['e5c7a0', 'e5c8b0', 'e5c9b0'])
        replace('int hkxAttributeGroup_getIntValue(const char*, bool, unsigned*);',
                'struct UnkRet;', '', ['e5c8a0'])
        replace('namespace ns_e5c5 {', 'extern float DAT_010ea628;', '', ['e5c540'])
    if path == ENUM:
        replace('struct hkPairE63E\n', 'struct FnvCpu_FUN_00e687f0_CpuObject', SHARED + '''
// @fnv 0x00e63e80
int HkAttributes::Enum::findValue(int key, const char** out) const {
    for (int i = 0; i < items.m_iElementCount; ++i) {
        if (items.m_data[i].value == key) {
            *out = items.m_data[i].name.cString();
            return 0;
        }
    }
    return 1;
}
''', ['e63e80'])
    if path in (VECTOR, QUAT):
        routine = 'e5ca80' if path == VECTOR else 'e5cb40'
        if re.findall(r'// @fnv 0x00([a-f0-9]{6})', source) != [routine]:
            raise ValueError(f'Unexpected variant: {path}')
        return SHARED + (lanes(routine, 'Vector', 162) if path == VECTOR else lanes(routine, 'Quaternion', 179))
    if path == ATTRIBUTES:
        replace('__forceinline void* __cdecl operator new(', '#include "hkErrStream.h"',
                '#include "fnv_win32_hk_attribute_copy.inl"\n', ['e5cdb0'])
        replace('struct __declspec(align(16)) HMat4', '// Default construction entry point',
                SHARED + r'''#include "fnv_native_havok_base.h"
#include "hkError.h"

void hkxAttributeGroup::reportMissing(const char* prefix, const char* name, int line) const {
    alignas(16) char scratch[512];
    hkErrStream message(scratch, sizeof(scratch));
    hkOstream& output = message;
    output << prefix << name << " not found in " << m_name << " attribute group";
    DAT_01268360->message(1, 0xabbaab81, scratch, ".\\Attributes\\hkxAttributeGroup.cpp", line);
}

''' + lanes('e5cc00', 'Matrix', 196, 16), ['e5cc00'])
        source += '\n// End attribute unit\n'
        replace('// Default construction entry point', '// End attribute unit', '', ['e5cce0'])
    if path.endswith('/hkphavoksnapshot_ehsc_noehsc_variant.cpp'):
        replace('__forceinline hkRefVariant::~hkRefVariant()', 'class hkRootLevelContainerNamedVariant', '')
    return source
