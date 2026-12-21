#include "../../../../include/NiLookAtInterpolator.h"
#include <float.h>
#include "../../../../include/NiAVObject.h"
#include "../../../../include/NiAVObjectPalette.h"
#include "../../../../include/NiRTTI.h"
#include "../../../../include/NiViewerStrings.h"
#include "../../../../include/NiInterpolator.h"
#include "../../../../include/NiPoint3.h"
#include "../../../../include/NiPoint3Unitize.h"
#include "../../../../include/NiQuaternion.h"
#include "../../../../include/NiQuatTransform.h"
#include "../../../../include/NiFixedString.h"
#include "../../../../include/NiObject.h"
#include "../../../../include/NiStream.h"
#include "../../../../include/NiTPointerMap.h"

// src/gamebryo2.2/corelibs/nianimation/nilookatinterpolator.cpp - unit created 2026-10-16 from the whole-binary attribution (360 source path: d:/_fallout3/platforms/common/code/gamebryo2.2/corelibs/nianimation/nilookatinterpolator.cpp).
// Functions are listed by their @fnv annotations; compile flags inferred from the PC code.

// @fnv 0x00a4be10
const NiRTTI* NiLookAtInterpolator::GetRTTI() const
{
    return &ms_RTTI;
}

// @fnv 0x00a4c5c0 is emitted by MSVC for the virtual destructor (sized NiMemObject delete).

// @fnv 0x00a4b8d0
// Resolves the named look-at target via the animation palette.
bool NiLookAtInterpolator::ResolveTargetObject(NiAVObjectPalette* pkPalette)
{
    if (m_pkLookAt)
        return true;
    NiAVObject* pkTarget = (NiAVObject*)pkPalette->FindAVObject((const NiFixedString&)m_kLookAtName);
    if (pkTarget)
    {
        m_pkLookAt = pkTarget;
        return true;
    }
    return false;
}

struct CloningProcess
{
    // Clone lookup 0x00a53c30 is also bound to NiTMapBase<NiTPointerAllocator<unsigned int>, NiObject*, NiObject*>::GetAt.
    NiTPointerMap<NiObject*, NiObject*>* m_pCloneMap;
};

// @fnv 0x00a4bb80
// pdb: NiLookAtInterpolator::ProcessClone | NiLookAtInterpolator.obj | retail, upstream name already matches, high
// pdb params: kCloning
// pdb locals: bCloned, pkClone, pkDest
void __thiscall NiLookAtInterpolator::ProcessClone(CloningProcess& kCloning)
{
    bool bCloned;
    NiObject* pkClone;
    NiLookAtInterpolator* pkDest;
    ((NiObject*)this)->NiObject::ProcessClone(kCloning);
    pkClone = 0;
    kCloning.m_pCloneMap->GetAt(this, pkClone);
    pkDest = (NiLookAtInterpolator*)pkClone;
    bCloned = kCloning.m_pCloneMap->GetAt((NiObject*)m_pkLookAt, pkClone);
    if (bCloned)
        pkDest->m_pkLookAt = (NiAVObject*)pkClone;
    else
        pkDest->m_pkLookAt = m_pkLookAt;
}

struct ObjType
{
    virtual void G0();
    virtual void G1();
    virtual void G2();
    virtual void G3();
    virtual void G4();
    virtual void G5();
    virtual void G6();
    virtual void G7();
    virtual void G8();
    virtual void G9();
    virtual void G10();
    virtual void G11();
    virtual void G12();
    virtual void G13();
    virtual void G14();
    virtual void G15();
    virtual void G16();
    virtual void G17();
    virtual void G18();
    virtual void G19();
    virtual void G20();
    virtual bool RegisterStreamables(NiStream*);
};
struct BaseInterp
{
    bool __thiscall BSTextureSet_RegisterStreamables(NiStream*);
};

// @fnv 0x00a4bbe0
// pdb: NiLookAtInterpolator::RegisterStreamables | NiLookAtInterpolator.obj | retail, upstream name already matches, high
// pdb params: kStream
// pdb locals: ui
bool __thiscall NiLookAtInterpolator::RegisterStreamables(NiStream& arStream)
{
    NiStream* kStream = &arStream;
    unsigned int ui;
    if (!((BaseInterp*)this)->BSTextureSet_RegisterStreamables(kStream))
        return false;
    for (ui = 0; ui < 3; ++ui)
    {
        ObjType* pkObj = ((ObjType**)m_aspInterpolators)[ui];
        if (pkObj)
        {
            if (!pkObj->RegisterStreamables(kStream))
                return false;
        }
    }
    kStream->RegisterFixedString(m_kLookAtName);
    return true;
}

// Placement construction uses the allocation already obtained from the game allocator.
inline void* operator new(size_t, NiLookAtInterpolator* p) throw() { return p; }

// @fnv 0x00a4c5a0
// src: EXE 0x00a4c5a0
// pdb: NiLookAtInterpolator::CreateObject | NiLookAtInterpolator.obj | retail, upstream name already matches, high
// pdb locals: pkObject
NiObject* __cdecl NiLookAtInterpolator::CreateObject()
{
    void* storage = NiMemObject::operator new(sizeof(NiLookAtInterpolator));
    return storage ? new (storage) NiLookAtInterpolator(0, 0, false) : nullptr;
}

// Iterates three pointers starting at offset 0x38 and calls v47 on each non-null one.
// @fnv 0x00a4b900
// pdb: NiLookAtInterpolator::Collapse | NiLookAtInterpolator.obj | retail, upstream name already matches, high
// pdb locals: ui
void NiLookAtInterpolator::Collapse()
{
    unsigned int ui;
    NiInterpolator** pp = m_aspInterpolators;
    for (ui = 3; ui > 0; --ui)
    {
        NiInterpolator* p = *pp;
        if (p)
            p->Collapse();
        pp++;
    }
}

// Calls the two-float virtual method on each of the three NiInterpolator pointers stored at offset 0x38, skipping null entries.
// @fnv 0x00a4b9f0
// pdb: NiLookAtInterpolator::GuaranteeTimeRange | NiLookAtInterpolator.obj | retail, object-file gap fill, high
// pdb params: fStartTime, fEndTime
// pdb locals: ui
void __thiscall NiLookAtInterpolator::SetActiveTimeRange(float fStartTime, float fEndTime)
{
    unsigned int ui;
    for (ui = 0; ui < 3; ui++)
    {
        NiInterpolator* p = m_aspInterpolators[ui];
        if (p)
            p->SetActiveTimeRange(fStartTime, fEndTime);
    }
}

// Slots 46 and 53 both use B606E0 in the PC look-at table.
bool NiLookAtInterpolator::IsTransformValueSupported() const
{
    return true;
}

bool NiLookAtInterpolator::AlwaysUpdate() const
{
    return true;
}

// @fnv 0x00a4b930
// pdb: NiLookAtInterpolator::GetActiveTimeRange | NiLookAtInterpolator.obj | retail, object-file gap fill, high
// pdb params: fBeginKeyTime, fEndKeyTime
// pdb locals: ui, fBegin, fEnd
void NiLookAtInterpolator::GetInterpolatorTimeRange(float& fBeginKeyTime, float& fEndKeyTime) const
{
    float a;
    float b;
    fBeginKeyTime = FLT_MAX;
    fEndKeyTime = -FLT_MAX;
    NiInterpolator* const* pp = m_aspInterpolators;
    unsigned int n = 3;
    do
    {
        NiInterpolator* item = *pp;
        if (item != 0)
        {
            item->GetInterpolatorTimeRange(a, b);
            if (a != b)
            {
                if (fBeginKeyTime > a)
                    fBeginKeyTime = a;
                if (fEndKeyTime < b)
                    fEndKeyTime = b;
            }
        }
        ++pp;
    } while (--n != 0);
    if (fBeginKeyTime == FLT_MAX && fEndKeyTime == -FLT_MAX)
    {
        fBeginKeyTime = 0.0f;
        fEndKeyTime = 0.0f;
    }
}

// @fnv 0x00a4bae0
// pdb: NiLookAtInterpolator::SetUpDependencies | NiLookAtInterpolator.obj | retail, object-file gap fill, high
// pdb locals: pcName
bool NiLookAtInterpolator::SetUpDependencies()
{
    const char* pcName = m_pkLookAt->m_kName.m_kHandle;
    if (pcName)
    {
        SetLookAtName(NiFixedString(pcName));
        m_pkLookAt = nullptr;
        return true;
    }
    SetLookAtName(DAT_011f49e0);
    return false;
}

struct A4BC40Transform
{
    bool operator==(const A4BC40Transform& kOther) const;

    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
};

// The shared interpolator lacks the IsEqual override at 0x00ba87d0.
class A4BC40Base
{
  public:
    bool BaseIsEqual(NiObject* apObject);
};

// @fnv 0x00a4bc40
// pdb: NiLookAtInterpolator::IsEqual | NiLookAtInterpolator.obj | retail, upstream name already matches, high
// pdb params: pkObject
// pdb locals: pkDest, ui, pkDestInterp, pkInterp
bool NiLookAtInterpolator::IsEqual(NiObject* apObject) const
{
    NiObject* pkObject = apObject;
    if (!((A4BC40Base*)this)->BaseIsEqual(pkObject))
        return false;

    const NiLookAtInterpolator* pkData = (const NiLookAtInterpolator*)pkObject;
    if (m_uFlags != pkData->m_uFlags)
        return false;

    if ((m_pkLookAt && !pkData->m_pkLookAt) || (!m_pkLookAt && pkData->m_pkLookAt))
        return false;
    if (m_pkLookAt && pkData->m_pkLookAt && !((const NiObject*)m_pkLookAt)->IsEqual((NiObject*)pkData->m_pkLookAt))
        return false;

    if (!((const A4BC40Transform&)m_kTransformValue == (const A4BC40Transform&)pkData->m_kTransformValue))
        return false;

    for (unsigned int i = 0; i < 3; i++)
    {
        const NiObject* pkKey = m_aspInterpolators[i];
        NiObject* pkOtherKey = pkData->m_aspInterpolators[i];
        if ((pkKey && !pkOtherKey) || (!pkKey && pkOtherKey))
            return false;
        if (pkKey && pkOtherKey && !pkKey->IsEqual(pkOtherKey))
            return false;
    }
    return true;
}

// @fnv 0x00a4c5e0
// pdb: NiLookAtInterpolator::CreateClone | NiLookAtInterpolator.obj | retail, object-file gap fill, high
// pdb params: kCloning
// pdb locals: pkObject
NiObject* NiLookAtInterpolator::MakeClone(CloningProcess& kCloning)
{
    NiLookAtInterpolator* allocated = static_cast<NiLookAtInterpolator*>(NiLookAtInterpolator::operator new(0x44));
    NiLookAtInterpolator* node = allocated ? ::new (allocated) NiLookAtInterpolator(0, 0, 0) : 0;
    CopyMembers_00a4c4b0(node, kCloning);
    return node;
}

// @fnv 0x00a4c780
// pdb: NiLookAtInterpolator::GetViewerStrings | NiLookAtInterpolator.obj | retail, string-set bridge, high
// pdb params: pkStrings
// pdb locals: ui
void NiLookAtInterpolator::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiInterpolator::GetViewerStrings(pkStrings);
    AppendViewerString(*pkStrings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    AppendViewerString(*pkStrings, NiGetViewerString_00a7d5a0("m_pkLookAt", m_pkLookAt));
    m_kTransformValue.GetViewerStrings(pkStrings);
    for (NiInterpolator* child : m_aspInterpolators)
        if (child)
            child->GetViewerStrings(pkStrings);
}

// Assigns kName's handle to the interpolator's name field, incrementing the new string's refcount and decrementing the old one's.
// @fnv 0x00eea6d0
// src: COMMUNITY 0x00eea6d0
// pdb: NiLookAtInterpolator::SetLookAtName | NiLookAtInterpolator.obj | debug, upstream name already matches, high
// pdb params: kName
void NiLookAtInterpolator::SetLookAtName(const NiFixedString& kName)
{
    GlobalStringHandle handle = kName.m_kHandle;
    if (m_kLookAtName.m_kHandle != handle)
    {
        NiGlobalStringTable::IncRefCount(handle);
        NiGlobalStringTable::DecRefCount(m_kLookAtName.m_kHandle);
        m_kLookAtName.m_kHandle = handle;
    }
}

// LoadBinary: base interpolator data, flags, the linked object, the name, the transform and three linked interpolators.

extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(long volatile* plAddend);
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(long volatile* plAddend);

class C630RefObject
{
  public:
    virtual void Unk00();
    virtual void DeleteThis();

    void IncRefCount()
    {
        InterlockedIncrement(&m_lRefCount);
    }
    void DecRefCount()
    {
        if (InterlockedDecrement(&m_lRefCount) == 0)
            DeleteThis();
    }

    long m_lRefCount;
};

template <class T> class C630Pointer
{
  public:
    C630Pointer& operator=(T* pObject)
    {
        if (m_pObject != pObject)
        {
            if (m_pObject != 0)
                m_pObject->DecRefCount();
            m_pObject = pObject;
            if (m_pObject != 0)
                m_pObject->IncRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class C630BinaryStream
{
  public:
    int unk00;
    unsigned int m_uiStreamFlags;
    unsigned int(__cdecl* m_pfnRead)(C630BinaryStream* pkThis, void* pvBuffer, unsigned int uiBytes,
                                     unsigned int* puiComponentSizes, unsigned int uiNumComponents);

    unsigned int BinaryRead(void* pvBuffer, unsigned int uiTotalBytes, unsigned int* puiComponentSizes,
                            unsigned int uiNumComponents)
    {
        unsigned int uiBytesRead = m_pfnRead(this, pvBuffer, uiTotalBytes, puiComponentSizes, uiNumComponents);
        m_uiStreamFlags += uiBytesRead;
        return uiBytesRead;
    }
};

template <class T> inline void C630LoadBinary(C630BinaryStream& kStream, T& rValue)
{
    unsigned int uiSize = sizeof(T);
    kStream.BinaryRead(&rValue, sizeof(T), &uiSize, 1);
}

// These stream accessors preserve the original binary layout.
inline unsigned int NiStream::GetFileVersion() const
{
    return *(const unsigned int*)((const char*)this + 0xD8);
}

inline NiBinaryStream* NiStream::GetBinaryStream()
{
    return *(NiBinaryStream**)((char*)this + 0x24C);
}

inline WriteStream* NiStream::GetWriter()
{
    return *(WriteStream**)((char*)this + 0x250);
}

// Loads the blend from the stream: base interpolator data, flags, target, name (version-dependent), transform, and three ref objects.
// @fnv 0x00a4c630
// pdb: NiLookAtInterpolator::LoadBinary | NiLookAtInterpolator.obj | retail, upstream name already matches, high
// pdb params: kStream
// pdb locals: ui
void NiLookAtInterpolator::LoadBinary(NiStream& arStream)
{
    NiStream& kStream = arStream;
    NiInterpolator::LoadBinary(kStream);

    C630LoadBinary(*(C630BinaryStream*)kStream.GetBinaryStream(), m_uFlags);
    m_pkLookAt = (NiAVObject*)kStream.DeserializeObject();
    if (kStream.GetFileVersion() < 0x14010001)
        kStream.ReadFixedString(m_kLookAtName);
    else
        kStream.ReadStringTableEntry(m_kLookAtName);
    m_kTransformValue.LoadBinary(kStream);

    for (unsigned int i = 0; i < 3; i++)
        ((C630Pointer<C630RefObject>*)m_aspInterpolators)[i] = (C630RefObject*)kStream.DeserializeObject();
}

struct BinaryOutput341
{
    void* state;
    unsigned int position;
    void* read;
    unsigned int(__cdecl* write)(BinaryOutput341*, const void*, unsigned int, unsigned int*, unsigned int);
    unsigned int Write(const void* data, unsigned int length, unsigned int* sizes, unsigned int count)
    {
        unsigned int bytes = write(this, data, length, sizes, count);
        position += bytes;
        return bytes;
    }
};
template <class T> inline void SaveBinary341(BinaryOutput341& output, const T& value)
{
    unsigned int size = sizeof(T);
    output.Write(&value, sizeof(T), &size, 1);
}
// The shared interpolator lacks the SaveBinary override at 0x00a724d0.
struct Interpolator341
{
    void NiInterpolator_LinkObject(NiStream*);
};

// Serializes the LookAt's flags, target link, target name, transform and three interpolator links to the stream.
// @fnv 0x00a4c700
// pdb: NiLookAtInterpolator::SaveBinary | NiLookAtInterpolator.obj | retail, upstream name already matches, high
// pdb params: kStream
// pdb locals: ui
void NiLookAtInterpolator::SaveBinary(NiStream& kStream)
{
    NiStream* stream = &kStream;
    ((Interpolator341*)this)->NiInterpolator_LinkObject(stream);
    SaveBinary341(*(BinaryOutput341*)stream->GetWriter(), m_uFlags);
    stream->SaveLinkID(reinterpret_cast<const NiObject*>(m_pkLookAt));
    stream->SerializeString((const char*)&m_kLookAtName);
    m_kTransformValue.SaveBinary(stream);
    for (unsigned int i = 0; i < 3; ++i)
        stream->SaveLinkID(reinterpret_cast<const NiObject*>(m_aspInterpolators[i]));
}

#include <windows.h>
struct S_00a4ba30_Ref
{
    virtual void v00();
    virtual void v01();
    LONG unk04;
};

struct S_00a4ba30_Ptr
{
    S_00a4ba30_Ref* m_p;
    operator NiInterpolator*() const
    {
        return (NiInterpolator*)m_p;
    }
    S_00a4ba30_Ptr& operator=(S_00a4ba30_Ref* p)
    {
        S_00a4ba30_Ref* old = m_p;
        if (old != p)
        {
            if (old)
            {
                if (!InterlockedDecrement(&old->unk04))
                    old->v01();
            }
            m_p = p;
            if (p)
                InterlockedIncrement(&p->unk04);
        }
        return *this;
    }
};

// Calls FUN_00a57050 with the two floats, then assigns each non-null unk38[i] entry's v50 result to the corresponding entry in r.
// @fnv 0x00a4ba30
// pdb: NiLookAtInterpolator::GetSequenceInterpolator | NiLookAtInterpolator.obj | retail, object-file gap fill, high
// pdb params: fStartTime, fEndTime
// pdb locals: pkSeqInterp, ui
NiInterpolator* __thiscall NiLookAtInterpolator::CloneForTimeRange(float fStartTime, float fEndTime)
{
    NiLookAtInterpolator* pResult = (NiLookAtInterpolator*)NiInterpolator::CloneForTimeRange(fStartTime, fEndTime);
    for (int i = 0; i < 3; i++)
    {
        if (((S_00a4ba30_Ptr*)m_aspInterpolators)[i])
            ((S_00a4ba30_Ptr*)pResult->m_aspInterpolators)[i] = (S_00a4ba30_Ref*)((NiInterpolator*)((S_00a4ba30_Ptr*)m_aspInterpolators)[i])->CloneForTimeRange(fStartTime, fEndTime);
    }
    return pResult;
}

// @fnv 0x00a4bcf0
// pdb: NiLookAtInterpolator::NiLookAtInterpolator | NiLookAtInterpolator.obj | retail, upstream name already matches, high
// pdb params: pkLookAt, eAxis, bFlip
NiLookAtInterpolator::NiLookAtInterpolator(unsigned int pkLookAt, unsigned int eAxis, bool bFlip)
    : m_uFlags(0), m_pkLookAt(reinterpret_cast<NiAVObject*>(pkLookAt)), m_aspInterpolators{}
{
    m_uFlags = static_cast<unsigned short>((eAxis << 1) | (bFlip ? 1u : 0u));
}

extern "C" void _ReadWriteBarrier(void);
const float DAT_01015f5c = -3.4028234663852886e38f;
const float DAT_01017d00 = 0.0010000000474974513f;
const float DAT_01098c00 = 1.0010000467300415f;
const double DAT_01098bf8 = 0.9990000128746033;
const float DAT_01098bf0 = -1.0010000467300415f;
const double DAT_01098be8 = -0.9990000128746033;
const double DAT_010241b0 = -3.4028234663852886e38;
struct LookNode;
struct LookVector
{
    float x, y, z;
    const float& GetX() const
    {
        return x;
    }
    const float& GetY() const
    {
        return y;
    }
    const float& GetZ() const
    {
        return z;
    }
    LookVector()
    {}
    LookVector(float a, float b, float c)
    {
        x = a;
        y = b;
        z = c;
    }
    LookVector operator+(const LookVector& v) const
    {
        LookVector result;
        const float* left = &x;
        const float* right = &v.x;
        for (int i = 0; i < 3; i++)
            (&result.x)[i] = left[i] + right[i];
        return result;
    }
    LookVector operator-(const LookVector& v) const
    {
        LookVector result;
        result.x = x - v.x;
        result.y = y - v.y;
        result.z = z - v.z;
        return result;
    }
    LookVector operator-() const
    {
        return LookVector(-x, -y, -z);
    }
    LookVector operator*(float k) const
    {
        LookVector result;
        result.x = x * k;
        result.y = y * k;
        result.z = z * k;
        return result;
    }
    LookVector& operator-=(const LookVector& v)
    {
        x -= v.x;
        y -= v.y;
        z -= v.z;
        return *this;
    }
    float SquaredLength() const
    {
        return x * x + y * y + z * z;
    }
    LookVector Cross(const LookVector& v) const
    {
        return LookVector(y * v.GetZ() - z * v.GetY(), z * v.GetX() - x * v.GetZ(), x * v.GetY() - y * v.GetX());
    }
};
struct LookMatrix
{
    float m00, m01, m02, m10, m11, m12, m20, m21, m22;
    LookVector FUN_004b4500(const LookVector&) const;
    LookMatrix FUN_00a588a0(const LookMatrix&) const;
    LookMatrix FUN_0043f8d0(const LookMatrix&) const;
    void FUN_004a0c90(float);
    void Identity()
    {
        m00 = 1.0f;
        m01 = 0.0f;
        m02 = 0.0f;
        m10 = 0.0f;
        m12 = 0.0f;
        m20 = 0.0f;
        m21 = 0.0f;
        m11 = 1.0f;
        m22 = 1.0f;
    }
    void Column0(const LookVector& v)
    {
        m00 = v.x;
        m10 = v.y;
        m20 = v.z;
    }
    void Column1(const LookVector& v)
    {
        m01 = v.x;
        m11 = v.y;
        m21 = v.z;
    }
    void Column2(const LookVector& v)
    {
        m02 = v.x;
        m12 = v.y;
        m22 = v.z;
    }
};
struct LookQuaternion
{
    float w, x, y, z;
    void FUN_00a6df40(const LookMatrix&);
};
struct LookTransform
{
    LookVector translation;
    LookQuaternion rotation;
    float scale;
    void Invalid()
    {
        translation.x = DAT_01015f5c;
        rotation.x = DAT_01015f5c;
        scale = DAT_01015f5c;
    }
    bool IsInvalid() const
    {
        return scale == DAT_010241b0 && rotation.x == DAT_010241b0 && translation.x == DAT_010241b0;
    }
};
struct LookNode
{
    int unk00, unk04, unk08, unk0C, unk10, unk14;
    LookNode* parent;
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
    LookVector localPosition;
    float localScale;
    LookMatrix worldRotation;
    LookVector worldPosition;
    float worldScale;
};
extern const LookMatrix DAT_011a9448;

inline void NiQuatTransform::MakeInvalid()
{
    m_kTranslate = DAT_01015f5c;
    qy = DAT_01015f5c;
    m_fScale = DAT_01015f5c;
}
inline bool NiQuatTransform::IsInvalid() const
{
    return m_fScale == DAT_010241b0 && qy == DAT_010241b0 && m_kTranslate == DAT_010241b0;
}

// Computes the look-at transform for a node by calculating world position, orientation toward target, and optional roll/scale, storing the result in output.
// @fnv 0x00a4bec0
// pdb: NiLookAtInterpolator::Update | NiLookAtInterpolator.obj | retail, object-file gap fill, high
// pdb params: fTime, pkInterpTarget, kValue
// pdb locals: kParentWorldRot, kTargetWorldPos, pkParent, kLocalTranslate, pkScaleInterp, pkTranslateInterp, kQuatValue, kMyWorldPos, pkTarget, kRot, kAt, pkRollInterp, kRight, kUp, fDot, fRoll, roll, fScale
bool NiLookAtInterpolator::UpdateTransform(float fTime, NiObjectNET* pkInterpTarget, NiQuatTransform& kValue)
{
    LookNode* apNode = (LookNode*)pkInterpTarget;
    LookTransform& apTransform = (LookTransform&)kValue;
    LookNode* target = (LookNode*)m_pkLookAt;
    if (!target)
    {
        apTransform.Invalid();
        m_kTransformValue.MakeInvalid();
        return false;
    }
    LookVector vTargetPosition = target->worldPosition;
    LookNode* parent = apNode->parent;
    LookVector localPosition;
    if (m_aspInterpolators[0])
    {
        if (!m_aspInterpolators[0]->UpdatePoint3(fTime, (NiObjectNET*)apNode, (NiPoint3&)localPosition))
        {
            m_kTransformValue.MakeInvalid();
            return false;
        }
        (LookVector&)m_kTransformValue.m_kTranslate = localPosition;
    }
    else
        localPosition = apNode->localPosition;
    LookMatrix mParentRotation;
    LookVector worldPosition;
    if (parent)
    {
        mParentRotation = parent->worldRotation;
        float parentScale = parent->worldScale;
        worldPosition = parent->worldPosition + mParentRotation.FUN_004b4500(localPosition) * parentScale;
    }
    else
    {
        mParentRotation = DAT_011a9448;
        worldPosition = localPosition;
    }
    LookVector vDirection = vTargetPosition - worldPosition;
    LookMatrix rotation;
    if (vDirection.SquaredLength() < DAT_01017d00)
        rotation.Identity();
    else
    {
        FnvMath::UnitizeComponents(vDirection.x, vDirection.y, vDirection.z);
        LookVector vUp;
        float projection;
        if ((vDirection.z < DAT_01098c00 && vDirection.z > DAT_01098bf8) ||
            (vDirection.z > DAT_01098bf0 && vDirection.z < DAT_01098be8))
        {
            vUp = {NiPoint3::UNIT_Y.x, NiPoint3::UNIT_Y.y, NiPoint3::UNIT_Y.z};
            projection = vDirection.y;
        }
        else
        {
            vUp = {NiPoint3::UNIT_Z.x, NiPoint3::UNIT_Z.y, NiPoint3::UNIT_Z.z};
            projection = vDirection.z;
        }
        vUp -= vDirection * projection;
        FnvMath::UnitizeComponents(vUp.x, vUp.y, vUp.z);
        if (!bool(m_uFlags & 1))
            vDirection = -vDirection;

        LookVector vRight;
        vRight = vUp.Cross(vDirection);
        switch ((m_uFlags >> 1) & 3)
        {
        case 0:
            rotation.Column0(vDirection);
            rotation.Column1(vUp);
            rotation.Column2(-vRight);
            break;
        case 1:
            rotation.Column0(vRight);
            rotation.Column1(vDirection);
            rotation.Column2(-vUp);
            break;
        case 2:
            rotation.Column0(vRight);
            rotation.Column1(vUp);
            rotation.Column2(vDirection);
            break;
        }
        rotation = mParentRotation.FUN_00a588a0(rotation);
        if (m_aspInterpolators[1])
        {
            float angle;
            if (!m_aspInterpolators[1]->UpdateFloat(fTime, (NiObjectNET*)apNode, angle))
            {
                m_kTransformValue.MakeInvalid();
                return false;
            }
            LookMatrix mRollRotation;
            mRollRotation.FUN_004a0c90(-angle);
            rotation = rotation.FUN_0043f8d0(mRollRotation);
        }
    }
    LookQuaternion qRotation;
    qRotation.FUN_00a6df40(rotation);
    (LookQuaternion&)m_kTransformValue.m_kRotate = qRotation;
    _ReadWriteBarrier();
    if (m_aspInterpolators[2])
    {
        float amount;
        if (!m_aspInterpolators[2]->UpdateFloat(fTime, (NiObjectNET*)apNode, amount))
        {
            m_kTransformValue.MakeInvalid();
            return false;
        }
        m_kTransformValue.m_fScale = amount;
    }
    if (m_kTransformValue.IsInvalid())
    {
        apTransform.Invalid();
        return false;
    }
    apTransform = (const LookTransform&)m_kTransformValue;
    m_fLastTime = fTime;
    return true;
}

// @fnv 0x00a4c4b0
// src: XBOX_PDB 0x00a4c4b0
// pdb: NiLookAtInterpolator::CopyMembers | NiLookAtInterpolator.obj | retail, object-file gap fill, high
// pdb params: pkDest, kCloning
// pdb locals: ui
void __thiscall NiLookAtInterpolator::CopyMembers_00a4c4b0(NiLookAtInterpolator* pkDest, CloningProcess& kCloning)
{
    NiObject::CopyMemberData(pkDest, kCloning);
    pkDest->m_uFlags = m_uFlags;
    pkDest->m_pkLookAt = m_pkLookAt;
    pkDest->SetLookAtName(DAT_011f49e0);
    pkDest->m_kTransformValue = m_kTransformValue;
    if (m_aspInterpolators[0])
        pkDest->SetTranslateInterpolator(static_cast<NiInterpolator*>(m_aspInterpolators[0]->Clone()));
    if (m_aspInterpolators[1])
        pkDest->SetRollInterpolator(static_cast<NiInterpolator*>(m_aspInterpolators[1]->Clone()));
    if (m_aspInterpolators[2])
        pkDest->SetScaleInterpolator(static_cast<NiInterpolator*>(m_aspInterpolators[2]->Clone()));
}
