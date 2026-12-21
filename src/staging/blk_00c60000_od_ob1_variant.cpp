#include "../../include/NiMathTolerance.h"
#include "../../include/NiPointer.h"
#include "../../include/NiTListItem.h"
#include "../../include/NiTArray.h"

// src/staging/blk_00c60000_od_ob1_variant.cpp - flag-variant unit created 2026-10-24 by flag_proofs.py: contributor code for these functions matched byte for
// byte only under /MT /Od /Oy- /GS /EHsc /Gy /Ob1 (unit src/staging/blk_00c60000_od.cpp lists /MT /Od /Oy- /GS /EHsc /Gy). Declarations copied from that unit's skeleton; move the functions
// to their real unit once identified.

// src/staging/blk_00c60000_od.cpp - STAGING unit created 2026-10-16 by stage_units.py for functions with no attributed unit
// (128 KB address window, od code style). Not a real source path: move functions to their real units once identified.
#include <stddef.h>
#include <string.h>
#pragma intrinsic(memcpy)
#include "../../include/BSDecalPlacementVectorExtraData.h"
#include "../../include/BSFaceGenMorphData.h"
#include "../../include/BSPSysSimpleColorModifier.h"
#include "../../include/Mat3.h"
#include "../../include/MemoryManager.h"
#include "../../include/NiAVObject.h"
#include "../../include/NiAllocator.h"
#include "../../include/NiBinaryExtraData.h"
#include "../../include/NiColorA.h"
#include "../../include/NiExtraData.h"
#include "../../include/NiFixedString.h"
#include "../../include/NiObject.h"
#include "../../include/NiPSysCylinderEmitter.h"
#include "../../include/NiPSysModifier.h"
#include "../../include/NiPSysPositionModifier.h"
#include "../../include/NiPSysVolumeEmitter.h"
#include "../../include/NiPoint3.h"
#include "../../include/NiRTTI.h"
#include "../../include/NiStream.h"
#include "../../include/StrMem.h"
// LocalVec3: unit-local copy of the former shared stand-in Vec3. Same layout as NiPoint3; with NiPoint3 (its in-class inline bodies, no stand-in constructor/operators), 0x00c63c30 does not match.
#include "../../include/NiPoint3.h"
class Allocator;
class Elem16;
struct Mat;
struct Matrix4;
class NiPoint3;

struct LocalVec3
{
public:
    union
    {
        float x;
        unsigned int xb;
    };
    union
    {
        float y;
        unsigned int yb;
    };
    union
    {
        float z;
        unsigned int zb;
    };

    LocalVec3();
    // Keep the implicit copy constructor trivial for by-value calls.
    LocalVec3(float x, float y = 0.0f, float z = 0.0f);
    LocalVec3(const float* data);

    __forceinline LocalVec3& operator=(const LocalVec3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    LocalVec3 operator+(const LocalVec3& other) const;
    LocalVec3 operator-(const LocalVec3& other) const;
    NiPoint3 operator-(const NiPoint3& other) const;
    LocalVec3 operator-() const;
    LocalVec3 operator*(float scale) const;
    LocalVec3 operator*(double scale) const;
    LocalVec3& operator+=(const LocalVec3& other);
    LocalVec3& operator*=(float scale);
    LocalVec3& operator/=(float scale);
    bool operator==(const LocalVec3& other) const;
    bool operator!=(const LocalVec3& other) const;
    float& operator[](int index);
    float& operator[](unsigned int index);

    LocalVec3* Self();
    void Set(float x, float y, float z);
    void AssignOutput(const LocalVec3& other);
    LocalVec3 Neg() const;
    LocalVec3 Add(const LocalVec3& other) const;
    LocalVec3 Added(const LocalVec3& other) const;
    LocalVec3& AddTo(const LocalVec3& other);
    LocalVec3 AddVector(const LocalVec3& other);
    LocalVec3 AddVector(const LocalVec3& other) const;
    void Subtract(const LocalVec3& other);
    LocalVec3 Scale(float scale) const;
    LocalVec3 ApplyScaled(float scale);
    LocalVec3 ApplyScaled(float scale) const;
    LocalVec3 ScaleSwizzled(float scale);
    LocalVec3 ScaleSwizzled(float scale) const;
    void ScaleByInverse(float scale);
    void Normalize();
    void Unitize();
    LocalVec3 Cross(const LocalVec3& other) const;
    float Dot(const LocalVec3& other) const;
    float DotProduct(const LocalVec3& other);
    float DotProduct(const LocalVec3& other) const;
    float DotProduct(const LocalVec3* other) const;
    float Length() const;
    float LengthSquared() const;
    float GetSquaredXYLength();
    float GetSquaredXYLength() const;
    Elem16& expand(Allocator& allocator);

    void SetComponents(float x, float y, float z);
    bool FUN_00439090(const LocalVec3* other);
    bool HasEqualComponents(const LocalVec3* other);
    bool HasEqualComponents(const LocalVec3* other) const;
    bool HasEqualComponents(const char* other);
    void ScaleComponents(float scale);
    LocalVec3 FUN_00439e90(const LocalVec3& other);
    LocalVec3 FUN_00439e90(const LocalVec3& other) const;
    void SubtractIntoVector();
    LocalVec3 SubtractIntoVector(const LocalVec3& other);
    LocalVec3 SubtractIntoVector(const LocalVec3& other) const;
    LocalVec3 SubtractIntoVector(LocalVec3* other);
    LocalVec3 SubtractIntoVector(const LocalVec3* other);
    void SubtractIntoVector(LocalVec3* output, const LocalVec3* other);
    LocalVec3* SubtractIntoVector(void* output, void* other);
    void FUN_0043d410(float x, int y, int z);
    void FUN_0043d410(float x, unsigned int y, unsigned int z);
    float FUN_00457910();
    float FUN_00457990();
    float FUN_00457990() const;
    void Unitize_004a0c10();
    float FUN_004a7290();
    float FUN_004a7290() const;
    LocalVec3 FUN_004b3800(const LocalVec3& pt) const;
    LocalVec3 ProcessAndReturnValue_0053d280(float divisor);
    float NiPoint3_XYLength();
    float NiPoint3_XYLength() const;
    void ComputeValue_0063c8a0(const LocalVec3* other);
    void ComputeValue_0063c8a0(void* other);
    void FUN_006815c0();
    float CVec3_Distance(LocalVec3* cVec);
    float CVec3_Distance(const LocalVec3& cVec) const;
    LocalVec3 TransformPointByMatrix4(const Mat& cTransform);
    LocalVec3 TransformPointByMatrix4(const Matrix4* cTransform);
    void Normalize_00b12790();
    LocalVec3 Diff_00b13040(void* other);
    LocalVec3 Diff_00b13040(const LocalVec3& other) const;
    float FUN_00b2a180(void* other);
    LocalVec3& AddComponents(void* other);
    void ProcessEntries_00ddc870();
    void FUN_00e0f6e0();
};

extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(volatile long* value);
extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(volatile long* value);

template <class T> inline NiPointer<T>::NiPointer()
{
    m_pObject = 0;
}
template <class T> inline NiPointer<T>::NiPointer(T* pkNew)
{
    m_pObject = pkNew;
    if (m_pObject != 0)
        m_pObject->IncRefCount();
}
template <class T> inline NiPointer<T>::NiPointer(const NiPointer<T>& kSrc)
{
    m_pObject = kSrc.m_pObject;
    if (m_pObject != 0)
        m_pObject->IncRefCount();
}
template <class T> inline NiPointer<T>::~NiPointer()
{
    if (m_pObject != 0)
        m_pObject->DecRefCount();
}
template <class T> inline NiPointer<T>::operator T*() const
{
    return m_pObject;
}
template <class T> inline T* NiPointer<T>::operator->() const
{
    return m_pObject;
}
template <class T> inline NiPointer<T>& NiPointer<T>::operator=(T* pkNew)
{
    if (m_pObject != pkNew)
    {
        if (m_pObject != 0)
            m_pObject->DecRefCount();
        m_pObject = pkNew;
        if (m_pObject != 0)
            m_pObject->IncRefCount();
    }
    return *this;
}
template <class T> inline NiPointer<T>& NiPointer<T>::operator=(const NiPointer<T>& kSrc)
{
    if (m_pObject != kSrc.m_pObject)
    {
        if (m_pObject != 0)
            m_pObject->DecRefCount();
        m_pObject = kSrc.m_pObject;
        if (m_pObject != 0)
            m_pObject->IncRefCount();
    }
    return *this;
}
template <class T> inline bool operator==(const NiPointer<T>& lhs, const NiPointer<T>& rhs)
{
    return lhs.m_pObject == rhs.m_pObject;
}
template <class T> inline bool operator!=(const NiPointer<T>& lhs, const NiPointer<T>& rhs)
{
    return lhs.m_pObject != rhs.m_pObject;
}
extern "C" void* BSPSysStripUpdateModifier_ms_RTTI; // src: XBOX_RETAIL_PDB 0x01204388 (old: g_01204388)
struct FUN_00c600f0_Class
{
    void* __thiscall BSPSysStripUpdateModifier_GetRTTI();
};
extern "C" void* g_01204390;
struct FUN_00c60d40_Class
{
    void* __thiscall BSPSysSimpleColorModifier_GetRTTI();
};
struct FUN_00c61420_Class
{
    void* __thiscall BSWArray_CreateClone(void* p);
};
struct FUN_00a99870_Class
{
    void __thiscall CopyMembers_00a99870(int, int);
};
// src: XBOX_PDB 0x00a99870
void __thiscall FUN_00a99870_Class::CopyMembers_00a99870(int, int)
{}
struct FUN_00c61430_Class
{
    void __thiscall ForwardCall_00c61430(int, int);
};
struct FUN_00c61450_Class
{
    void FUN_00a99a90(int);
    void BSWArray_LoadBinary(int arStream);
};
struct FUN_00a9af00_class
{
    void NiBinaryExtraData_LinkObject(int a);
};
struct FUN_00c61470_class : FUN_00a9af00_class
{
    void CallBaseWithArg(int a);
};
struct FUN_00c61490_Class
{
    bool RegisterStreamables_00a89ae0(const void* arg);
    bool IsNot(const void* arg);
};
struct FUN_00c614c0_Class
{
    void __thiscall SaveBinary_00a89210(void*);
    void __thiscall BSWArray_SaveBinary(void* arStream);
};
struct FUN_00c614e0_Class
{
    char IsEqual_00a998e0(int arg);
    char BSWArray_IsEqual(int apObject);
};
extern NiFixedString* DAT_012043a0;
extern "C" void* g_012043a4;
struct FUN_00c61810_class
{
    void* BSWArray_GetRTTI();
};
struct FUN_00c61820_class
{
    void* PArrayPoint_Copy(int);
};
struct FUN_00c61f60_class
{
    void __thiscall NiPSysAirFieldModifier_RegisterStreamables(int);
    void __thiscall BSPSysArrayEmitter_RegisterStreamables(int);
};
struct FUN_00c61f80_cls
{
    void FUN_00c31b60(void* kStream);
    void BSPSysArrayEmitter_SaveBinary(void* arStream);
};
struct FUN_00c627e0_Class
{
    void __thiscall BSPSysArrayEmitter_SetupArray();
    void __thiscall BSPSysArrayEmitter_SetEmitterObj(void* apEmitter);
};
extern "C" void* g_012043b8;
struct FUN_00c632e0_Class
{
    void* __thiscall PArrayPoint_GetRTTI();
};
struct FUN_00c31670_class
{
    void __thiscall FUN_00c31670(int a);
};
struct FUN_00c63950_class
{
    void __thiscall ForwardToOther(int a);
};
struct GlobalObject_00a7b610;
extern GlobalObject_00a7b610 BSParentVelocityModifier_ms_RTTI; // src: XBOX_RETAIL_PDB 0x012043c8 (old: g_012043c8)
void __cdecl BSDecalPlacementVectorExtraData_FindDecalPlacementVectorGroupRecurse(int, int);
void __cdecl CallWithSameArgumentTwice(int a);
struct FUN_00c644d0_Class
{
    unsigned char Equals(const char*);
    unsigned char BSDecalPlacementVectorExtraData_IsEqual(const char*);
};
extern "C" void* g_012043d4;
struct FUN_00c64600_Class
{
    void* __thiscall GetGlobalPointer();
};
struct FUN_00c64b70 : NiObject
{
    bool RegisterStreamables(NiStream& stream);
};
struct FUN_00c64fc0_class
{
    int __thiscall GetThisAddress(int);
};
struct C00c541e0
{
    bool FUN_00a7b3d0(int);
    bool BSAttachPoints_IsEqual(int apObject);
};
extern "C" void* DAT_012043f0;
struct FUN_00c657e0_class
{
    void* GetGlobalDataPtr();
};
extern "C" void NiFreeAlias(void*);
extern int DAT_010c377c;
extern "C" void NiFreeAlias(void*);
extern int DAT_010c3a08;
struct FUN_00c65680_Class
{
    void* m_iWordAt00;
    void* m_iWordAt04;
    void __thiscall FUN_00c65680();
};
struct FUN_00c600c0_class
{
    void* __thiscall UpdateState_00c5fd50();
    void* __thiscall FUN_00c600c0(unsigned int flags);
    static void __cdecl operator delete(void* p, unsigned int size);
};
struct FUN_00c613a0_Class
{
    void __thiscall FUN_00c613a0();
    void* __thiscall FUN_00c617e0(unsigned int flags);
    void operator delete(void* p, unsigned int size);
};
extern "C" void NiFree(void*);
extern MemoryManager g_memoryManager;
struct FUN_00c63210_Class
{
    void* m_iWordAt00;
    void* m_iWordAt04;
    void* __thiscall FUN_00c63210(int flag);
};
struct FUN_00c632f0_class
{
    void* __thiscall FUN_00c632f0(unsigned int flags);
};
void __cdecl operator delete(void*, int);
struct CloningProcess;
struct FUN_00c63840_Class : NiPSysModifier
{
    void __thiscall CopyModifierWithValue(NiPSysModifier* dst, CloningProcess* proc);
};
struct SStream;
struct SObj;
void __cdecl CallAnimCallback(SStream*, SObj*);
struct FUN_00c63970_class : NiPSysModifier
{
    void __thiscall BSParentVelocityModifier_SaveBinary(void* arStream);
};
void __cdecl FUN_00c63b40(void* p);
void __cdecl operator delete(void* p, unsigned int size);
struct FUN_00c64930_Class
{
    void BSReference_LinkObject(int a);
};
struct FUN_00c64940_Class
{
    bool BSReference_RegisterStreamables(int a);
};
struct FUN_00c64c30_Class
{
    bool __thiscall BSNodeReferences_IsEqual(int a);
};
extern int DAT_010c3384;
struct FUN_00c60240 : NiPSysPositionModifier
{
    int m_vt;
    float m_f[4];
    float m_v[4];
    float m_w[4];
    FUN_00c60240();
};
int _sprintf_s(char*, unsigned int, const char*, ...);
size_t _strlen(const char*);
struct FUN_00c62090_Class
{
    char* __thiscall BSPSysArrayEmitter_GetViewerString(const char* apPrefix, int aeType);
};
extern GlobalObject_00a7b610 g_012043b0;
struct FUN_00c63320_Class
{
    GlobalObject_00a7b610* __thiscall BSPSysArrayEmitter_GetRTTI();
};
struct FUN_00c65210_class
{
    void* m_iWordAt00;
    void* m_iWordAt04;
    void* m_8;
    void* m_iThirdValue;
    void* m_10;
    void* m_14;
    unsigned short m_18;
    void __thiscall BSAttachPoints_SaveBinary(NiStream& arStream);
};
void __cdecl NiStreamSaveBinary_unsigned_int(NiStream& kStream, const unsigned int& value);
extern "C" void* __cdecl NiMalloc(unsigned int size);
struct FUN_00c65760_Class
{
    int* m_pVtbl;
    void* m_pData;
    unsigned short m_iArrayLength;
    unsigned short m_iFlags;
    unsigned short m_iPad;
    unsigned short m_iType;
    void* __thiscall InitArray(unsigned short count, unsigned short type);
};
struct FUN_00c61b10
{
    char m_iWordAt00[0x6c];
    FUN_00c61b10();
    ~FUN_00c61b10();
    static void* operator new(unsigned int size);
};
FUN_00c61b10* BSPSysArrayEmitter_CreateObject();
extern "C" void* __cdecl NiMalloc(unsigned int);
struct FUN_00c63260_class
{
    int* m_ppVirtualMethodTable;
    void* m_data;
    unsigned short m_uiX;
    unsigned short m_iElementCount;
    unsigned short m_uiItemCount;
    unsigned short m_uiY;
    FUN_00c63260_class(unsigned short x, unsigned short y);
};
extern int _DAT_011f4270;
extern int _DAT_011f4274;
extern int DAT_010c37fc;
struct FUN_00c63330 : NiPSysPositionModifier
{
    FUN_00c63330();
};
int strcpy_s(char* dst, unsigned int size, const char* src);
size_t strlen(const char*);
struct FUN_00c64780_Class
{
    void* m_iWordAt00;
    void* m_iWordAt04;
    void* m_8;
    void BSReference_SetName(const char* apName);
};
struct FUN_00c65710_Class
{
    void* m_iWordAt00;
    void* m_iWordAt04;
    void* __thiscall FUN_00c65710(unsigned int flags);
};
struct FUN_00c60000_Class
{
    bool __thiscall IsEqualWithFloat(void* pkObject);
};
struct FUN_00c60700_Data
{
    unsigned char padding[0x18];
    NiColorA group00;
    NiColorA group10;
    NiColorA group20;
    float value30;
    float value34;
    float value38;
    float value3c;
    float value40;
    float value44;
};
struct FUN_00c60700_Class : NiPSysModifier
{
    void BSPSysSimpleColorModifier_CopyMembers(NiPSysModifier* pkDest, CloningProcess& kCloning);
};
template <class T> void __cdecl ReadBinaryValue(NiStream& stream, T& value);
struct FUN_00c60850_Class : public NiPSysModifier
{
    void BSPSysSimpleColorModifier_LoadBinary(NiStream& kStream);
};
struct FUN_00c60a10_Class
{
    unsigned char m_00[0x48];
    float m_48;
    float m_4c;
    float m_50;
    float m_54;
    float m_58;
    float m_5c;

    bool __thiscall BSPSysSimpleColorModifier_IsEqual(NiObject*);
};
void __cdecl FUN_00c31750(void);
void __cdecl operator delete(void* p, unsigned int size);
struct FUN_00c60d10_Class
{
    void FUN_00c31750();
    void* __thiscall FUN_00c60d10(unsigned int flags);
};
struct A51BF0Base
{
    static void* __cdecl operator new(unsigned int size);
};
struct FUN_00c612b0_Class : NiAVObject, A51BF0Base
{
    unsigned char m_data[19];

    FUN_00c612b0_Class();
};
extern NiFixedString DAT_011f49e0;
NiAVObject* __cdecl BSWArray_CreateObject();
struct FUN_00a7b330_shell
{
    void CopyMembers_00a7b330(void* a, void* b);
};
struct FUN_00c61830_class
{
    void ForwardCall_00c61830(void* a, void* b);
};
struct FUN_00c62390_class
{
    void BSPSysArrayEmitter_GetAPoint(void*, void*);
};
struct FUN_00c61ba0_class : FUN_00c62390_class
{
    void ForwardToBase(void* a, void* b, void* c);
};
template <class T> void ReadBinaryValue(NiStream&, T&);
struct FUN_00c63900_class : NiPSysModifier
{
    void LoadModifierData(NiStream& arStream);
};
void __cdecl operator delete(void* p, unsigned int size);
struct FUN_00c31750_Class
{
    void __thiscall FUN_00c31750();
};
struct FUN_00c64500_Class : FUN_00c61490_Class
{
    bool BSDecalPlacementVectorExtraData_RegisterStreamables(const void* arStream);
};
struct A46BB0Object
{
    bool IsEqual(A46BB0Object*);
};
int __cdecl __stricmp(const char*, const char*);
struct FUN_00c64980_Class : A46BB0Object
{
    bool BSReference_IsEqual(A46BB0Object* apObject);
};
struct FUN_0043ba10_shell
{
    FUN_0043ba10_shell* AssignInternedString(unsigned int);
};
struct FUN_00c64dc0_Class
{
    char m_iWordAt00;
    char m_cByteAtOffset1;
    char m_cByteAtOffset2;
    char m_cByteAtOffset3;
    FUN_0043ba10_shell m_iWordAt04;
    int m_8;
    int m_iThirdValue;
    int m_10;
    FUN_0043ba10_shell* BSAttachPointPair_SetChild(unsigned int arChild);
};
void __cdecl operator delete(void* p, unsigned int size);
struct FUN_00c64e70_Class
{
    void __thiscall FUN_00c64e70();
    void* __thiscall FUN_00c65650(unsigned int flags);
};
void* __cdecl Object_DispatchCommandFour(unsigned int size);
struct SpawnedObject_b9118
{
    char m00[0x60];
    SpawnedObject_b9118();
    static void* operator new(unsigned int size)
    {
        return Object_DispatchCommandFour(size);
    }
};
SpawnedObject_b9118* BSPSysSimpleColorModifier_CreateObject();
class C61330Base
{
  public:
    C61330Base(int iA, int iB);
    virtual ~C61330Base();

    int unk04;
};
class FUN_00c61330 : public C61330Base
{
  public:
    void Initialize();

    FUN_00c61330(int iA, int iB);
    virtual ~FUN_00c61330();
};
struct FUN_00c61c50_sub
{
    void SetSize(unsigned int n);
    void NiTArray_NiPointer_NiAVObject_NiTMallocInterface_NiPointer_NiAVObject_SetAt(unsigned int n, unsigned int* p);
};
struct FUN_00c61c50_cls
{
    unsigned int pad0[0x18];
    unsigned int* m_60;
    unsigned short pad1[1];
    unsigned short m_66;
    void NiPSysVolumeEmitter_CopyMembers(unsigned int pkDest, unsigned int kCloning);
    void BSPSysArrayEmitter_CopyMembers(unsigned int apDest, unsigned int arCloneData);
};
struct FUN_00c62140_Elem;
struct FUN_00c62140_Item;
struct FUN_00c62140_Val
{
    float m_00;
    unsigned char m_04;
    unsigned char m_05;
    unsigned char m_06;
    unsigned char m_07;
    unsigned char m_08;
};
struct FUN_00c62140_Item
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    void NiAVObject_Update(FUN_00c62140_Val* pVal);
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
    FUN_00c62140_Elem** m_a0;
    unsigned short unkA4;
    unsigned short m_a6;
};
struct FUN_00c62140_Obj
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual FUN_00c62140_Item* v03();
};
struct FUN_00c62140_Pad
{
    int m_00;
    int m_04;
    int m_08;
    int m_0c;
};
struct FUN_00c62140_Pad5
{
    int m_00;
    int m_04;
    int m_08;
    int m_0c;
    int m_10;
};
struct FUN_00c62140_Sub
{
    void NiTArray_NiPointer_NiAVObject_NiTMallocInterface_NiPointer_NiAVObject_RemoveAll();
};
struct FUN_00c62140_cls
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
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
    int unk50;
    FUN_00c62140_Obj* m_54;
    int unk58;
    FUN_00c62140_Sub m_5c;

    void BSPSysArrayEmitter_SetupArray();
    void BSPSysArrayEmitter_SetObjectPointers(FUN_00c62140_Elem* pObject);
};
struct S_00c62cc0_Class
{
    void* unk0;
    void* unk4;
    unsigned short m_8;
    unsigned short m_kPointA;
    unsigned short unk_c;
    unsigned short m_usTrailingValue;

    void SetSize(unsigned int arg);
    void NiTArray_NiPointer_NiAVObject_NiTMallocInterface_NiPointer_NiAVObject_SetAt(unsigned int arg1, unsigned int arg2);
    unsigned int FUN_00c62cc0(unsigned int arg);
};
struct S_00c62cc0_Locals
{
    unsigned int value;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
};
// FUN_00c634b0: thiscall (this in ecx), 2 stack params (a1 pointer, unsigned short index).
class XSub30
{
  public:
    unsigned int unk00;
    unsigned int Call0045bb20(NiPoint3* out);
};
class XItem12
{
  public:
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    void Call004578c0(unsigned int r, float f);
};
class XItem28
{
  public:
    unsigned int unk00, unk04, unk08, unk0c, unk10, unk14, unk18;
    void Call0063c8a0(XSub30* arg);
};
class XObj70
{
  public:
    unsigned int unk00, unk04, unk08, unk0c, unk10, unk14, unk18, unk1c;
    XItem12* m_20;
    unsigned int unk24, unk28, unk2c, unk30, unk34, unk38, unk3c, unk40, unk44, unk48, unk4c, unk50, unk54, unk58,
        unk5c, unk60, unk64, unk68, unk6c;
    XItem28* m_70;
};
class FUN_00c634b0_cls
{
  public:
    unsigned int m_00, m_04, m_08, m_0c, m_10, m_14;
    float m_18;
    unsigned int m_1c;
    unsigned int m_20, m_24, m_28, m_2c;
    XSub30 m_30;
    void BSParentVelocityModifier_Initialize(XObj70* a1, unsigned short idx);
};
struct FUN_00c63780_c
{
    int pad[9];
    NiPoint3 v;
    void ResetVector();
};
void* __cdecl Object_DispatchCommandFour(unsigned int size);
struct PositionModifierObject_b9439
{
    char m00[0x3c];
    PositionModifierObject_b9439();
    static void* operator new(unsigned int size)
    {
        return Object_DispatchCommandFour(size);
    }
};
PositionModifierObject_b9439* CreatePositionModifierObject();
struct Pad32
{
    unsigned int a0, a1, a2, a3, a4, a5, a6, a7;
};
struct ArgObj
{
    void FUN_0096a610(void* p);
};
struct FUN_00c63a00_cls
{
    void FUN_00c319e0(void* a);
    void BSParentVelocityModifier_GetViewerStrings(ArgObj* apStrings);
};
unsigned int __cdecl NiViewerStrings_NiGetViewerString_Title(unsigned int v);
unsigned int __cdecl NiGetViewerString_00a7d550(const char* name, float f);
struct S_00c643d0_Foo
{
    void* unk00;
    void* unk04;
    void* unk08;
    void* unk0c;
    unsigned short m_uiItemCount;
    void* m_entries[16];

    void __thiscall FUN_00a9a4e0(int arg);
    void __thiscall BSDecalPlacementVectorExtraData_SaveBinary(int arStream);
};
extern "C" void __cdecl NiStreamSaveBinary_unsigned_short(int arg, void* object);
extern "C" void __cdecl NiPoint3_SaveBinary(int stream, void* pkValues, int uiNumValues);
class FUN_00c64b90_target;
class FUN_00c64b90_item
{
  public:
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    unsigned int m_18;
};
class FUN_00c64b90_target
{
  public:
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
    virtual void v30(unsigned int value);
};
class FUN_00c64b90_cls
{
  public:
    int unk00;
    int unk04;
    int unk08;
    FUN_00c64b90_item** m_0c;
    int unk10;
    unsigned short m_14;
    void BSNodeReferences_SaveBinary(FUN_00c64b90_target* arStream);
    void nullsub_3(FUN_00c64b90_target* a1);
};
void __cdecl NiStreamSaveBinary_unsigned_int(FUN_00c64b90_target* kStream, unsigned int* value);
struct FUN_00c64da0_cls
{
    int unk00;
    void Callee0043ba10(int a);
    void BSAttachPointPair_SetParent(int arParent);
};
struct DispatchStub_c64
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    void** m10;
    int unk14;
    unsigned short m18;
    void DispatchToItems(int a8, int cc);
};
struct ItemCallee_c64
{
    void BSAttachPoints_AddPair(int arParent, int arChild);
};
struct FUN_00c65180_VTable
{
    virtual void FUN_00c65180_v0();
    virtual void FUN_00c65180_v1();
    virtual void FUN_00c65180_v2();
    virtual void FUN_00c65180_v3();
    virtual void FUN_00c65180_v4();
    virtual void FUN_00c65180_v5();
    virtual void FUN_00c65180_v6();
    virtual void FUN_00c65180_v7();
    virtual void FUN_00c65180_v8(void* p);
};
struct FUN_00c65180_Class
{
    unsigned char __thiscall FUN_00a7b290(FUN_00c65180_VTable* p);

    void* m_iWordAt00;
    void* m_iWordAt04;
    void* m_8;
    void* m_iThirdValue;
    void** m_10;
    int m_14;
    unsigned short m_18;

    unsigned char __thiscall VisitEntries(FUN_00c65180_VTable* p);
};

extern char* DAT_0109b220;
extern int DAT_010c3384;
// These inline bodies belong to this unit's original /Ob1 implementation.
inline NiFixedString::operator const char*() const
{
    return m_kHandle;
}

// NiPSysModifier.h lacks the (NiFixedString const&, unsigned int) constructor.
struct Base316
{
    virtual void vf0();
    int unk04, unk08, unk0c, unk10, unk14;
    Base316(const NiFixedString&, unsigned int);
};
struct FUN_00c60100 : Base316
{
    NiColorA first, second, third;
    float f48, f4c, f50, f54, f58, f5c;
    FUN_00c60100(const char*, const NiColorA&, const NiColorA&, const NiColorA&, float, float, float, float, float,
                 float);
};
// @fnv 0x00c60100
FUN_00c60100::FUN_00c60100(const char* name, const NiColorA& c1, const NiColorA& c2, const NiColorA& c3, float a,
                           float b, float c, float d, float e, float f)
    : Base316(NiFixedString(name), 3000), first(c1), second(c2), third(c3), f48(a), f4c(b), f50(c), f54(d), f58(e),
      f5c(f)
{}

struct EmitBaseB10
{
    virtual ~EmitBaseB10();
    unsigned int unk04, unk08, unk0c, unk10, unk14, unk18, unk1c, unk20;
    unsigned int unk24, unk28, unk2c, unk30, unk34, unk38, unk3c, unk40;
    unsigned int unk44, unk48, unk4c, unk50, unk54;
    EmitBaseB10();
};
struct PrimArrayBaseB10
{
    virtual ~PrimArrayBaseB10();
    void* m_data;
    unsigned short m_pRayCursor, m_iElementCount, m_uiItemCount, m_growBy;
    PrimArrayBaseB10(unsigned short initial, unsigned short grow)
    {
        m_pRayCursor = initial;
        m_growBy = grow;
        m_iElementCount = 0;
        m_uiItemCount = 0;
        if (m_pRayCursor > 0)
        {
            unsigned int uiBytes = m_pRayCursor * 4;
            m_data = NiMalloc(uiBytes);
        }
        else
            m_data = 0;
    }
};
template <class T> struct PrimArrayB10 : PrimArrayBaseB10
{
    PrimArrayB10(unsigned short capacity = 0, unsigned short grow = 1) : PrimArrayBaseB10(capacity, grow)
    {}
};
namespace emitB10 {
struct FUN_00c61b10 : EmitBaseB10
{
    unsigned int unk58;
    PrimArrayB10<void*> m_kThirdFollowingStreamField;
    virtual ~FUN_00c61b10();
    FUN_00c61b10();
};
// @fnv 0x00c61b10
// pdb: NiTPrimitiveArray<NiPointer<NiAVObject> >::NiTPrimitiveArray<NiPointer<NiAVObject> > | BSPSysArrayEmitter.obj | retail, call graph (shared callers), low
// pdb note: debug build links it to BSPSysArrayEmitter::BSPSysArrayEmitter
// pdb params: uiMaxSize, uiGrowBy
FUN_00c61b10::FUN_00c61b10() : unk58(2), m_kThirdFollowingStreamField(0, 1)
{}
}

extern char* g_pcEmptyString;

// The named position-modifier constructor and its state are absent from the shared headers.
class NiPSysPositionModifierBase
{
  public:
    NiPSysPositionModifierBase(const NiFixedString& kName, unsigned int uiOrder);
    virtual void v00();
    unsigned int m_04;
    char* m_pcName;
    unsigned int m_uiUpdateOrder;
    unsigned int m_uiValue1;
    unsigned char m_14;
    unsigned char m_15;
    unsigned char m_16;
    unsigned char m_17;
};
class FUN_00c633b0 : public NiPSysPositionModifierBase
{
  public:
    FUN_00c633b0(const char* pcName);
    float m_f18;
    int m_1c;
    float m_f20;
    NiPoint3 m_kPoint24;
    NiPoint3 m_kPoint30;
};
// @fnv 0x00c633b0
// pdb: BSParentVelocityModifier::BSParentVelocityModifier | BSParentVelocityModifier.obj | debug, object-file gap fill, medium
// pdb params: pcName
FUN_00c633b0::FUN_00c633b0(const char* pcName) : NiPSysPositionModifierBase(NiFixedString(pcName), 0xbb8)
{
    m_kPoint24 = NiPoint3::ZERO;
    m_kPoint30 = NiPoint3::ZERO;
    m_f20 = 0.0f;
    m_f18 = 0.0f;
}

inline const char* NiRTTI::GetName() const
{
    return m_pcName;
}
extern const NiRTTI DAT_011f4428;

char* __cdecl NiViewerStrings_NiGetViewerString_Title(const char* pcText);
void* NiMalloc645(unsigned int uiSize);
void NiFree645(void* p);

template <class T> struct PrimArray645
{
    void* m_vtbl;
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;

    static T* Allocate(unsigned int auiCount)
    {
        return (T*)NiMalloc645(sizeof(T) * auiCount);
    }
    void SetSize(unsigned int uiMaxSize)
    {
        if (uiMaxSize == m_usMaxSize)
            return;
        unsigned int i;
        if (uiMaxSize < m_usSize)
        {
            for (i = uiMaxSize; i < m_usSize; i++)
            {
                if (m_pBase[i] != T(0))
                {
                    m_pBase[i] = T(0);
                    m_usESize--;
                }
            }
            m_usSize = (unsigned short)uiMaxSize;
        }
        T* pSaveBase = m_pBase;
        m_usMaxSize = (unsigned short)uiMaxSize;
        if (uiMaxSize > 0)
        {
            m_pBase = Allocate(m_usMaxSize);
            for (i = 0; i < m_usSize; i++)
                m_pBase[i] = pSaveBase[i];
            for (i = m_usSize; i < m_usMaxSize; i++)
                m_pBase[i] = T(0);
        }
        else
        {
            m_pBase = 0;
        }
        NiFree645(pSaveBase);
    }
    void SetAt(unsigned int uiIndex, const T& element)
    {
        if (uiIndex >= m_usSize)
        {
            m_usSize = (unsigned short)(uiIndex + 1);
            if (element != T(0))
                m_usESize++;
        }
        else
        {
            if (element != T(0))
            {
                if (m_pBase[uiIndex] == T(0))
                    m_usESize++;
            }
            else
            {
                if (m_pBase[uiIndex] != T(0))
                    m_usESize--;
            }
        }
        m_pBase[uiIndex] = element;
    }
    unsigned int SetAtGrow(unsigned int uiIndex, const T& element)
    {
        if (uiIndex >= m_usMaxSize)
            SetSize(uiIndex + m_usGrowBy);
        SetAt(uiIndex, element);
        return uiIndex;
    }
    unsigned int FUN_0096a610(const T& element)
    {
        return SetAtGrow(m_usSize, element);
    }
};
typedef PrimArray645<char*> ViewerStrings645;

struct Parent645
{
    void FUN_00a99d70(ViewerStrings645* pkStrings);
};

struct Obj645 : Parent645
{
    void BSDecalPlacementVectorExtraData_GetViewerStrings(ViewerStrings645* pkStrings);
};

// @fnv 0x00c645c0
// src: XBOX_PDB 0x00c645c0
// pdb: BSDecalPlacementVectorExtraData::GetViewerStrings | BSDecalPVExtraData.obj | retail, upstream name already matches, high
// pdb params: pkStrings
void Obj645::BSDecalPlacementVectorExtraData_GetViewerStrings(ViewerStrings645* pkStrings)
{
    Parent645::FUN_00a99d70(pkStrings);
    pkStrings->FUN_0096a610(NiViewerStrings_NiGetViewerString_Title(DAT_011f4428.GetName()));
}

extern const char* DAT_012043ec;
void* NiMalloc64d(unsigned int uiSize);

struct ModBase64d
{
    virtual void V00();
    int m_04;
    int m_08;
    ModBase64d(const char* pcName);
    ~ModBase64d();
};

struct ArrBase64d
{
    virtual void V00();
    void* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
    static void* Allocate(unsigned int auiCount)
    {
        return NiMalloc64d(4 * auiCount);
    }
    ArrBase64d(unsigned int uiMaxSize, unsigned int uiGrowBy)
    {
        m_usMaxSize = (unsigned short)uiMaxSize;
        m_usGrowBy = (unsigned short)uiGrowBy;
        m_usSize = 0;
        m_usESize = 0;
        if (m_usMaxSize > 0)
        {
            m_pBase = Allocate(m_usMaxSize);
        }
        else
        {
            m_pBase = 0;
        }
    }
};

struct Arr64d : ArrBase64d
{
    Arr64d(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1) : ArrBase64d(uiMaxSize, uiGrowBy)
    {}
    virtual void V00();
};

inline const char* GetDefaultName64d()
{
    return DAT_012043ec;
}

struct FUN_00c64de0 : ModBase64d
{
    Arr64d m_kArray;
    FUN_00c64de0();
    virtual void V00();
};

// @fnv 0x00c64de0
// pdb: BSAttachPoints::BSAttachPoints | BSAttachPoints.obj | debug, call graph, medium
FUN_00c64de0::FUN_00c64de0() : ModBase64d(GetDefaultName64d())
{}

struct ViewerStrings
{
    void FUN_0096a610(const unsigned int& s);
};

namespace fnv_00c60b20 {
extern const char str_010c3494[];
extern const char str_010c3480[];
extern const char str_010c3470[];
extern const char str_010c345c[];
extern const char str_010c3450[];
extern const char str_010c3440[];
extern const char str_010c3438[];
extern const char str_010c3430[];
extern const char str_010c3428[];

struct RTTI_Stub
{
    const char* m_pcName;
    const char* GetName() const
    {
        return m_pcName;
    }
};

char* __cdecl NiViewerStrings_NiGetViewerString_Title(const char* name);

unsigned int __cdecl strlen(const char*);
void* __cdecl _NiMalloc_00aa1070(unsigned int);
int __cdecl FUN_00a305b0(char*, unsigned int, const char*, ...);
extern const char str_0109dcec[];
// src: XBOX_PDB 0x00a7d550
inline unsigned int __cdecl NiGetViewerString_00a7d550(const char* label, float value)
{
    unsigned int length = strlen(label) + 20;
    char* result = static_cast<char*>(_NiMalloc_00aa1070(length));
    FUN_00a305b0(result, length, str_0109dcec, value);
    return reinterpret_cast<unsigned int>(result);
}

extern const char str_0109dca0[];
// src: COMMUNITY 0x00a7d330
inline char* __cdecl NiViewerStrings_NiGetViewerString_Title(const char* name)
{
    char* result = static_cast<char*>(_NiMalloc_00aa1070(strlen(name) + 9));
    FUN_00a305b0(result, strlen(name) + 9, str_0109dca0, name);
    return result;
}

struct ModifierBase_Stub
{
    void FUN_00c319e0(ViewerStrings* strings);
};
}  // namespace fnv_00c60b20

// Use the shared NiColorA formatter (0x00a69720), including the prefix argument.

// @fnv 0x00c60b20
// src: XBOX_PDB 0x00c60b20
// pdb: BSPSysSimpleColorModifier::GetViewerStrings | BSPSysSimpleColorModifier.obj | retail, string-set bridge, high
// pdb params: pkStrings
void BSPSysSimpleColorModifier::GetViewerStrings_00c60b20(ViewerStrings* pkStrings)
{
    using namespace fnv_00c60b20;
    reinterpret_cast<ModifierBase_Stub*>(this)->FUN_00c319e0(pkStrings);
    pkStrings->FUN_0096a610((unsigned int)fnv_00c60b20::NiViewerStrings_NiGetViewerString_Title(reinterpret_cast<RTTI_Stub*>(&g_01204390)->GetName()));
    pkStrings->FUN_0096a610((unsigned int)fnv_00c60b20::NiGetViewerString_00a7d550(str_010c3494, fColor1EndPct * 100.0));
    pkStrings->FUN_0096a610((unsigned int)fnv_00c60b20::NiGetViewerString_00a7d550(str_010c3480, fColor2StartPct * 100.0));
    pkStrings->FUN_0096a610((unsigned int)fnv_00c60b20::NiGetViewerString_00a7d550(str_010c3470, fColor2EndPct * 100.0));
    pkStrings->FUN_0096a610((unsigned int)fnv_00c60b20::NiGetViewerString_00a7d550(str_010c345c, fColor3StartPct * 100.0));
    pkStrings->FUN_0096a610((unsigned int)fnv_00c60b20::NiGetViewerString_00a7d550(str_010c3450, fFadeInPct * 100.0));
    pkStrings->FUN_0096a610((unsigned int)fnv_00c60b20::NiGetViewerString_00a7d550(str_010c3440, fFadeOutPct * 100.0));
    pkStrings->FUN_0096a610((unsigned int)kColor1.GetViewerString(str_010c3438));
    pkStrings->FUN_0096a610((unsigned int)kColor2.GetViewerString(str_010c3430));
    pkStrings->FUN_0096a610((unsigned int)kColor3.GetViewerString(str_010c3428));
}

void* NiMalloc(unsigned int size);
void NiFree(void* p);

struct CmpRefObject
{
    virtual ~CmpRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
    void IncRefCount()
    {
        InterlockedIncrement(&m_uiRefCount);
    }
    void DecRefCount()
    {
        if (InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }
};

struct CmpPtr
{
    CmpRefObject* m_pObject;
    CmpPtr(CmpRefObject* object = 0)
    {
        m_pObject = object;
        if (m_pObject != 0)
            m_pObject->IncRefCount();
    }
    ~CmpPtr()
    {
        if (m_pObject != 0)
            m_pObject->DecRefCount();
    }
    CmpPtr& operator=(const CmpPtr& other)
    {
        if (m_pObject != other.m_pObject)
        {
            if (m_pObject != 0)
                m_pObject->DecRefCount();
            m_pObject = other.m_pObject;
            if (m_pObject != 0)
                m_pObject->IncRefCount();
        }
        return *this;
    }
    bool operator!=(const CmpPtr& other) const
    {
        return m_pObject != other.m_pObject;
    }
};

inline CmpPtr* CmpPtrArrayAllocate(unsigned int count) { return (CmpPtr*)NiMalloc(sizeof(CmpPtr) * count); }
typedef NiTArray<CmpPtr, NiTMallocInterface<CmpPtr> > CmpPtrArray;


// @fnv 0x00c63030
// pdb: NiTArray<NiPointer<NiAVObject>,NiTMallocInterface<NiPointer<NiAVObject> > >::Compact | BSPSysArrayEmitter.obj | retail, call graph, high
// pdb locals: pSaveBase, j, i
template <> void NiTArray<CmpPtr, NiTMallocInterface<CmpPtr> >::Compact()
{
    if (m_usESize == m_usSize)
        return;

    if (m_usESize)
    {
        for (unsigned short i = 0, j = 0; i < m_usSize; i++)
        {
            if (m_pBase[i] != CmpPtr(0))
            {
                if (m_pBase[j] != m_pBase[i])
                    m_pBase[j] = m_pBase[i];
                j++;
            }
        }
    }

    CmpPtr* pSaveBase = m_pBase;
    m_usMaxSize = m_usSize = m_usESize;
    if (m_usMaxSize > 0)
    {
        m_pBase = CmpPtrArrayAllocate(m_usMaxSize);
        for (unsigned short i = 0; i < m_usSize; i++)
            m_pBase[i] = pSaveBase[i];
    }
    else
    {
        m_pBase = 0;
    }
    NiFree(pSaveBase);
}

extern unsigned char DAT_011f426c;
inline NiPoint3::NiPoint3(float a, float b, float c) : x(a), y(b), z(c)
{}
inline NiPoint3 NiPoint3::operator-(const NiPoint3& b) const
{
    return NiPoint3(x - b.x, y - b.y, z - b.z);
}
inline NiPoint3 NiPoint3::operator/(float f) const
{
    float reciprocal = 1.0f / f;
    return NiPoint3(x * reciprocal, y * reciprocal, z * reciprocal);
}
__forceinline bool NiPoint3::operator==(const NiPoint3& b) const
{
    return x == b.x && y == b.y && z == b.z;
}
inline NiPoint3 operator*(float f, const NiPoint3& b)
{
    return NiPoint3(f * b.x, f * b.y, f * b.z);
}
namespace fnv_00c63520 {
extern unsigned char DAT_011f426c;
extern unsigned char DAT_011f4270;
extern unsigned char DAT_011f4274;
struct MovingObject
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
    int unk7c;
    int unk80;
    int unk84;
    int unk88;
    NiPoint3 position;
};
struct Owner
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    MovingObject* object;
    inline MovingObject* GetObject() const
    {
        const Owner* source = this;
        return source->object;
    }
};
struct Particle
{
    NiPoint3 position;
    int unk0c, unk10, unk14, unk18;
};
struct System
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    unsigned short count;
    unsigned short unk52;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    Particle* particles;
    __forceinline unsigned short GetCount() const
    {
        return count;
    }
};
struct Modifier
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
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6c();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7c();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8c();
    virtual void v90();
    virtual void Reset();
    int unk04, unk08, unk0c;
    Owner* owner;
    int unk14;
    float elapsed, lastTime, scale;
    NiPoint3 previous, offset;
    void BSParentVelocityModifier_Update(float afTime, System* apData);
};
// @fnv 0x00c63520
// src: XBOX_PDB 0x00c63520
// pdb: BSParentVelocityModifier::Update | BSParentVelocityModifier.obj | retail, upstream name already matches, high
// pdb params: afTime, apData
// pdb locals: pParent, I, pntCurrent, deltaTime, currentVel, deltaVel, pcurrentParticle
void Modifier::BSParentVelocityModifier_Update(float afTime, System* apData)
{
    if (!apData->GetCount())
        return;
    MovingObject* object5 = owner->GetObject();
    if (!object5)
    {
        Reset();
        return;
    }
    if (static_cast<const NiPoint3&>(previous) == (*reinterpret_cast<const NiPoint3*>(&DAT_011f426c)))
    {
        offset = (*reinterpret_cast<const NiPoint3*>(&DAT_011f426c));
        lastTime = afTime;
        previous = object5->position;
    }
    unsigned int count2 = apData->GetCount();
    NiPoint3 position = object5->position;
    float delta8 = afTime - lastTime;
    if (delta8 != 0.0)
    {
        NiPoint3 movement = (scale * (position - previous)) / delta8;
        NiPoint3 difference2 = movement - offset;
        if (difference2 != (*reinterpret_cast<const NiPoint3*>(&DAT_011f426c)))
        {
            Particle* particle = apData->particles;
            while (count2--)
            {
                particle->position += difference2;
                ++particle;
            }
        }
        offset = movement;
    }
    elapsed = delta8;
    lastTime = afTime;
    previous = position;
}

}  // namespace fnv_00c63520

extern MemoryManager DAT_011f6238;
struct FUN_00c64640
{
    unsigned short m_usPassCountLocal;
    short pad;
    NiPoint3 a[8];
    NiPoint3 b[8];
    FUN_00c64640();
    static void* operator new(unsigned n)
    {
        return DAT_011f6238.Allocate(n);
    }
};
struct BaseX
{
    void NiIntegerExtraData_CopyMembers(BaseX* pDest, int kCloning);
};
struct ObjX : BaseX
{
    int pad[4];
    unsigned short m10;
    FUN_00c64640* m14[1];
    void BSDecalPlacementVectorExtraData_CopyMembers(ObjX* pDest, int arCloneData);
};
inline void DbgX()
{
    const char* a;
    const char* b;
    const char* c;
    const char* d;
    const char* e;
}
// @fnv 0x00c640f0
// src: XBOX_PDB 0x00c640f0
// pdb: BSDecalPlacementVectorExtraData::CopyMembers | BSDecalPVExtraData.obj | retail, upstream name already matches, high
// pdb params: pDest, arCloneData
// pdb locals: i, j
void ObjX::BSDecalPlacementVectorExtraData_CopyMembers(ObjX* pDest, int arCloneData)
{
    NiIntegerExtraData_CopyMembers(pDest, arCloneData);
    pDest->m10 = m10;
    for (int i = 0; i < m10; i++)
    {
        pDest->m14[i] = new FUN_00c64640;
        pDest->m14[i]->m_usPassCountLocal = m14[i]->m_usPassCountLocal;
        for (int j = 0; j < m14[i]->m_usPassCountLocal; j++)
        {
            pDest->m14[i]->a[j] = m14[i]->a[j];
            pDest->m14[i]->b[j] = m14[i]->b[j];
        }
    }
    DbgX();
}

namespace fnv_00c64270 {
extern MemoryManager DAT_011f6238;
void NiStreamLoadBinary_unsigned_short(NiStream& kStream, unsigned short* pusVal);
void ReadElements(NiStream& kStream, float* pValue, unsigned int uiNumEls);
inline void ReadPointsFromFile(NiStream& kStream, NiPoint3* pkPts, unsigned int uiElementCount)
{
    ReadElements(kStream, &pkPts->x, uiElementCount * 3);
}
struct FUN_00c64640
{
    unsigned short m_usNum;
    NiPoint3 m_akA[8];
    NiPoint3 m_akB[8];
    FUN_00c64640();
    static void* operator new(unsigned int uiSize)
    {
        int aiD[5];
        return DAT_011f6238.Allocate(uiSize);
    }
    static void operator delete(void* pv);
};
struct BaseY
{
    void FUN_00a99d30(NiStream& kStream);
    int m_ai[4];
};
struct ObjY : BaseY
{
    unsigned short m_usElementCount;
    FUN_00c64640* m_apRecs[1];
    void BSDecalPlacementVectorExtraData_LoadBinary(NiStream& arStream);
};
// @fnv 0x00c64270
// src: XBOX_PDB 0x00c64270
// pdb: BSDecalPlacementVectorExtraData::LoadBinary | BSDecalPVExtraData.obj | retail, upstream name already matches, high
// pdb params: arStream
// pdb locals: i
void ObjY::BSDecalPlacementVectorExtraData_LoadBinary(NiStream& arStream)
{
    FUN_00a99d30(arStream);
    NiStreamLoadBinary_unsigned_short(arStream, &m_usElementCount);
    for (int i = 0; i < m_usElementCount; i++)
    {
        m_apRecs[i] = new FUN_00c64640;
        NiStreamLoadBinary_unsigned_short(arStream, &m_apRecs[i]->m_usNum);
        ReadPointsFromFile(arStream, m_apRecs[i]->m_akA, m_apRecs[i]->m_usNum);
        ReadPointsFromFile(arStream, m_apRecs[i]->m_akB, m_apRecs[i]->m_usNum);
    }
}
}  // namespace fnv_00c64270

namespace fnv_00c65040 {
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(long volatile* pl);
extern char* DAT_0109b220;
void NiStreamLoadBinary_float(NiStream& kStream, unsigned int& uiVal);
struct MapX
{
    void FUN_00c4c920(unsigned int uiSize);
};
struct BaseX
{
    void FUN_00a7b4a0(NiStream& kStream);
};
struct ObjM : BaseX
{
    int m_i0, m_i4, m_i8;
    MapX m_kFormatEntries;
    void BSAttachPoints_AddPair(NiFixedString& arParent, NiFixedString& arChild);
    void Insert(NiFixedString& kKey, NiFixedString& kVal)
    {
        int aiD[3];
        BSAttachPoints_AddPair(kKey, kVal);
    }
    void BSAttachPoints_LoadBinary(NiStream& arStream);
};
// @fnv 0x00c65040
// src: XBOX_PDB 0x00c65040
// pdb: BSAttachPoints::LoadBinary | BSAttachPoints.obj | debug, upstream name already matches, high
// pdb params: arStream
// pdb locals: ipairs, I, parent, child
void ObjM::BSAttachPoints_LoadBinary(NiStream& arStream)
{
    FUN_00a7b4a0(arStream);
    unsigned int ItemUpdateArray = 0;
    NiStreamLoadBinary_float(arStream, ItemUpdateArray);
    m_kFormatEntries.FUN_00c4c920(ItemUpdateArray);
    for (unsigned int i = 0; i < ItemUpdateArray; i++)
    {
        NiFixedString kKey;
        NiFixedString kVal;
        arStream.ReadStringTableEntry(kKey);
        arStream.ReadStringTableEntry(kVal);
        Insert(kKey, kVal);
    }
}
}  // namespace fnv_00c65040

// BSWArray derives from NiIntegersExtraData, which owns a count and int buffer.
// The shared no-argument NiExtraData constructor does not bind to the required 0x00a7b2e0.
struct ExtraData244
{
    virtual ~ExtraData244();
    int references;
    void* name;
    ExtraData244();
};
struct IntegerExtraData244 : ExtraData244
{
    unsigned int count;
    int* values;
    virtual ~IntegerExtraData244();
    IntegerExtraData244()
    {
        values = 0;
        count = 0;
    }
};
struct FUN_00c612b0 : IntegerExtraData244
{
    virtual ~FUN_00c612b0();
    void BSWArray_SetName();
    FUN_00c612b0();
};
// @fnv 0x00c612b0
// pdb: BSWArray::BSWArray | BSWArray.obj | debug, call graph, medium
FUN_00c612b0::FUN_00c612b0()
{
    BSWArray_SetName();
}

struct C616Node
{
    int m_unk00;
    C616Node* m_pNext;
};

extern NiFixedString* DAT_012043a0;
extern "C" void* g_012043a4;

inline bool C616Contains(C616Node* node)
{
    while (node != 0)
    {
        if ((void*)node == (void*)&g_012043a4)
            return true;
        node = node->m_pNext;
    }
    return false;
}

// @fnv 0x00c61630
// src: GUESS 0x00c61630 (confidence: low)
// pdb: BSWArray::Find | BSWArray.obj | debug, object-file gap fill, medium
// pdb params: apObject
// pdb locals: pd, pe
void* NiAVObject_UpdateState_00c61630(NiAVObject* host)
{
    void* result2 = 0;
    if (host != 0)
    {
        NiFixedString* key = DAT_012043a0;
        NiExtraData* obj2 = host->FUN_00a5bdd0(*key);
        if (obj2 == 0)
        {
            result2 = 0;
        }
        else
        {
            result2 = C616Contains(reinterpret_cast<C616Node*>(const_cast<NiRTTI*>(obj2->GetRTTI()))) ? (void*)obj2 : 0;
        }
    }
    return result2;
}

namespace fnv_00c616c0 {
extern MemoryManager DAT_011f6238;
}
__forceinline void* NiFixedString::operator new(size_t size)
{
    return fnv_00c616c0::DAT_011f6238.Allocate(size);
}
namespace fnv_00c616c0 {
extern char str_010c3610[];
extern "C" void* g_0109b220;

char* __cdecl FUN_00a5b690(const char* arg);

extern "C" void* g_012043a0;

// @fnv 0x00c616c0
// src: COMMUNITY 0x00c616c0
// pdb: BSWArray::InitSDM | BSWArray.obj | retail, upstream name already matches, high
void __cdecl BSWArray_InitSDM()
{
    g_012043a0 = new NiFixedString(static_cast<const char*>(str_010c3610));
}
}  // namespace fnv_00c616c0


struct SubBase
{
    SubBase(unsigned short x, unsigned short y);
    virtual ~SubBase();
    int m_data;
    unsigned short m_uiX;
    unsigned short m_uiY;
};

struct SubObj : SubBase
{
    SubObj() : SubBase(0, 1)
    {}
    virtual ~SubObj();
};

struct BaseObj
{
    BaseObj(int a, int b, float f0, float f1, float f2, float f3, float f4, float f5, NiColorA q, float g0, float g1,
            float g2, float g3);
    virtual ~BaseObj();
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
    void BSPSysArrayEmitter_SetupArray();
};

struct FUN_00c61a10 : BaseObj
{
    int m_58;
    SubObj m_5c;
    FUN_00c61a10(int p1, int p2, int p3, float f0, float f1, float f2, float f3, float f4, float f5, NiColorA q, float g0,
                 float g1, float g2, float g3);
    virtual ~FUN_00c61a10();
};

// @fnv 0x00c61a10
// pdb: BSPSysArrayEmitter::BSPSysArrayEmitter | BSPSysArrayEmitter.obj | debug, object-file gap fill, medium
// pdb params: apName, apEmitter, aeType, afSpeed, afSpeedV, afDeclination, afDeclinationV, afPlanarAngle, afPlanarAngleV, aInitialColor, afInitialRadius, afLifeSpan, afLifeSpanV, afRadiusV
FUN_00c61a10::FUN_00c61a10(int p1, int p2, int p3, float f0, float f1, float f2, float f3, float f4, float f5, NiColorA q,
                           float g0, float g1, float g2, float g3)
    : BaseObj(p1, p2, f0, f1, f2, f3, f4, f5, q, g0, g1, g2, g3), m_58(p3)
{
    SubObj* sub;
    BSPSysArrayEmitter_SetupArray();
}

inline void NiAVObject::IncRefCount()
{
    InterlockedIncrement((long*)&m_uiRefCount);
}
inline void NiAVObject::DecRefCount()
{
    if (InterlockedDecrement((long*)&m_uiRefCount) == 0)
        DeleteThis();
}
struct Node62
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
    int unk7c;
    int unk80;
    int unk84;
    int unk88;
    int unk8c;
    int unk90;
    int unk94;
    int unk98;
    int unk9c;
    NiPointer<NiAVObject>* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned int GetSize() const
    {
        return m_usSize;
    }
    NiPointer<NiAVObject>& GetAt(unsigned int index)
    {
        return m_pBase[index];
    }
};
extern NiFixedString g_kExtraName62;
// local form of NiTListItem: 0x00c62200 needs the original node/helper inline split; shared-node trial shifts frame slots by four bytes.
struct Item62
{
    Item62* m_pkNext;
    Item62* m_pkPrev;
    NiPointer<NiAVObject> m_element;
    void SetElement(const NiPointer<NiAVObject>& p);
};
struct List62
{
    Item62* m_pkHead;
    Item62* m_pkTail;
    unsigned int m_uiCount;
    Item62* NewItem();
    void* Add62(const NiPointer<NiAVObject>& p)
    {
        Item62* pkItem = NewItem();
        pkItem->SetElement(p);
        pkItem->m_pkNext = 0;
        pkItem->m_pkPrev = m_pkTail;
        if (m_pkTail)
            m_pkTail->m_pkNext = pkItem;
        else
            m_pkHead = pkItem;
        m_pkTail = pkItem;
        ++m_uiCount;
        return pkItem;
    }
};
struct Collector62
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    NiAVObject* unk54;
    int unk58;
    List62 unk5c;
    int GetMode() const
    {
        return unk58;
    }
    void BSPSysArrayEmitter_SetObjectPointers(NiAVObject* pObject);
};

// @fnv 0x00c62200
// src: XBOX_PDB 0x00c62200
// pdb: BSPSysArrayEmitter::SetObjectPointers | BSPSysArrayEmitter.obj | retail, upstream name already matches, high
// pdb params: pObject
// pdb locals: badd, pnode, pt, I
void Collector62::BSPSysArrayEmitter_SetObjectPointers(NiAVObject* pObject)
{
    if (pObject)
    {
        Node62* pkNode2 = reinterpret_cast<Node62*>(pObject->IsSceneNode());
        NiAVObject* pkExcl = unk54;
        if (pObject == pkExcl)
            return;
        bool bAdd2;
        switch (GetMode())
        {
        case 0:
            bAdd2 = bool(pObject->IsGeometry());
            break;
        case 1:
            bAdd2 = pObject->GetExtraData(*reinterpret_cast<const NiFixedString*>(static_cast<const char*>(g_kExtraName62))) != 0;
            break;
        default:
            bAdd2 = pkNode2 != 0;
            break;
        }
        if (bAdd2)
        {
            unk5c.Add62(pObject);
        }
        if (pkNode2)
        {
            unsigned int i2 = pkNode2->GetSize();
            while (i2--)
                BSPSysArrayEmitter_SetObjectPointers(pkNode2->GetAt(i2));
        }
    }
}

extern double DAT_01029790;
int __cdecl FUN_00ecadb8();

inline float UnitRandom()
{
    return (float)(FUN_00ecadb8() / DAT_01029790);
}

class FUN_00c62390_cls
{
  public:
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
    int m_58;
    int unk5C;
    void** m_60;
    unsigned short unk64;
    unsigned short m_66;

    int GetMode() const
    {
        return m_58;
    }
    void* GetAt(unsigned int i)
    {
        void*& r = m_60[i];
        return r;
    }
    void BSPSysArrayEmitter_GetPointFromGeometry(void* pObject, void* arPos, void* arVel);
    void BSPSysArrayEmitter_GetPointFromObject(void* pObject, void* arPos, void* arVel);
    void BSPSysArrayEmitter_GetAPoint(void* arPos, void* arVel);
};

// @fnv 0x00c62390
// src: XBOX_PDB 0x00c62390
// pdb: BSPSysArrayEmitter::GetAPoint | BSPSysArrayEmitter.obj | retail, upstream name already matches, high
// pdb params: arPos, arVel
// pdb locals: uitotal, pobj, uirandIndex
void FUN_00c62390_cls::BSPSysArrayEmitter_GetAPoint(void* arPos, void* arVel)
{
    void* pick;
    unsigned int n = m_66;
    if (n != 0)
    {
        unsigned int idx = (unsigned int)((double)n * UnitRandom());
        if (idx == n)
        {
            idx--;
        }
        pick = GetAt(idx);
    }
    else
    {
        pick = 0;
    }
    switch (GetMode())
    {
    case 0:
        BSPSysArrayEmitter_GetPointFromGeometry(pick, arPos, arVel);
        break;
    default:
        BSPSysArrayEmitter_GetPointFromObject(pick, arPos, arVel);
        break;
    }
}

inline NiPoint3 NiPoint3::operator*(float scale) const
{
    return NiPoint3(scale * x, scale * y, scale * z);
}
float NiSqrt_004579e0(float);
inline float NiPoint3::Length() const
{
    float squared = x * x + y * y + z * z;
    return NiSqrt_004579e0(squared);
}

namespace fnv_00c625f0 {
extern int __cdecl FUN_00ecadb8(void);
extern double DAT_01029790;

struct Matrix9
{
    float m00;
    float m01;
    float m02;
    float m10;
    float m11;
    float m12;
    float m20;
    float m21;
    float m22;
    NiPoint3 FUN_004b4500(const NiPoint3& point)
    {
        return NiPoint3(m00 * point.x + m01 * point.y + m02 * point.z, m10 * point.x + m11 * point.y + m12 * point.z,
                        m20 * point.x + m21 * point.y + m22 * point.z);
    }
};

struct GeometryData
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
    virtual unsigned short GetVertexCount();
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    NiPoint3* vertices;
    NiPoint3* normals;
};

struct Geometry
{
    void** vtable;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
    int unk7c;
    int unk80;
    int unk84;
    int unk88;
    int unk8c;
    int unk90;
    int unk94;
    int unk98;
    int unk9c;
    int unka0;
    int unka4;
    int unka8;
    int unkac;
    int unkb0;
    int unkb4;
    struct DataPtr
    {
        GeometryData* object;
        GeometryData* operator->() const
        {
            return object;
        }
    } modelData;
    NiPoint3* GetVertices() const
    {
        return modelData->vertices;
    }
    NiPoint3* GetNormals() const
    {
        return modelData->normals;
    }
};

struct EmitterObject
{
    void** vtable;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    Matrix9 rotation;
    int unk8c;
    int unk90;
    int unk94;
    float scale;
    float GetScale() const
    {
        return scale;
    }
};

typedef Geometry*(__thiscall* GetGeometryFunction)(EmitterObject*);
typedef unsigned short(__thiscall* GetVertexCountFunction)(GeometryData*);

struct EmitterSampler
{
    void BSPSysArrayEmitter_GetPointFromGeometry(EmitterObject* pObject, NiPoint3& arPos, NiPoint3& arVel);
};

// @fnv 0x00c625f0
// src: COMMUNITY 0x00c625f0
// pdb: BSPSysArrayEmitter::GetPointFromGeometry | BSPSysArrayEmitter.obj | retail, upstream name already matches, high
// pdb params: pObject, arPos, arVel
// pdb locals: pgeometry, uivert, uscount, norm
void EmitterSampler::BSPSysArrayEmitter_GetPointFromGeometry(EmitterObject* pObject, NiPoint3& arPos, NiPoint3& arVel)
{
    Geometry* geometry = pObject ? ((GetGeometryFunction)pObject->vtable[6])(pObject) : 0;
    if (geometry)
    {
        unsigned short count = geometry->modelData->GetVertexCount();
        int index = (unsigned int)((double)count * (float)(FUN_00ecadb8() / DAT_01029790));
        if (index == count)
            index--;
        arPos = geometry->GetVertices()[index];
        arPos *= pObject->GetScale();
        if (geometry->GetNormals())
        {
            NiPoint3 normal = geometry->GetNormals()[index];
            normal = pObject->rotation.FUN_004b4500(normal);
            arVel = normal * static_cast<const NiPoint3&>(arVel).Length();
        }
    }
    else
    {
        arPos = NiPoint3::ZERO;
    }
}
}  // namespace fnv_00c625f0

void __cdecl _NiFree_00aa10f0(void* p);

struct S00c62800_Arr
{
    int vptr;
    void* m_data;
    int m_iElementCount;
    int m_cap;
    __forceinline ~S00c62800_Arr();
};

__forceinline S00c62800_Arr::~S00c62800_Arr()
{
    *(int*)this = (int)&DAT_010c377c;
    void* data = m_data;
    _NiFree_00aa10f0(data);
}

struct S00c62800_Base
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    __forceinline ~S00c62800_Base();
};

__forceinline S00c62800_Base::~S00c62800_Base()
{
    ((FUN_00c31750_Class*)this)->FUN_00c31750();
}

struct S00c62800_Obj : S00c62800_Base
{
    S00c62800_Arr m_aiIndexedValues;
    __forceinline ~S00c62800_Obj();
    void* __thiscall FUN_00c62800(unsigned int flags);
};

__forceinline S00c62800_Obj::~S00c62800_Obj()
{}

// @fnv 0x00c62800
// pdb: BSPSysArrayEmitter::`scalar deleting destructor' | BSPSysArrayEmitter.obj | retail, vtable slot, high
void* __thiscall S00c62800_Obj::FUN_00c62800(unsigned int flags)
{
    this->S00c62800_Obj::~S00c62800_Obj();
    if (flags & 1)
        operator delete(this, 0x6c);
    return this;
}

extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(volatile long* value);
extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(volatile long* value);
extern "C" void* __cdecl NiMalloc(unsigned int size);
extern "C" void __cdecl NiFree(void* p);

struct RefObj
{
    virtual ~RefObj();
    virtual void DeleteThis();
    long m_uiRefCount;
    __forceinline void IncRefCount()
    {
        InterlockedIncrement(&m_uiRefCount);
    }
    __forceinline void DecRefCount()
    {
        if (InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }
};

// Exe NiTArray<NiPointer<RefObj>>::Compact: preserve the original inline pointer comparison.
__forceinline bool operator!=(const ::NiPointer<RefObj>& left, const ::NiPointer<RefObj>& right) { return left.m_pObject != right.m_pObject; }


template <class T> struct MallocIf
{
    static T* Allocate(unsigned int auiCount)
    {
        return (T*)NiMalloc(sizeof(T) * auiCount);
    }
};



// @fnv 0x00c628c0
// pdb: NiTArray<NiPointer<NiAVObject>,NiTMallocInterface<NiPointer<NiAVObject> > >::SetSize | BSPSysArrayEmitter.obj | retail, call graph, medium
// pdb params: uiMaxSize
// pdb locals: pSaveBase, i
template <class T, class TAlloc> void NiTArray<T, TAlloc>::SetSize(unsigned int uiMaxSize)
{
    if (uiMaxSize == m_usMaxSize)
        return;

    unsigned short i;
    if (uiMaxSize < m_usSize)
    {
        for (i = (unsigned short)uiMaxSize; i < m_usSize; i++)
        {
            if (m_pBase[i] != T(0))
            {
                m_pBase[i] = T(0);
                m_usESize--;
            }
        }
        m_usSize = (unsigned short)uiMaxSize;
    }

    T* pSaveBase = m_pBase;
    m_usMaxSize = (unsigned short)uiMaxSize;
    if (uiMaxSize > 0)
    {
        m_pBase = MallocIf<T>::Allocate(m_usMaxSize);
        for (i = 0; i < m_usSize; i++)
            m_pBase[i] = pSaveBase[i];
        for (i = m_usSize; i < m_usMaxSize; i++)
            m_pBase[i] = T(0);
    }
    else
    {
        m_pBase = 0;
    }
    NiFree(pSaveBase);
}

template class NiTArray<NiPointer<RefObj> , NiTMallocInterface<NiPointer<RefObj>> >;

struct RefC62
{
    virtual void v00();
    virtual void v04();
    volatile long m_04;
    void Inc()
    {
        InterlockedIncrement(&m_04);
    }
    void Dec()
    {
        if (!InterlockedDecrement(&m_04))
            v04();
    }
};
struct PtrC62
{
    RefC62* m_00;
    PtrC62(RefC62* p = 0)
    {
        m_00 = p;
        if (m_00)
            m_00->Inc();
    }
    PtrC62(const PtrC62& p)
    {
        m_00 = p.m_00;
        if (m_00)
            m_00->Inc();
    }
    ~PtrC62()
    {
        if (m_00)
            m_00->Dec();
    }
    PtrC62& operator=(const PtrC62&);
    bool operator!=(const PtrC62& p) const
    {
        return m_00 != p.m_00;
    }
};
struct ArrayC62
{
    void* m_00;
    PtrC62* m_04;
    unsigned short m_08, m_0a, m_0c, m_0e;
    PtrC62 UpdateState_00c62d10(unsigned int i);
};
inline void FrameC62()
{
    struct Slots
    {
        unsigned int m_00, m_04;
    } slots;
    (void)&slots;
}
// @fnv 0x00c62d10
// src: GUESS 0x00c62d10 (confidence: low)
// pdb: NiTArray<NiPointer<NiAVObject>,NiTNewInterface<NiPointer<NiAVObject> > >::RemoveAt | GarbageCollector.obj | retail, call graph, medium
// pdb params: uiIndex
// pdb locals: element
PtrC62 ArrayC62::UpdateState_00c62d10(unsigned int i)
{
    if (i >= m_0a)
        return PtrC62();
    PtrC62 result = m_04[i];
    m_04[i] = PtrC62(), FrameC62();
    if (result != PtrC62())
        --m_0c;
    if (i == (unsigned short)(m_0a - 1))
        --m_0a;
    return result;
}

inline char* StrMem::GetText() const
{
    return text;
}
inline unsigned int StrMem::GetLength() const
{
    return length == 0xffff ? (unsigned int)_strlen(GetText()) : (unsigned int)length;
}
inline StrMem::~StrMem()
{
    Set(0, 0);
}
namespace fnv_00c63c30 {
struct NiManager630
{
    NiAllocator* allocator;
};
extern NiManager630* DAT_011f6080;
float NiSqrt_004579e0(float);
extern int DAT_012043d0;
extern int DAT_0109b220;

extern MemoryManager g_mm630;

char* __cdecl FUN_00a5b690(const char* s);
int __cdecl BSstristr(void* p, const char* name);
long __cdecl FUN_00eca6d3(const char* s);

}  // namespace fnv_00c63c30

inline void Mat3::GetColumn(unsigned int col, ::NiPoint3& out) const
{
    out.x = (&m00)[col];
    out.y = (&m10)[col];
    out.z = (&m20)[col];
}

inline LocalVec3::LocalVec3()
{}

inline float LocalVec3::Length() const
{
    float squared = x * x + y * y + z * z;
    return fnv_00c63c30::NiSqrt_004579e0(squared);
}

// src: XBOX_PDB 0x004a0c10
inline void LocalVec3::Unitize_004a0c10()
{
    float length = Length();
    if (length > FnvMath::wideZeroTolerance)
    {
        float reciprocal = 1.0f / length;
        x *= reciprocal;
        y *= reciprocal;
        z *= reciprocal;
    }
    else
    {
        x = 0;
        y = 0;
        z = 0;
    }
}

namespace fnv_00c63c30 {
struct Child
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    Mat3 m34;
    LocalVec3 m58;
};

extern const LocalVec3 ZERO;
struct VecGroup
{
    unsigned short m0;
    unsigned short pad2;
    LocalVec3 m4[8];
    LocalVec3 m64[8];
    VecGroup()
    {
        m0 = 0;
        for (int i = 0; i < 8; i++)
        {
            m4[i].x = ZERO.x;
            m4[i].y = ZERO.y;
            m4[i].z = ZERO.z;
            m64[i].x = ZERO.x;
            m64[i].y = ZERO.y;
            m64[i].z = ZERO.z;
        }
    }
    __forceinline static void* operator new(unsigned int n)
    {
        return g_mm630.Allocate(n);
    }
};

}  // namespace fnv_00c63c30

inline BSDecalPlacementVectorExtraData::ExtraList::ExtraList()
{
    size = 0;
    head = 0;
    tail = 0;
}

inline BSDecalPlacementVectorExtraData::BSDecalPlacementVectorExtraData(int iValue)
{
    m_iValue = iValue;
    usGroupCount = 0;
    for (int i = 0; i < 8; i++)
        pDecalPlacementGroups[i] = 0;
}

inline void* BSDecalPlacementVectorExtraData::operator new(unsigned n)
{
    unsigned size = n ? n : 1;
    unsigned alignment = 4;
    return fnv_00c63c30::DAT_011f6080->allocator->vfn_04(size, alignment, 1, true, 0, -1, 0);
}

namespace fnv_00c63c30 {
struct ChildPtr
{
    Child* object;
    operator Child*() const
    {
        Child* element = object;
        return element;
    }
};
struct ChildArray
{
    ChildPtr* data;
    unsigned short capacity, size, used, grow;
    ChildPtr& GetAt(unsigned int i) const
    {
        return data[i];
    }
};
struct ObjC63
{
    virtual int v00();
    virtual int v04();
    virtual int v08();
    virtual int v0c();
    int m4;
    char* m8;
    void* GetMesh()
    {
        void* name = m8;
        return name;
    }
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
    int unk7c;
    int unk80;
    int unk84;
    int unk88;
    int unk8c;
    int unk90;
    ChildArray children;
    BSDecalPlacementVectorExtraData* GetExtraData(int kKey);
    bool NiObjectNET_AddExtraData(int kKey, BSDecalPlacementVectorExtraData* pkExtra);
};

// @fnv 0x00c63c30
// src: XBOX_DEBUG_PDB 0x00c63c30
// pdb: BSDecalPlacementVectorExtraData::FindDecalPlacementVectorGroupRecurse | BSDecalPVExtraData.obj | debug, unique string literal, high
// pdb params: apObject, apRootObject
// pdb locals: pextra, pnode, tmp, igroupnum, cname, pnewdata, j, rot, direction, pplace, i, child
bool __cdecl BSDecalPlacementVectorExtraData_FindDecalPlacementVectorGroupRecurse(ObjC63* apObject, ObjC63* apRootObject)
{
    if (apObject->v0c())
    {
        if (!DAT_012043d0)
            DAT_012043d0 = (int)new NiFixedString("DVPG");
        BSDecalPlacementVectorExtraData* extra = apRootObject->GetExtraData(DAT_012043d0);
        ObjC63* p = apObject;
        if (p->GetMesh() && BSstristr(p->GetMesh(), "DecalPlacementVectorGroup"))
        {
            if (!extra)
            {
                extra = new BSDecalPlacementVectorExtraData(0);
                apRootObject->NiObjectNET_AddExtraData(DAT_012043d0, extra);
            }
            StrMem str4("DecalPlacementVectorGroup");
            const char* suffix3 = (const char*)p->GetMesh();
            suffix3 += str4.GetLength();
            int idx = (int)FUN_00eca6d3(suffix3);
            if ((int)extra->usGroupCount < 8 && idx < 8 && extra->pDecalPlacementGroups[idx] == 0)
            {
                VecGroup* pv = new VecGroup();
                for (int i = 0; i < (int)p->children.used; i++)
                {
                    if (i < 8)
                    {
                        Child* child = (Child*)p->children.GetAt(i);
                        Mat3 m = child->m34;
                        LocalVec3 v5;
                        m.GetColumn(2, reinterpret_cast<::NiPoint3&>(v5));
                        v5.Unitize_004a0c10();
                        memcpy(&pv->m4[pv->m0], &child->m58, sizeof(LocalVec3));
                        memcpy(&pv->m64[pv->m0], &v5, sizeof(LocalVec3));
                        pv->m0++;
                    }
                }
                extra->pDecalPlacementGroups[idx] = pv;
                extra->usGroupCount++;
            }
            return true;
        }
        else
        {
            unsigned i = 0;
            while (i < p->children.size)
            {
                Child* c = (Child*)p->children.GetAt(i);
                if (c)
                {
                    if (BSDecalPlacementVectorExtraData_FindDecalPlacementVectorGroupRecurse((ObjC63*)c, apRootObject))
                        c = 0;
                }
                i++;
            }
        }
    }
    return false;
}
}  // namespace fnv_00c63c30

extern int DAT_010c1364;
// pdb: class BSReference, size 0xc, bases: NiObject, 1 members
class BSReference : public NiObject // src: EXE 0x010c1364 (vtable; old: FactoryObject)
{
  public:
    static void* operator new(unsigned int size)
    {
        return BSFaceGenMorphData::operator new(size);
    }
    virtual ~BSReference();
    BSReference()
    {
        pName = 0;
    }
    int pName; // src: XBOX_RETAIL_PDB +0x8 (old: value)
};
// @fnv 0x00c64810
// src: EXE 0x00c64810
// pdb: BSReference::CreateObject | BSReference.obj | retail, upstream name already matches, high
BSReference* __cdecl BSReference_CreateObject()
{
    return new BSReference;
}

extern int DAT_01069d84;
namespace fnv_00c649f0 {
extern int DAT_010c13f4;
using ::DAT_01069d84;
class C649F0_SubBase
{
  public:
    void NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_NiTArray_NiAVObject_NiTMallocInterface_NiAVObject(unsigned int uiMaxSize, unsigned int uiGrowBy);
};
class C649F0_Sub : public C649F0_SubBase
{
  public:
    void* m_00;
    int m_04;
    int m_08;
    int m_0c;
    __forceinline C649F0_Sub()
    {
        int unused;
        (void)unused;
        NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_NiTArray_NiAVObject_NiTMallocInterface_NiAVObject(0, 1);
        m_00 = &DAT_01069d84;
    }
};
class C649F0_Object : public NiObject
{
  public:
    C649F0_Sub m_08;
    static void* operator new(unsigned int size)
    {
        return Object_DispatchCommandFour(size);
    }
    virtual ~C649F0_Object();
};
// @fnv 0x00c649f0
// src: EXE 0x00c649f0
// pdb: BSNodeReferences::CreateObject | BSReference.obj | retail, upstream name already matches, high
C649F0_Object* __cdecl BSNodeReferences_CreateObject()
{
    return new C649F0_Object;
}
}  // namespace fnv_00c649f0

extern int DAT_011f4280;

class FNVListObj
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void* v2();
};

class FNVSubHelper
{
  public:
    void __thiscall FUN_00c4c8d0(void* p);
};

class FNVCtxHelper
{
  public:
    void __thiscall FUN_00853130(void* a, void* b);
};

inline bool InList(void*& p)
{
    while (p != 0)
    {
        if (p == (void*)&DAT_011f4280)
            return true;
        p = *(void**)((char*)p + 4);
    }
    return false;
}

class FUN_00c64c40_cls
{
  public:
    bool __thiscall BSNodeReferences_AddParentRef(void* arStream, FNVListObj* apObject);
};

// @fnv 0x00c64c40
// src: COMMUNITY 0x00c64c40
// pdb: BSNodeReferences::AddParentRef | BSReference.obj | retail, upstream name already matches, high
// pdb params: arStream, apObject
// pdb locals: pchild, pparent
bool FUN_00c64c40_cls::BSNodeReferences_AddParentRef(void* arStream, FNVListObj* apObject)
{
    void* local2;
    void* m18;
    void* p3;
    bool found2;
    void* r9;
    void* m9;
    {
        void* out;
        {
            unsigned int pad[6];
        }

        if (apObject == 0)
        {
            r9 = 0;
        }
        else
        {
            p3 = apObject->v2();
            found2 = InList(p3);
            r9 = (void*)((found2 ? -1 : 0) & (int)apObject);
        }

        local2 = r9;
        if (local2 != 0)
        {
            m18 = *(void**)((char*)local2 + 0x18);
            if (m18 != 0)
            {
                m9 = *(void**)((char*)m18 + 8);
                out = 0;
                if (*(void**)((char*)arStream + 0x5c4) != 0 && m9 != 0)
                {
                    static_cast<FNVCtxHelper*>(*(void**)((char*)arStream + 0x5c4))->FUN_00853130(m9, &out);
                }
                if (out != 0)
                {
                    static_cast<FNVSubHelper*>((void*)((char*)this + 8))->FUN_00c4c8d0(&local2);
                    return true;
                }
            }
        }
    }
    return false;
}

namespace fnv_00c64d10 {
struct FUN_00c64d10
{
    NiFixedString m_pHeadNode;
    NiFixedString m_iSecondInteger;
    FUN_00c64d10(int first, int second);
    void BSAttachPointPair_SetParent(int arParent);
    void BSAttachPointPair_SetChild(int arChild);
};
// @fnv 0x00c64d10
// pdb: BSAttachPointPair::BSAttachPointPair | BSAttachPoints.obj | debug, call graph, medium
// pdb params: arParent, arChild
FUN_00c64d10::FUN_00c64d10(int first, int second) : m_pHeadNode(), m_iSecondInteger()
{
    BSAttachPointPair_SetParent(first);
    BSAttachPointPair_SetChild(second);
}
}  // namespace fnv_00c64d10

extern const char* g_c64e70Empty;
struct C64e70Elem
{
    NiFixedString m_name;
    NiFixedString m_target;
    ~C64e70Elem()
    {}
    static void operator delete(void* p)
    {
        g_memoryManager.Deallocate(p);
    }
};

inline void C64e70ArrayFree(C64e70Elem** p) { NiFree(p); }
typedef NiTArray<C64e70Elem*, NiTMallocInterface<C64e70Elem*> > C64e70Array;
template <> inline NiTArray<C64e70Elem*, NiTMallocInterface<C64e70Elem*> >::~NiTArray()
{
        C64e70ArrayFree(m_pBase);
    }
template <> inline void NiTArray<C64e70Elem*, NiTMallocInterface<C64e70Elem*> >::RemoveAll()
{
        for (unsigned short i = 0; i < m_usSize; i++)
            m_pBase[i] = 0;
        m_usSize = 0;
        m_usESize = 0;
    }

struct C64e70Base
{
    virtual ~C64e70Base();
    int unk04;
    int unk08;
};

struct FUN_00c64e70 : C64e70Base
{
    C64e70Array m_ppData;
    virtual ~FUN_00c64e70();
};

// @fnv 0x00c64e70
// pdb: BSAttachPoints::~BSAttachPoints | BSAttachPoints.obj | debug, call graph, medium
// pdb locals: ipoints, I
FUN_00c64e70::~FUN_00c64e70()
{
    unsigned int count = m_ppData.m_usESize;
    for (unsigned int i = 0; i < count; i++)
    {
        delete m_ppData.m_pBase[i];
    }
    m_ppData.RemoveAll();
}

namespace fnv_00c65490 {
extern MemoryManager DAT_011f6238;
struct FUN_00c64d10
{
    int m_pHeadNode;
    int m_iSecondInteger;
    FUN_00c64d10(int first, int second);
    static void* operator new(unsigned int size)
    {
        int unused[4];
        (void)unused;
        return DAT_011f6238.Allocate(size);
    }
    static void operator delete(void* p);
};
struct C65490_List
{
    void FUN_00c4c8d0(FUN_00c64d10* const& item);
};
struct C65490_Owner
{
    int unk00;
    int unk04;
    int unk08;
    C65490_List m_kNode;
    void BSAttachPoints_AddPair(int arParent, int arChild);
};
// @fnv 0x00c65490
// src: COMMUNITY 0x00c65490
// pdb: BSAttachPoints::AddPair | BSAttachPoints.obj | debug, upstream name already matches, high
// pdb params: arParent, arChild
// pdb locals: ppair
void C65490_Owner::BSAttachPoints_AddPair(int arParent, int arChild)
{
    FUN_00c64d10* item = new FUN_00c64d10(arParent, arChild);
    m_kNode.FUN_00c4c8d0(item);
}
}  // namespace fnv_00c65490

namespace fnv_00c65530 {
extern MemoryManager DAT_011f6238;
extern int DAT_0109b220;
int __cdecl FUN_00a5b690(const char* s);

extern NiFixedString* DAT_012043ec;

// @fnv 0x00c65530
// src: COMMUNITY 0x00c65530
// pdb: BSAttachPoints::InitSDM | BSAttachPoints.obj | retail, upstream name already matches, high
void __cdecl BSAttachPoints_InitSDM()
{
    DAT_012043ec = new NiFixedString("ATP");
}
}  // namespace fnv_00c65530

namespace fnv_00c655d0 {
extern const char* DAT_0109b220;
extern MemoryManager DAT_011f6238;
}
inline void NiFixedString::operator delete(void* p)
{
    fnv_00c655d0::DAT_011f6238.Deallocate(p);
}
namespace fnv_00c655d0 {
extern NiFixedString* DAT_012043ec;
// @fnv 0x00c655d0
// src: GUESS 0x00c655d0 (confidence: low)
// pdb: BSAttachPoints::KillSDM | BSAttachPoints.obj | retail, object-file run extension, high
void Runtime_ReleaseStorage_00c655d0()
{
    delete DAT_012043ec;
    DAT_012043ec = 0;
}
}  // namespace fnv_00c655d0

void __cdecl _NiFree_00aa10f0(void* p);
// NiExtraData's virtual destructor changes the original staged destructor at 0x00c613a0.
struct FUN_00a7b300
{
    virtual void vf00();
    int m_04;
    int m_08;
    int m_0C;
    ~FUN_00a7b300();
};
struct C613A0_StringsData : FUN_00a7b300
{
    void* m_pData;
    ~C613A0_StringsData()
    {
        _NiFree_00aa10f0(m_pData);
        m_pData = 0;
    }
};
struct C613A0_Extra : C613A0_StringsData
{
    ~C613A0_Extra();
};
// @fnv 0x00c613a0
// pdb: BSWArray::~BSWArray | BSWArray.obj | debug, call graph, low
C613A0_Extra::~C613A0_Extra()
{}

struct SetAtRefObject
{
    virtual ~SetAtRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
    void IncRefCount()
    {
        InterlockedIncrement(&m_uiRefCount);
    }
    void DecRefCount()
    {
        if (InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }
};

typedef NiPointer<SetAtRefObject> SetAtPointer;

struct SetAtArray
{
    void* m_ppVirtualMethodTable;
    SetAtPointer* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
    void NiTArray_NiPointer_NiAVObject_NiTMallocInterface_NiPointer_NiAVObject_SetAt(unsigned int uiIndex, const SetAtPointer& element);
};

// @fnv 0x00c62b90
// src: XBOX_PDB 0x00c62b90
// pdb: NiTArray<NiPointer<NiAVObject>,NiTMallocInterface<NiPointer<NiAVObject> > >::SetAt | BSPSysArrayEmitter.obj | retail, call graph, medium
// pdb params: uiIndex, element
void SetAtArray::NiTArray_NiPointer_NiAVObject_NiTMallocInterface_NiPointer_NiAVObject_SetAt(unsigned int uiIndex, const SetAtPointer& element)
{
    static SetAtPointer kNull(0);
    if (uiIndex >= m_usSize)
    {
        m_usSize = (unsigned short)(uiIndex + 1);
        if (element != kNull)
            m_usESize++;
    }
    else
    {
        if (element != kNull)
        {
            if (m_pBase[uiIndex] == kNull)
                m_usESize++;
        }
        else
        {
            if (m_pBase[uiIndex] != kNull)
                m_usESize--;
        }
    }
    m_pBase[uiIndex] = element;
}

extern unsigned int DAT_011c16bc;

extern "C" int(__stdcall* DAT_00fdf1c0)(void*);
extern "C" int(__stdcall* DAT_00fdf1c4)(void*);

class S00c62f40_RefObject
{
  public:
    virtual void vf00();
    virtual void vf04();

    int m_uiRefCount;

    void IncRefCount()
    {
        DAT_00fdf1c0(&m_uiRefCount);
    }
    void DecRefCount()
    {
        if (DAT_00fdf1c4(&m_uiRefCount) == 0)
            vf04();
    }
};

class S00c62f40_Pointer
{
  public:
    __forceinline S00c62f40_Pointer(S00c62f40_RefObject* object = 0)
    {
        m_pObject = object;
        if (m_pObject)
        {
            m_pObject->IncRefCount();
        }
    }

    __forceinline ~S00c62f40_Pointer()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }

    S00c62f40_Pointer& __thiscall FUN_006e5cc0(const S00c62f40_Pointer& source)
    {
        if (m_pObject != source.m_pObject)
        {
            if (m_pObject != 0)
                m_pObject->DecRefCount();
            m_pObject = source.m_pObject;
            if (m_pObject != 0)
                m_pObject->IncRefCount();
        }
        return *this;
    }

    S00c62f40_RefObject* m_pObject;
};

class S00c62f40_Array
{
  public:
    void* m_ppVirtualMethodTable;
    S00c62f40_Pointer* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;

    void NiTArray_NiPointer_NiAVObject_NiTMallocInterface_NiPointer_NiAVObject_RemoveAll();
};

// @fnv 0x00c62f40
// src: COMMUNITY 0x00c62f40
// pdb: NiTArray<NiPointer<NiAVObject>,NiTMallocInterface<NiPointer<NiAVObject> > >::RemoveAll | BSPSysArrayEmitter.obj | debug, object-file run extension, low
// pdb locals: i
void S00c62f40_Array::NiTArray_NiPointer_NiAVObject_NiTMallocInterface_NiPointer_NiAVObject_RemoveAll()
{
    unsigned short index;

    for (index = 0; index < m_usSize; ++index)
    {
        {
            m_pBase[index].FUN_006e5cc0(S00c62f40_Pointer());
        }
    }

    m_usSize = 0;
    m_usESize = 0;
}

// Preserve the no-throw deallocation contract used by this destructor.
__forceinline void DeallocateNoThrow(MemoryManager& manager, void* memory) throw()
{
    manager.Deallocate(memory);
}

namespace fnv_00c63b40 {
struct BaseB3
{
    virtual ~BaseB3();
    int unk04, unk08, unk0c, unk10;
};
struct MidB3 : BaseB3
{
    __forceinline virtual ~MidB3()
    {}
};
struct ListBaseB3
{
    __forceinline ~ListBaseB3()
    {}
};
struct ListB3 : ListBaseB3
{
    int unk00, unk04, unk08;
    void ReleaseStorage_00c64710();
    __forceinline ~ListB3()
    {
        int a, b, c;
        ReleaseStorage_00c64710();
    }
};
extern MemoryManager DAT_011f6238;
// BSDecalPlacementVectorExtraData's destructor (vftable 0x010c38ac). The shared class cannot carry it yet: with the
// list's destructors inline (base EH state around RemoveAll 0x00c64710) and NiIntegerExtraData's inline (vftable
// 0x010a0d24 + ~NiExtraData 0x00a7b300), this body still lacks 12 bytes of frame and 0x00c63c30 loses a 4-byte slot.
struct BSDecalPlacementVectorExtraData_DtorView : MidB3
{
    void* groups[8];
    ListB3 list;
    virtual ~BSDecalPlacementVectorExtraData_DtorView();
};
// @fnv 0x00c63b40
// pdb: BSDecalPlacementVectorExtraData::~BSDecalPlacementVectorExtraData | BSDecalPVExtraData.obj | debug, call graph, medium
// pdb locals: i
BSDecalPlacementVectorExtraData_DtorView::~BSDecalPlacementVectorExtraData_DtorView()
{
    for (int i = 0; i < 8; i++)
    {
        if (groups[i])
        {
            void* p = groups[i];
            DeallocateNoThrow(DAT_011f6238, p);
        }
        groups[i] = 0;
    }
}
}  // namespace fnv_00c63b40

extern "C" int __cdecl rand();
inline void ScalePoint(NiPoint3& point, float scale)
{
    point.ScaleComponents(scale);
}
struct M68Q
{
    NiPoint3 FUN_004b4500(const NiPoint3& v) const;
};
struct NodeQ
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    M68Q k68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
    int unk7c;
    int unk80;
    int unk84;
    int unk88;
    NiPoint3 kPos;
};
struct CamQ
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
    int unk7c;
    int unk80;
    int unk84;
    int unk88;
    int unk8c;
    int unk90;
    int unk94;
    float f98;
};
inline void Dead3()
{
    int d1;
    int d2;
    int d3;
}
inline void Dead6()
{
    int d1;
    int d2;
    int d3;
    int d4;
    int d5;
    int d6;
}
inline float Rand01()
{
    return rand() / 32767.0;
}
// @fnv 0x00c62470
// src: COMMUNITY 0x00c62470
// pdb: BSPSysArrayEmitter::GetPointFromObject | BSPSysArrayEmitter.obj | retail, upstream name already matches, high
// pdb params: pObject, arPos, arVel
// pdb locals: pparent, fscale
void FUN_00c62390_cls::BSPSysArrayEmitter_GetPointFromObject(void* pObject, void* arPos, void* arVel)
{
    if (pObject)
    {
        NodeQ* pParent = *(NodeQ**)((char*)pObject + 0x18);
        if (GetMode() != 1 && pParent)
        {
            *(NiPoint3*)arPos = ((NodeQ*)pObject)->kPos.SubtractIntoVector(pParent->kPos);
            Dead3();
            *(NiPoint3*)arPos = pParent->kPos.FUN_00439e90(((NiPoint3*)arPos)->ApplyScaled(Rand01()));
            Dead6();
            if (unk10)
            {
                float fScale = ((CamQ*)unk10)->f98;
                if (fScale != 1.0 && fScale != 0.0)
                    ScalePoint(*(NiPoint3*)arPos, 1.0f / fScale);
            }
        }
        else
        {
            *(NiPoint3*)arPos = ((NodeQ*)pObject)->kPos;
            if (GetMode() == 1)
                *(NiPoint3*)arVel = ((NodeQ*)pObject)->k68.FUN_004b4500(*(NiPoint3*)arVel);
            Dead3();
        }
    }
    else
    {
        *(NiPoint3*)arPos = *(NiPoint3*)&DAT_011f426c;
    }
}

extern NiFixedString* DAT_012043ac;
// pdb: class PArrayPoint, size 0xc, bases: NiExtraData, 0 members
struct PArrayPoint : NiExtraData // src: EXE 0x010c361c (vtable; old: ExtraData850)
{
    PArrayPoint(const NiFixedString& kName) : NiExtraData(kName)
    {}
    virtual ~PArrayPoint();
};
// @fnv 0x00c61850
// src: COMMUNITY 0x00c61850
// pdb: PArrayPoint::PArrayPoint | BSPSysArrayEmitter.obj | debug, upstream name already matches, high, not renamed: the link is the existing name itself, so its spelling stays
PArrayPoint* __cdecl PArrayPoint_PArrayPoint()
{
    PArrayPoint* pkData = new PArrayPoint(*DAT_012043ac);
    pkData->SetName(DAT_011f49e0);
    return pkData;
}

struct FUN_00c656b0
{
    NiFixedString m_kName;
    NiFixedString m_kValue;
    ~FUN_00c656b0();
};

// @fnv 0x00c656b0
// pdb: BSAttachPointPair::`scalar deleting destructor' | BSAttachPoints.obj | debug, object-file run extension, low
FUN_00c656b0::~FUN_00c656b0()
{}

namespace fnv_00c618f0 {
extern MemoryManager DAT_011f6238;

extern char* DAT_0109b220;
extern const char str_010c36b0[];
char* __cdecl FUN_00a5b690(const char* text);
void __cdecl FormHeapFreeAndLog_00401030(void* buffer);

extern NiFixedString* DAT_012043ac;

// @fnv 0x00c618f0
// src: COMMUNITY 0x00c618f0
// pdb: PArrayPoint::InitSDM | BSPSysArrayEmitter.obj | retail, upstream name already matches, high
void PArrayPoint_InitSDM()
{
    DAT_012043ac = new NiFixedString(str_010c36b0);
}
}  // namespace fnv_00c618f0

extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(long volatile*);
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(long volatile*);
inline void S61_Pad1()
{
    int a;
}
inline void S61_Pad2()
{
    int a;
    int b;
}
inline void S61_Pad12()
{
    int a0;
    int a1;
    int a2;
    int a3;
    int a4;
    int a5;
    int a6;
    int a7;
    int a8;
    int a9;
    int a10;
    int a11;
}
struct RefObjV61
{
    virtual void Unk00();
    virtual void DeleteThis();
    long m_uiRefCount;
    void IncRefCount()
    {
        InterlockedIncrement(&m_uiRefCount);
    }
    void DecRefCount()
    {
        if (InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }
};
template <class T> class NiPointer61
{
  public:
    T* m_pObject;
    NiPointer61(T* object = 0)
    {
        m_pObject = object;
        if (m_pObject != 0)
            m_pObject->IncRefCount();
    }
    ~NiPointer61()
    {
        if (m_pObject != 0)
            m_pObject->DecRefCount();
    }
    operator T*() const
    {
        return m_pObject;
    }
};
typedef NiPointer61<RefObjV61> Ptr61;
struct CloneMap61
{
    bool FUN_00a53c30(void* key, void*& out);
};
struct Cloning61
{
    CloneMap61* m_pCloneMap;
};
struct PtrArray61
{
    void* vtbl;
    Ptr61* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned int GetSize() const
    {
        return m_usSize;
    }
    Ptr61& GetAt(unsigned int i)
    {
        return m_pBase[i];
    }
    void NiTArray_NiPointer_NiAVObject_NiTMallocInterface_NiPointer_NiAVObject_SetAt(unsigned int i, Ptr61& p);
    Ptr61 UpdateState_00c62d10(unsigned int i);
    void Compact();
};
struct Base61
{
    void FUN_00c31c90(Cloning61& c);
};
struct Emitter61 : Base61
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    PtrArray61 m_kArray;
    void BSPSysArrayEmitter_ProcessClone(Cloning61& arCloneData);
};

// @fnv 0x00c61cc0
// src: XBOX_PDB 0x00c61cc0
// pdb: BSPSysArrayEmitter::ProcessClone | BSPSysArrayEmitter.obj | retail, upstream name already matches, high
// pdb params: arCloneData
// pdb locals: bfound, pclone, pobj, I, inumBones, pdest, bcloned
void Emitter61::BSPSysArrayEmitter_ProcessClone(Cloning61& arCloneData)
{
    Base61::FUN_00c31c90(arCloneData);
    void* pkClone4;
    Emitter61* pkDest9;
    bool bCloned3 = arCloneData.m_pCloneMap->FUN_00a53c30(this, pkClone4);
    if (bCloned3)
    {
        pkDest9 = (Emitter61*)pkClone4;
        unsigned int uiCount4 = pkDest9->m_kArray.GetSize();
        unsigned int uiFound2 = 0;
        while (uiCount4--)
        {
            void* pkNew;
            S61_Pad2();
            bool bNewA = arCloneData.m_pCloneMap->FUN_00a53c30(pkDest9->m_kArray.GetAt(uiCount4), pkNew);
            if (bNewA)
            {
                uiFound2++;
                S61_Pad2();
                Ptr61 spNew3 = (RefObjV61*)pkNew;
                S61_Pad1();
                pkDest9->m_kArray.NiTArray_NiPointer_NiAVObject_NiTMallocInterface_NiPointer_NiAVObject_SetAt(uiCount4, spNew3);
            }
            else
            {
                pkDest9->m_kArray.UpdateState_00c62d10(uiCount4);
            }
        }
        S61_Pad12();
        if (uiFound2 != pkDest9->m_kArray.GetSize())
            pkDest9->m_kArray.Compact();
    }
}
