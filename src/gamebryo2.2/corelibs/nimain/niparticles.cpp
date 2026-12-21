
// src/gamebryo2.2/corelibs/nimain/niparticles.cpp - unit created 2026-10-16 from the whole-binary attribution (360 source path: d:/_fallout3/platforms/common/code/gamebryo2.2/corelibs/nimain/niparticles.cpp).
// Functions are listed by their @fnv annotations; compile flags inferred from the PC code.

#include "../../../../include/NiGeometryData.h"
#include "../../../../include/NiParticles.h"
#include "../../../../include/NiRenderer.h"
#include "NiGeometryRTTI.h"
#include "NiViewerStrings.h"

// @fnv 0x00a9b1b0
// src: COMMUNITY 0x00a9b1b0
const NiRTTI* NiParticles::GetRTTI() const
{
    return &NiGeometryTypes::NiParticles;
}

// @fnv 0x00a9b230
// pdb: NiParticles::CalculateConsistency | NiParticles.obj | debug, upstream name already matches, high
// pdb params: bTool
void NiParticles::CalculateConsistency(bool bTool)
{
    NiGeometryData* p = m_spModelData.m_pObject;
    p->SetDataConsistency((NiGeometryData::Consistency)0);
}

// @fnv 0x00a9b1f0
// pdb: NiParticles::RenderImmediate | NiParticles.obj | debug, object-file run extension, low
// pdb params: apkRenderer
// pdb locals: pkRenderer
void __fastcall SetupRenderer(NiParticles* self, void*, NiRenderer* apkRenderer)
{
    NiRenderer* pkRenderer = apkRenderer;
    self->NiGeometry::RenderImmediate(pkRenderer);
    if ((pkRenderer->m_eFrameState == 1 || pkRenderer->m_eFrameState == 2) && pkRenderer->m_bRenderTargetGroupActive == 1)
    {
        ((void(__thiscall*)(NiRenderer*, void*))(*(void***)pkRenderer)[111])(pkRenderer, self);
    }
}

// @fnv 0x00a9b2e0
// src: XBOX_PDB 0x00a9b2e0
// pdb: NiParticles::GetViewerStrings | NiParticles.obj | retail, upstream name already matches, high
// pdb params: pStrings
void NiParticles::GetViewerStrings(NiViewerStringsArray* pStrings)
{
    NiGeometry::GetViewerStrings(pStrings);
    AppendViewerString(*pStrings, NiViewerStrings_NiGetViewerString_Title(NiGeometryTypes::NiParticles.m_pcName));
}

void* __cdecl Object_DispatchCommandFour(unsigned int size);
extern int DAT_010a11d4;

inline void* operator new(size_t, void* memory) { return memory; }

// @fnv 0x00a9b250
NiParticles* __fastcall CreateAndInitObject(NiParticles* self, void*, unsigned int arg)
{
    NiParticles* p = (NiParticles*)Object_DispatchCommandFour(0xc4);
    if (p != 0)
    {
        ::new (p) NiGeometry;
        *(void**)p = (void*)&DAT_010a11d4;
    }
    else
    {
        p = 0;
    }
    self->NiGeometry::CopyMemberData(p, (CloningProcess*)arg);
    return p;
}

struct ObjHdr
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    union
    {
        unsigned char m_18b;
        unsigned short m_18w;
    };
};

struct HolderB8
{
    void NiParticlesData_SortParticles(unsigned int);
};

struct ArgRec
{
    int unk00;
    int unk04;
    int unk08;
    unsigned int m_0C;
};

// If m_9C is set and its flag bits are set, forwards pArg->m_0C to m_B8, then calls FUN_00a7fd90(pArg).
// @fnv 0x00a9b2a0
// pdb: NiParticles::CreateClone | NiParticles.obj | retail, object-file run extension, low
// pdb params: kCloning
// pdb locals: pkObject
void __fastcall ProcessArgIfFlagged(NiParticles* self, void*, ArgRec* pArg)
{
    ObjHdr* pObjHdr = (ObjHdr*)self->m_PropertyState.m_aspProps[0];
    if (pObjHdr != 0 && (pObjHdr->m_18b & 1) != 0 && (pObjHdr->m_18w & 0x1E0) != 0)
    {
        ((HolderB8*)self->m_spModelData.m_pObject)->NiParticlesData_SortParticles(pArg->m_0C);
    }
    self->NiGeometry::OnVisible(*reinterpret_cast<NiCullingProcess*>(pArg));
}
