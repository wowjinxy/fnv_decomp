#include "../../../../include/NiGlobalStringTable.h"
// Gamebryo 2.2 NiAlphaAccumulator
#include "../../../../include/NiStream.h"
#include "../../../../include/NiAlphaAccumulator.h"
#include "../../../../include/NiAlphaProperty.h"
#include "../../../../include/NiGeometry.h"
#include "../../../../include/NiRenderer.h"

FNV_NI_LAYOUT_CHECK(AlphaAccumulatorSize, sizeof(NiAlphaAccumulator), 0x34, 0x60);
FNV_NI_LAYOUT_CHECK(ObserveNoSortHint, offsetof(NiAlphaAccumulator, m_bObserveNoSortHint), 0x30, 0x58);
FNV_NI_LAYOUT_CHECK(AlphaFlagsOffset, offsetof(NiAlphaProperty, m_uFlags), 0x18, 0x30);

// @fnv 0x00a9b480
NiAlphaAccumulator::NiAlphaAccumulator()
    : m_bObserveNoSortHint(true), m_bSortByClosestPoint(false), m_bInterfaceSort(false)
{}

// The deleting entry tests bit zero before calling sized NiMemObject::operator delete.
// @fnv 0x00a9b4a0
// @fnv 0x00a9b540
NiAlphaAccumulator::~NiAlphaAccumulator() = default;

extern float DAT_01096b8c;
extern int DAT_011a8400;
extern int DAT_011a8404;
extern int DAT_011a8408;
extern int DAT_011f3704;
extern int DAT_011f3708;
extern int DAT_011f370c;
extern int DAT_011f3710;

struct DummyObj
{
    int f00, f04, f08;
    int f0c, f10, f14, f18;
    float f1c;
    int f20, f24, f28;
    int f2c, f30, f34, f38;
    float f3c;
    GlobalStringHandle f40;
};

// @fnv 0x00a433b0
DummyObj* __fastcall InitFromGlobals(DummyObj* pThis)
{
    pThis->f00 = DAT_011a8400;
    pThis->f04 = DAT_011a8404;
    pThis->f08 = DAT_011a8408;
    pThis->f0c = DAT_011f3704;
    pThis->f10 = DAT_011f3708;
    pThis->f14 = DAT_011f370c;
    pThis->f18 = DAT_011f3710;
    pThis->f1c = DAT_01096b8c;
    pThis->f20 = DAT_011a8400;
    pThis->f24 = DAT_011a8404;
    pThis->f28 = DAT_011a8408;
    pThis->f2c = DAT_011f3704;
    pThis->f30 = DAT_011f3708;
    pThis->f34 = DAT_011f370c;
    pThis->f38 = DAT_011f3710;
    pThis->f3c = DAT_01096b8c;
    pThis->f40 = ::NiGlobalStringTable::ms_pcEmptyString;
    return pThis;
}

struct FUN_00a43350_shell
{
    unsigned int BSTreadTransfInterpolator_GetKeyContent(unsigned short usChannel);
};
// @fnv 0x00a43350
// src: XBOX_PDB 0x00a43350
// pdb: BSTreadTransfInterpolator::GetKeyContent | BSTreadTransfInterpolator.obj | debug, upstream name already matches, high
// pdb params: usChannel
unsigned int FUN_00a43350_shell::BSTreadTransfInterpolator_GetKeyContent(unsigned short usChannel)
{
    return usChannel ? 6 : 0;
}

struct GlobalObjectO2_00a7b610
{
    char c;
};
extern GlobalObjectO2_00a7b610 BSTreadTransfInterpolator_ms_RTTI; // src: XBOX_RETAIL_PDB 0x011f3ed8 (old: g_011f3ed8)
// Returns the address of the global object g_011f3ed8.
// @fnv 0x00a43360
// src: COMMUNITY 0x00a43360
GlobalObjectO2_00a7b610* __cdecl BSTreadTransfInterpolator_GetRTTI()
{
    return &BSTreadTransfInterpolator_ms_RTTI;
}

struct FUN_00a43450_fs
{
    char* pszString;
};
struct FUN_00a43450_stream
{
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void RegisterFixedString(FUN_00a43450_fs* kString);
};
struct FUN_00a43450_data
{
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual void d19();
    virtual void d20();
    virtual bool RegisterStreamables(FUN_00a43450_stream& kStream);
};
struct FUN_00a43450_link
{
    char pad[0x40];
    FUN_00a43450_fs kName;
};
struct FUN_00aa0ad0_base
{
    bool BSPackedAdditionalGeometryData_RegisterStreamables(FUN_00a43450_stream* arStream);
};
struct FUN_00a43450_shell : FUN_00aa0ad0_base
{
    char pad[0xc - 1];
    FUN_00a43450_link* Links;
    unsigned int m_uiLinkCount;
    char pad2[0x20 - 0x14];
    FUN_00a43450_data* m_pData;
    bool BSTreadTransfInterpolator_RegisterStreamables(FUN_00a43450_stream* arStream);
};
// Calls the base register, then registers each link's name string and the data object's streamables with the stream; returns the base result.
// @fnv 0x00a43450
// src: XBOX_PDB 0x00a43450
// pdb: BSTreadTransfInterpolator::RegisterStreamables | BSTreadTransfInterpolator.obj | retail, upstream name already matches, high
// pdb params: arStream
// pdb locals: bret, ui
bool FUN_00a43450_shell::BSTreadTransfInterpolator_RegisterStreamables(FUN_00a43450_stream* arStream)
{
    bool bret = BSPackedAdditionalGeometryData_RegisterStreamables(arStream);
    if (bret)
    {
        for (unsigned int ui = 0; ui < m_uiLinkCount; ui++)
            arStream->RegisterFixedString(&Links[ui].kName);
        FUN_00a43450_data* pkLerp = m_pData;
        if (pkLerp)
            pkLerp->RegisterStreamables(*arStream);
    }
    return bret;
}

// @fnv 0x00a9b510
bool NiAlphaAccumulator::IsEqual(NiObject* object) const
{
    return NiBackToFrontAccumulator::IsEqual(object);
}

// @fnv 0x00a9b530
const NiRTTI* NiAlphaAccumulator::GetRTTI() const
{
    return &ms_kRTTI;
}

void* __cdecl Object_DispatchCommandFour(unsigned int);

struct Base0_a43370
{
    virtual void v0();
    int unk04;
    int unk08;
    Base0_a43370() throw();
};

struct Base1_a43370 : Base0_a43370
{
    int unk0c;
    int unk10;
    float unk14;
    float unk18;
    int unk1c;
    Base1_a43370() throw() : unk0c(0), unk10(0), unk14(0.0f), unk18(0.0f), unk1c(0)
    {}
};

struct Ptr_a43370
{
    void* p;
    Ptr_a43370() throw() : p(0)
    {}
};

struct Derived_a43370 : Base1_a43370
{
    Ptr_a43370 unk20;
    Derived_a43370() throw()
    {}
    static void* __cdecl operator new(unsigned int s) throw()
    {
        return Object_DispatchCommandFour(s);
    }
};

// Allocates and default-constructs a Derived_a43370 object via its operator new and returns the pointer.
// @fnv 0x00a43370
Derived_a43370* __cdecl CreateDerivedA43370()
{
    return new Derived_a43370();
}

// 0x00a9b850 and 0x00a9b790 both inspect the first property slot (+0x9c),
// and both render immediately unless sorting blended geometry is permitted.
void NiAlphaAccumulator::RegisterGeometry(NiGeometry* geometry, NiRenderer* renderer)
{
    const auto* alpha = static_cast<const NiAlphaProperty*>(geometry->m_PropertyState.m_aspProps[0]);
    const auto flags = alpha->m_uFlags;
    if ((flags & 1) && !(m_bObserveNoSortHint && (flags & 0x2000)) && !(geometry->m_uFlags & 0x40))
        m_kItems.AddTail(geometry);
    else
        geometry->RenderImmediate(renderer);
}

// @fnv 0x00a9b850
bool NiAlphaAccumulator::RegisterObject(NiGeometry* geometry)
{
    RegisterGeometry(geometry, NiRenderer::ms_pRenderer);
    return true;
}

void NiKeyBasedInterpolator_LinkObject();
// @fnv 0x00a43330
// src: COMMUNITY 0x00a43330
void j_j_j_nullsub_3()
{
    NiKeyBasedInterpolator_LinkObject();
}

struct C8CCC0Base
{
    bool IsEqual(const C8CCC0Base&) const;
};
struct FUN_00a43340 : C8CCC0Base
{
    bool IsEqual(const FUN_00a43340&);
};
// @fnv 0x00a43340
bool FUN_00a43340::IsEqual(const FUN_00a43340& apObject)
{
    return C8CCC0Base::IsEqual(apObject);
}

// The PC stream thunks reach NiObject via the back-to-front base.
// @fnv 0x00a9b4f0
void NiAlphaAccumulator::LoadBinary(NiStream& stream)
{
    NiBackToFrontAccumulator::LoadBinary(stream);
}

// @fnv 0x00a9b500
bool NiAlphaAccumulator::RegisterStreamables(NiStream& stream)
{
    return NiObject::RegisterStreamables(stream);
}

// Both 0x00a43330 tail-call chains end in the base callback (0x00a89af0).
void NiAlphaAccumulator::LinkObject(NiStream& stream)
{
    NiObject::LinkObject(stream);
}

void NiAlphaAccumulator::SaveBinary(NiStream& stream)
{
    NiObject::SaveBinary(stream);
}

// @fnv 0x00a9b570
void NiAlphaAccumulator::Sort()
{
    SortItems(m_bInterfaceSort, m_bSortByClosestPoint);
}

// @fnv 0x00a9b790
void NiAlphaAccumulator::RegisterObjectArray(NiVisibleArray* array)
{
    auto* renderer = NiRenderer::ms_pRenderer;
    const VisibleGeometryRange visible(array);
    for (unsigned i = 0; i < visible.count; ++i)
        RegisterGeometry(visible.items[i], renderer);
}

// @fnv 0x00a9b730
NiObject* NiAlphaAccumulator::MakeClone(CloningProcess& cloning)
{
    auto* copy = new NiAlphaAccumulator;
    CopyMemberData(copy, cloning);
    copy->m_bObserveNoSortHint = m_bObserveNoSortHint;
    copy->m_bSortByClosestPoint = m_bSortByClosestPoint;
    // On PC the clone deliberately retains the default interface-sort flag.
    return copy;
}
