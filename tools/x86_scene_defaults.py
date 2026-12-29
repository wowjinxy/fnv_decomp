"""Win32 owned scene defaults; keep SDM and process-exit references distinct."""
from x86_doors import block, edit
from x86_scene_lock import NI

ALPHA = NI + 'nialphaproperty.cpp'
CULLING = NI + 'nicullingproperty.cpp'
SHADE = NI + 'nishadeproperty.cpp'
STENCIL = NI + 'nistencilproperty_o2_variant.cpp'
MATERIAL = NI + 'nimaterialproperty.cpp'
TEXTURE = NI + 'nitexturingproperty.cpp'
EFFECT = NI + 'nitextureeffect.cpp'
EFFECT_HEADER = NI + 'nitextureeffect.h'
SDM = NI + 'nimainsdm.cpp'
DITHER = NI + 'niditherproperty.cpp'
FOG = NI + 'nifogproperty.cpp'
SEQUENCE = NI + 'nitexture.cpp'
VERTEX = NI + 'nivertexcolorproperty.cpp'
SPECULAR = 'src/staging/blk_00a80000_o2.cpp'
PROPERTY_CTOR = 'src/staging/blk_00420000_od.cpp'
PROPERTY_DTOR = 'src/fallout_shared/multiboundmarkerdata.cpp'
STENCIL_CTOR = 'src/staging/blk_00480000_od.cpp'
WATER = 'src/fallout_shared/bgsautowater.cpp'
SKY = 'src/fallout/misc/main.cpp'
STENCIL_HEADER = '#include "fnv_win32_stencil.h"\n'
VERTEX_COUNT = NI + 'niavobject_od_variant.cpp'
MODEL_LOADER = 'src/fallout_shared/modelloader.cpp'
BIPED = 'src/fallout_shared/bipedanim.cpp'
MODEL_READS = {
    BIPED: 4,
    'src/fallout_shared/facegen/bsfacegenmorph.cpp': 2,
    'src/fallout_shared/globalfunc.cpp': 2,
}
GEOMETRY_DATA = '#include "NiGeometry.h"\n#include "NiGeometryData.h"\n'
SHUTDOWN = 'src/staging/blk_00a60000_o2.cpp'
CACHE = 'src/staging/blk_00e80000_o2.cpp'
RENDERER = 'src/gamebryo2.2/corelibs/niconsolerenderer/'
SHADER = RENDERER + 'nid3dshaderfactory.cpp'
CONSOLE = RENDERER + 'niconsolerenderer.cpp'
GLOBALS = 'src/generated/global_object_initializers_o2.cpp'
RTTI = '#include "NiRTTI.h"\nextern const NiRTTI g_cullingPropertyRTTI;\n'
HEADER = '#include "fnv_win32_scene_defaults.h"\n'
MAP_NAMES = 'NiFixedString NiTexturingProperty::ms_kTextureMapNames[10];'


def owner(name):
    return HEADER + 'namespace fnv_scene { DefaultProperty ' + name + '; }\n\n'


def init_parent(text, path):
    # These hand-built objects call A5C200, then install the concrete
    # table themselves. A5C200 initializes NiObjectNET, not NiProperty
    # (439260). Leave implicit base initialization in C++ ctors alone.
    sites = {
        CULLING: ('p',), DITHER: ('property', 'copy'), FOG: ('property',),
        SHADE: ('node', 'replacement'), SEQUENCE: ('p',), SPECULAR: ('p',),
    }
    for var in sites.get(path, ()):
        text = edit(text, f'{var}->NiProperty::NiProperty();',
                    f'{var}->NiObjectNET::NiObjectNET();')
    if path == VERTEX:
        text = edit(text, 'p->NiProperty::NiProperty();', 'p->NiObjectNET::NiObjectNET();', 2)
    if path == SEQUENCE:
        text = edit(text, 'NiProperty* p = (NiProperty*)NiRefObject::operator new(0x18);',
                    'NiObjectNET* p = static_cast<NiObjectNET*>(NiMemObject::operator new(0x18));')
        text = edit(text, 'Allocates a 0x18-byte NiProperty, runs its constructor,',
                    'Allocates the 0x18-byte sequence helper, initializes NiObjectNET,')
    if path in (CULLING, SHADE):
        var = 'pProperty' if path == CULLING else 'pkObject'
        text = edit(text, f'::new ({var}) NiProperty();', f'::new ({var}) NiObjectNET();')
    if path == STENCIL:
        for var in ('p', 'pkObject', 'obj'):
            text = edit(text, f'::new ({var}) NiProperty;', f'::new ({var}) NiObjectNET;')
    if path == CULLING:
        text = edit(text, 'extern "C" void __fastcall FUN_00a5c200(void*);\n', '')
        text = edit(text, 'FUN_00a5c200(allocated);', 'allocated->NiObjectNET::NiObjectNET();')
    # AA13E0, not a command dispatcher. Limit the conversion to the
    # checked allocation sizes; other uses of that spelling are unrelated.
    allocations = {
        CULLING: ('sizeof(NiCullingProperty)',),
        SHADE: ('32',), VERTEX: ('0x1c',),
        FOG: ('0x2c', 'sizeof(NiFogProperty)', 'sizeof(NiFogProperty)'),
    }
    for size in set(allocations.get(path, ())):
        text = edit(text, f'Object_DispatchCommandFour({size})',
                    f'NiMemObject::operator new({size})', allocations[path].count(size))
    return text


def water_geometry(text):
    # 56C7F0 and 4A8A90 borrow different scene handles via 559450.
    # Keep the existing owner and destructor; neither read takes a reference.
    text = block(text, 'struct AVObj\n', '#include "TESWaterForm.h"', '''#include "NiGeometry.h"
struct NodeObj
{
    ~NodeObj();
    NiAVObject* Model() const { return model; }
    NiGeometry* Geometry() const { return geometry; }
    int FUN_0049e3e0(unsigned int);
    unsigned char prefix[0x2c];
    NiAVObject* model;
    NiGeometry* geometry;
};
static_assert(offsetof(NodeObj, model) == 0x2c);
static_assert(offsetof(NodeObj, geometry) == 0x30);
''')
    text = edit(text, 'AVObj* bufA;', 'NiGeometry* bufA;')
    text = edit(text, '->GetModel_0056c7f0()', '->Model()', 4)
    text = edit(text, '->NiTimeController_GetNext()', '->Geometry()', 5)
    text = edit(text, '->AssignFixedString(', '->SetName(', 2)
    text = edit(text, '->FUN_0049ec60()', '->GetVertices()')
    return edit(text, '->NiGeometry_GetVertexCount()', '->GetVertexCount()')


def scene_defaults(text, path):
    if path in MODEL_READS:
        if path == BIPED:
            # 4ADDE0 invokes 66B0D0 on the +BC smart pointer. This is
            # assignment, unlike the borrowed read at 43FAD0.
            text = block(text, 'struct FUN_004adde0_shell\n', '// @fnv 0x004adde0',
                         'static_assert(offsetof(NiGeometry, m_spSkinInstance) == 0xbc);\n')
            text = edit(text, '''void FUN_004adde0_shell::NiGeometry_SetSkinInstance(NiNode* pSkinInstance)
{
    m_ptr = pSkinInstance;
}''', '''void NiGeometry::SetSkinInstance(NiSkinInstance* pSkinInstance)
{
    m_spSkinInstance = pSkinInstance;
}''')
        return edit(text, '->NiGeometry_GetModelData()', '->GetModelData()', MODEL_READS[path])
    if path == MODEL_LOADER:
        # Both call 559450. These aren't BSStringT conversions. GetModelData
        # is already emitted by NiTimeController and Font at the same +B8.
        text = block(text, 'namespace fnv_0043fad0 {', 'extern ProcessLists g_011d5a44;', '''#include "NiGeometry.h"
static_assert(offsetof(NiGeometry, m_spSkinInstance) == 0xbc);
// @fnv 0x0043fad0
NiSkinInstance* NiGeometry::GetSkinInstance()
{
    return m_spSkinInstance.m_pObject;
}

''')
        return block(text, 'namespace fnv_005495f0 {', '// @fnv 0x00559450',
                     '// 005495F0: NiGeometry::GetModelData, shared inline implementation.\n')
    if path == VERTEX_COUNT:
        text = block(text, 'struct Flt\n', '// @fnv 0x00456650', GEOMETRY_DATA + '''
static_assert(offsetof(NiGeometry, m_spModelData) == 0xb8);
static_assert(offsetof(NiGeometryData, m_usVertices) == 8);
''')
        return edit(text, '''unsigned short FUN_00456650_shell::NiGeometry_GetVertexCount() const
{
    return ((TESActorBaseData*)((const Flt*)((const char*)this + 0xb8))->operator unsigned int())->GetFatigue();
}''', '''unsigned short NiGeometry::GetVertexCount()
{
    return m_spModelData.m_pObject->m_usVertices;
}''')
    if path == PROPERTY_CTOR:
        # 439260 calls A5C200 and installs NiProperty's own method table.
        text = block(text, 'struct NiPropertyBase\n', '// @fnv 0x00439260',
                     '#include "NiProperty.h"\nstatic_assert(sizeof(NiProperty) == 0x18);\n\n')
        return edit(text, 'FUN_00439260::FUN_00439260()\n{}', 'NiProperty::NiProperty() = default;')
    if path == PROPERTY_DTOR:
        # 439290 calls 4392C0 before conditionally freeing the 0x18 bytes.
        # Let C++ destroy NiObjectNET exactly once, including on unwind.
        text = edit(text, 'void __fastcall DestroyNiProperty(NiProperty* property);\n', '')
        text = edit(text, '    DestroyNiProperty(this);', '    this->NiProperty::~NiProperty();')
        return edit(text, '''void __fastcall DestroyNiProperty(NiProperty* property)
{
    property->NiObjectNET::~NiObjectNET();
}''', 'NiProperty::~NiProperty() = default;')
    if path == STENCIL_CTOR:
        text = block(text, 'struct FUN_0049ec60\n', 'extern int DAT_010159d4;', GEOMETRY_DATA + '''
static_assert(offsetof(NiGeometry, m_spModelData) == 0xb8);
static_assert(offsetof(NiGeometryData, m_pkVertex) == 0x20);
// @fnv 0x0049ec60
NiPoint3* NiGeometry::GetVertices()
{
    return m_spModelData.m_pObject->m_pkVertex;
}

''')
        text = block(text, 'class FUN_00439260\n', '// @fnv 0x0049ec80', STENCIL_HEADER)
        text = edit(text, '    NiAlphaProperty_SetAlphaBlending(0);\n    NiStencilProperty_SetStencilFunction(4);',
                    '    SetEnabled(false);\n    NiStencilProperty_SetStencilFunction(4);')
        return edit(text, '    FUN_0049ede0(3);', '    SetPassAction(3);')
    if path == SKY:
        # 877845 constructs a stencil, not an alpha property. 50F9A0
        # stores a full word at +1C, not the byte at +1A.
        text = edit(text, 'namespace fnv_00877730 {', STENCIL_HEADER + 'namespace fnv_00877730 {')
        text = block(text, 'struct FUN_0049ec80_Property : NiRefObject\n', 'struct HostV\n', '')
        return edit(text, '''        NiAlphaProperty* obj = new NiAlphaProperty;
        ((NiAlphaProperty*)obj)->NiAlphaProperty_SetAlphaBlending(true);
        obj->FUN_0049ede0(2);
        obj->FUN_0050f9a0(0xff);''', '''        auto* obj = new ::FUN_0049ec80;
        obj->SetEnabled(true);
        obj->SetPassAction(2);
        obj->SetReference(0xff);''')
    if path == WATER:
        text = water_geometry(text)
        # 49E6B3 uses the same constructor, then changes only the draw mode.
        text = edit(text, '#include "../../include/NiStencilProperty.h"\n',
                    '#include "../../include/NiStencilProperty.h"\n' + STENCIL_HEADER)
        text = edit(text, 'NiStencilProperty* minY;', 'FUN_0049ec80* minY;')
        text = edit(text, 'new NiStencilProperty;', 'new FUN_0049ec80;')
        # 49ED40 invokes 49ED70, then AA1460 only for a deleting call.
        text = edit(text, 'extern void __cdecl __Dummy_00b6fef0(void*, unsigned int);',
                    'static_assert(sizeof(NiStencilProperty) == 0x24);')
        text = edit(text, 'this->NiStencilProperty::~NiStencilProperty();', 'this->NiStencilProperty::Destroy();')
        text = edit(text, '__Dummy_00b6fef0(this, 0x24);',
                    'NiMemObject::operator delete(this, sizeof(NiStencilProperty));')
        return edit(text, '    DestroyBase();', '    this->NiProperty::~NiProperty();')
    text = init_parent(text, path)
    if path == ALPHA:
        text = block(text, 'struct RefObj\n', '// @fnv 0x00a5cf60', owner('alpha'))
        text = block(text, '    if (DAT_011f4410)\n    {', '\n}', '    fnv_scene::alpha.Set(nullptr);')
        text = block(text, '    if (DAT_011f4410 != (RefObj*)pAlphaProperty)', '\n}',
                     '    fnv_scene::alpha.Set(reinterpret_cast<NiAlphaProperty*>(pAlphaProperty));')
    elif path == CULLING:
        text = block(text, 'struct GlobalObjectO2_00a7b610;\n', '// @fnv 0x00a8f520',
                     RTTI + 'static_assert(sizeof(NiRTTI) == 8);\n\n')
        text = edit(text, 'GlobalObjectO2_00a7b610* __cdecl NiCullingProperty_GetRTTI()',
                    'const NiRTTI* __cdecl NiCullingProperty_GetRTTI()')
        text = edit(text, 'return &g_011f5d20;', 'return &g_cullingPropertyRTTI;')
        text = edit(text, 'extern const char* g_pcA8F690Name;\n', '')
        text = edit(text, 'NiViewerStrings_NiGetViewerString_Title(g_pcA8F690Name)',
                    'NiViewerStrings_NiGetViewerString_Title(g_cullingPropertyRTTI.m_pcName)')
        text = block(text, '__forceinline void DecCullingPropertyRef(', '// @fnv 0x00a8f5b0', owner('culling'))
        text = edit(text, 'g_011f5d20.cullingProperty = fresh;', 'fnv_scene::culling.Set(fresh);')
        text = edit(text, 'extern NiCullingProperty* DAT_011f5d28;\n', '')
        text = block(text, '    if (DAT_011f5d28 != 0)', '\n}', '    fnv_scene::culling.Set(nullptr);')
    elif path == GLOBALS:
        # Keep FB6130 in its original initialization order. A7B610 writes
        # two pointers; the generic generated holder only has four bytes.
        text = '#include "NiProperty.h"\n' + RTTI + text
        text = edit(text, 'GlobalObjectO2_00a7b610 g_011f5d20(g_011f5d20_arg0, g_011f5d20_arg1);',
                    'const NiRTTI g_cullingPropertyRTTI("NiCullingProperty", &NiProperty::ms_RTTI);')
    elif path == SHADE:
        text = edit(text, 'namespace fnv_00a81590 {\n', '')
        text = edit(text, '}  // namespace fnv_00a81590\n', '')
        text = block(text, 'inline void ReleaseProperty(NiShadeProperty* property)', '// @fnv 0x00a81520', owner('shade'))
        text = edit(text, 'DAT_011f5ae8.set(replacement);', 'fnv_scene::shade.Set(replacement);')
        text = edit(text, 'extern NiShadeProperty* DAT_011f5ae8;\n', '')
        text = block(text, '    if (DAT_011f5ae8)', '\n}', '    fnv_scene::shade.Set(nullptr);')
    elif path == STENCIL:
        text = edit(text, 'extern NiObject* DAT_011f4a14;\n', owner('stencil'))
        text = block(text, '    if (DAT_011f4a14)', '\n}', '    fnv_scene::stencil.Set(nullptr);')
        text = block(text, '    if ((NiStencilProperty*)DAT_011f4a14 != obj)', '\n}', '    fnv_scene::stencil.Set(obj);')
    elif path == MATERIAL:
        text = block(text, 'extern void* DAT_011f4a64;\n\nstruct Holder', '// @fnv 0x00a75a40', '')
        text = edit(text, 'extern void* DAT_011f4a64;\n', owner('material'))
        text = block(text, '    NiRefObject* pFadeNode = (NiRefObject*)(pMemory ?', '\n}',
                     '    fnv_scene::material.Set(pMemory ? static_cast<NiMaterialProperty*>(NiMaterialProperty_ctor(pMemory)) : nullptr);')
        text = block(text, '    if (DAT_011f4a64)\n', '\n}', '    fnv_scene::material.Set(nullptr);')
    elif path == SDM:
        # 00A8A200 releases the blocks owned by the BSCore pointer allocator.
        # 00A8A240 is a second pool: same first-word links, no shared lock.
        text = block(text, 'struct MM\n{\n    void __thiscall _DeallocateAlias(void*);',
                     'struct FUN_00a8f730\n', '''#include "NiTAbstractPoolAllocator.h"
// @fnv 0x00a8a200
void NiTAbstractPoolAllocator_unsigned_int__SDMShutdown()
{
    NiTAbstractPoolAllocator<unsigned>::_SDMShutdown();
}

namespace fnv_single_thread_pool {
    using Node = NiTAbstractPoolAllocator<unsigned>::AllocNode;
    Node* blocks = nullptr; // 011F6034
    Node* freeHead = nullptr; // 011F6038
}

// @fnv 0x00a8a240
void NiTAbstractPoolAllocatorSingleThread_unsigned_int__SDMShutdown()
{
    using namespace fnv_single_thread_pool;
    for (Node* block = blocks; block; )
    {
        Node* next = block->m_pkNext;
        ::operator delete(block);
        block = next;
    }
    freeHead = nullptr;
    blocks = nullptr;
}

''')
        text = edit(text, 'void __cdecl NiTAbstractPoolAllocatorSingleThread_unsigned_int__SDMShutdown();\n', '')
        text = block(text, 'struct FUN_00a928b0_shell\n', 'void __cdecl NiGlobalStringTable__SDMShutdown();',
                     '#include "nitextureeffect.h"\n')
        text = edit(text, 'FUN_00a928b0_shell::NiTextureEffect__SDMShutdown();', 'NiTextureEffect::ShutdownNames();')
        text = edit(text, 'void __cdecl FUN_00a927e0();\n', '')
        text = edit(text, '        FUN_00a927e0();', '        NiTextureEffect::InitializePoint3();')
        # A8A0F1 registers A6AD40, not a void callback. Retain its mapped
        # derived return type and perform the base conversion in the adapter.
        text = edit(text, 'void __cdecl FUN_00a6b410();', '#include "NiTexturingProperty.h"')
        text = edit(text, '        FUN_00a6b410();', '        NiTexturingProperty::InitializePoint3();')
        text = edit(text, 'void __cdecl CreateTexturingProperty();', '''NiTexturingProperty* __cdecl CreateTexturingProperty();
static NiObject* __cdecl LoadTexturingProperty()
{
    return CreateTexturingProperty();
}''')
        text = edit(text, 'FUN_00a64900("NiTexturingProperty", CreateTexturingProperty);',
                    'NiStream::RegisterObjectLoader("NiTexturingProperty", LoadTexturingProperty);')
    elif path == EFFECT_HEADER:
        text = edit(text, 'extern NiFixedString EmptyFS;', '''#include "NiDynamicEffect.h"
#include "NiMatrix3.h"
#include "NiPlane.h"''')
        text = edit(text, '    static void InitializePoint3();',
                    '    static void InitializePoint3();\n    static void ShutdownNames();')
    elif path == EFFECT:
        # 00A927E0, 00A928B0 and 00A92960 share the four entries at
        # 011F5E9C..011F5EA8. Store the replacement before dropping the old handle.
        text = block(text, '    char* pcOld = ms_kTextureEffectNames[0].m_kHandle;', '\n}', '''    static_assert(sizeof(ms_kTextureEffectNames) == 16);
    FnvAssignFixedString(ms_kTextureEffectNames[0], "ProjectedLight");
    FnvAssignFixedString(ms_kTextureEffectNames[1], "ProjectedShadow");
    FnvAssignFixedString(ms_kTextureEffectNames[2], "EnvironmentMap");
    FnvAssignFixedString(ms_kTextureEffectNames[3], "FogMap");''')
        text = block(text, 'extern long DAT_011f5ea0;', '// @fnv 0x00a928b0', '')
        text = block(text, 'void FUN_00a928b0_shell::NiTextureEffect__SDMShutdown()', '\n}', '''void NiTextureEffect::ShutdownNames()
{
    for (auto& name : ms_kTextureEffectNames)
        FnvAssignFixedString(name, nullptr);''')
    elif path == TEXTURE:
        # 011F49B0..011F49D4: A69D80 indexes the same ten handles that
        # A6B410 initializes and A6A6F0 clears in increasing address order.
        text = edit(text, '// @fnv 0x00a6b410', owner('texture') + MAP_NAMES +
                    '\nstatic_assert(sizeof(NiTexturingProperty::ms_kTextureMapNames) == 0x28);\n\n// @fnv 0x00a6b410')
        text = edit(text, 'ms_pDefaultProperty = ::new (TEXTURING_PROPERTY_ALLOCATION) NiTexturingProperty;',
                    'fnv_scene::texture.Set(::new (TEXTURING_PROPERTY_ALLOCATION) NiTexturingProperty);')
    elif path == SHUTDOWN:
        text = edit(text, 'extern NiRefObject* DAT_011f49ac;\n', '#include "NiProperty.h"\n' + HEADER)
        text = block(text, '    if (DAT_011f49ac)\n', '    DAT_011f49b0.Clear();',
                     '    fnv_scene::texture.Set(nullptr);\n')
        slots = [f'DAT_{0x011f49b0 + 4*i:08x}' for i in range(10)]
        text = edit(text, ''.join(f'extern NiFixedString {slot};\n' for slot in slots), '')
        text = edit(text, ''.join(f'    {slot}.Clear();\n' for slot in slots),
                    '    for (auto& name : NiTexturingProperty::ms_kTextureMapNames)\n        name.Clear();\n')
    elif path == CONSOLE:
        text = edit(text, 'namespace fnv_00e750e0 {', '#include "NiProperty.h"\n' + HEADER + 'namespace fnv_00e750e0 {')
        text = edit(text, 'extern Property* lastProperty;\n', '')
        for name in ('p1', 'p2'):
            text = edit(text, f'properties->SetSlot((::Property*){name});', f'properties->SetSlot({name});')
        for name in ('p3', 'input->property'):
            text = edit(text, f'properties->SetSlot((::Property*){name});',
                        f'properties->SetSlot(reinterpret_cast<NiProperty*>({name}));')
        text = edit(text, 'properties->SetSlot((::Property*)lastProperty);',
                    'properties->SetSlot(fnv_scene::texture.value);')
    elif path == SHADER:
        text = edit(text, 'extern void* DAT_011f4a64;\n', '#include "NiProperty.h"\n' + HEADER)
        text = edit(text, 'UpdateShaderMaterialCache(DAT_011f4a64);',
                    'UpdateShaderMaterialCache(fnv_scene::material.value);')
        text = edit(text, '// @fnv 0x00e940d0', '''static_assert(sizeof(ShaderMaterialCache) == 0x48);
static_assert(offsetof(ShaderMaterialSource, cache) == 0x48);
// @fnv 0x00e940d0''')
    elif path == CACHE:
        text = block(text, 'struct FUN_00e940a0_Global {', 'struct FUN_00e940a0_Class {',
                     '#include "NiMaterialProperty.h"\n' + HEADER +
                     'static_assert(offsetof(NiMaterialProperty, m_pvRendererData) == 0x48);\n')
        text = edit(text, '    if (DAT_011f4a64 != 0) {\n        void* p = DAT_011f4a64->unk_48;',
                    '''    auto* material = static_cast<NiMaterialProperty*>(fnv_scene::material.value);
    if (material) {
        void* p = reinterpret_cast<void*>(material->m_pvRendererData);''')
        text = edit(text, 'DAT_011f4a64->unk_48 = 0;', 'material->m_pvRendererData = 0;')
        text = edit(text, 'operator delete(p, 0x48);', 'NiMemObject::operator delete(p, 0x48);')
    return text
