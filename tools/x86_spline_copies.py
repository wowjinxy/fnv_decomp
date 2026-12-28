"""Native Win32 spline clone copies (00A57FD0) and legacy morph assignment."""
from x86_doors import edit

ANIM = 'src/gamebryo2.2/corelibs/nianimation/'
COLOR = ANIM + 'nibsplinecolorinterpolator.cpp'
COMP_COLOR = ANIM + 'nibsplinecompcolorinterpolator.cpp'
TRANSFORM = ANIM + 'nibsplinetransforminterpolator.cpp'
COMP_TRANSFORM = ANIM + 'nibsplinecomptransforminterpolator.cpp'
FLOAT = ANIM + 'nibsplinefloatinterpolator.cpp'
POINT = ANIM + 'nibsplinepoint3interpolator.cpp'
STAGING = 'src/staging/blk_00a40000_o2.cpp'
MORPH = ANIM + 'nimorphdata_noehsc_variant.cpp'
MORPH_OWNER = 'src/gamebryo2.2/corelibs/nimain/niobjectnet.cpp'
COPY = '    void NiBSplineInterpolator_CopyMembers(NiBSplineInterpolator*, CloningProcess&);'


def spline_copies(text, path):
    if path == MORPH:
        # A41C1B..A41C5A assigns the +C pointer. The A5C000 owner
        # implements the same identity test, release, store, acquire.
        return edit(text, '''inline void NiMorphData::MorphTarget::SetTargetInterpolator(NiInterpolator* pkInterp)
{
    m_spLegacyInterpolator = pkInterp;
}''', '''static_assert(sizeof(NiMorphData::MorphTarget) == 0x10);
static_assert(offsetof(NiMorphData::MorphTarget, m_spLegacyInterpolator) == 0xc);''')
    if path == 'include/NiBSplineInterpolator.h':
        anchor = '    NiBSplineInterpolator();'
        return edit(text, anchor, anchor + '\n' + COPY)
    if path == TRANSFORM:
        text = edit(text, COPY, '')
        text = edit(text, 'void BSplineInterpolatorCalls::NiBSplineInterpolator_CopyMembers(',
                    'void NiBSplineInterpolator::NiBSplineInterpolator_CopyMembers(')
        return edit(text, 'reinterpret_cast<BSplineInterpolatorCalls*>(self)->NiBSplineInterpolator_CopyMembers(',
                    'self->NiBSplineInterpolator_CopyMembers(')
    if path == COLOR:
        # A51C36 inlines the A51A60 copy, not a copy of the entire class.
        text = edit(text, COPY, '')
        return edit(text, '''__forceinline void NiBSplineColorInterpolator::CopyTo(NiBSplineColorInterpolator* pkDest, CloningProcess& kCloning)
{
    ((SplineBaseOperations*)this)->NiBSplineInterpolator_CopyMembers(pkDest, kCloning);
    pkDest->m_kColorAValue = m_kColorAValue;
    pkDest->m_kColorACPHandle = m_kColorACPHandle;
}''', '')
    if path == COMP_COLOR:
        text = edit(text, '''struct FUN_00a50110_obj
{
    void NiBSplineInterpolator_CopyMembers(FUN_00a50110_obj*, CloningProcess&);
};''', '''#include <cstring>
static_assert(sizeof(NiBSplineInterpolator) == 0x1C && sizeof(NiColorA) == 16);
static_assert(offsetof(NiBSplineColorInterpolator, m_kColorAValue) == 0x1C);
static_assert(offsetof(NiBSplineColorInterpolator, m_kColorACPHandle) == 0x2C);
static_assert(offsetof(NiBSplineColorInterpolator, m_kBasisHandle) == 0x30);''')
        return edit(text, '''    ((FUN_00a50110_obj*)this)->NiBSplineInterpolator_CopyMembers((FUN_00a50110_obj*)apTarget, proc);
    *(int*)&apTarget->m_kColorAValue.r = *(int*)&m_kColorAValue.r;
    *(int*)&apTarget->m_kColorAValue.g = *(int*)&m_kColorAValue.g;
    *(int*)&apTarget->m_kColorAValue.b = *(int*)&m_kColorAValue.b;
    *(int*)&apTarget->m_kColorAValue.a = *(int*)&m_kColorAValue.a;
    *(int*)&apTarget->m_kColorACPHandle = *(int*)&m_kColorACPHandle;''',
                    '''    NiBSplineInterpolator_CopyMembers(apTarget, proc);
    // Only the five words at +1C..+2C, including all floating-point payload bits.
    if (apTarget != this)
        std::memcpy(&apTarget->m_kColorAValue, &m_kColorAValue, sizeof(m_kColorAValue));
    apTarget->m_kColorACPHandle = m_kColorACPHandle;''')
    if path == COMP_TRANSFORM:
        text = edit(text, COPY, '')
        return edit(text, 'reinterpret_cast<SplineBaseOperations*>(this)->NiBSplineInterpolator_CopyMembers(',
                    'NiBSplineInterpolator_CopyMembers(')
    if path == FLOAT:
        text = edit(text, '''void __fastcall NiBSplineInterpolator_CopyMembers(NiBSplineInterpolator* pkDest, int, NiBSplineInterpolator* object,
                                       CloningProcess& cloning);''', '')
        return edit(text, '(((ThisCallStub*)self)->*MemberCall<void (ThisCallStub::*)(NiBSplineInterpolator*, CloningProcess&)>(NiBSplineInterpolator_CopyMembers))(pkObject, kCloning);',
                    'self->NiBSplineInterpolator_CopyMembers(pkObject, kCloning);')
    if path == POINT:
        text = edit(text, '''// The shared base header does not yet declare its clone-copy helper.
struct BSplineCloneBase
{
    void __thiscall NiBSplineInterpolator_CopyMembers(BSplineCloneBase*, CloningProcess&);
};''', '')
        for owner, dest, proc in [('this', 'dest', 'process'), ('self', 'pkObject', 'kCloning')]:
            text = edit(text, f'''reinterpret_cast<BSplineCloneBase*>({owner})->NiBSplineInterpolator_CopyMembers(
        reinterpret_cast<BSplineCloneBase*>({dest}), {proc});''',
                        f'{owner}->NiBSplineInterpolator_CopyMembers({dest}, {proc});')
        return text
    if path == STAGING:
        text = edit(text, '''namespace fnv_00a50aa0 {
struct A51BF0Base
{
    void* __thiscall NiBSplineInterpolator_CopyMembers(void* pkDest, void* kCloning);
};
struct FUN_00a50aa0_class : A51BF0Base''', '''#include "../../include/NiBSplineInterpolator.h"
namespace fnv_00a50aa0 {
struct FUN_00a50aa0_class''')
        return edit(text, '    NiBSplineInterpolator_CopyMembers(pkDest, kCloning);',
                    '''    reinterpret_cast<NiBSplineInterpolator*>(this)->NiBSplineInterpolator_CopyMembers(
        static_cast<NiBSplineInterpolator*>(pkDest), *static_cast<::CloningProcess*>(kCloning));''')
    return text
