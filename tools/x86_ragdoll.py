"""Win32 ragdoll: one 14h owner across the reference, copy and load paths."""
from x86_curve_owners import definition
from x86_doors import block, edit

CTOR = 'src/bscore/bssimplelist.cpp'
CLEAN = 'src/staging/blk_004c0000_od.cpp'
LIST = 'src/fallout_shared/extradatalist.cpp'
DATA = 'src/fallout_shared/ragdolldata.cpp'
OBJECT = 'src/fallout_shared/extradataobjects.cpp'
EXTRA = 'include/ExtraRagDollData.h'
HEADER = '#include "fnv_win32_ragdoll_data.h"\n'


def ragdoll(text, path):
    if path == CTOR:
        return block(text, 'struct FUN_004d9330\n', 'struct GObj;', HEADER + '''
// @fnv 0x004d9330
RagDollData::RagDollData()
{
    count = 0;
    bones = nullptr;
    rotation = NiPoint3::ZERO;
}

''')
    if path == CLEAN:
        return block(text, 'struct FUN_004d9380_Class\n', 'unsigned char DAT_011f4508', HEADER + '''
// @fnv 0x004d9380
RagDollData::~RagDollData()
{
    delete[] bones;
    count = 0;
    bones = nullptr;
}

''')
    if path == EXTRA:
        # 01015C48[1] = 00432DD0; without an override it calls 0040F700.
        return edit(text, 'bool CompareRagDollData(BSExtraData* apCompare);',
                    'bool Compare(BSExtraData* apCompare) override;')
    if path == OBJECT:
        text = block(text, 'struct FUN_00432da0\n', '// @fnv 0x00432dd0', HEADER + '''
static_assert(sizeof(ExtraRagDollData) == 0x10);
static_assert(offsetof(ExtraRagDollData, m_pRagDollData) == 0xc);
// 00432CE0 -> 00432D10 -> 00432DA0 -> 004D9380, then base destruction.
// @fnv 0x00432d10
ExtraRagDollData::~ExtraRagDollData()
{
    delete m_pRagDollData;
}

''')
        text = block(text, 'struct FUN_00432da0_object\n', 'class C432F80Form', '')
        text = block(text, 'struct FUN_00432ce0\n', '// Scalar deleting destructor of ExtraEmittanceSource', '')
        text = edit(text, 'ExtraRagDollData::CompareRagDollData(', 'ExtraRagDollData::Compare(')
        return edit(text, 'm_pRagDollData->RagDollData_Compare(', 'm_pRagDollData->Compare(')
    if path == LIST:
        return list_calls(text)
    if path == DATA:
        return ragdoll_data(text)
    return text


def list_calls(text):
    text = edit(text, 'struct RagDollData;\n', '', 2)
    text = block(text, 'struct FUN_004d9330\n{\n    unsigned int m_uiBoneCount;', 'struct ExtraListRemover', '')
    text = edit(text, 'reinterpret_cast<FUN_004d9330*>(pextra->m_pRagDollData)', 'pextra->m_pRagDollData', 2)
    text = edit(text, 'reinterpret_cast<::RagDollData*>(new FUN_004d9330)', 'new RagDollData')
    text = block(text, 'struct FUN_004d9330\n', 'struct _FUN_00410020_cls', '')
    text = edit(text, 'reinterpret_cast<FUN_004d9330*>(*reinterpret_cast<void**>(reinterpret_cast<char*>(extra) + 0xc))',
                'static_cast<ExtraRagDollData*>(extra)->m_pRagDollData', 2)
    text = edit(text, '->RagDollData_Copy(apRagData);', '->Copy(static_cast<const RagDollData*>(apRagData));', 2)
    text = edit(text, '*reinterpret_cast<void**>(reinterpret_cast<char*>(extra) + 0xc) = new FUN_004d9330();',
                'static_cast<ExtraRagDollData*>(extra)->m_pRagDollData = new RagDollData;')
    # 0041547D and 004154E1: same construction, then 004D94A0.
    text = block(text, 'struct RagdollData\n', 'struct ParentData', '')
    text = edit(text, 'RagdollData* ragdollData = 0;', '::RagDollData* ragdollData = 0;')
    text = edit(text, 'reinterpret_cast<RagdollData*>(extra->m_pRagDollData)', 'extra->m_pRagDollData', 2)
    text = edit(text, 'reinterpret_cast<::RagDollData*>(new RagdollData)', 'new ::RagDollData')
    return HEADER + edit(text, 'ragdollData->LoadRagdollChunk(apFile)',
                         'ragdollData->LoadRagdollChunk(reinterpret_cast<::TESFile*>(apFile))')


def ragdoll_data(text):
    text = block(text, 'struct TransformEntry\n', '// Returns the negation of operator==', HEADER + '#include <string.h>\n')
    # Use the same bone type at the three 0055A400 array-ctor sites.
    text = block(text, 'struct FUN_004d9280\n{\n    void __thiscall EndianSwap();', '// Byte-swaps the six', '')
    text = edit(text, 'void __thiscall FUN_004d9280::EndianSwap()', 'void __thiscall TransformEntry::EndianSwap()')
    text = block(text, 'struct FUN_004d94a0_shell :', 'template <int N> struct EndianSizeTag', '')
    text = block(text, 'struct FUN_004d9280\n', '// @fnv 0x004d94a0',
                 '}  // namespace fnv_004d94a0\n')
    text = edit(text, 'bool FUN_004d94a0_shell::LoadRagdollChunk(TESFile* apFile)\n{',
                'bool RagDollData::LoadRagdollChunk(TESFile* apFile)\n{\n'
                '    using fnv_004d94a0::BSEndian;\n    using fnv_004d94a0::EndianSizeTag;')
    text = edit(text, '*(FUN_0055a400**)((char*)this + 4)', 'bones', 3)
    text = edit(text, '*(unsigned char*)this', 'count', 5)
    text = edit(text, 'FUN_0055a400', 'TransformEntry', 2)
    text = block(text, 'return bretval;\n}\n}  // namespace fnv_004d94a0',
                 'struct FUN_004d93c0_bone', '''return bretval;
}

// 00439090 negates 004390C0 (three ordered float comparisons).
static bool RotationDiffers(const NiPoint3& a, const NiPoint3& b)
{
    return a.x != b.x || a.y != b.y || a.z != b.z;
}

// @fnv 0x004d9780
bool RagDollData::Compare(const RagDollData* other) const
{
    return !other || count != other->count || RotationDiffers(rotation, other->rotation) ||
        (count && memcmp(bones, other->bones, count * sizeof(TransformEntry)) != 0);
}

// @fnv 0x004d9670
void RagDollData::Copy(const RagDollData* source)
{
    if (source) {
        delete[] bones;
        count = source->count;
        rotation = source->rotation;
        bones = new TransformEntry[count];
        memcpy(bones, source->bones, count * sizeof(TransformEntry));
    }
}

''')
    text = edit(text, 'ReadFromRef(apRef);', 'InitFromRef(apRef);', 2)
    text = edit(text, 'ApplyToAnimationData(pNode2, uiIndex, 0)', 'CollectBoneTransforms(pNode2, uiIndex, false)')
    text = block(text, 'struct RagDollWalker\n', '// @fnv 0x004d9bd0', '')
    text = edit(text, 'bool RagDollWalker::CollectBoneTransforms', 'bool RagDollData::CollectBoneTransforms')
    text = block(text, 'struct LocalRagdollTransform\n', '// @fnv 0x004da340', '')
    text = edit(text, 'LocalRagdollTransform::RagDollData_UpdateRagDollDataFromBip01Node', 'RagDollData::ReadFromActor')
    text = edit(text, 'reinterpret_cast<float&>(field08), reinterpret_cast<float&>(field0c), reinterpret_cast<float&>(field10)',
                'rotation.x, rotation.y, rotation.z')
    text = edit(text, 'extern NiPoint3 _NiPoint3_ZERO;', '')
    text = edit(text, 'reinterpret_cast<Call_439090&>(position) == reinterpret_cast<Call_439090&>(_NiPoint3_ZERO)',
                'RotationDiffers(position, NiPoint3::ZERO)')
    text = block(text, 'struct RagDollBoneInit :', '// Initializes ragdoll bone data', '')
    text = edit(text, 'void RagDollDataInit::InitFromRef', 'void RagDollData::InitFromRef')
    text = edit(text, 'new RagDollBoneInit[count]', 'new TransformEntry[count]')
    return edit(text, '((RagDollWalker*)this)->CollectBoneTransforms', 'CollectBoneTransforms')
