"""Use one native NiPSysModifier base in the Win32 particle factories."""
from x86_doors import block, edit
from x86_particle_loaders import PARTICLE


def particle_modifier(text, path):
    if path == 'include/NiPSysModifier.h':
        text = edit(text, '    NiPSysModifier();', '''    static const NiRTTI ms_RTTI;
    const NiRTTI* GetRTTI() const override;
    void GetViewerStrings(NiViewerStringsArray* strings) override;
    NiPSysModifier();''')
        return edit(text, 'virtual void Update(float time, NiPSysData* data);',
                    'virtual void Update(float time, NiPSysData* data) = 0;')
    if path == PARTICLE + 'nipsysmodifier.cpp':
        text = block(text, 'extern const char* const g_01202528_arg1;', '// @fnv 0x00c31830', '')
        text = edit(text, 'if (::IsSameAs(pkObject)', 'if (NiObject::IsEqual(pkObject)')
        # The old tail constructs and destroys with a hard-coded table. The
        # compiler now emits the scalar deleting destructor from the real bases.
        tail = text[text.index('extern "C" char* DAT_0109b220;'):]
        if not tail.rstrip().endswith('    return modifier;\n}') or tail.count('// @fnv ') != 3:
            raise ValueError('Review NiPSysModifier lifetime and viewer methods')
        return edit(text, tail, '#include "fnv_win32_particle_modifier.inl"\n')
    if path == 'include/NiPSysEmitter.h':
        # Both emitter tables supply D070A0 at slot 35.
        return edit(text, '    virtual ~NiPSysEmitter();', '''    virtual ~NiPSysEmitter();
    void Update(float, NiPSysData*) override {}''')
    if path == PARTICLE + 'bsstrippsysdata.cpp':
        text = block(text, 'struct FUN_00c25de0_shell', '// @fnv 0x00c24c90', '''#include "fnv_win32_particle_trail.h"
// 00C25DE0
float TrailSystem::GetEntryFloat(unsigned short index)
{
    return buffers[index].lastTime;
}

''')
        return block(text, 'struct FUN_00c25d40_entry', 'extern "C" void __cdecl NiFree', '''// 00C25D40 retains the preallocated records.
void TrailSystem::ResetEntry(unsigned short index)
{
    auto& entry = buffers[index];
    entry.count = entry.added = 0;
    entry.capacity = maxCount;
    entry.lastTime = kNegMax.f;
    entry.first = -1;
    entry.next = 0;
    entry.unk0c = entry.remaining = maxCount;
}

''')
    if path == 'src/staging/blk_00c20000_o2.cpp':
        text = block(text, 'struct TrailVector\n', 'struct TrailFrame\n',
                     '#include "fnv_win32_particle_trail.h"\n')
        return block(text, 'struct TrailSystem\n', '// Adds a new trail record', '')
    return derived(text, path)


def derived(text, path):
    if path == PARTICLE + 'nipsysdragfieldmodifier.cpp':
        # 00C2C8D0 calls 00C31FF0 then installs the drag-field table.
        text = edit(text, 'extern NiPoint3 _NiPoint3_ZERO;', '''#include "fnv_win32_field_modifier.h"
#include "fnv_point_zero.h"
extern NiPoint3 _NiPoint3_ZERO;''')
        text = edit(text, 'BSFadeNode::operator new(0x40)', 'NiMemObject::operator new(0x40)')
        text = edit(text, '::new (clone) NiPSysFieldModifier;', 'ConstructFieldModifier(clone);')
        return edit(text, '*(NiPoint3*)((char*)clone + 0x34) = _NiPoint3_ZERO;',
                    'FnvPoint::CopyZero((char*)clone + 0x34);')
    if path == 'include/BSPSysSimpleColorModifier.h':
        return block(text, '    virtual void LinkObject(NiStream& stream);', '    NiColorA kColor1;', '''    static const NiRTTI ms_RTTI;
    BSPSysSimpleColorModifier();
    const NiRTTI* GetRTTI() const override;
    NiObject* MakeClone(CloningProcess&) override;
    void LoadBinary(NiStream&) override;
    void SaveBinary(NiStream&) override;
    bool IsEqual(NiObject*) const override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    void Update(float, NiPSysData*) override;

''')
    if path == 'src/staging/blk_00c60000_od_ob1_variant.cpp':
        text = edit(text, 'extern "C" void* g_01204390;', '')
        return block(text, 'namespace fnv_00c60b20 {', 'void* NiMalloc(unsigned int size);', '')
    if path == 'src/staging/blk_00c60000_od.cpp':
        # 00C60910/00C60930 simply forward to the parent. Remove the
        # mismatched wrappers, not the neighboring strip/attach methods.
        for start, stop in (
                ('// @fnv 0x00c60910', 'struct FUN_00c61430_Class'),
                ('// The shared color modifier has no constructor declaration.', 'int _sprintf_s('),
                ('struct FUN_00c60700_Class', 'template <class T> void __cdecl ReadBinaryValue'),
                ('struct FUN_00c60850_Class', 'void __cdecl FUN_00c31750(void);'),
                ('struct FUN_00c60d10_Class', 'struct A51BF0Base'),
                ('class SimpleColorModifierClone :', 'struct GlobalObject_00a7b610;')):
            text = block(text, start, stop, '')
        text = block(text, 'struct SpawnedObject_b9118\n', 'struct FUN_00c61c50_cls',
                     '#include "fnv_win32_particle_color.inl"\n\n')
        text = edit(text, 'int strcpy_s(char* dst, size_t size, const char* src);\nsize_t strlen(const char*);',
                    '#include <string.h>')
        text = edit(text, 'unsigned int __cdecl NiGetViewerString_00a7d550(const char* name, float f);', '')
        for call in ('"Damping", *(float*)((char*)this + 0x20)', '"fUpdateDeltaTime", m_fValue'):
            expr = f'NiGetViewerString_00a7d550({call})'
            text = edit(text, expr, f'reinterpret_cast<unsigned int>({expr})')
        text = block(text, 'struct SimpleColorModifierEntries :', '// For each particle, lerps RGB', '')
        return edit(text, 'void SimpleColorModifierEntries::UpdateParticleColors(',
                    'void BSPSysSimpleColorModifier::Update(')
    if path == PARTICLE + 'nipsysdragmodifier.cpp':
        text = block(text, 'struct StreamArray;', '#ifndef _WIN64',
                     '#include "fnv_win32_particle_drag.h"\n\n')
        return edit(text, 'NiPSysModifier::FUN_00c31950(kStream);', 'NiPSysModifier::SaveBinary(kStream);')
    if path == PARTICLE + 'nipsysvortexfieldmodifier.cpp':
        text = block(text, 'struct AirField\n', '    float axisSquared = axis.SquaredLength();', '''}
#include "fnv_win32_particle_drag.h"
// 00C2C170. Both transforms are at +68. Snapshot them before the
// inverse and multiplication, just as in the two PC rep movsd loops.
void NiPSysDragModifier::Update(float fTime, NiPSysData* data)
{
    using namespace fnv_00c2c170;
    static_assert(offsetof(AirNode, world) == 0x68);
    static_assert(offsetof(AirParticles, count) == 0x50 && offsetof(AirParticles, particles) == 0x70);
    const auto* pkData = reinterpret_cast<const AirParticles*>(data);
    const float magnitude = m_fDragStrength;
    if (!(magnitude > 0.0f) || !pkData->count || !m_pkDragObj)
        return;
    const auto fieldWorld = reinterpret_cast<const AirNode*>(m_pkDragObj)->world;
    auto transform = reinterpret_cast<const AirNode*>(m_pkTarget)->world;
    NiTransform inverse;
    transform.CalculateInverse(inverse);
    transform = inverse * fieldWorld;
    NiPoint3 unit = transform.m_Rotate * m_kDragDirection;
    unit.Unitize();
    const AirVector axis{unit.x, unit.y, unit.z};
    const float nearDistance = m_fFirstLightParameter;
    const float farDistance = m_fSecondLightParameter;
''')
        return edit(text, '}  // namespace fnv_00c2c170', '')
    if path == 'src/staging/blk_00c40000_od.cpp':
        text = edit(text, '    unsigned int fUpdateDeltaTime;', '''    void Initialize(NiPSysData*, unsigned short) override;
    void Update(float, NiPSysData*) override;
    float fUpdateDeltaTime;''')
        text = block(text, 'struct FUN_00c25d40_Class {', 'struct FUN_00c5ffd0 :', '''#include "fnv_win32_particle_trail.h"
static_assert(offsetof(BSPSysStripUpdateModifier, fUpdateDeltaTime) == 0x18);
// 00C5FD70
void BSPSysStripUpdateModifier::Initialize(NiPSysData* data, unsigned short index)
{
    reinterpret_cast<TrailSystem*>(data)->ResetEntry(index);
}

''')
        return block(text, 'struct FDA0Key {', 'struct Inner5b', '''// 00C5FDA0: equality does not advance the ring. 00C26120
// appends a point, not a timestamp assignment.
void BSPSysStripUpdateModifier::Update(float time, NiPSysData* data)
{
    auto* strip = reinterpret_cast<TrailSystem*>(data);
    const auto count = strip->activeCount;
    for (unsigned short i = 0; i < count; ++i)
        if (time - strip->GetEntryFloat(i) > fUpdateDeltaTime)
            strip->AddTrailPoint(i, time);
}

''')
    if path == PARTICLE + 'nipsysgrowfademodifier_decls.h':
        return edit(text, '    virtual void LoadBinary(NiStream&);', '''    virtual void LoadBinary(NiStream&);
    void Update(float, NiPSysData*) override;''')
    if path == PARTICLE + 'nipsysgrowfademodifier.cpp':
        text = edit(text, 'extern float DAT_010c09c0;', 'static constexpr float DAT_010c09c0 = 0.0001f;')
        text = block(text, 'struct FUN_00c2a390_shell :', '// For each active particle', '''static_assert(offsetof(ParticleData_00c2a390, scales) == 0x54);
static_assert(offsetof(ParticleData_00c2a390, particles) == 0x70);
static_assert(sizeof(ParticleInfo_00c2a390) == 0x1c);
''')
        text = edit(text, 'void FUN_00c2a390_shell::ComputeParticleScales(unsigned int, ParticleData_00c2a390* data)\n{',
                    '''void NiPSysGrowFadeModifier::Update(float, NiPSysData* input)
{
    auto* data = reinterpret_cast<ParticleData_00c2a390*>(input);''')
        text = block(text, 'class A4b0Cls : public NiPSysModifier', '    NiPSysModifier* __thiscall NiPSysGrowFadeModifier_CreateClone', '''class A4b0Cls : public NiPSysGrowFadeModifier
{
public:
    A4b0Cls() : NiPSysGrowFadeModifier() {}
''')
        for off, field in zip(('18', '1c', '20', '24', '28'),
                              ('fGrowTime', 'usGrowGeneration', 'fFadeTime', 'usFadeGeneration', 'fBaseScale')):
            text = edit(text, f'p->m_{off} = m_{off};', f'p->m_{field} = m_{field};')
        return text
    return text
