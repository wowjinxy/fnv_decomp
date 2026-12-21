#include "../../../include/hkMemoryAllocator.h"
#include "../../../include/hkMemoryRouter.h"
#include "../../../include/AutoMemContext.h"
#include "../../../include/BSAudio.h"
#include "../../../include/BSTreeNode.h"
#include "../../../include/MemoryManager.h"
#include "../../../include/NiCollisionObject.h"
#include "../../../include/NiNode.h"
#include "../../../include/NiPoint3.h"
#include "../../../include/NiRTTI.h"
#include "../../../include/NiStream.h"
#include "../../../include/NiTransform.h"
#include "../../../include/hkMemoryRouter.h"
#include "../../../include/StrArr.h"
#include "../../../include/NiPoint3.h"
#include "../../../include/bhkCapsuleShape.h"
#include "../../../include/hkMemoryAllocator.h"


inline void* AllocateHavokMemory(hkMemoryRouter* router, unsigned int size)
{
    return router->m_heap->blockAlloc(size);
}

// src/fallout_shared/speedtree/bstreenode_o2_variant.cpp - flag-variant unit created 2026-10-17 by flag_variants.py for src/fallout_shared/speedtree/bstreenode.cpp functions whose prologue its flags cannot
// produce (frameless code in an /Od unit). Declarations copied from that unit's skeleton; move the functions to their real unit once identified.

// src/fallout_shared/speedtree/bstreenode.cpp - unit created 2026-10-16 from the whole-binary attribution (360 source path: d:/_fallout3/platforms/common/code/fallout shared/speedtree/bstreenode.cpp).
// Functions are listed by their @fnv annotations; compile flags inferred from the PC code.
struct GlobalObjectO2_00a7b610
{
};
extern GlobalObjectO2_00a7b610 g_012681b4;

struct HC1Base
{
    bool BSPackedAdditionalGeometryData_RegisterStreamables(NiStream*);
};
struct VirtCls
{
    virtual void f00();
    virtual void f01();
    virtual void f02();
    virtual void f03();
    virtual void f04();
    virtual void f05();
    virtual void f06();
    virtual void f07();
    virtual void f08();
    virtual void f09();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void Target(NiStream*);
};
struct Mid8
{
    char _0[8];
    VirtCls* p8;
};
struct Mid14
{
    char _0[20];
    Mid8* p14;
};
struct S_00c8c390
{
    char _0[8];
    Mid14* p8;
    bool bhkTransformShape_RegisterStreamables(NiStream*);
};
// @fnv 0x00c8c390
// src: XBOX_PDB 0x00c8c390
// pdb: bhkTransformShape::RegisterStreamables | bhkTransformShape.obj | retail, upstream name already matches, high
// pdb params: arStream
// pdb locals: ps
bool S_00c8c390::bhkTransformShape_RegisterStreamables(NiStream* arStream)
{
    if (this)
    {
        Mid14* v1 = p8;
        if (v1)
        {
            Mid8* v2 = v1->p14;
            if (v2)
            {
                VirtCls* v3 = v2->p8;
                if (v3)
                    v3->Target(arStream);
            }
        }
    }
    return ((HC1Base*)this)->BSPackedAdditionalGeometryData_RegisterStreamables(arStream);
}

struct S_00c8c810_A
{
    int _0;
    volatile long _ref;
};
struct S_00c8c810_B
{
    char _p[8];
    S_00c8c810_A* p;
};
struct S_00c8c810_C
{
    char _p[20];
    S_00c8c810_B* p;
};
struct H_00c8c810
{
    char _p[8];
    S_00c8c810_C* p;
    void __thiscall bhkShape_Link(bool);
    void __thiscall bhkTransformShape_RembhkShapeRef();
    void __thiscall bhkTransformShape_Link(bool);
};
extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(long volatile*);
// @fnv 0x00c8c810
// src: XBOX_PDB 0x00c8c810
// pdb: bhkTransformShape::Link | bhkTransformShape.obj | retail, upstream name already matches, high
// pdb params: abAttach
void __thiscall H_00c8c810::bhkTransformShape_Link(bool abAttach)
{
    if (abAttach)
    {
        if (this && p && p->p && p->p->p)
        {
            InterlockedIncrement(&p->p->p->_ref);
            bhkShape_Link(abAttach);
            return;
        }
    }
    else
    {
        bhkTransformShape_RembhkShapeRef();
    }
    bhkShape_Link(abAttach);
}

struct Buf00cb7750
{
    int m00;
    int m04;
    int m08;
    int m0C;
    int m10;
    int m14;
    int m18;
    int m1C;
    int m20;
    int m24;
    int m28;
    int m2C;
    int m30;
};
struct Inner00cb7750
{
    int _00;
    int _04;
    int m_08;
    void __thiscall bhkShapePhantom_GetTransform_00c9ec60(Buf00cb7750*);
};
struct S00cb7750
{
    virtual void a00()
    {}
    virtual void a01()
    {}
    virtual void a02()
    {}
    virtual void a03()
    {}
    virtual void a04()
    {}
    virtual void a05()
    {}
    virtual void a06()
    {}
    virtual void a07()
    {}
    virtual void a08()
    {}
    virtual void a09()
    {}
    virtual void a10()
    {}
    virtual void a11()
    {}
    virtual void a12()
    {}
    virtual void a13()
    {}
    virtual void a14()
    {}
    virtual void a15()
    {}
    virtual void a16()
    {}
    virtual void a17()
    {}
    virtual void a18()
    {}
    virtual void a19()
    {}
    virtual void a20()
    {}
    virtual void a21()
    {}
    virtual void a22()
    {}
    virtual void a23()
    {}
    virtual void a24()
    {}
    virtual void a25()
    {}
    virtual void a26()
    {}
    virtual void a27()
    {}
    virtual void a28()
    {}
    virtual void a29()
    {}
    virtual void a30()
    {}
    virtual void a31()
    {}
    virtual void a32()
    {}
    virtual void a33()
    {}
    virtual void a34()
    {}
    virtual void a35()
    {}
    virtual void a36()
    {}
    virtual void a37()
    {}
    virtual void a38()
    {}
    virtual void a39()
    {}
    virtual void a40()
    {}
    virtual void a41()
    {}
    virtual void a42()
    {}
    virtual void a43()
    {}
    virtual void a44()
    {}
    virtual void a45()
    {}
    virtual void f46(Buf00cb7750*)
    {}
    int _04;
    int _08;
    int _0C;
    Inner00cb7750* m_10;
    void __thiscall bhkSPCollisionObject_hktoNiTransform();
};
// @fnv 0x00cb7750
// src: XBOX_PDB 0x00cb7750
// pdb: bhkSPCollisionObject::hktoNiTransform | bhkSPCollisionObject.obj | retail, upstream name already matches, high
// pdb locals: psp, nit
void __thiscall S00cb7750::bhkSPCollisionObject_hktoNiTransform()
{
    if (m_10 && m_10->m_08)
    {
        Buf00cb7750 b;
        m_10->bhkShapePhantom_GetTransform_00c9ec60(&b);
        f46(&b);
    }
}

void* __fastcall NiRTTI_UpdateState_00c6b910(void*);
extern int DAT_01066b94;
struct CollisionNodeStub
{
    void* vf;
    char pad[16];
    static void* __cdecl operator new(unsigned int);
    CollisionNodeStub()
    {
        NiRTTI_UpdateState_00c6b910(this);
        vf = (void*)&DAT_01066b94;
    }
};
// @fnv 0x00c87fc0
// src: EXE 0x00c87fc0
// pdb: bhkPCollisionObject::CreateObject | bhkPCollisionObject.obj | retail, upstream name already matches, high
CollisionNodeStub* bhkPCollisionObject_CreateObject()
{
    return new CollisionNodeStub;
}

extern int DAT_01066acc;
namespace fnv_00cb7640 {
struct CollisionNodeStub
{
    static void* __cdecl operator new(unsigned int);
};
void* __fastcall NiRTTI_UpdateState_00c6b910(void*);
using ::DAT_01066acc;
struct NewObjA : CollisionNodeStub
{
    int a;
    int b;
    int c;
    int d;
    int e;
    NewObjA()
    {
        NiRTTI_UpdateState_00c6b910(this);
        *(void**)this = &DAT_01066acc;
    }
};
// @fnv 0x00cb7640
// src: EXE 0x00cb7640
// pdb: bhkSPCollisionObject::CreateObject | bhkSPCollisionObject.obj | retail, upstream name already matches, high
void* bhkSPCollisionObject_CreateObject()
{
    return new NewObjA;
}
}  // namespace fnv_00cb7640

struct Middle
{
    int unk00;
    int unk04;
    unsigned int value;
};
struct This
{
    int unk00;
    int unk04;
    Middle* middle;
    void bhkShape_CopyCinfo(unsigned int* arInfo);
};
// @fnv 0x00c84e20
// src: XBOX_PDB 0x00c84e20
// pdb: bhkShape::CopyCinfo | bhkShape.obj | debug, upstream name already matches, high
// pdb params: arInfo
// pdb locals: ps
void This::bhkShape_CopyCinfo(unsigned int* arInfo)
{
    *arInfo = (this != 0 && middle != 0) ? middle->value : 0;
}

struct LegacyLinker : NiCollisionObject
{
    void FUN_00c6bb70(NiStream*);
    void bhkPCollisionObject_LinkObject(NiStream*);
};
// @fnv 0x00c87f80
// src: XBOX_PDB 0x00c87f80
// pdb: bhkPCollisionObject::LinkObject | bhkPCollisionObject.obj | debug, upstream name already matches, high
// pdb params: arStream
void LegacyLinker::bhkPCollisionObject_LinkObject(NiStream* arStream)
{
    if (arStream->m_BSStreamHeader.uiVersion >= 0x15)
        FUN_00c6bb70(arStream);
    else
        NiCollisionObject::LinkObject(*arStream);
}

struct C8C330Source
{
    int unk00;
    int unk04;
    int m_uiFilterValue;
};

struct C8C330Node
{
    C8C330Source* FUN_00a63430();
};

struct C8C330Child
{
    int unk00;
    int m_uiFilterValue;
};

struct C8C330Owner
{
    virtual void vfunc000();
    virtual void vfunc004();
    virtual void vfunc008();
    virtual void vfunc00C();
    virtual void vfunc010();
    virtual void vfunc014();
    virtual void vfunc018();
    virtual void vfunc01C();
    virtual void vfunc020();
    virtual void vfunc024();
    virtual void vfunc028();
    virtual void vfunc02C();
    virtual void vfunc030();
    virtual void vfunc034();
    virtual void vfunc038();
    virtual void vfunc03C();
    virtual void vfunc040();
    virtual void vfunc044();
    virtual void vfunc048();
    virtual void vfunc04C();
    virtual void vfunc050();
    virtual void vfunc054();
    virtual void vfunc058();
    virtual void vfunc05C();
    virtual void vfunc060();
    virtual void vfunc064();
    virtual void vfunc068();
    virtual void vfunc06C();
    virtual void vfunc070();
    virtual void vfunc074();
    virtual void vfunc078();
    virtual void vfunc07C();
    virtual void vfunc080();
    virtual void vfunc084();
    virtual void vfunc088();
    virtual void vfunc08C();
    virtual void vfunc090();
    virtual void vfunc094();
    virtual void vfunc098();
    virtual void vfunc09C();
    virtual void vfunc0A0();
    virtual void vfunc0A4();
    virtual void vfunc0A8();
    virtual void vfunc0AC();
    virtual void vfunc0B0();
    virtual C8C330Child* GetOrCreateChild(bool* pbCreated);

    void bhkShape_LinkObject(C8C330Node* pkNode);
    void bhkTransformShape_LinkObject(C8C330Node* arStream);
};

// @fnv 0x00c8c330
// src: XBOX_PDB 0x00c8c330
// pdb: bhkTransformShape::LinkObject | bhkTransformShape.obj | retail, upstream name already matches, high
// pdb params: arStream
// pdb locals: cinfo, ps
void C8C330Owner::bhkTransformShape_LinkObject(C8C330Node* arStream)
{
    bool bCreated;
    C8C330Child* pkChild = GetOrCreateChild(&bCreated);
    C8C330Source* pkSource = arStream->FUN_00a63430();
    pkChild->m_uiFilterValue = pkSource ? pkSource->m_uiFilterValue : 0;
    bhkShape_LinkObject(arStream);
}

typedef unsigned int C8CA60size_t;

struct C8CA60MemoryManager
{
    void* Allocate(unsigned int uiSize);
};
extern C8CA60MemoryManager g_C8CA60MemoryManager;

inline void* C8CA60AlignedAlloc(unsigned int uiSize)
{
    char* pcMem = (char*)g_C8CA60MemoryManager.Allocate(uiSize);
    unsigned char ucOffset = (unsigned char)(16 - ((unsigned char)(unsigned int)pcMem & 0xf));
    pcMem += ucOffset;
    pcMem[-1] = ucOffset;
    return pcMem;
}

struct C8CA60Child
{
    C8CA60Child();

    static void* operator new(C8CA60size_t, void* pvMem)
    {
        return pvMem;
    }
};

struct C8CA60Owner
{
    int unk00;
    int unk04;
    void* m_pParentNode;
    C8CA60Child* m_pkChild;

    void bhkTransformShape_CopyCinfo(C8CA60Child* arInfo);
    C8CA60Child* bhkTransformShape_CreateCinfo(bool* arCreated);
};

// @fnv 0x00c8ca60
// src: XBOX_PDB 0x00c8ca60
// pdb: bhkTransformShape::CreateCinfo | bhkTransformShape.obj | retail, upstream name already matches, high
// pdb params: arCreated
// pdb locals: tempMemContext
C8CA60Child* C8CA60Owner::bhkTransformShape_CreateCinfo(bool* arCreated)
{
    AutoMemContext kScope(0x10);
    *arCreated = (m_pkChild == 0);
    if (*arCreated)
    {
        m_pkChild = new (C8CA60AlignedAlloc(0x60)) C8CA60Child();
        if (m_pParentNode)
            bhkTransformShape_CopyCinfo(m_pkChild);
    }
    return m_pkChild;
}

struct NativeTransform
{
    float rotation[12];
    float translation[4];
};
void __cdecl HK2NI_00624b10(NiTransform*, NiPoint3*);
void __cdecl FUN_00458620(NiPoint3*, const float*);
extern NativeTransform DAT_01268370;
char* __cdecl NiViewerStrings_NiGetViewerString_Title(void*);
extern unsigned int DAT_0126fd98;
extern __declspec(thread) unsigned int currentTask;
inline AutoMemContext::AutoMemContext()
{
    iOldMemContext = static_cast<MEM_CONTEXT>(currentTask);
    currentTask = 16;
}
inline AutoMemContext::AutoMemContext(int context)
{
    iOldMemContext = static_cast<MEM_CONTEXT>(currentTask);
    currentTask = context;
}
inline AutoMemContext::~AutoMemContext()
{
    currentTask = iOldMemContext;
}
inline NiTransform::NiTransform() {}
inline unsigned int StrArr::SetAtGrow(unsigned int index, char*& text)
{
    if (index >= m_usMaxSize)
        SetSize(index + m_usGrowBy);
    SetAt(index, text);
    return index;
}
inline unsigned int StrArr::Add(char*& text)
{
    return SetAtGrow(m_usSize, text);
}
inline void StrArr::append(char* const& text)
{
    unsigned int index = m_usSize;
    if (index >= m_usMaxSize)
        SetSize(index + m_usGrowBy);
    SetAt(index, text);
}

struct Component
{
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5c();
    virtual void serialize(StrArr*);
};
struct Holder
{
    unsigned int unk00, unk04;
    Component* component;
};
struct State
{
    unsigned int unk00, unk04, unk08, unk0c, unk10;
    Holder* holder;
    unsigned int unk18, unk1c, unk20, unk24, unk28, unk2c;
    NativeTransform world;
};
struct Object
{
    unsigned int unk00, unk04;
    State* state;
    void bhkShape_GetViewerStrings(StrArr*);
    void bhkTransformShape_GetViewerStrings(StrArr*);
    Component* getComponent()
    {
        if (this)
        {
            State* current = state;
            if (current)
            {
                Holder* holder = current->holder;
                if (!holder)
                    return 0;
                return holder->component;
            }
            return 0;
        }
        return 0;
    }
};
// @fnv 0x00c8cb20
// src: XBOX_PDB 0x00c8cb20
// pdb: bhkTransformShape::GetViewerStrings | bhkTransformShape.obj | retail, upstream name already matches, high
// pdb params: apStrings
// pdb locals: tempMemContext, nit, ps
void Object::bhkTransformShape_GetViewerStrings(StrArr* apStrings)
{
    AutoMemContext task;
    bhkShape_GetViewerStrings(apStrings);
    apStrings->append(NiViewerStrings_NiGetViewerString_Title(*(void**)&g_012681b4));
    const NativeTransform* world = this && state ? &state->world : &DAT_01268370;
    NiTransform transform;
    HK2NI_00624b10(&transform, (NiPoint3*)world);
    FUN_00458620(&transform.m_Translate, world->translation);
    apStrings->append(transform.m_Translate.GetViewerString_00a59af0("Trans"));
    apStrings->append(transform.ToString("Rot"));
    Component* component = getComponent();
    if (component)
        component->serialize(apStrings);
}

struct CB7800RTTI
{
    const char* m_pcName;
    const CB7800RTTI* m_pBaseRTTI;

    const char* GetName() const
    {
        return m_pcName;
    }
};

extern "C" char* __cdecl NiViewerStrings_NiGetViewerString_Title(const char* pcText);

struct CB7800Base
{
    void GetViewerStrings(StrArr* apStrings);
};

struct CB7800Object : CB7800Base
{
    static CB7800RTTI ms_kRTTI;

    void bhkSPCollisionObject_AddViewerStrings(StrArr* apStrings);
};

// @fnv 0x00cb7800
// src: XBOX_PDB 0x00cb7800
// pdb: bhkSPCollisionObject::AddViewerStrings | bhkSPCollisionObject.obj | retail, upstream name already matches, high
// pdb params: apStrings
// pdb locals: tempMemContext
void CB7800Object::bhkSPCollisionObject_AddViewerStrings(StrArr* apStrings)
{
    AutoMemContext kScope(0x10);
    CB7800Base::GetViewerStrings(apStrings);
    char* pcString = NiViewerStrings_NiGetViewerString_Title(ms_kRTTI.GetName());
    (apStrings->*static_cast<unsigned int (StrArr::*)(char*&)>(&StrArr::Add))(pcString);
}

struct S_00cb78b0_Base
{
    virtual ~S_00cb78b0_Base();
};

struct FUN_00cb78b0 : S_00cb78b0_Base
{
    static int ms_count;
    void bhkSerializable_Kill();
    virtual ~FUN_00cb78b0();
};

// @fnv 0x00cb78b0
// pdb: bhkMultiSphereShape::~bhkMultiSphereShape | bhkMultiSphereShape.obj | retail, object-file run extension, low
FUN_00cb78b0::~FUN_00cb78b0()
{
    bhkSerializable_Kill();
    --ms_count;
}

void bhkSerializable_CloneCritLock();
void bhkSerializable_CloneCritUnlock();

extern int DAT_012680f8;
extern int DAT_01268274;
extern int DAT_012683dc;

struct S_00cb79d0_Base
{
    static void* operator new(unsigned int size);
    static void operator delete(void* p);
    S_00cb79d0_Base();
    virtual void v00();
    int unk04;
    int unk08;
};

struct S_00cb79d0_A : S_00cb79d0_Base
{
    int unk0C;
    int unk10;
    S_00cb79d0_A()
    {
        unk0C = 0;
        unk10 = 0;
        DAT_012680f8++;
    }
    virtual void v00();
};

struct S_00cb79d0_B : S_00cb79d0_A
{
    S_00cb79d0_B()
    {
        DAT_01268274++;
    }
    virtual void v00();
};

struct S_00cb79d0_C : S_00cb79d0_B
{
    S_00cb79d0_C()
    {
        DAT_012683dc++;
    }
    virtual void v00();
};

struct S_00cb79d0
{
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049(S_00cb79d0_Base* obj, int arg);
    S_00cb79d0_C* bhkMultiSphereShape_CreateClone(int arCloneData);
};

// @fnv 0x00cb79d0
// src: XBOX_PDB 0x00cb79d0
// pdb: bhkMultiSphereShape::CreateClone | bhkMultiSphereShape.obj | retail, upstream name already matches, high
// pdb params: arCloneData
// pdb locals: pobj
S_00cb79d0_C* S_00cb79d0::bhkMultiSphereShape_CreateClone(int arCloneData)
{
    bhkSerializable_CloneCritLock();
    S_00cb79d0_C* obj = new S_00cb79d0_C;
    v049(obj, arCloneData);
    bhkSerializable_CloneCritUnlock();
    return obj;
}

void SwapByteQuadWords(void* buffer, int words);
// @fnv 0x00cf0930
// src: XBOX_PDB 0x00cf0930
// pdb: bhkStream::SwapHKArray | bhkStream.obj | retail, upstream name already matches, high
// pdb params: apCInfo, aiSize, apArray
// pdb locals: cBuff
void __cdecl bhkStream_SwapHKArray(void* apCInfo, int aiSize, NiPoint3* apArray)
{
    int words = aiSize / 4;
    SwapByteQuadWords(apCInfo, words);
    char savedBytes[sizeof(NiPoint3)];
    NiPoint3* saved = reinterpret_cast<NiPoint3*>(savedBytes);
    *saved = *apArray;
    SwapByteQuadWords(apCInfo, words);
    *apArray = *saved;
}

struct FUN_00c88210_cls
{
    void __thiscall bhkNiCollisionObject_CopyMembers(CollisionNodeStub* apDest, unsigned int arCloneData);
    CollisionNodeStub* bhkPCollisionObject_CreateClone(unsigned int arCloneData);
};

// @fnv 0x00c88210
// src: XBOX_PDB 0x00c88210
// pdb: bhkPCollisionObject::CreateClone | bhkPCollisionObject.obj | retail, upstream name already matches, high
// pdb params: arCloneData
// pdb locals: tempMemContext, pobj
CollisionNodeStub* FUN_00c88210_cls::bhkPCollisionObject_CreateClone(unsigned int arCloneData)
{
    AutoMemContext guard(0x10);
    CollisionNodeStub* node = new CollisionNodeStub;
    this->bhkNiCollisionObject_CopyMembers(node, arCloneData);
    return node;
}

extern const char* g_pcC882C0Name;

char* __cdecl NiViewerStrings_NiGetViewerString_Title(const char* pcString);

class FUN_00c882c0_cls
{
  public:
    void C882C0BaseGetViewerStrings(StrArr* apStrings);
    void bhkPCollisionObject_AddViewerStrings(StrArr* apStrings);
};

// @fnv 0x00c882c0
// src: XBOX_PDB 0x00c882c0
// pdb: bhkPCollisionObject::AddViewerStrings | bhkPCollisionObject.obj | retail, upstream name already matches, high
// pdb params: apStrings
// pdb locals: tempMemContext
void FUN_00c882c0_cls::bhkPCollisionObject_AddViewerStrings(StrArr* apStrings)
{
    AutoMemContext kScope(0x10);
    C882C0BaseGetViewerStrings(apStrings);
    char* pcName = NiViewerStrings_NiGetViewerString_Title(g_pcC882C0Name);
    apStrings->append(static_cast<char* const&>(pcName));
}

struct ScaleMatrix
{
    float m00;
    float m04;
    float m08;
    float m0c;
    float m10;
    float m14;
    float m18;
    float m1c;
    float m20;
    float m24;
    float m28;
    float m2c;
};
struct SourceObject
{
    int m00;
    int m04;
    int m08;
    int m0c;
    float scale;
};
struct FUN_00caaea0_shell
{
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void v09() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void v17() = 0;
    virtual void v18() = 0;
    virtual void v19() = 0;
    virtual void v20() = 0;
    virtual void v21() = 0;
    virtual void v22() = 0;
    virtual void v23() = 0;
    virtual void v24() = 0;
    virtual void v25() = 0;
    virtual void v26() = 0;
    virtual void v27() = 0;
    virtual void v28() = 0;
    virtual void v29() = 0;
    virtual void v30() = 0;
    virtual void v31() = 0;
    virtual void v32() = 0;
    virtual void v33() = 0;
    virtual void v34() = 0;
    virtual void v35() = 0;
    virtual void v36() = 0;
    virtual void v37() = 0;
    virtual void v38() = 0;
    virtual void v39() = 0;
    virtual void v40() = 0;
    virtual void v41() = 0;
    virtual void v42() = 0;
    virtual void v43() = 0;
    virtual void v44() = 0;
    virtual ScaleMatrix* getMatrix(bool* outFlag) = 0;
    void bhkShape_CopyMembers(void* apDest, SourceObject* arCloneData);
    void bhkCapsuleShape_CopyMembers(void* apDest, SourceObject* arCloneData);
};
// @fnv 0x00caaea0
// src: XBOX_PDB 0x00caaea0
// pdb: bhkCapsuleShape::CopyMembers | bhkCapsuleShape.obj | retail, upstream name already matches, high
// pdb params: apDest, arCloneData
// pdb locals: fscale, cinfo
void FUN_00caaea0_shell::bhkCapsuleShape_CopyMembers(void* apDest, SourceObject* arCloneData)
{
    bool flag;
    ScaleMatrix* matrix = getMatrix(&flag);
    float scale = arCloneData->scale;
    if (scale != 1.0f)
    {
        matrix->m10 *= scale;
        matrix->m14 *= scale;
        matrix->m18 *= scale;
        matrix->m1c *= scale;
        matrix->m20 *= scale;
        matrix->m24 *= scale;
        matrix->m28 *= scale;
        matrix->m2c *= scale;
        matrix->m04 *= scale;
    }
    bhkShape_CopyMembers(apDest, arCloneData);
}

void bhkSerializable_CloneCritLock();
void bhkSerializable_CloneCritUnlock();

struct S_00caaf40_Obj
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    static void* operator new(unsigned int);
    S_00caaf40_Obj();
};

struct S_00caaf40
{
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual void vfn_3c();
    virtual void vfn_40();
    virtual void vfn_44();
    virtual void vfn_48();
    virtual void vfn_4c();
    virtual void vfn_50();
    virtual void vfn_54();
    virtual void vfn_58();
    virtual void vfn_5c();
    virtual void vfn_60();
    virtual void vfn_64();
    virtual void vfn_68();
    virtual void vfn_6c();
    virtual void vfn_70();
    virtual void vfn_74();
    virtual void vfn_78();
    virtual void vfn_7c();
    virtual void vfn_80();
    virtual void vfn_84();
    virtual void vfn_88();
    virtual void vfn_8c();
    virtual void vfn_90();
    virtual void vfn_94();
    virtual void vfn_98();
    virtual void vfn_9c();
    virtual void vfn_a0();
    virtual void vfn_a4();
    virtual void vfn_a8();
    virtual void vfn_ac();
    virtual void vfn_b0();
    virtual void vfn_b4();
    virtual void vfn_b8();
    virtual void vfn_bc();
    virtual void vfn_c0();
    virtual void vfn_c4(S_00caaf40_Obj* o, int a);
    S_00caaf40_Obj* bhkCapsuleShape_CreateClone(int arCloneData);
};

// @fnv 0x00caaf40
// src: XBOX_PDB 0x00caaf40
// pdb: bhkCapsuleShape::CreateClone | bhkCapsuleShape.obj | retail, upstream name already matches, high
// pdb params: arCloneData
// pdb locals: tempMemContext, pobj
S_00caaf40_Obj* S_00caaf40::bhkCapsuleShape_CreateClone(int arCloneData)
{
    AutoMemContext ctx(0x10);
    bhkSerializable_CloneCritLock();
    S_00caaf40_Obj* o = new S_00caaf40_Obj;
    vfn_c4(o, arCloneData);
    bhkSerializable_CloneCritUnlock();
    return o;
}

namespace fnv_00cab000 {
// FUN_00cab000 - bhkCapsuleShape::FUN_00cab000 (vtable slot 46 of .?AVbhkCapsuleShape@@)
//
// The original thiscall entry takes one bool* stack argument.  The unused EDX
// parameter lets this free helper retain the same ECX receiver and stack layout.
// AutoMemContext preserves the thread's allocation context around initialization.
extern MemoryManager g_memoryManager;

// The game's default radius (0.1f) lives in this float table.
extern float DAT_010c72bc[];

// ---------------------------------------------------------------------------
// The 0x30 byte object that is allocated on first use.
// The eight matrix floats at +0x10 are volatile because the original initialiser
// writes the whole matrix area and then rewrites part of it: a plain store that
// is overwritten later is deleted by the optimiser, a volatile one is kept.
// ---------------------------------------------------------------------------
struct BhkAllocObj
{
    int unk00;
    float unk04;
    int unk08;
    int unk0c;
    volatile float unk10;
    volatile float unk14;
    volatile float unk18;
    volatile float unk1c;
    volatile float unk20;
    volatile float unk24;
    volatile float unk28;
    volatile float unk2c;
};

// The shared class has no declaration for the cinfo update helper.  Keep its
// call here through a member-function pointer, with the original thiscall ABI.
extern void __cdecl FUN_00caade0();

// ThisCallStub has no bases, so its member pointers are one code address (bhkCapsuleShape's NiRefObject base
// derives NiMemObject, which makes its member pointers carry a this-adjustment).
struct ThisCallStub
{
};

// @fnv 0x00cab000
// src: XBOX_PDB 0x00cab000
// pdb: bhkCapsuleShape::CreateCinfo | bhkCapsuleShape.obj | retail, upstream name already matches, high
// pdb params: arCreated
// pdb locals: tempMemContext
int __fastcall bhkCapsuleShape_CreateCinfo(bhkCapsuleShape* shape, void*, bool* out)
{
    AutoMemContext guard(0x10);

    bool b = (shape->m_0c == 0);
    *out = b;
    if (b)
    {
        BhkAllocObj* p = (BhkAllocObj*)g_memoryManager.Allocate(0x30);
        if (p)
        {
            p->unk00 = 0;
            p->unk04 = DAT_010c72bc[0];
            p->unk10 = 0.0f;
            p->unk14 = 0.0f;
            p->unk18 = 0.0f;
            p->unk1c = 0.0f;
            p->unk20 = 0.0f;
            p->unk24 = 0.0f;
            p->unk28 = 0.0f;
            p->unk2c = 0.0f;
            p->unk20 = 1.0f;
            p->unk24 = 0.0f;
            p->unk28 = 0.0f;
            p->unk2c = 0.0f;
        }
        else
        {
            p = 0;
        }
        shape->m_0c = (int)p;
        if (shape->phkObject != 0)
        {
            union
            {
                void (__cdecl* address)();
                void (ThisCallStub::*member)(BhkAllocObj*);
            } update;
            update.address = &FUN_00caade0;
            (((ThisCallStub*)shape)->*update.member)(p);
        }
    }
    return shape->m_0c;
}
}  // namespace fnv_00cab000

hkMemoryRouter* hkMemoryRouter_getInstance();

struct FUN_00d22590
{
    int unk00;
    short unk04;
    short unk06;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    FUN_00d22590(int vertexA, int vertexB, float c);
    void FUN_00c905b0();
    static void* operator new(unsigned int size)
    {
        FUN_00d22590* p = (FUN_00d22590*)AllocateHavokMemory(hkMemoryRouter_getInstance(), size);
        p->unk04 = (short)size;
        return p;
    }
    static void operator delete(void* p);
};

struct Owner
{
    virtual void f00();
    virtual void f01();
    virtual void f02();
    virtual void f03();
    virtual void f04();
    virtual void f05();
    virtual void f06();
    virtual void f07();
    virtual void f08();
    virtual void f09();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual void f23();
    virtual void f24();
    virtual void f25();
    virtual void f26();
    virtual void f27();
    virtual void f28();
    virtual void f29();
    virtual void f30();
    virtual void f31();
    virtual void f32();
    virtual void f33();
    virtual void f34();
    virtual void AddElement(FUN_00d22590* e);
    void bhkCapsuleShape_Init(int a, int b, float c);
};

// @fnv 0x00cab0e0
// src: COMMUNITY 0x00cab0e0
// pdb: bhkCapsuleShape::Init | bhkCapsuleShape.obj | retail, object-file gap fill, medium
// pdb note: debug build links it to bhkCapsuleShape::KillCinfo
// pdb params: arInfo
// pdb locals: hka, cinfo, hkb
void Owner::bhkCapsuleShape_Init(int a, int b, float c)
{
    AutoMemContext scope(0x10);
    FUN_00d22590* e = new FUN_00d22590(a, b, c);
    AddElement(e);
    e->FUN_00c905b0();
}

namespace fnv_00cab8c0 {

extern int DAT_0126832c;
char* NiViewerStrings_NiGetViewerString_Title(int s);
struct S_00cab8c0_Owner
{
    void bhkConvexShape_GetViewerStrings(StrArr* apStrings);
    void bhkCapsuleShape_GetViewerStrings(StrArr* apStrings);
};
// @fnv 0x00cab8c0
// src: XBOX_PDB 0x00cab8c0
// pdb: bhkCapsuleShape::GetViewerStrings | bhkCapsuleShape.obj | retail, upstream name already matches, high
// pdb params: apStrings
// pdb locals: tempMemContext
void S_00cab8c0_Owner::bhkCapsuleShape_GetViewerStrings(StrArr* apStrings)
{
    AutoMemContext guard(0x10);
    bhkConvexShape_GetViewerStrings(apStrings);
    char* s = NiViewerStrings_NiGetViewerString_Title(DAT_0126832c);
    unsigned idx = apStrings->m_usSize;
    if (idx >= apStrings->m_usMaxSize)
        apStrings->SetSize(idx + apStrings->m_usGrowBy);
    apStrings->SetAt(idx, s);
}
}  // namespace fnv_00cab8c0

extern int DAT_01066acc;
namespace fnv_00cb76a0 {

using ::DAT_01066acc;

struct SpawnedFade
{
    void* vf;
    char pad[16];

    static void* __cdecl operator new(unsigned int);
    SpawnedFade()
    {
        NiRTTI_UpdateState_00c6b910(this);
        vf = (void*)&DAT_01066acc;
    }
};

struct FUN_00cb76a0_cls
{
    void __thiscall bhkPCollisionObject_CopyMembers(void* obj, unsigned int arg);
    void* bhkSPCollisionObject_CreateClone(unsigned int arCloneData);
};

// @fnv 0x00cb76a0
// src: XBOX_PDB 0x00cb76a0
// pdb: bhkSPCollisionObject::CreateClone | bhkSPCollisionObject.obj | retail, upstream name already matches, high
// pdb params: arCloneData
// pdb locals: tempMemContext, pobj
void* FUN_00cb76a0_cls::bhkSPCollisionObject_CreateClone(unsigned int arCloneData)
{
    AutoMemContext guard(0x10);
    SpawnedFade* obj = new SpawnedFade;
    this->bhkPCollisionObject_CopyMembers(obj, arCloneData);
    return obj;
}
}  // namespace fnv_00cb76a0

struct FUN_00cb7790_node
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0C;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1C;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2C;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3C;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4C;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5C;
    unsigned int unk60;
    unsigned int unk64;
    Buf00cb7750 transform;
    void __thiscall FUN_00a68bf0();
};

struct FUN_00cb7790_receiver
{
    unsigned int unk00;
    unsigned int unk04;
    void* object;
    void __thiscall bhkShapePhantom_SetTransform(Buf00cb7750*);
};

struct FUN_00cb7790_state
{
    unsigned int owner;
    unsigned int depth;
    void __thiscall BSSpinLock_Lock(int);
};
extern FUN_00cb7790_state DAT_01267b80;

struct FUN_00cb7790_class
{
    unsigned int unk00;
    unsigned int unk04;
    FUN_00cb7790_node* node;
    unsigned int unk0C;
    FUN_00cb7790_receiver* receiver;
    void __thiscall bhkSPCollisionObject_NitohkTransform();
};

// @fnv 0x00cb7790
// src: XBOX_PDB 0x00cb7790
// pdb: bhkSPCollisionObject::NitohkTransform | bhkSPCollisionObject.obj | retail, upstream name already matches, high
// pdb locals: psp, pobj, nit
void FUN_00cb7790_class::bhkSPCollisionObject_NitohkTransform()
{
    FUN_00cb7790_receiver* target = receiver;
    FUN_00cb7790_node* source = node;
    if (source)
    {
        source->FUN_00a68bf0();
        if (target && target->object)
        {
            Buf00cb7750 transform = source->transform;
            DAT_01267b80.BSSpinLock_Lock(0);
            target->bhkShapePhantom_SetTransform(&transform);
            if (--DAT_01267b80.depth == 0)
                DAT_01267b80.owner = 0;
        }
    }
}

// FUN_00cb7920 - factory for a bhkMultiSphereShape.
//
// The shape is allocated with the class' own operator new, the base
// constructor is run on it and the vtable pointer of the object is moved
// through the vtables of the whole class chain while the per class instance
// counters are bumped.  A guard object keeps the raw pointer alive so that
// the memory is released again if the construction throws.

struct VTable
{
    void* entries[1];
};

static void g_vtblDummy()
{}

// The vtables of the three class levels the shape is built from.
static const VTable g_vtblShape = {{(void*)&g_vtblDummy}};
static const VTable g_vtblSphereRep = {{(void*)&g_vtblDummy}};
static const VTable g_vtblMultiSphere = {{(void*)&g_vtblDummy}};

// Live instance counters of the three class levels.
static volatile int g_nShape;
static volatile int g_nSphereRep;
static volatile int g_nMultiSphere;

struct Node
{
    void* vf;
    int m_04;
    int m_08;
    int m_0c;
    int m_10;
    void Init();
};

// Releases the raw shape again when the construction throws.
struct Guard
{
    void* p;
    Guard(void* q) : p(q)
    {}
    ~Guard()
    {
        p = 0;
    }
};

void* __cdecl opnew(unsigned int);
void __cdecl opdelete(void*);

// @fnv 0x00cb7920
// src: EXE 0x00cb7920
// pdb: bhkMultiSphereShape::CreateObject | bhkMultiSphereShape.obj | retail, upstream name already matches, high
Node* bhkMultiSphereShape_CreateObject()
{
    Node* p = (Node*)opnew(0x14);
    {
        Guard g(p);
        if (p)
        {
            p->Init();
            p->vf = (void*)&g_vtblShape;
            p->m_0c = 0;
            p->m_10 = 0;
            ++g_nShape;
            p->vf = (void*)&g_vtblSphereRep;
            ++g_nSphereRep;
            p->vf = (void*)&g_vtblMultiSphere;
            ++g_nMultiSphere;
            return p;
        }
        return 0;
    }
}

struct Shader
{
    virtual void f00();
    virtual void f01();
    virtual void f02();
    virtual void f03();
    virtual void f04();
    virtual void f05();
    virtual void f06();
    virtual void f07();
    virtual void f08();
    virtual void f09();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual void f23();
    virtual void f24();
    virtual void f25();
    virtual void f26();
    virtual void f27();
    virtual void f28();
    virtual void f29();
    virtual void f30();
    virtual void f31();
    virtual void f32();
    virtual void f33();
    virtual void f34();
    virtual void f35();
    virtual void f36();
    virtual void f37();
    virtual void f38();
    virtual void f39();
    virtual void f40();
    virtual void f41();
    virtual int f42();
    virtual void f43();
    virtual void f44();
    virtual int* f45(struct Pass** pass);
    void bhkShape_LoadBinary(struct Pass* arStream);
    void bhkMultiSphereShape_LoadBinary(struct Pass* arStream);
};

struct Pass
{
    int unk000;
    char unk004;
};

void bhkStream_SwapHKArray(int* apCInfo, int aiSize, int* apArray);
void bhkStream_LoadBinary(Pass* arStream, int* arArray);

// @fnv 0x00cb7b20
// src: XBOX_PDB 0x00cb7b20
// pdb: bhkMultiSphereShape::LoadBinary | bhkMultiSphereShape.obj | retail, upstream name already matches, high
// pdb params: arStream
// pdb locals: cinfo, iSize
void Shader::bhkMultiSphereShape_LoadBinary(Pass* arStream)
{
    Pass* p = arStream;
    bhkShape_LoadBinary(p);
    int* data = f45(&arStream);
    if (*((char*)p + 0x1e5) != 1)
    {
        int r = f42();
        bhkStream_SwapHKArray(data, r, data + 1);
    }
    bhkStream_LoadBinary(p, data + 1);
}

namespace fnv_00cb7b80 {

extern "C" void* __cdecl hkMemoryRouter_getInstance();

struct SpawnArgs
{
    int unk00;
    unsigned int m_kPointA;
    unsigned int m_kPointB;
};

struct SpawnedNode
{
    void* m_vtbl;
    unsigned short m_iElementCount;
    unsigned short unk06;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
    int unk50;
    int unk54;
    int unk58;
    int unk5C;
    int unk60;
    int unk64;
    int unk68;
    int unk6C;
    int unk70;
    int unk74;
    int unk78;
    int unk7C;
    int unk80;
    int unk84;
    int unk88;
    int unk8C;
    int unk90;
    int unk94;
    int unk98;
    int unk9C;
    SpawnedNode(unsigned int a, unsigned int b);
    void Finish();
    static void operator delete(void* p) throw()
    {}
    static void* operator new(unsigned int size) throw()
    {
        hkMemoryRouter* h = (hkMemoryRouter*)hkMemoryRouter_getInstance();
        void* p = reinterpret_cast<hkMemoryAllocator*>(h->m_heap)->blockAlloc(size);
        ((SpawnedNode*)p)->m_iElementCount = (unsigned short)size;
        return p;
    }
};

struct FUN_00cb7b80_cls
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35(SpawnedNode* n);
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47(SpawnArgs* a);
    void bhkMultiSphereShape_Init(SpawnArgs* arInfo);
};

// @fnv 0x00cb7b80
// src: XBOX_PDB 0x00cb7b80
// pdb: bhkMultiSphereShape::Init | bhkMultiSphereShape.obj | retail, upstream name already matches, high
// pdb params: arInfo
// pdb locals: po, tempMemContext, cinfo
void FUN_00cb7b80_cls::bhkMultiSphereShape_Init(SpawnArgs* arInfo)
{
    AutoMemContext guard(0x10);
    unsigned int b, c;
    SpawnedNode* n = new SpawnedNode(c = arInfo->m_kPointA, b = arInfo->m_kPointB);
    this->v35(n);
    n->Finish();
    this->v47(arInfo);
}
}  // namespace fnv_00cb7b80

namespace fnv_00cb8150 {
BSAudio* __cdecl hkMemoryRouter_getInstance();

struct CbArr8150
{
    int unk00;
    void* m_pData;
    int m_iArrayLength;
    unsigned int m_uCapBits;

    CbArr8150() : unk00(0), m_pData(0), m_iArrayLength(0), m_uCapBits(0x80000000u)
    {}
    ~CbArr8150()
    {
        hkMemoryRouter* pHolder = reinterpret_cast<hkMemoryRouter*>(hkMemoryRouter_getInstance());
        hkMemoryAllocator* pAllocator = reinterpret_cast<hkMemoryAllocator*>(pHolder->m_heap);
        m_iArrayLength = 0;
        unsigned int uCapBits = m_uCapBits;
        if ((uCapBits & 0x80000000u) == 0)
        {
            pAllocator->bufFree(m_pData, (uCapBits & 0x3fffffffu) * 16);
        }
        m_pData = 0;
        m_uCapBits = 0x80000000u;
    }
};

extern "C" unsigned char __stdcall bhkShape_IsEqual(void* apObject);
extern "C" unsigned char __cdecl bhkStream_IsEqual(int* arArray1, void** arArray2);

struct FUN_00cb8150_cls
{
    int unk00;
    void bhkMultiSphereShape_CopyCinfo(CbArr8150* arInfo);

    unsigned char bhkMultiSphereShape_IsEqual(void* apObject);
};

// @fnv 0x00cb8150
// src: XBOX_PDB 0x00cb8150
// pdb: bhkMultiSphereShape::IsEqual | bhkMultiSphereShape.obj | retail, upstream name already matches, high
// pdb params: apObject
// pdb locals: bres, dstInfo, srcInfo, pobj
unsigned char FUN_00cb8150_cls::bhkMultiSphereShape_IsEqual(void* apObject)
{
    FUN_00cb8150_cls* other = (FUN_00cb8150_cls*)apObject;
    unsigned char r = bhkShape_IsEqual(apObject);
    if (r != 0)
    {
        CbArr8150 a;
        CbArr8150 b;
        this->bhkMultiSphereShape_CopyCinfo(&a);
        other->bhkMultiSphereShape_CopyCinfo(&b);
        r = bhkStream_IsEqual((int*)&a.m_pData, (void**)&b.m_pData);
    }
    return r;
}
}  // namespace fnv_00cb8150

namespace fnv_00cb8330 {

extern "C" hkMemoryRouter* __cdecl hkMemoryRouter_getInstance();
struct S_00cb8330_Pool
{
    void MemoryManager_Deallocate(void* apMem);
};
extern S_00cb8330_Pool DAT_011f6238;
struct S_00cb8330_Obj
{
    int unk00;
    void* m_data;
    int m_iElementCount;
    int m_cap;
};
struct S_00cb8330_cls
{
    int unk00;
    int unk04;
    int unk08;
    S_00cb8330_Obj* m_0c;
    void bhkMultiSphereShape_KillCinfo(bool abCreated);
};
// @fnv 0x00cb8330
// src: XBOX_PDB 0x00cb8330
// pdb: bhkMultiSphereShape::KillCinfo | bhkMultiSphereShape.obj | retail, upstream name already matches, high
// pdb params: abCreated
// pdb locals: tempMemContext, pi
void S_00cb8330_cls::bhkMultiSphereShape_KillCinfo(bool abCreated)
{
    AutoMemContext guard(0x10);
    if (abCreated)
    {
        S_00cb8330_Obj* p = m_0c;
        if (p)
        {
            hkMemoryAllocator& h = hkMemoryRouter_getInstance()->heap();
            int cap = p->m_cap;
            p->m_iElementCount = 0;
            if ((cap & 0x80000000) == 0)
                h.bufFree(p->m_data, (cap & 0x3fffffff) * 16);
            p->m_data = 0;
            p->m_cap = 0x80000000;
            DAT_011f6238.MemoryManager_Deallocate(p);
        }
        m_0c = 0;
    }
}
}  // namespace fnv_00cb8330

struct A1Owner
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0C;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1C;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2C;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3C;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4C;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5C;
    unsigned int unk60;
    unsigned int unk64;
    unsigned int unk68;
    unsigned int unk6C;
    unsigned int unk70;
    unsigned int unk74;
    unsigned int unk78;
    unsigned int unk7C;
    unsigned int unk80;
    unsigned int unk84;
    unsigned int unk88;
    unsigned int unk8C;
    unsigned int unk90;
    unsigned int unk94;
    unsigned int unk98;
    unsigned int unk9C;
    unsigned int unkA0;
    unsigned int unkA4;
    unsigned int unkA8;
    unsigned int unkAC;
    unsigned int unkB0;
    unsigned int unkB4;
    unsigned int unkB8;
    unsigned int unkBC;
    unsigned int unkC0;
    unsigned int unkC4;
    unsigned int unkC8;
    unsigned int unkCC;
    unsigned int unkD0;
    unsigned int unkD4;
    unsigned int unkD8;
    unsigned int unkDC;
    unsigned int unkE0;
    unsigned int unkE4;
    unsigned int unkE8;
    unsigned int unkEC;
    unsigned int unkF0;
    unsigned int unkF4;
    unsigned int unkF8;
    unsigned int unkFC;
    unsigned int unk100;
    unsigned int unk104;
    unsigned int unk108;
    unsigned int unk10C;
    unsigned int unk110;
    unsigned int unk114;
    unsigned int unk118;
    unsigned int unk11C;
    unsigned int unk120;
    unsigned int unk124;
    unsigned int unk128;
    unsigned int unk12C;
    unsigned int unk130;
    unsigned int unk134;
    unsigned int unk138;
    unsigned int unk13C;
    unsigned int unk140;
    unsigned int unk144;
    unsigned int unk148;
    unsigned int unk14C;
    unsigned int unk150;
    unsigned int unk154;
    unsigned int unk158;
    unsigned int unk15C;
    unsigned int unk160;
    unsigned int unk164;
    unsigned int unk168;
    unsigned int unk16C;
    unsigned int unk170;
    unsigned int unk174;
    unsigned int unk178;
    unsigned int unk17C;
    unsigned int unk180;
    unsigned int unk184;
    unsigned int unk188;
    unsigned int unk18C;
    unsigned int unk190;
    unsigned int unk194;
    unsigned int unk198;
    unsigned int unk19C;
    unsigned int unk1A0;
    unsigned int unk1A4;
    unsigned int unk1A8;
    unsigned int unk1AC;
    unsigned int unk1B0;
    unsigned int unk1B4;
    unsigned int unk1B8;
    unsigned int unk1BC;
    unsigned int unk1C0;
    unsigned int unk1C4;
    unsigned int unk1C8;
    unsigned int unk1CC;
    unsigned int unk1D0;
    unsigned int unk1D4;
    unsigned int unk1D8;
    unsigned int unk1DC;
    unsigned int unk1E0;
    unsigned char m1E4;
};

struct Triple
{
    unsigned int m00;
    unsigned int m04;
    unsigned int m08;
};

struct OwnerB
{
    unsigned int unk00;
    Triple m04;
};

void __cdecl bhkStream_SwapHKArray(void* apCInfo, void* aiSize, void* apArray);
void __cdecl bhkStream_SaveBinary(void* arStream, void* arArray);

struct TmpGuard
{
    unsigned int m0;
    unsigned int m1;
    unsigned int m2;

    TmpGuard()
    {
        m0 = 0;
        m1 = 0;
        m2 = 0x80000000;
    }
    ~TmpGuard()
    {
        hkMemoryRouter* pHolder = reinterpret_cast<hkMemoryRouter*>(hkMemoryRouter_getInstance());
        hkMemoryAllocator* pAllocator = reinterpret_cast<hkMemoryAllocator*>(pHolder->m_heap);
        m1 = 0;
        if ((m2 & 0x80000000u) == 0)
        {
            pAllocator->bufFree((void*)m0, (m2 & 0x3fffffffu) * 16u);
        }
    }
};

struct FUN_00cb8010_cls
{
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7C();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8C();
    virtual void v90();
    virtual void v94();
    virtual void v98();
    virtual void v9C();
    virtual void vA0();
    virtual void v41(unsigned int a);
    virtual void* v42();
    virtual void vAC();
    virtual void vB0();
    virtual OwnerB* v45(unsigned char* pFlag);

    void __thiscall bhkShape_SaveBinary(A1Owner* arStream);
    void __thiscall bhkMultiSphereShape_SaveBinary(A1Owner* arStream);
};

// @fnv 0x00cb8010
// src: XBOX_PDB 0x00cb8010
// pdb: bhkMultiSphereShape::SaveBinary | bhkMultiSphereShape.obj | retail, upstream name already matches, high
// pdb params: arStream
// pdb locals: bcreated, cinfo, spheres, iSize
void __thiscall FUN_00cb8010_cls::bhkMultiSphereShape_SaveBinary(A1Owner* arStream)
{
    unsigned int flagSlot;
    OwnerB* p = this->v45((unsigned char*)&flagSlot);
    TmpGuard tmp;
    Triple* src = &p->m04;
    unsigned int s0 = src->m00;
    tmp.m0 = s0;
    src->m00 = 0;
    unsigned int t1 = tmp.m1;
    unsigned int s1 = src->m04;
    tmp.m1 = s1;
    src->m04 = t1;
    unsigned int t2 = tmp.m2;
    unsigned int s2 = src->m08;
    tmp.m2 = s2;
    src->m08 = t2;

    if (arStream->m1E4 != 1)
    {
        void* r = this->v42();
        bhkStream_SwapHKArray(p, r, &p->m04);
    }
    this->bhkShape_SaveBinary(arStream);
    bhkStream_SaveBinary(arStream, &tmp);
    this->v41(flagSlot);
    if (*(unsigned char*)&flagSlot == 0 && arStream->m1E4 != 1)
    {
        void* r = this->v42();
        bhkStream_SwapHKArray(p, r, &p->m04);
    }
}

struct CTarget
{
    virtual void vf000();
    virtual void vf004();
    virtual void vf008();
    virtual void vf00C();
    virtual void vf010();
    virtual void vf014();
    virtual void vf018();
    virtual void vf01C();
    virtual void vf020();
    virtual void vf024();
    virtual void vf028();
    virtual void vf02C();
    virtual void vf030();
    virtual void vf034();
    virtual void vf038();
    virtual void vf03C();
    virtual void vf040();
    virtual void vf044();
    virtual void vf048();
    virtual void vf04C();
    virtual void vf050();
    virtual void vf054();
    virtual void vf058();
    virtual void vf05C();
    virtual void vf060();
    virtual void vf064();
    virtual void vf068();
    virtual void vf06C();
    virtual void vf070();
    virtual void vf074();
    virtual void vf078();
    virtual void vf07C();
    virtual void vf080();
    virtual void vf084();
    virtual void vf088();
    virtual void vf08C();
    virtual void vf090();
    virtual void vf094();
    virtual void vf098();
    virtual void vf09C();
    virtual void vf0A0();
    virtual void vf0A4();
    virtual void vf0A8();
    virtual void vf0AC();
    virtual void vf0B0();
    virtual void vf0B4();
    virtual void vf0B8();
    virtual void vf0BC();
    virtual void vf0C0();
    virtual void vf0C4();
    virtual void vf0C8();
    virtual void vf0CC();
    virtual bool vf0D0(int value);
};

struct CLevel2
{
    int unk00;
    int unk04;
    CTarget* unk08;
};

struct CLevel1
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    CLevel2* unk14;
};

struct CObj
{
    int unk00;
    int unk04;
    CLevel1* unk08;

    bool __thiscall bhkTransformShape_CanShare(int arCloneData);
};

bool __stdcall bhkShape_CanShare(void* arCloneData);

inline bool Walk(CObj* o, int v, bool r)
{
    if (o)
    {
        CLevel1* l = o->unk08;
        if (l)
        {
            CLevel2* l2 = l->unk14;
            if (l2)
            {
                CTarget* t = l2->unk08;
                if (t)
                    r = t->vf0D0(v);
            }
        }
    }
    return r;
}
// @fnv 0x00c8c3d0
// src: XBOX_PDB 0x00c8c3d0
// pdb: bhkTransformShape::CanShare | bhkTransformShape.obj | retail, upstream name already matches, high
// pdb params: arCloneData
// pdb locals: bres, ps
bool __thiscall CObj::bhkTransformShape_CanShare(int arCloneData)
{
    bool r = bhkShape_CanShare((void*)arCloneData);
    if (r)
        r = Walk(this, arCloneData, r);
    return r;
}

extern "C" unsigned long __cdecl _byteswap_ulong(unsigned long);
// @fnv 0x00c8c020
// src: XBOX_PDB 0x00c8c020
// pdb: bhkStream::Endian | bhkTransformShape.obj | retail, call graph, high
// pdb params: arVector
void __cdecl bhkStream_Endian(unsigned int* arTrans)
{
    *(volatile unsigned int*)&arTrans[0] = _byteswap_ulong(*(volatile unsigned int*)&arTrans[0]);
    *(volatile unsigned int*)&arTrans[1] = _byteswap_ulong(*(volatile unsigned int*)&arTrans[1]);
    *(volatile unsigned int*)&arTrans[2] = _byteswap_ulong(*(volatile unsigned int*)&arTrans[2]);
    *(volatile unsigned int*)&arTrans[3] = _byteswap_ulong(*(volatile unsigned int*)&arTrans[3]);
    *(volatile unsigned int*)&arTrans[4] = _byteswap_ulong(*(volatile unsigned int*)&arTrans[4]);
    *(volatile unsigned int*)&arTrans[5] = _byteswap_ulong(*(volatile unsigned int*)&arTrans[5]);
    *(volatile unsigned int*)&arTrans[6] = _byteswap_ulong(*(volatile unsigned int*)&arTrans[6]);
    *(volatile unsigned int*)&arTrans[7] = _byteswap_ulong(*(volatile unsigned int*)&arTrans[7]);
    *(volatile unsigned int*)&arTrans[8] = _byteswap_ulong(*(volatile unsigned int*)&arTrans[8]);
    *(volatile unsigned int*)&arTrans[9] = _byteswap_ulong(*(volatile unsigned int*)&arTrans[9]);
    *(volatile unsigned int*)&arTrans[10] = _byteswap_ulong(*(volatile unsigned int*)&arTrans[10]);
    *(volatile unsigned int*)&arTrans[11] = _byteswap_ulong(*(volatile unsigned int*)&arTrans[11]);
}

struct FUN_00c8c1e0_arg
{
    int unk00;
    unsigned int m04;
    void ReadLinkID();
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
    int unk50;
    int unk54;
    int unk58;
    int unk5C;
    int unk60;
    int unk64;
    int unk68;
    int unk6C;
    int unk70;
    int unk74;
    int unk78;
    int unk7C;
    int unk80;
    int unk84;
    int unk88;
    int unk8C;
    int unk90;
    int unk94;
    int unk98;
    int unk9C;
    int unkA0;
    int unkA4;
    int unkA8;
    int unkAC;
    int unkB0;
    int unkB4;
    int unkB8;
    int unkBC;
    int unkC0;
    int unkC4;
    int unkC8;
    int unkCC;
    int unkD0;
    int unkD4;
    int unkD8;
    int unkDC;
    int unkE0;
    int unkE4;
    int unkE8;
    int unkEC;
    int unkF0;
    int unkF4;
    int unkF8;
    int unkFC;
    int unk100;
    int unk104;
    int unk108;
    int unk10C;
    int unk110;
    int unk114;
    int unk118;
    int unk11C;
    int unk120;
    int unk124;
    int unk128;
    int unk12C;
    int unk130;
    int unk134;
    int unk138;
    int unk13C;
    int unk140;
    int unk144;
    int unk148;
    int unk14C;
    int unk150;
    int unk154;
    int unk158;
    int unk15C;
    int unk160;
    int unk164;
    int unk168;
    int unk16C;
    int unk170;
    int unk174;
    int unk178;
    int unk17C;
    int unk180;
    int unk184;
    int unk188;
    int unk18C;
    int unk190;
    int unk194;
    int unk198;
    int unk19C;
    int unk1A0;
    int unk1A4;
    int unk1A8;
    int unk1AC;
    int unk1B0;
    int unk1B4;
    int unk1B8;
    int unk1BC;
    int unk1C0;
    int unk1C4;
    int unk1C8;
    int unk1CC;
    int unk1D0;
    int unk1D4;
    int unk1D8;
    int unk1DC;
    char unk1E0;
    char unk1E1;
    char unk1E2;
    char unk1E3;
    char unk1E4;
    char m1E5;
};

struct FUN_00c8c1e0_sub
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    unsigned int m30;
    unsigned int m34;
    unsigned int m38;
    unsigned int m3C;
    void Flush();
};

struct FUN_00c8c1e0_rec
{
    int unk00;
    unsigned int m04;
    int unk08;
    int unk0C;
    FUN_00c8c1e0_sub sub;
};

extern "C" void __cdecl bhkStream_Endian(void* arTrans);

struct FUN_00c8c1e0_cls
{
    virtual void v00()
    {}
    virtual void v01()
    {}
    virtual void v02()
    {}
    virtual void v03()
    {}
    virtual void v04()
    {}
    virtual void v05()
    {}
    virtual void v06()
    {}
    virtual void v07()
    {}
    virtual void v08()
    {}
    virtual void v09()
    {}
    virtual void v10()
    {}
    virtual void v11()
    {}
    virtual void v12()
    {}
    virtual void v13()
    {}
    virtual void v14()
    {}
    virtual void v15()
    {}
    virtual void v16()
    {}
    virtual void v17()
    {}
    virtual void v18()
    {}
    virtual void v19()
    {}
    virtual void v20()
    {}
    virtual void v21()
    {}
    virtual void v22()
    {}
    virtual void v23()
    {}
    virtual void v24()
    {}
    virtual void v25()
    {}
    virtual void v26()
    {}
    virtual void v27()
    {}
    virtual void v28()
    {}
    virtual void v29()
    {}
    virtual void v30()
    {}
    virtual void v31()
    {}
    virtual void v32()
    {}
    virtual void v33()
    {}
    virtual void v34()
    {}
    virtual void v35()
    {}
    virtual void v36()
    {}
    virtual void v37()
    {}
    virtual void v38()
    {}
    virtual void v39()
    {}
    virtual void v40()
    {}
    virtual void v41()
    {}
    virtual void v42()
    {}
    virtual void v43()
    {}
    virtual void v44()
    {}
    virtual FUN_00c8c1e0_rec* GetRec(FUN_00c8c1e0_arg*& a);
    void bhkShape_LoadBinary(FUN_00c8c1e0_arg* arStream);
    void bhkTransformShape_LoadBinary(FUN_00c8c1e0_arg* arStream);
};

// @fnv 0x00c8c1e0
// src: XBOX_PDB 0x00c8c1e0
// pdb: bhkTransformShape::LoadBinary | bhkTransformShape.obj | retail, upstream name already matches, high
// pdb params: arStream
// pdb locals: cinfo
void FUN_00c8c1e0_cls::bhkTransformShape_LoadBinary(FUN_00c8c1e0_arg* arStream)
{
    FUN_00c8c1e0_rec* r;
    FUN_00c8c1e0_arg* volatile* pa = &arStream;
    FUN_00c8c1e0_arg* a = *pa;
    a->ReadLinkID();
    bhkShape_LoadBinary(a);
    r = GetRec(arStream);
    r->m04 = 0;
    if (a->m1E5 != 1)
    {
        FUN_00c8c1e0_sub* s = &r->sub;
        volatile unsigned int* w = &s->m30;
        w[0] = _byteswap_ulong(w[0]);
        w[1] = _byteswap_ulong(w[1]);
        w[2] = _byteswap_ulong(w[2]);
        w[3] = _byteswap_ulong(w[3]);
        bhkStream_Endian(s);
    }
    if (a->m04 < 0x32)
    {
        r->sub.Flush();
    }
}

struct C8C260Block
{
    int unk00;
    int m_flags;
    int unk08;
    int unk0C;
    int m_kHeader[12];
    unsigned int m_iSlotIds[4];
};

void __cdecl bhkStream_Endian(int* arTrans);

inline void C8C260Swap32(unsigned int* p)
{
    *p = _byteswap_ulong(*p);
}

struct C8C260Renderer
{
    virtual void vfunc00();
    virtual void vfunc04();
    virtual void vfunc08();
    virtual void vfunc0C();
    virtual void vfunc10();
    virtual void vfunc14();
    virtual void vfunc18();
    virtual void vfunc1C();
    virtual void vfunc20();
    virtual void vfunc24();
    virtual void vfunc28();
    virtual void vfunc2C();
    virtual void SetTarget(void* target);

    int unk004;
    int unk008;
    int unk00C;
    int unk010;
    int unk014;
    int unk018;
    int unk01C;
    int unk020;
    int unk024;
    int unk028;
    int unk02C;
    int unk030;
    int unk034;
    int unk038;
    int unk03C;
    int unk040;
    int unk044;
    int unk048;
    int unk04C;
    int unk050;
    int unk054;
    int unk058;
    int unk05C;
    int unk060;
    int unk064;
    int unk068;
    int unk06C;
    int unk070;
    int unk074;
    int unk078;
    int unk07C;
    int unk080;
    int unk084;
    int unk088;
    int unk08C;
    int unk090;
    int unk094;
    int unk098;
    int unk09C;
    int unk0A0;
    int unk0A4;
    int unk0A8;
    int unk0AC;
    int unk0B0;
    int unk0B4;
    int unk0B8;
    int unk0BC;
    int unk0C0;
    int unk0C4;
    int unk0C8;
    int unk0CC;
    int unk0D0;
    int unk0D4;
    int unk0D8;
    int unk0DC;
    int unk0E0;
    int unk0E4;
    int unk0E8;
    int unk0EC;
    int unk0F0;
    int unk0F4;
    int unk0F8;
    int unk0FC;
    int unk100;
    int unk104;
    int unk108;
    int unk10C;
    int unk110;
    int unk114;
    int unk118;
    int unk11C;
    int unk120;
    int unk124;
    int unk128;
    int unk12C;
    int unk130;
    int unk134;
    int unk138;
    int unk13C;
    int unk140;
    int unk144;
    int unk148;
    int unk14C;
    int unk150;
    int unk154;
    int unk158;
    int unk15C;
    int unk160;
    int unk164;
    int unk168;
    int unk16C;
    int unk170;
    int unk174;
    int unk178;
    int unk17C;
    int unk180;
    int unk184;
    int unk188;
    int unk18C;
    int unk190;
    int unk194;
    int unk198;
    int unk19C;
    int unk1A0;
    int unk1A4;
    int unk1A8;
    int unk1AC;
    int unk1B0;
    int unk1B4;
    int unk1B8;
    int unk1BC;
    int unk1C0;
    int unk1C4;
    int unk1C8;
    int unk1CC;
    int unk1D0;
    int unk1D4;
    int unk1D8;
    int unk1DC;
    int unk1E0;
    unsigned char m_ucLittleEndian;
};

inline void C8C260Prepare(C8C260Block* block, C8C260Renderer* pkRenderer)
{
    block->m_flags = 0;
    if (pkRenderer->m_ucLittleEndian != 1)
    {
        int* header = block->m_kHeader;
        C8C260Swap32((unsigned int*)(header + 12));
        C8C260Swap32((unsigned int*)(header + 13));
        C8C260Swap32((unsigned int*)(header + 14));
        C8C260Swap32((unsigned int*)(header + 15));
        bhkStream_Endian(header);
    }
}

struct C8C260Inner
{
    int unk00;
    int unk04;
    void* m_target;
};

struct C8C260Link
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    C8C260Inner* m_inner;
};

struct C8C260Shader
{
    virtual void vfunc000();
    virtual void vfunc004();
    virtual void vfunc008();
    virtual void vfunc00C();
    virtual void vfunc010();
    virtual void vfunc014();
    virtual void vfunc018();
    virtual void vfunc01C();
    virtual void vfunc020();
    virtual void vfunc024();
    virtual void vfunc028();
    virtual void vfunc02C();
    virtual void vfunc030();
    virtual void vfunc034();
    virtual void vfunc038();
    virtual void vfunc03C();
    virtual void vfunc040();
    virtual void vfunc044();
    virtual void vfunc048();
    virtual void vfunc04C();
    virtual void vfunc050();
    virtual void vfunc054();
    virtual void vfunc058();
    virtual void vfunc05C();
    virtual void vfunc060();
    virtual void vfunc064();
    virtual void vfunc068();
    virtual void vfunc06C();
    virtual void vfunc070();
    virtual void vfunc074();
    virtual void vfunc078();
    virtual void vfunc07C();
    virtual void vfunc080();
    virtual void vfunc084();
    virtual void vfunc088();
    virtual void vfunc08C();
    virtual void vfunc090();
    virtual void vfunc094();
    virtual void vfunc098();
    virtual void vfunc09C();
    virtual void vfunc0A0();
    virtual void vfunc0A4();
    virtual void vfunc0A8();
    virtual void vfunc0AC();
    virtual void vfunc0B0();
    virtual C8C260Block* GetBlock(bool* pbCreated);

    int unk04;
    C8C260Link* m_link;

    void bhkShape_SaveBinary(C8C260Renderer* arStream);
    void bhkTransformShape_SaveBinary(C8C260Renderer* arStream);
};

inline void* C8C260GetTarget(C8C260Shader* p)
{
    return (p && p->m_link && p->m_link->m_inner) ? p->m_link->m_inner->m_target : 0;
}

// @fnv 0x00c8c260
// src: XBOX_PDB 0x00c8c260
// pdb: bhkTransformShape::SaveBinary | bhkTransformShape.obj | retail, upstream name already matches, high
// pdb params: arStream
// pdb locals: cinfo, ps
void C8C260Shader::bhkTransformShape_SaveBinary(C8C260Renderer* arStream)
{
    arStream->SetTarget(C8C260GetTarget(this));
    bool bCreated;
    C8C260Block* pkBlock = GetBlock(&bCreated);
    C8C260Prepare(pkBlock, arStream);
    bhkShape_SaveBinary(arStream);
    C8C260Prepare(pkBlock, arStream);
}

extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(long volatile*);

typedef void(__thiscall* ReleaseFn_t)(S_00c8c810_A* apObj);

// @fnv 0x00c8c770
// src: XBOX_PDB 0x00c8c770
// pdb: bhkTransformShape::RembhkShapeRef | bhkTransformShape.obj | retail, upstream name already matches, high
// pdb locals: tempMemContext, psc
void H_00c8c810::bhkTransformShape_RembhkShapeRef()
{
    AutoMemContext guard(0x10);
    if (this != 0)
    {
        S_00c8c810_C* pC = this->p;
        if (pC != 0)
        {
            S_00c8c810_B* pB = pC->p;
            if (pB != 0)
            {
                S_00c8c810_A* pA = pB->p;
                if (pA != 0)
                {
                    if (InterlockedDecrement(&pA->_ref) == 0)
                    {
                        void** vt = *(void***)pA;
                        ReleaseFn_t fn = (ReleaseFn_t)vt[1];
                        fn(pA);
                    }
                }
            }
        }
    }
}

namespace fnv_00c8c130 {
struct RenderArg
{
    unsigned int unknown0, unknown4, unknown8, unknownC;
    float alpha;
};
struct Holder;
struct HolderResult;
struct RenderResult;
struct RenderNode
{
    virtual void method0();
    virtual void method1();
    virtual void method2();
    virtual void method3();
    virtual void method4();
    virtual void method5();
    virtual void method6();
    virtual void method7();
    virtual void method8();
    virtual void method9();
    virtual void method10();
    virtual void method11();
    virtual void method12();
    virtual void method13();
    virtual void method14();
    virtual void method15();
    virtual void method16();
    virtual void method17();
    virtual HolderResult* Fetch(RenderArg*);
    virtual void method19();
    virtual void method20();
    virtual void method21();
    virtual void method22();
    virtual void method23();
    virtual void method24();
    virtual void method25();
    virtual void method26();
    virtual void method27();
    virtual void method28();
    virtual void method29();
    virtual void method30();
    virtual void method31();
    virtual void method32();
    virtual void method33();
    virtual void method34();
    virtual void method35();
    virtual void method36();
    virtual void method37();
    virtual void method38();
    virtual void method39();
    virtual void method40();
    virtual void method41();
    virtual void method42();
    virtual void method43();
    virtual void method44();
    virtual void method45();
    virtual void method46();
    virtual void method47();
    virtual void method48();
    virtual void method49();
    virtual void method50();
    virtual void method51();
    virtual bool NeedsRefresh(RenderArg*);
};
struct Holder
{
    unsigned int value00, value04;
    RenderNode* node08;
};
struct HolderResult
{
    unsigned int value00, value04;
    Holder* link08;
};
struct RenderResult
{
    unsigned int unknown00;
    Holder* holder04;
    unsigned int unused8;
    unsigned int unused12;
    unsigned int unused16;
    unsigned int unused20;
    unsigned int unused24;
    unsigned int unused28;
    unsigned int unused32;
    unsigned int unused36;
    unsigned int unused40;
    unsigned int unused44;
    unsigned int unused48;
    unsigned int unused52;
    unsigned int unused56;
    unsigned int unused60;
    volatile float colour40;
    float colour44;
    volatile float colour48;
    float colour4C;
};
struct RenderProcessor
{
    virtual void method0();
    virtual void method1();
    virtual void method2();
    virtual void method3();
    virtual void method4();
    virtual void method5();
    virtual void method6();
    virtual void method7();
    virtual void method8();
    virtual void method9();
    virtual void method10();
    virtual void method11();
    virtual void method12();
    virtual void method13();
    virtual void method14();
    virtual void method15();
    virtual void method16();
    virtual void method17();
    virtual void method18();
    virtual void method19();
    virtual void method20();
    virtual void method21();
    virtual void method22();
    virtual void method23();
    virtual void method24();
    virtual void method25();
    virtual void method26();
    virtual void method27();
    virtual void method28();
    virtual void method29();
    virtual void method30();
    virtual void method31();
    virtual void method32();
    virtual void method33();
    virtual void method34();
    virtual void method35();
    virtual void method36();
    virtual void method37();
    virtual void method38();
    virtual void method39();
    virtual void method40();
    virtual void method41();
    virtual void method42();
    virtual void method43();
    virtual void method44();
    virtual RenderResult* GetRendered(unsigned char*);
    void bhkShape_CopyMembers(void* apDest, RenderArg* arCloneData);
    void bhkTransformShape_CopyMembers(void* apDest, RenderArg* arCloneData);
};
// @fnv 0x00c8c130
// src: XBOX_PDB 0x00c8c130
// pdb: bhkTransformShape::CopyMembers | bhkTransformShape.obj | retail, upstream name already matches, high
// pdb params: apDest, arCloneData
// pdb locals: fscale, bclone, cinfo, ps, pnewS
void RenderProcessor::bhkTransformShape_CopyMembers(void* apDest, RenderArg* arCloneData)
{
    unsigned char ignored;
    RenderResult* result = GetRendered(&ignored);
    RenderNode* node = result->holder04 ? result->holder04->node08 : 0;
    float alpha = arCloneData->alpha;
    if (alpha != 1.0f)
    {
        result->colour40 = result->colour40 * alpha;
        result->colour44 *= alpha;
        result->colour48 *= alpha;
        result->colour4C *= alpha;
    }
    else
    {
        if (node == 0)
            goto complete;
        if (node->NeedsRefresh(arCloneData))
            goto complete;
    }
    {
        HolderResult* replacement = node->Fetch(arCloneData);
        result->holder04 = replacement ? replacement->link08 : 0;
    }
complete:
    bhkShape_CopyMembers(apDest, arCloneData);
}
}  // namespace fnv_00c8c130

namespace fnv_00c8c4d0 {

extern "C" void* __cdecl Object_DispatchCommandFour(unsigned int);
extern "C" void __cdecl bhkSerializable_CloneCritLock();
extern "C" void __cdecl bhkSerializable_CloneCritUnlock();
extern "C" char DAT_01030bf4[];
extern "C" char DAT_01066d44[];
extern "C" int DAT_012680f8;
extern "C" int DAT_012681b0;

struct SpawnedObject
{
    void* m_vtbl;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    void ctorBase();
    SpawnedObject()
    {
        ctorBase();
        m_vtbl = (void*)DAT_01030bf4;
        unk0C = 0;
        unk10 = 0;
        DAT_012680f8++;
        m_vtbl = (void*)DAT_01066d44;
        DAT_012681b0++;
    }
    void* operator new(unsigned int size) throw()
    {
        return Object_DispatchCommandFour(size);
    }
};

struct FUN_00c8c4d0_cls
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49(SpawnedObject* obj, int a1);
    SpawnedObject* bhkTransformShape_CreateClone(int arCloneData);
};

// @fnv 0x00c8c4d0
// src: XBOX_PDB 0x00c8c4d0
// pdb: bhkTransformShape::CreateClone | bhkTransformShape.obj | retail, upstream name already matches, high
// pdb params: arCloneData
// pdb locals: tempMemContext, pobj
SpawnedObject* FUN_00c8c4d0_cls::bhkTransformShape_CreateClone(int arCloneData)
{
    AutoMemContext guard(0x10);
    bhkSerializable_CloneCritLock();
    SpawnedObject* p = new SpawnedObject();
    this->v49(p, arCloneData);
    bhkSerializable_CloneCritUnlock();
    return p;
}
}  // namespace fnv_00c8c4d0

namespace fnv_00cb8270 {

struct S_00cb8270_MM
{
    void* Game_DoHeapAlloc(unsigned int);
};
extern S_00cb8270_MM DAT_011f6238;

struct S_00cb8270_Array
{
    int unk00;
    int unk04;
    int unk08;
    unsigned int unk0C;

    void* operator new(unsigned int sz)
    {
        return DAT_011f6238.Game_DoHeapAlloc(sz);
    }
    void operator delete(void*)
    {}

    S_00cb8270_Array() : unk00(0), unk04(0), unk08(0), unk0C(0x80000000)
    {}
};

struct S_00cb8270
{
    int unk00;
    int unk04;
    int unk08;
    S_00cb8270_Array* unk0C;

    void bhkMultiSphereShape_CopyCinfo(S_00cb8270_Array*);

    S_00cb8270_Array* bhkMultiSphereShape_CreateCinfo(bool& arCreated);
};

// @fnv 0x00cb8270
// src: XBOX_PDB 0x00cb8270
// pdb: bhkMultiSphereShape::CreateCinfo | bhkMultiSphereShape.obj | retail, upstream name already matches, high
// pdb params: arCreated
// pdb locals: tempMemContext
S_00cb8270_Array* S_00cb8270::bhkMultiSphereShape_CreateCinfo(bool& arCreated)
{
    AutoMemContext memContext(0x10);

    bool created = (unk0C == 0);
    arCreated = created;
    if (created)
    {
        S_00cb8270_Array* arr = new S_00cb8270_Array();
        unk0C = arr;
        if (unk08 != 0)
        {
            bhkMultiSphereShape_CopyCinfo(arr);
        }
    }
    return unk0C;
}
}  // namespace fnv_00cb8270

struct CollisionStreamLoader : NiCollisionObject
{
    void __thiscall bhkNiCollisionObject_LoadBinary(NiStream& arStream);
    void __thiscall FUN_00a80fd0(NiStream& kStream);
};

struct LegacyCollisionLoader : CollisionStreamLoader
{
    void __thiscall bhkPCollisionObject_LoadBinary(NiStream& arStream);
};

// @fnv 0x00c87f60
// src: XBOX_PDB 0x00c87f60
// pdb: bhkPCollisionObject::LoadBinary | bhkPCollisionObject.obj | debug, upstream name already matches, high
// pdb params: arStream
void __thiscall LegacyCollisionLoader::bhkPCollisionObject_LoadBinary(NiStream& arStream)
{
    if (arStream.m_BSStreamHeader.uiVersion >= 0x15)
    {
        bhkNiCollisionObject_LoadBinary(arStream);
    }
    else
    {
        FUN_00a80fd0(arStream);
    }
}
