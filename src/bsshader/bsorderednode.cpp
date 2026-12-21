// bsshader/bsorderednode.cpp: BSOrderedNode, NiBound (6 functions)
#include "../../include/NiStream.h"
#include "../../include/BSOrderedNode.h"
#include "../../include/NiViewerStrings.h"
#include "../../include/NiDefaultBound.h"
#include "../../include/BSCullingProcess.h"
#include "../../include/BSShaderAccumulator.h"
#include "../../include/NiTransform.h"
#include "fnv_native_stream_bytes.h"

// @fnv 0x00bc2d20
bool BSOrderedNode::IsEqual(NiObject* object) const
{
    if (!NiNode::IsEqual(object))
        return false;
    const auto* other = static_cast<const BSOrderedNode*>(object);
    return staticBound == other->staticBound && (!staticBound || bound == other->bound);
}

// BS versions through 23 have no static-bound byte.
// @fnv 0x00bc2e80
// pdb: BSOrderedNode::LoadBinary | BSOrderedNode.obj | retail, upstream name already matches, high
// pdb params: kStream
void BSOrderedNode::LoadBinary(NiStream& kStream)
{
    NiNode::LoadBinary(kStream);
    bound.LoadBinary(kStream);
    if (kStream.m_BSStreamHeader.uiVersion > 23)
    {
        unsigned char flag;
        FnvStartup::ReadStreamValue(kStream, flag);
        staticBound = flag != 0;
    }
    else
    {
        staticBound = true;
    }
}

// Returns true when this NiBound differs from b, i.e. the negation of operator==.
// @fnv 0x00a926b0
// src: GUESS 0x00a926b0 (confidence: high)
bool NiBound::IsDifferent(const NiBound& b)
{
    return !(*this == b);
}

// ---------------------------------------------------------------------------
// UpdateCullingBound - the culling helper of a BSOrderedNode.
//
// The node hands its bound over to the accumulator of the culling process.
// A node with a static bound transforms the centre of its bound sphere with
// its own transform and scales the radius of the sphere; every other node
// just passes the bound it keeps itself (or the default bound when it has
// none).  Afterwards the node is notified about the culling process and the
// accumulator is closed.
// ---------------------------------------------------------------------------

#if defined(_M_IX86)
static_assert(offsetof(BSCullingProcess, m_acRendererDataA) == 0xc4, "PC culler accumulator slot");
#endif

// @fnv 0x00bc2d70
// src: XBOX_RETAIL_PDB 0x00bc2d70
// pdb: BSOrderedNode::OnVisible | BSOrderedNode.obj | retail, object-file gap fill, high
// pdb params: arCuller
// pdb locals: paccum, kboundWorldCenter, bound
void BSOrderedNode::OnVisible(NiCullingProcess& arCuller)
{
    // The accumulator at +0xc4 belongs to the extended culler. Plain or
    // unattached cullers still traverse the children without a render group.
    auto* process = dynamic_cast<BSCullingProcess*>(&arCuller);
    auto* accum = process ? BSShaderAccumulator::FromAccumulator(process->m_acRendererDataA.m_pObject) : nullptr;
    if (!accum)
    {
        NiNode::OnVisible(arCuller);
        return;
    }

    if (staticBound)
    {
        NiBound out;
        GetAlphaSortBound(out);
        accum->StartGroupingAlphas(out, false);
    }
    else
    {
        const auto* bound = reinterpret_cast<const NiBound*>(m_kWorldBound);
        accum->StartGroupingAlphas(bound ? *bound : ::DAT_011f4288, false);
    }

    NiNode::OnVisible(arCuller);
    accum->StopGroupingAlphas();
}

void* __cdecl Object_DispatchCommandFour(unsigned int size);

struct SpawnedObject
{
    unsigned int unk00, unk04, unk08, unk0C, unk10, unk14, unk18, unk1C;
    unsigned int unk20, unk24, unk28, unk2C, unk30, unk34, unk38, unk3C;
    unsigned int unk40, unk44, unk48, unk4C, unk50, unk54, unk58, unk5C;
    unsigned int unk60, unk64, unk68, unk6C, unk70, unk74, unk78, unk7C;
    unsigned int unk80, unk84, unk88, unk8C, unk90, unk94, unk98, unk9C;
    unsigned int unkA0, unkA4, unkA8, unkAC, unkB0, unkB4, unkB8, unkBC;

    static void* operator new(size_t size)
    {
        return Object_DispatchCommandFour(size);
    }

    SpawnedObject();
};

class FUN_00bc2e00_cls
{
  public:
    void CopyTailFields(SpawnedObject* obj, void* arg);
    SpawnedObject* BSOrderedNode_CreateClone(void* kCloning);
};

// Allocates a SpawnedObject, initialises it via CopyTailFields with arg, and returns the new object.
// @fnv 0x00bc2e00
// src: XBOX_RETAIL_PDB 0x00bc2e00
// pdb: BSOrderedNode::CreateClone | BSOrderedNode.obj | retail, object-file gap fill, high
// pdb params: kCloning
// pdb locals: pkObject
SpawnedObject* FUN_00bc2e00_cls::BSOrderedNode_CreateClone(void* kCloning)
{
    SpawnedObject* obj = 0;
    obj = new SpawnedObject();
    this->CopyTailFields(obj, kCloning);
    return obj;
}

// The PC writer always emits the current format, including the static-bound byte.
// @fnv 0x00bc2ee0
// src: XBOX_RETAIL_PDB 0x00bc2ee0
// pdb: BSOrderedNode::SaveBinary | BSOrderedNode.obj | retail, object-file gap fill, high
// pdb params: kStream
void BSOrderedNode::SaveBinary(NiStream& kStream)
{
    NiNode::SaveBinary(kStream);
    bound.SaveBinary(kStream);
    FnvStartup::WriteStreamValue(kStream, static_cast<unsigned char>(staticBound));
}

// @fnv 0x00bc2f30
// src: XBOX_RETAIL_PDB 0x00bc2f30
// pdb: BSOrderedNode::GetViewerStrings | BSOrderedNode.obj | retail, unique string literal, high
// pdb params: pkStrings
// pdb locals: kboundWorldCenter, bound
void BSOrderedNode::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiNode::GetViewerStrings(pkStrings);
    // PC 0x00fbaa00 initializes the descriptor at 0x01201f84 with this title.
    AppendViewerString(*pkStrings, NiViewerStrings_NiGetViewerString_Title("BSOrderedNode"));
    AppendViewerString(*pkStrings, NiGetViewerString("bHasStaticBound", staticBound));
    // Unlike OnVisible, the viewer displays the transformed local sphere in both modes.
    NiBound worldBound;
    GetAlphaSortBound(worldBound);
    AppendViewerString(*pkStrings, worldBound.GetViewerString_00a7fb20("Alpha Sort Bound"));
}
