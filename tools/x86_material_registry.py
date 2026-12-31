"""Win32 Gamebryo material registry: shared lifetime and interned-key operations."""
from x86_doors import block, edit
from x86_scene_defaults import NI, SDM

ALPHA = NI + 'nialphaproperty.cpp'
REGISTRY = NI + 'nimaterial.cpp'
SINGLE = NI + 'nisingleshadermaterial.cpp'
STAGE = 'src/staging/blk_00a80000_o2.cpp'
INCLUDE = '#include "fnv_win32_material_registry.h"\n'


def material_registry(text, path):
    if path == SDM:
        text = edit(text, 'struct FUN_00a8f730\n{\n    static void Release();\n};', INCLUDE)
        text = edit(text, 'FUN_00a8f730::Release();', 'FnvMaterials::Shutdown();')
        text = edit(text, 'void __cdecl CreateSdmDerived();', '')
        return edit(text, 'CreateSdmDerived();', 'FnvMaterials::Initialize();')
    if path == ALPHA:
        return block(text, 'void* _NiMalloc(unsigned int);', '// @fnv 0x00a5cef0', INCLUDE + '''
#include "fnv_native_allocator.h"
#include <new>

FnvMaterials::Registry* FnvMaterials::instances;
signed char FnvMaterials::flag;

// @fnv 0x00a8fa50
void FnvMaterials::Initialize()
{
    void* storage = FnvMemory::Allocate(sizeof(Registry));
    instances = storage ? ::new (storage) Registry(37) : nullptr;
    flag = 0;
}

''')
    if path == STAGE:
        text = block(text, 'struct SdmBase;', '// @fnv 0x00a8f750', INCLUDE + '''
#include "fnv_native_allocator.h"
// @fnv 0x00a8f730
void FnvMaterials::Shutdown()
{
    if (instances) {
        instances->~Registry();
        FnvMemory::Free(instances);
    }
    instances = nullptr;
}

''')
        text = edit(text, 'DAT_011f5d30', 'FnvMaterials::flag', 2)
        # A8F810 and the A8FA10 deleting destructor now come from the
        # material class and the instantiated map, respectively.
        text = block(text, 'struct Stub {', 'extern void* _EmptyFS;', '')
        text = block(text, 'struct FUN_00a8f810_class {', 'struct CloningProcess;', '')
        text = block(text, 'extern const void* vftable_SdmDerived;', 'extern char DAT_0109f9a4[];', '')
        return block(text, 'struct HashNode_cls {', 'extern const void* DAT_0109f7f4;', '''
// @fnv 0x00a8fe20
NiMaterial* FnvMaterials::Find(const NiFixedString& name)
{
    if (!name.m_kHandle || !reinterpret_cast<const unsigned*>(name.m_kHandle)[-1])
        return nullptr;
    NiMaterial* result = nullptr;
    instances->GetAt(name, result);
    return result;
}

''')
    if path == 'include/NiMaterial.h':
        return BASE_HEADER
    if path == 'include/NiSingleShaderMaterial.h':
        text = block(text, '    virtual ~NiSingleShaderMaterial();', '    NiFixedString m_kShaderName;', '''
    NiSingleShaderMaterial(const NiFixedString& name, const char* filename, bool createShader);
    ~NiSingleShaderMaterial() override;
    static const NiRTTI ms_RTTI;
    const NiRTTI* GetRTTI() const override;
    bool MatchesShaderFilename(NiShader*, const NiGeometry*, const NiSkinInstance*,
                               const NiPropertyState*, const NiDynamicEffectState*, unsigned) override;
    NiShader* GetCurrentShader(int, int, int, int, int) override;
    void ReleaseShader() override;

''')
        return text + '''
static_assert(sizeof(NiSingleShaderMaterial) == 0x18);
static_assert(offsetof(NiSingleShaderMaterial, m_kShaderName) == 0xc);
static_assert(offsetof(NiSingleShaderMaterial, m_spCachedShader) == 0x10);
static_assert(offsetof(NiSingleShaderMaterial, m_bManualShaderManagement) == 0x14);
'''
    if path == REGISTRY:
        return block(text, 'extern "C" char const* const g_011f6048_arg1;', 'struct ArrayStandIn', INCLUDE + '''
#include "NiMaterial.h"
#include "NiRTTI.h"

const NiRTTI NiMaterial::ms_RTTI("NiMaterial", nullptr);
// @fnv 0x00a8f860
const NiRTTI* NiMaterial::GetRTTI() const { return &ms_RTTI; }

// @fnv 0x00a8f870
extern "C" void __cdecl RunRegistryHandlers() throw()
{
    void* pos = FnvMaterials::instances->GetFirstPos();
    NiFixedString key;
    NiMaterial* material = nullptr;
    while (pos) {
        FnvMaterials::instances->GetNext(pos, key, material);
        if (material)
            material->ReleaseShader();
    }
}

// @fnv 0x00a8f950
NiMaterial::NiMaterial(const NiFixedString& name) : m_name(name)
{
    FnvMaterials::instances->SetAt(m_name, this);
}

// @fnv 0x00a8f810 (00A8F9B0 deleting form)
NiMaterial::~NiMaterial()
{
    FnvMaterials::instances->RemoveAt(m_name);
}

''')
    if path == SINGLE:
        return single_shader(text)
    return text


BASE_HEADER = '''#pragma once
#include "NiRefObject.h"
#include "NiFixedString.h"
class NiRTTI;
class NiShader;
class NiGeometry;
class NiSkinInstance;
class NiPropertyState;
class NiDynamicEffectState;

class NiMaterial : public NiRefObject {
public:
    explicit NiMaterial(const NiFixedString&);
    ~NiMaterial() override;
    static const NiRTTI ms_RTTI;
    virtual const NiRTTI* GetRTTI() const;
    // 0109F73C and 010A21DC: slots 3..17 all target 00E7CD40 (zero, ret).
''' + ''.join(f'    virtual void* vf{i:02}() {{ return nullptr; }}\n' for i in range(3, 18)) + '''
    virtual bool MatchesShaderFilename(NiShader*, const NiGeometry*, const NiSkinInstance*,
                                       const NiPropertyState*, const NiDynamicEffectState*, unsigned) = 0;
    virtual NiShader* GetCurrentShader(int, int, int, int, int) = 0;
    virtual void ReleaseShader() = 0;
    // 00A89AF0: unconditional ret 4 on both tables.
    virtual void vf21(void*) {}
    NiFixedString m_name;
};
static_assert(sizeof(NiMaterial) == 12);
static_assert(offsetof(NiMaterial, m_name) == 8);
'''


def single_shader(text):
    text = block(text, 'extern "C" void* NiSingleShaderMaterial_ms_RTTI;',
                 '// Returns true if pkShader', INCLUDE + '''
#include "NiRTTI.h"
const NiRTTI NiSingleShaderMaterial::ms_RTTI("NiSingleShaderMaterial", &NiMaterial::ms_RTTI);
// @fnv 0x00aa06e0
const NiRTTI* NiSingleShaderMaterial::GetRTTI() const { return &ms_RTTI; }

''')
    text = block(text, 'extern int DAT_010a21dc;', '    if (abCreateShader)', '''
// @fnv 0x00aa06f0
NiSingleShaderMaterial::NiSingleShaderMaterial(const NiFixedString& name, const char* apcString, bool abCreateShader)
    : NiMaterial(name), m_kShaderName(apcString), m_spCachedShader(nullptr), m_bManualShaderManagement(false)
{
''')
    text = edit(text, '    return this;\n}\n\n// The shared NiShader header', '}\n\n// The shared NiShader header')
    # The original manual destructor always drops a cached reference, even
    # when the virtual ReleaseShader operation would leave it alone.
    end = text.index('\n}', text.index('NiShader* NiSingleShaderMaterial::GetCurrentShader(')) + 2
    tail = text[text.index('NiSingleShaderMaterial* __cdecl FindOrCreateShaderEntry('):]
    if tail.count('\n}') != 1:
        raise ValueError('Unexpected material factory tail')
    return text[:end] + '''

// @fnv 0x00aa0870
NiSingleShaderMaterial::~NiSingleShaderMaterial()
{
    if (m_spCachedShader)
        m_spCachedShader->DecRefCount();
}

// @fnv 0x00aa08d0
NiSingleShaderMaterial* __cdecl FindOrCreateShaderEntry(const char* pcName, bool bFlag)
{
    if (auto* found = FnvMaterials::Find(NiFixedString(pcName)))
        return static_cast<NiSingleShaderMaterial*>(found);
    void* storage = NiMemObject::operator new(sizeof(NiSingleShaderMaterial));
    return storage ? ::new (storage) NiSingleShaderMaterial(NiFixedString(pcName), pcName, bFlag) : nullptr;
}
'''
