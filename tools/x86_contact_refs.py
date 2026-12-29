"""Win32 633C90 smart-pointer sites, separated from surrounding records."""
from x86_doors import edit, block

SPLAT = 'src/fallout_shared/screensplatter.cpp'
DECAL = 'src/staging/blk_00620000_o2_od_oy_noo2_variant.cpp'
ZONE = 'src/fallout_shared/havok/bgszonetargetlistener.cpp'
PROC = 'src/fallout/ai/middlehighprocess.cpp'
MAGIC = 'src/fallout/magic/magicshaderhiteffect.cpp'
EYES = 'src/fallout_shared/tesnpc_ctx_variant.cpp'
WATER = 'src/fallout_shared/teswater.cpp'
EXTRA = 'src/staging/blk_00400000_od.cpp'
TARGET = 'src/staging/blk_009a0000_od.cpp'
HIT = 'src/staging/blk_00620000_od.cpp'
REF = '#include "fnv_win32_contact_ref.h"\n'
CAST = '#include "fnv_win32_decal_caster.h"\n'


def contact_refs(text, path):
    if path == HIT:
        text = edit(text, '    void* m_iSecondInteger;', '    FnvContactRef m_iSecondInteger;')
        return REF + text
    if path == SPLAT:
        # GetInstance (622A70) and DestroyStatics (622BC0) share the two
        # zero-initialized caster slots. Keep the large and small owners distinct.
        for slot in ('011cc200', '011cc1fc'):
            text = edit(text, f'extern FUN_00622c80* DAT_{slot};',
                        f'FUN_00622c80* DAT_{slot} = nullptr;')
        text = block(text, 'class FUN_00622c80\n', 'unsigned int bhkCollisionFilter_GetNewSystemGroup();', CAST)
        text = block(text, 'struct Dummy00622c50\n', 'struct IntSettin', '''void FUN_00622c80::operator delete(void* p)
{
    CallWithParam(reinterpret_cast<int>(p));
}

// @fnv 0x00622c50
void* FUN_00622c80::Destroy(unsigned flags)
{
    this->~FUN_00622c80();
    if (flags & 1)
        FUN_00622c80::operator delete(this);
    return this;
}

''')
        for name in ('b5', 'd'):
            text = edit(text, f'((Dummy00622c50*){name})->FUN_00622c50(1)', f'{name}->Destroy(1)')
        text = block(text, 'class FUN_00620ff0\n', '// Initializes m_kSplatters', '')
        return edit(text, '    DecalCaster_Init(value, id);\n}\n}', '    DecalCaster_Init(value, id);\n}')
    if path == ZONE:
        text = edit(text, 'void ourMemalignFree(int apPtr);', 'void ourMemalignFree(void*);')
        return edit(text, '    ourMemalignFree(param);', '    ourMemalignFree(reinterpret_cast<void*>(param));')
    if path == DECAL:
        start = text.index('namespace fnv_00622d60 {')
        end = text.index('}  // namespace fnv_00622d60', start)
        before = text[start:end]
        cast = block(before, 'struct xPtr\n', 'void xFUN_00c82870', '')
        cast = block(cast, 'struct xCaster\n', '// @fnv 0x00622d60', '}\n')
        cast = edit(cast, 'void xCaster::DecalCaster_Init(float afRadius, unsigned int aiGroup)\n{',
                    '''void FUN_00622c80::DecalCaster_Init(float afRadius, unsigned int aiGroup)
{
    using fnv_00622d60::xCinfo;
    using fnv_00622d60::xFilter;
    using fnv_00622d60::xBody;
    using fnv_00622d60::xPhantom;
    using fnv_00622d60::xFUN_00c82870;''')
        cast = edit(cast, '    m_3a0.FUN_0066b0d0(new xBody(&CINFO));',
                    '    m_kSplatters.Set(reinterpret_cast<NiRefObject*>(new xBody(&CINFO)));')
        cast = edit(cast, '    m_3a0->bhkWorldObject_SetName(',
                    '    reinterpret_cast<xPhantom*>(m_kSplatters.value)->bhkWorldObject_SetName(')
        return edit(text, before + '}  // namespace fnv_00622d60', CAST + cast)
    if path == PROC:
        text = block(text, 'struct FUN_00633c90\n', '\n};', '''struct ProcessRef
{
    FnvContactRef ref;
    int f_04, f_08, f_0c;
    explicit ProcessRef(NiRefObject* p) : ref(p) {}''')
        text = edit(text, '    FUN_00633c90 m_', '    ProcessRef m_', 2)
        text = edit(text, 'm_220.FUN_0066b0d0(0);', 'm_220.ref.Set(nullptr);')
        return REF + text
    if path == TARGET:
        text = block(text, 'struct FUN_00633c90\n', '\n};', '''struct ThreatRef
{
    FnvContactRef ref;
    int unk04, unk08;
    explicit ThreatRef(NiRefObject* p) : ref(p) {}''')
        return REF + edit(text, '    FUN_00633c90 unk14;', '    ThreatRef unk14;')
    if path == EXTRA:
        text = block(text, 'class FUN_00633c90\n', 'class FUN_0040ec00 :', REF)
        text = edit(text, '    FUN_00633c90 m_ref;', '    FnvContactRef m_ref;')
        return edit(text, 'reinterpret_cast<NiPointer<NiRefObject>*>(&m_ref)->operator=(static_cast<NiRefObject*>(0));',
                    'm_ref.Set(nullptr);')
    if path == MAGIC:
        text = block(text, 'class FUN_00633c90\n', 'class ArrX\n', REF)
        return edit(text, 'new (&pData[i]) FUN_00633c90(0);', 'new (&pData[i]) FnvContactRef(nullptr);')
    if path == WATER:
        text = block(text, 'struct FUN_00633c90\n', 'struct FUN_004ed5f0\n', REF)
        text = edit(text, '    FUN_00633c90 pointer', '    FnvContactRef pointer', 6)
        for i in (1, 2, 3):
            text = edit(text, f'pointer{i}.FUN_0066b0d0(0);', f'pointer{i}.Set(nullptr);')
        return text
    if path == EYES:
        text = edit(text, '''    FUN_00633c90(int);
    ~FUN_00633c90();
    ListT* Modelloader_GetReferencedThis();
    void FUN_0066b0d0(PartT*);
    int f0;''', '''    FnvContactRef ref;
    explicit FUN_00633c90(NiRefObject* p) : ref(p) {}
    ListT* Modelloader_GetReferencedThis() { return reinterpret_cast<ListT*>(ref.value); }
    void FUN_0066b0d0(PartT* p) { ref.Set(reinterpret_cast<NiRefObject*>(p)); }''')
        return REF + text
    return text
