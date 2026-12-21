#include "../../include/NiGlobalStringTable.h"
#include "../../include/NiFloatKey.h"
#include "../../include/BSMultiTargetTreadTransfController.h"
#include "../../include/NiPositionCallbacks.h"
#include "../../include/NiPayloadCallbacks.h"
#include "../../include/NiTrackStorage.h"
#include "../../include/NiTrackStream.h"
#include "NiBoolTrack.h"
#include "../../include/NiNoInterpKeys.h"
#include "../../include/NiTransformKeys.h"
#include <cstring>
#include <initializer_list>
extern int DAT_011f3d20;
extern int DAT_011f3c90;
extern int DAT_011f3c00;
extern int DAT_011f3b70;
extern int DAT_011f3ae0;
extern int DAT_011f3780;
extern int DAT_011f3810;


// src/staging/blk_00a20000_o2.cpp - STAGING unit created 2026-10-16 by stage_units.py for functions with no attributed unit
// (128 KB address window, o2 code style). Not a real source path: move functions to their real units once identified.

#include <string.h>
// Constructor-free position and tangent payloads use PointStorage; Vec3 constructs objects.
#include "PointStorage.h"
#include "../../include/NiAnimationKey.h"
#include "../../include/NiPoint3.h"
#include "../../include/NiBinaryStream.h"
#include <cstddef>
#include "../../include/NiFloatInterpolator.h"
#include "../../include/NiKeyBasedInterpolator.h"
#include "../../include/NiPathInterpolator.h"
#include "../../include/NiPathFrame.h"
#include "../../include/NiQuaternion.h"
#include "../../include/NiTMapBase.h"
#include "../../include/NiTPointerMap.h"
#include "../../include/NiTStringPointerMap.h"
#include "../../include/NiColorA.h"

#include "../../include/MemoryManager.h"
#include "../../include/NiColor.h"
#include "../../include/NiStream.h"
// NiStreamStandInW_blk_00a20000_o2: local type (was include/NiStreamStandInW.h, which had no evidence of one real class); no method of it is bound to a named game function

struct NiStreamStandInW_blk_00a20000_o2
{
public:
    char _000[0x250];
    NiBinaryStream* m_pBackingStream;
};
#include "../../include/NiTFixedStringMap_NiAVObject___.h"
#include "../../include/NiPoint3.h"

inline NiPoint3::NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
inline NiPoint3 NiPoint3::operator+(const NiPoint3& pt) const { return NiPoint3((x + pt.x), (y + pt.y), (z + pt.z)); }
inline NiPoint3 NiPoint3::operator-(const NiPoint3& pt) const { return NiPoint3((x - pt.x), (y - pt.y), (z - pt.z)); }
inline NiPoint3 NiPoint3::operator*(float fScalar) const { return NiPoint3(x * fScalar, y * fScalar, z * fScalar); }
inline NiPoint3 operator*(float fScalar, const NiPoint3& pt) { return NiPoint3(fScalar * pt.x, fScalar * pt.y, fScalar * pt.z); }

inline unsigned int NiBinaryStream::BinaryRead(void* buffer, unsigned int bytes, unsigned int* sizes, unsigned int count)
{
    unsigned int read = m_pfnRead(this, buffer, bytes, sizes, count);
    m_uiAbsoluteCurrentPos += read;
    return read;
}

inline unsigned int NiBinaryStream::BinaryWrite(const void* buffer, unsigned int bytes, unsigned int* sizes, unsigned int count)
{
    unsigned int written = m_pfnWrite(this, buffer, bytes, sizes, count);
    m_uiAbsoluteCurrentPos += written;
    return written;
}

template <class T> inline void NiBinaryStream::Read(T& value)
{
    unsigned int size = sizeof(T);
    BinaryRead(&value, sizeof(T), &size, 1);
}

inline unsigned int NiBinaryStream::Read(void* value, unsigned int bytes)
{
    unsigned int size = bytes;
    return BinaryRead(value, bytes, &size, 1);
}

inline void NiBinaryStream::Write(void* value, unsigned int bytes)
{
    unsigned int size = bytes;
    BinaryWrite(value, bytes, &size, 1);
}

inline void NiBinaryStream::Write(void* value)
{
    unsigned int size = 4;
    BinaryWrite(value, 4, &size, 1);
}

inline float NiQuaternion::Dot(const NiQuaternion& p, const NiQuaternion& q)
{
    return (p.m_fX * q.m_fX) + p.m_fW * q.m_fW + p.m_fY * q.m_fY + p.m_fZ * q.m_fZ;
}

// @fnv 0x00a26f80
// src: GAMEBRYO_LIB 0x00a26f80
void NiBezFloatKey_Copy(float* afDest, const float* afSrc)
{
    afDest[0] = afSrc[0];
    afDest[1] = afSrc[1];
    afDest[2] = afSrc[2];
    afDest[3] = afSrc[3];
}

// @fnv 0x00a27470
void __cdecl NiNoInterp::Position(float, const NiAnimationKey*, const NiAnimationKey*, void* out)
{
    std::memcpy(out, &NiPoint3::ZERO, sizeof(NiPoint3));
}

extern "C" void __cdecl NiEulerRotKey_LoadBinary(void*, void*);

// Calls ReadBlockEntries for each of c elements, passing a and successive 0x48-byte records starting at b.
// @fnv 0x00a2a0e0
// src: GAMEBRYO_LIB 0x00a2a0e0
// pdb: NiEulerRotKey::SaveToStream | NiEulerRotKey.obj | retail, upstream name already matches, high
// pdb params: stream, pkKeys, uiNumKeys
// pdb locals: pkEulerRotKeys, ui
void __cdecl NiEulerRotKey_SaveToStream(void* stream, void* pkKeys, unsigned int uiNumKeys)
{
    for (unsigned int i = 0; i < uiNumKeys; ++i)
        NiEulerRotKey_LoadBinary(stream, (char*)pkKeys + i * 0x48);
}

extern MemoryManager g_memoryManager;

// @fnv 0x00a2a600
// src: COMMUNITY 0x00a2a600
// pdb: NiStepPosKey::DeleteArray | NiStepPosKey.obj | debug, upstream name already matches, high
// pdb params: pkKeyArray
// pdb locals: pkStepPosKeyArray
void NiStepPosKey_DeleteArray(void* pkKeyArray)
{
    if (pkKeyArray)
        g_memoryManager.Deallocate((char*)pkKeyArray - 4);
}

// @fnv 0x00a2bb60
void __cdecl NiTrackSampling::SaveTCBPosition(NiStream& stream, void* data, unsigned count)
{
    auto* keys = static_cast<TCBPositionKey*>(data);
    for (unsigned i = 0; i < count; ++i) {
        auto& key = keys[i];
        NiTrackStream::WriteTCBPosition(stream, key);
    }
}

// @fnv 0x00a2cc10
void __cdecl NiTrackSampling::CopyStepBool(void* dest, const void* source)
{
    // The three bytes following the Boolean are padding, not part of its value.
    std::memmove(dest, source, sizeof(float) + sizeof(unsigned char));
}

// @fnv 0x00a2d1e0
void CopyFloat2(float* dst, const float* src)
{
    *dst = *src;
    dst[1] = src[1];
}

extern int DAT_011f49e0;
void __stdcall FUN_00a312d0(int, int, int, int, int);
// @fnv 0x00a31680
// src: GUESS 0x00a31680 (confidence: low)
void __cdecl Object_ForwardCall_00a31680()
{
    FUN_00a312d0((int)&DAT_011f49e0, (int)&DAT_011f49e0, (int)&DAT_011f49e0, (int)&DAT_011f49e0, (int)&DAT_011f49e0);
}

// @fnv 0x00a3ea40
void NiPathInterpolator::SetConstantVelocityData()
{
    if (m_uFlags & 1)
    {
        m_fTotalLength = CalcTotalLength();
        m_uFlags &= ~1u;
    }
}

void* _memmove(void* d, const void* s, unsigned int n);


void NiInterpScalar_AdjustBezier(float p0, float t0, float* tan0, float p1, float t1, float* tan1, float t, float p, float* a, float* b);

// @fnv 0x00a282a0
bool __cdecl NiTrackSampling::InsertBezierPosition(float time, void** data, unsigned* count)
{
    return InsertKey<BezierPositionKey>(time, data, count,
        [=](BezierPositionKey* keys, unsigned i, const void* old, unsigned n) {
            const auto value = Position(time, old, NiAnimationKey::BEZKEY, n, sizeof(BezierPositionKey));
            auto& cur = keys[i];
            cur.time = time;
            cur.pos = {value.x, value.y, value.z};
            cur.in = cur.out = {};
            if (i && i < n) {
                auto& prev = keys[i - 1];
                auto& next = keys[i + 1];
                for (auto axis : {&PointStorage::x, &PointStorage::y, &PointStorage::z}) {
                    NiInterpScalar_AdjustBezier(prev.pos.*axis, prev.time, &(prev.out.*axis),
                        next.pos.*axis, next.time, &(next.in.*axis), time, cur.pos.*axis,
                        &(cur.in.*axis), &(cur.out.*axis));
                }
            }
        }, FillBezierPosition);
}

// @fnv 0x00a291d0
void __cdecl NiNoInterp::Boolean(float, const NiAnimationKey*, const NiAnimationKey*, void* out)
{
    // PC 011F367D is the zero-initialized bool default.
    *static_cast<unsigned char*>(out) = 0;
}


// Calls Set on the object with each element of c multiplied by b, then returns the object.
// @fnv 0x00a2bc90
// pdb: operator* | NiTCBRotKey.obj | debug, call graph, medium
// pdb params: c, q
NiQuaternion* ScaleAndApply(NiQuaternion* apObject, float afScale, const float* afValues)
{
    apObject->SetValues(afScale * afValues[0], afScale * afValues[1], afScale * afValues[2], afScale * afValues[3]);
    return apObject;
}

// Copies seven consecutive floats from src to dst.
// @fnv 0x00a2c5d0
void CopyFloat7(float* dst, const float* src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
}


struct FUN_00a30880_T { void ClearTargets(); };
struct HolderBase { void FUN_00a2e620(); };
// Partial view of the owning NiControllerManager, not a map.
class NiControllerSequence;
struct ControllerManagerStorage {
    char pad[0x34];
    HolderBase h1;
    unsigned short usSize1;
    void** pp1;
    unsigned short unk3c;
    unsigned short usSize2;
    char pad40[0x10];
    // NiControllerManager ctor 0x00a2eed0 stores base vftable 0x01096124
    // and final NiTStringPointerMap<NiControllerSequence*> vftable 0x01096260.
    NiTStringPointerMap<NiControllerSequence*> map;
    void ClearEntries();
};
// Iterates the pp1 array up to usSize2, calls ReleaseItems and zeroes offset 0x40 on each entry, then calls FUN_00a2e620 and RemoveAll on the embedded holders.
// @fnv 0x00a2e9a0
// pdb: NiControllerManager::RemoveAllSequences | NiControllerManager.obj | retail, object-file run extension, low
// pdb locals: ui, pkSequence
void ControllerManagerStorage::ClearEntries()
{
    unsigned int i = 0;
    if (i < usSize2) {
        do {
            FUN_00a30880_T* t = (FUN_00a30880_T*)pp1[i];
            if (t) {
                t->ClearTargets();
                *(unsigned int*)((char*)t + 0x40) = 0;
            }
            i++;
        } while (i < usSize2);
    }
    ((HolderBase*)((char*)this + 0x34))->FUN_00a2e620();
    map.RemoveAll();
}

// @fnv 0x00a2ae10
void __cdecl NiTrackSampling::CopyTCBPosition(void* dest, const void* source)
{
    std::memmove(dest, source, sizeof(TCBPositionKey));
}

struct FUN_00a29a70 {
    float a, b, c, d;
    float e, f, g;
    char h, i, j;
    float k, l, m;
    float n, o, p;
    float q, r, s;
    FUN_00a29a70();
};
// @fnv 0x00a29a70
FUN_00a29a70::FUN_00a29a70()
{
    ((NiQuaternion*)((char*)this + 4))->SetValues(0.0f, 0.0f, 0.0f, 0.0f);
    *(unsigned int*)((char*)this + 0x14) = 0;
    *(unsigned int*)((char*)this + 0x18) = 0;
    *(unsigned int*)((char*)this + 0x1c) = 0;
    *(unsigned int*)((char*)this + 0x30) = 0;
    *(unsigned int*)((char*)this + 0x34) = 0;
    *(unsigned int*)((char*)this + 0x38) = 0;
    *(unsigned int*)((char*)this + 0x20) = 0;
    *(unsigned int*)((char*)this + 0x24) = 0;
    *(unsigned int*)((char*)this + 0x28) = 0;
    *(unsigned int*)((char*)this + 0x3c) = 0;
    *(unsigned int*)((char*)this + 0x40) = 0;
    *(unsigned int*)((char*)this + 0x44) = 0;
    *(char*)((char*)this + 0x2c) = 0;
    *(char*)((char*)this + 0x2d) = 0;
    *(char*)((char*)this + 0x2e) = 0;
}

// Stores seven function pointers into seven global tables at the slot computed from a and b.
// @fnv 0x00a2baa0
// src: GUESS 0x00a2baa0 (confidence: medium)
void __cdecl Object_SetKeyFunctionTables(int a, int b)
{
    unsigned int idx = (b + a * 6) * 4;
    *(void**)((int)&DAT_011f3d20 + idx) = (void*)NiTCBPosKey_ComputeMaxCurvature;
    *(void**)((int)&DAT_011f3c90 + idx) = (void*)NiTCBPosKey_Interpolate;
    *(void**)((int)&DAT_011f3c00 + idx) = (void*)NiTCBPosKey_InterpolateD1;
    *(void**)((int)&DAT_011f3b70 + idx) = (void*)NiTCBPosKey_InterpolateD2;
    *(void**)((int)&DAT_011f3ae0 + idx) = (void*)NiTrackSampling::EqualTCBPosition;
    *(void**)((int)&DAT_011f3780 + idx) = (void*)NiTrackSampling::FillTCBPosition;
    *(void**)((int)&DAT_011f3810 + idx) = (void*)NiTrackSampling::InsertTCBPosition;
}

struct FUN_00a2ceb0_cls {
    float pad;
    float x, y, z, w;
    FUN_00a2ceb0_cls& Clear();
};

// @fnv 0x00a2ceb0
FUN_00a2ceb0_cls& FUN_00a2ceb0_cls::Clear() {
    w = z = y = x = 0.0f;
    return *this;
}

extern unsigned char DAT_01096968;
typedef int (__stdcall *FnInterlockedDecrement)(void*);
extern FnInterlockedDecrement DAT_00fdf1c4;
struct FUN_00a31260_StandIn {
    void* p0;
    void* p1;
    void* p2;
    unsigned char b3;
    unsigned char b4;
    void ReleaseReferencedObjectsAndResetFlags();
};
// Releases p0 and p1 via an interlocked decrement and virtual destructor when the count reaches zero, then clears p2 and sets b3/b4.
// @fnv 0x00a31260
// src: GUESS 0x00a31260 (confidence: medium)
// pdb: NiControllerSequence::InterpArrayItem::AreValuesClear | NiControllerSequence.obj | debug, object-file run extension, low
void FUN_00a31260_StandIn::ReleaseReferencedObjectsAndResetFlags()
{
    FnInterlockedDecrement pfnDecrement = DAT_00fdf1c4;
    void* obj;
    obj = p0;
    if (obj) {
        if (pfnDecrement((char*)obj + 4) == 0)
            ((void (__thiscall*)(void*))(*(void***)obj)[1])(obj);
        p0 = 0;
    }
    obj = p1;
    if (obj) {
        if (pfnDecrement((char*)obj + 4) == 0)
            ((void (__thiscall*)(void*))(*(void***)obj)[1])(obj);
        p1 = 0;
    }
    p2 = 0;
    b3 = DAT_01096968;
    b4 = 0xff;
}

struct FUN_00a30700_T {
    void* p0;
    void* p1;
    void ReleaseRefs();
};

// @fnv 0x00a30700
// pdb: NiControllerSequence::InterpArrayItem::~InterpArrayItem | NiControllerSequence.obj | debug, object-file run extension, low
void FUN_00a30700_T::ReleaseRefs()
{
    FnInterlockedDecrement fn = DAT_00fdf1c4;
    void* p;

    p = p1;
    if (p)
    {
        if (fn((char*)p + 4) == 0)
        {
            void** vt = *(void***)p;
            ((void (__thiscall*)(void*))vt[1])(p);
        }
    }

    p = p0;
    if (p)
    {
        if (fn((char*)p + 4) == 0)
        {
            void** vt = *(void***)p;
            ((void (__thiscall*)(void*))vt[1])(p);
        }
    }
}

// @fnv 0x00a27430
void NiTrackStream::ReadPosition(NiStream& stream, float& time, float& x, float& y, float& z)
{
    ReadTime(stream, time);
    Read(stream, x);
    Read(stream, y);
    Read(stream, z);
}

extern int DAT_011f3d20;
extern int DAT_011f3c90;
extern int DAT_011f3c00;
extern int DAT_011f3b70;
extern int DAT_011f3ae0;
extern int DAT_011f3780;
extern int DAT_011f3810;

// @fnv 0x00a28620
// src: XBOX_RETAIL_PDB 0x00a28620
// pdb: NiBezPosKey::RegisterSupportedFunctions | NiBezPosKey.obj | retail, object-file gap fill, high
// pdb params: eContent, eType
void NiBezPosKey_RegisterSupportedFunctions(int eContent, int eType)
{
    int iVar1 = (eType + eContent * 6) * 4;
    *(void**)((char*)&DAT_011f3d20 + iVar1) = (void*)NiBezPosKey_ComputeMaxCurvature;
    *(void**)((char*)&DAT_011f3c90 + iVar1) = (void*)NiBezPosKey_Interpolate;
    *(void**)((char*)&DAT_011f3c00 + iVar1) = (void*)NiBezPosKey_InterpolateD1;
    *(void**)((char*)&DAT_011f3b70 + iVar1) = (void*)NiBezPosKey_InterpolateD2;
    *(void**)((char*)&DAT_011f3ae0 + iVar1) = (void*)NiTrackSampling::EqualBezierPosition;
    *(void**)((char*)&DAT_011f3780 + iVar1) = (void*)NiTrackSampling::FillBezierPosition;
    *(void**)((char*)&DAT_011f3810 + iVar1) = (void*)NiTrackSampling::InsertBezierPosition;
}

// @fnv 0x00a291a0
bool __cdecl NiNoInterp::EqualBool(const void* left, const void* right)
{
    return EqualPrefix<1>(left, right) &&
           static_cast<const unsigned char*>(left)[sizeof(float)] ==
           static_cast<const unsigned char*>(right)[sizeof(float)];
}

// NiColorA does not yet declare LoadBinary; preserve its original member-call ABI.
extern "C" void NiColorA_LoadBinary();

// @fnv 0x00a29640
// The raw input format is identical for WXYZ and RGBA; no Snap on input.
void NiTrackStream::ReadFour(NiStream& stream, float& time, float (&value)[4])
{
    ReadTime(stream, time);
    for (float& component : value)
        Read(stream, component);
}

struct SStream;
struct SObj;
void __cdecl WriteFloatToStream(SStream*, SObj*);

// Calls WriteFloatToStream for each of c SObj entries starting at b, advancing 8 bytes per entry.
// @fnv 0x00a2d230
// src: COMMUNITY 0x00a2d230
// pdb: NiAnimationKey::SaveToStream | NiAnimationKey.obj | debug, upstream name already matches, high
// pdb params: stream, pkKeys, uiNumKeys
void __cdecl NiAnimationKey_SaveToStream(SStream* stream, SObj* pkKeys, unsigned int uiNumKeys)
{
    if (uiNumKeys > 0) {
        SObj* d = pkKeys;
        unsigned int n = uiNumKeys;
        do {
            WriteFloatToStream(stream, d);
            d = (SObj*)((char*)d + 8);
        } while (--n);
    }
}

namespace fnv_00a2d5b0 {
extern unsigned int DAT_011f3d20;
extern unsigned int DAT_011f3c90;
extern unsigned int DAT_011f3c00;
extern unsigned int DAT_011f3b70;
extern unsigned int DAT_011f3ae0;
extern unsigned int DAT_011f3780;
extern unsigned int DAT_011f3810;

// Fills the seven function-pointer tables at index (param_2 + param_1 * 6) * 4 with the given handler addresses.
// @fnv 0x00a2d5b0
// src: GUESS 0x00a2d5b0 (confidence: medium)
// pdb: NiStepPosKey::RegisterSupportedFunctions | NiStepPosKey.obj | retail, object-file run extension, low
// pdb params: eContent, eType
void NiStepPosKey_InterpolateD1_RegisterSevenKeyHandlers(int param_1, int param_2)
{
    int iVar1 = (param_2 + param_1 * 6) * 4;
    *(void**)((char*)&DAT_011f3d20 + iVar1) = (void*)&NiNoInterp::Curvature;
    *(void**)((char*)&DAT_011f3c90 + iVar1) = (void*)&::NiStepPosKey_Interpolate;
    *(void**)((char*)&DAT_011f3c00 + iVar1) = (void*)&::NiStepPosKey_InterpolateD1;
    *(void**)((char*)&DAT_011f3b70 + iVar1) = (void*)&::NiNoInterp::Position;
    *(void**)((char*)&DAT_011f3ae0 + iVar1) = (void*)&Object_AreDataEqual_Thunk;
    *(void**)((char*)&DAT_011f3780 + iVar1) = (void*)&NiNoInterp::Fill;
    *(void**)((char*)&DAT_011f3810 + iVar1) = (void*)&NiTrackSampling::InsertStepPosition;
}
}  // namespace fnv_00a2d5b0


extern int DAT_01096114;
extern void __cdecl _NiFree(void*);
extern MemoryManager _g_memoryManager;

struct FUN_00a2e790_StandIn : public NiTFixedStringMap_NiAVObject___ {
    void* p;
    void* DestroyFixedStringMap(unsigned char deleting);
};

// @fnv 0x00a2e790
void* FUN_00a2e790_StandIn::DestroyFixedStringMap(unsigned char deleting)
{
    *(void**)this = (void*)&DAT_01096114;
    RemoveAll();
    _NiFree(p);
    if (deleting & 1)
        _g_memoryManager.Deallocate(this);
    return this;
}

// @fnv 0x00a39120
// src: GUESS 0x00a39120 (confidence: medium)
// pdb: NiQuaternion::operator* | NiBlendAccumTransformInterpolator.obj | debug, call graph, medium
// pdb params: c
NiQuaternion NiQuaternion::ScaleFourComponents(float scale) const
{
    return *this * scale;
}

// @fnv 0x00a26b00
bool __cdecl NiNoInterp::EqualFloat(const void* left, const void* right)
{
    return EqualPrefix<2>(left, right);
}

typedef void (__thiscall *Fn_00a26fa0_cb)(void *);

// Walks a strided array backwards: the callback is invoked with
// pBase + step*(count-1) down to pBase, one element per step.
// @fnv 0x00a26fa0
void __stdcall ApplyCallbackBackwards(char *pBase, int iStride, int nCount, Fn_00a26fa0_cb pFn)
{
    pBase += iStride * nCount;
    while (--nCount >= 0) {
        pBase -= iStride;
        pFn(pBase);
    }
}

// @fnv 0x00a27040
void* __cdecl NiTrackSampling::AllocateBasicPosition(unsigned count)
{
    return AllocateNumericKeys<LinearPositionKey>(count);
}

extern MemoryManager g_memoryManager;

void* _memmove(void* d, const void* s, unsigned int n);

struct BezFloatKey {
    float time;
    float value;
    float inTan;
    float outTan;
    ~BezFloatKey() {}
    static void* operator new[](unsigned int n) { return g_memoryManager.Allocate(n); }
    static void operator delete[](void* p, unsigned int) { g_memoryManager.Deallocate(p); }
};

void NiInterpScalar_AdjustBezier(float p0, float t0, float* tan0, float p1, float t1, float* tan1, float t, float p, float* a, float* b);

// Inserts a new BezFloatKey at fTime into the key array, reallocating it, interpolating the value, and recomputing tangents for neighbouring keys.
// @fnv 0x00a27080
// src: GUESS 0x00a27080 (confidence: medium)
bool Object_InsertBezierFloatKey(float fTime, BezFloatKey*& pkKeys, unsigned int& uiNumKeys)
{
    unsigned int uiInsertIndex;
    BezFloatKey* pkOld = pkKeys;
    if (NiAnimationKey::FindKeyIndex(fTime, pkOld, uiNumKeys, uiInsertIndex, 16))
    {

    BezFloatKey* pkNewKeys = new BezFloatKey[uiNumKeys + 1];
    _memmove(pkNewKeys, pkOld, uiInsertIndex * 16);
    if (uiNumKeys > uiInsertIndex)
        _memmove((char*)pkNewKeys + uiInsertIndex * 16 + 16, (char*)pkOld + uiInsertIndex * 16,
                 (uiNumKeys - uiInsertIndex) * 16);

    float fValue = NiFloatKey::GetValueAtTime(fTime, pkOld, NiAnimationKey::BEZKEY, uiNumKeys, 16);
    BezFloatKey* pkNew = (BezFloatKey*)((char*)pkNewKeys + uiInsertIndex * 16);
    pkNew->time = fTime;
    pkNew->value = fValue;
    pkNew->inTan = 0.0f;
    pkNew->outTan = 0.0f;

    if (uiInsertIndex != 0 && uiInsertIndex != uiNumKeys)
    {
        BezFloatKey* pkPrev = (BezFloatKey*)((char*)pkNewKeys + (uiInsertIndex - 1) * 16);
        BezFloatKey* pkNext = (BezFloatKey*)((char*)pkNewKeys + (uiInsertIndex + 1) * 16);
        float fPrevValue = pkPrev->value;
        float fPriorKeyTime = pkPrev->time;
        float fPrevOutTan = pkPrev->outTan;
        float fNextValue = pkNext->value;
        float fNextTime = pkNext->time;
        float fNextInTan = pkNext->inTan;
        float fInTan, fOutTan;
        NiInterpScalar_AdjustBezier(fPrevValue, fPriorKeyTime, &fPrevOutTan, fNextValue, fNextTime, &fNextInTan,
                     fTime, fValue, &fInTan, &fOutTan);
        pkPrev->outTan = fPrevOutTan;
        pkNew->inTan = fInTan;
        pkNew->outTan = fOutTan;
        pkNext->inTan = fNextInTan;
    }

    uiNumKeys++;
    if (pkOld)
        g_memoryManager.Deallocate((unsigned int*)pkOld - 1);
    pkKeys = pkNewKeys;
    return true;
    }
    return false;
}

class A27250Heap {
public:
    void* Allocate(unsigned int uiSize);
};




class A27250Stream {
public:
    int unk000;
    int unk004; int unk008; int unk00C; int unk010; int unk014; int unk018; int unk01C; int unk020; int unk024; int unk028; int unk02C; int unk030;
    int unk034; int unk038; int unk03C; int unk040; int unk044; int unk048; int unk04C; int unk050; int unk054; int unk058; int unk05C; int unk060;
    int unk064; int unk068; int unk06C; int unk070; int unk074; int unk078; int unk07C; int unk080; int unk084; int unk088; int unk08C; int unk090;
    int unk094; int unk098; int unk09C; int unk0A0; int unk0A4; int unk0A8; int unk0AC; int unk0B0; int unk0B4; int unk0B8; int unk0BC; int unk0C0;
    int unk0C4; int unk0C8; int unk0CC; int unk0D0; int unk0D4; int unk0D8; int unk0DC; int unk0E0; int unk0E4; int unk0E8; int unk0EC; int unk0F0;
    int unk0F4; int unk0F8; int unk0FC; int unk100; int unk104; int unk108; int unk10C; int unk110; int unk114; int unk118; int unk11C; int unk120;
    int unk124; int unk128; int unk12C; int unk130; int unk134; int unk138; int unk13C; int unk140; int unk144; int unk148; int unk14C; int unk150;
    int unk154; int unk158; int unk15C; int unk160; int unk164; int unk168; int unk16C; int unk170; int unk174; int unk178; int unk17C; int unk180;
    int unk184; int unk188; int unk18C; int unk190; int unk194; int unk198; int unk19C; int unk1A0; int unk1A4; int unk1A8; int unk1AC; int unk1B0;
    int unk1B4; int unk1B8; int unk1BC; int unk1C0; int unk1C4; int unk1C8; int unk1CC; int unk1D0; int unk1D4; int unk1D8; int unk1DC; int unk1E0;
    int unk1E4; int unk1E8; int unk1EC; int unk1F0; int unk1F4; int unk1F8; int unk1FC; int unk200; int unk204; int unk208; int unk20C; int unk210;
    int unk214; int unk218; int unk21C; int unk220; int unk224; int unk228; int unk22C; int unk230; int unk234; int unk238; int unk23C; int unk240;
    int unk244; int unk248;
    NiBinaryStream* m_pUnderlyingStream;
};

template <class T>
inline void A27250BinaryStreamLoad(NiBinaryStream& kIstr, T* pValue, unsigned int uiNumEls = 1)
{
    unsigned int uiSize = sizeof(T);
    kIstr.BinaryRead(pValue, uiNumEls * uiSize, &uiSize, 1);
}

template <class T>
inline void A27250LoadBinary(A27250Stream& kStream, T& value)
{
    A27250BinaryStreamLoad(*kStream.m_pUnderlyingStream, &value);
}

class A27250FloatKey {
public:
    ~A27250FloatKey();

    static void* operator new[](unsigned int uiSize)
    {
        return reinterpret_cast<A27250Heap&>(g_memoryManager).Allocate(uiSize);
    }

    void LoadBinary(A27250Stream& kStream);

    float m_fTime;
    float m_fValue;
    float m_fForwardTangent;
    float m_fBackwardTangent;
};

// Allocates an array of uiNumKeys float keys, loads each key via LoadBinary plus its two extra floats from kStream, and returns the array.
// @fnv 0x00a27250
A27250FloatKey* LoadFloatKeys(A27250Stream& kStream, unsigned int uiNumKeys)
{
    A27250FloatKey* pkKeys = new A27250FloatKey[uiNumKeys];
    for (unsigned int i = 0; i < uiNumKeys; i++) {
        pkKeys[i].LoadBinary(kStream);
        A27250LoadBinary(kStream, pkKeys[i].m_fForwardTangent);
        A27250LoadBinary(kStream, pkKeys[i].m_fBackwardTangent);
    }
    return pkKeys;
}

// @fnv 0x00a27450
void NiTrackStream::WritePosition(NiStream& stream, const float& time, const float& x, const float& y, const float& z)
{
    WriteTime(stream, time);
    Write(stream, x);
    Write(stream, y);
    Write(stream, z);
}

// @fnv 0x00a27b60
void __cdecl NiTrackSampling::CopyBezierPosition(void* dest, const void* source)
{
    std::memmove(dest, source, sizeof(BezierPositionKey));
}

// @fnv 0x00a27bd0
bool __cdecl NiTrackSampling::EqualBezierPosition(const void* left, const void* right)
{
    // Only time, position and the two tangents participate, not the six cached terms.
    return NiNoInterp::EqualPrefix<offsetof(BezierPositionKey, extra) / sizeof(float)>(left, right);
}

struct DynamicMemoryAllocator {
    void* Allocate(unsigned int auiSize);
    void Free(void* apMem);
};

extern "C" DynamicMemoryAllocator DAT_011f6238;

// @fnv 0x00a27c40
void* __cdecl NiTrackSampling::AllocateBezierPosition(unsigned count)
{
    return AllocateNumericKeys<BezierPositionKey>(count);
}

// @fnv 0x00a27c80
// pdb: NiBezPosKey::Interpolate | NiBezPosKey.obj | debug, object-file run extension, low
// pdb params: fTime, pKey0, pKey1, pResult
// pdb locals: pBezKey0
void __cdecl NiBezPosKey_Interpolate(float time, const NiAnimationKey* first, const NiAnimationKey*, void* output)
{
    const auto& key = *reinterpret_cast<const BezierPositionKey*>(first);
    const auto sample = [&](float position, float tangent, unsigned axis) {
        return position + time * (tangent + time * (key.extra[axis] + time * key.extra[axis + 3]));
    };
    const PointStorage value{sample(key.pos.x, key.out.x, 0), sample(key.pos.y, key.out.y, 1), sample(key.pos.z, key.out.z, 2)};
    std::memcpy(output, &value, sizeof(value));
}

// @fnv 0x00a27d60
// src: GAMEBRYO_LIB 0x00a27d60
// pdb: NiBezPosKey::InterpolateD1 | NiBezPosKey.obj | debug, upstream name already matches, high
void __cdecl NiBezPosKey_InterpolateD1(float time, const NiAnimationKey* first, const NiAnimationKey*, void* output)
{
    const auto& key = *reinterpret_cast<const BezierPositionKey*>(first);
    const float scaled = 3.f * time;
    const auto derivative = [&](float tangent, unsigned axis) {
        const float quadratic = 2.f * key.extra[axis];
        const float cubic = scaled * key.extra[axis + 3];
        return tangent + time * (quadratic + cubic);
    };
    const PointStorage result{derivative(key.out.x, 0), derivative(key.out.y, 1), derivative(key.out.z, 2)};
    std::memcpy(output, &result, sizeof(result));
}

// @fnv 0x00a27e40
// src: GAMEBRYO_LIB 0x00a27e40
// pdb: NiBezPosKey::InterpolateD2 | NiBezPosKey.obj | debug, upstream name already matches, high
void __cdecl NiBezPosKey_InterpolateD2(float time, const NiAnimationKey* first, const NiAnimationKey*, void* output)
{
    const auto& key = *reinterpret_cast<const BezierPositionKey*>(first);
    const float scaled = 6.f * time;
    const PointStorage result{2.f * key.extra[0] + scaled * key.extra[3],
                              2.f * key.extra[1] + scaled * key.extra[4],
                              2.f * key.extra[2] + scaled * key.extra[5]};
    std::memcpy(output, &result, sizeof(result));
}

// @fnv 0x00a281e0
void* __cdecl NiTrackSampling::LoadBezierPosition(NiStream& stream, unsigned count)
{
    return NiTrackStream::Load<BezierPositionKey>(stream, count, AllocateBezierPosition,
        [](NiStream& input, BezierPositionKey& key) {
            NiTrackStream::ReadPosition(input, key.time, key.pos.x, key.pos.y, key.pos.z);
            for (auto* point : {&key.in, &key.out}) {
                NiTrackStream::Read(input, point->x);
                NiTrackStream::Read(input, point->y);
                NiTrackStream::Read(input, point->z);
            }
        });
}

// @fnv 0x00a28260
void __cdecl NiTrackSampling::SaveBezierPosition(NiStream& stream, void* data, unsigned count)
{
    auto* keys = static_cast<BezierPositionKey*>(data);
    for (unsigned i = 0; i < count; ++i) {
        auto& key = keys[i];
        NiTrackStream::WritePosition(stream, key.time, key.pos.x, key.pos.y, key.pos.z);
        for (const auto* point : {&key.in, &key.out}) {
            NiTrackStream::Write(stream, point->x);
            NiTrackStream::Write(stream, point->y);
            NiTrackStream::Write(stream, point->z);
        }
    }
}

// @fnv 0x00a286e0
void __cdecl NiNoInterp::Rotation(float, const TimedRotationKey*, const TimedRotationKey*, NiQuaternion* out)
{
    std::memcpy(out, &NiQuaternion::IDENTITY, sizeof(*out));
}

// @fnv 0x00a28720
void NiTrackStream::WriteRotation(NiStream& stream, const float& time, float (&rotation)[4])
{
    WriteTime(stream, time);
    // 00A6E4A0 snaps the live WXYZ before the first component transfer.
    // Record storage is float[4], not a constructed NiQuaternion.
    NiQuaternion q(rotation[0], rotation[1], rotation[2], rotation[3]);
    q.Snap();
    rotation[0] = q.m_fW;
    rotation[1] = q.m_fX;
    rotation[2] = q.m_fY;
    rotation[3] = q.m_fZ;
    for (const float& component : rotation)
        Write(stream, component);
}

// @fnv 0x00a289b0
// NiRotKey::GenInterpDefault. Clamp only outside the track, not on exact endpoints.
NiQuaternion NiTrackSampling::Rotation(float time, const void* keys, NiAnimationKey::KeyType type,
                                        unsigned count, unsigned char stride)
{
    if (!count)
        return NiQuaternion::IDENTITY;
    auto* first = static_cast<TimedRotationKey*>(const_cast<void*>(keys));
    if (time < first->GetTime())
        return first->m_kRotationValue;
    auto* last = reinterpret_cast<const TimedRotationKey*>(
        static_cast<const unsigned char*>(keys) + (count - 1) * stride);
    if (time > last->GetTime())
        return last->m_kRotationValue;

    unsigned cursor = 0;
    return TimedRotationKey::InterpolatePosition(time, first, type, count, cursor, stride);
}

// @fnv 0x00a28a80
bool __cdecl NiNoInterp::EqualRotation(const void* left, const void* right)
{
    return EqualPrefix<5>(left, right);
}

// @fnv 0x00a28d40
void __cdecl NiTrackSampling::CopyBezierRotation(void* dest, const void* source)
{
    std::memmove(dest, source, sizeof(BezierRotationKey));
}

// The registry stores float arrays, not constructed NiQuaternion objects.
static NiQuaternion KeyQuaternion(const float* v)
{
    return NiQuaternion(v[0], v[1], v[2], v[3]);
}

// @fnv 0x00a28d90
void __cdecl NiBezRotKey_Interpolate(float t, const TimedRotationKey* first,
                                    const TimedRotationKey* second, NiQuaternion* out)
{
    const auto& p = *reinterpret_cast<const BezierRotationKey*>(first);
    const auto& q = *reinterpret_cast<const BezierRotationKey*>(second);
    out->Squad(t, KeyQuaternion(p.rotation), KeyQuaternion(p.intermediate),
               KeyQuaternion(q.intermediate), KeyQuaternion(q.rotation));
}

static void StoreKeyQuaternion(float* values, const NiQuaternion& q)
{
    values[0] = q.m_fW;
    values[1] = q.m_fX;
    values[2] = q.m_fY;
    values[3] = q.m_fZ;
}

// @fnv 0x00a28dc0
void __cdecl NiTrackSampling::FillBezierRotation(void* data, unsigned count, unsigned char stride)
{
    if (count < 2)
        return;
    FillRotations(data, count, stride);
    auto* keys = static_cast<BezierRotationKey*>(data);
    for (unsigned i = 0; i < count; ++i) {
        const auto& previous = keys[i ? i - 1 : i];
        const auto& next = keys[i + 1 < count ? i + 1 : i];
        StoreKeyQuaternion(keys[i].intermediate, NiQuaternion::Intermediate(
            KeyQuaternion(previous.rotation), KeyQuaternion(keys[i].rotation), KeyQuaternion(next.rotation)));
    }
}

// @fnv 0x00a28ea0
bool __cdecl NiTrackSampling::EqualBezierRotation(const void* left, const void* right)
{
    return NiNoInterp::EqualPrefix<sizeof(BezierRotationKey) / sizeof(float)>(left, right);
}

// @fnv 0x00a28ed0
void __cdecl NiTrackSampling::SaveBezierRotation(NiStream& stream, void* data, unsigned count)
{
    auto* keys = static_cast<BezierRotationKey*>(data);
    for (unsigned i = 0; i < count; ++i) {
        auto& key = keys[i];
        NiTrackStream::WriteRotation(stream, key.time, key.rotation);
    }
}

// @fnv 0x00a291f0
void __cdecl RegisterCurveOps(int content, int type)
{
    const unsigned slot = content * FnvKeys::Modes + type;
    NiNoInterp::Set(slot, FnvKeys::Curvature, NiNoInterp::Curvature);
    NiNoInterp::Set(slot, FnvKeys::Interpolate, NiNoInterp::Boolean);
    NiNoInterp::Set(slot, FnvKeys::Derivative1, NiNoInterp::Boolean);
    NiNoInterp::Set(slot, FnvKeys::Derivative2, NiNoInterp::Boolean);
    NiNoInterp::Set(slot, FnvKeys::Equal, NiNoInterp::EqualBool);
    NiNoInterp::Set(slot, FnvKeys::Fill, NiNoInterp::Fill);
    FnvKeys::registry.functions[FnvKeys::Insert][slot] = nullptr;
}

struct FUN_00a29550_stream;
typedef int (__cdecl *FUN_00a29550_fn)(FUN_00a29550_stream*, int, int, int*, int);
struct FUN_00a29550_stream {
    unsigned int unk00;
    int m_04;
    unsigned int unk08;
    FUN_00a29550_fn m_0c;
};
struct FUN_00a29550_owner {
    unsigned int unk000;
    unsigned int unk004;
    unsigned int unk008;
    unsigned int unk00C;
    unsigned int unk010;
    unsigned int unk014;
    unsigned int unk018;
    unsigned int unk01C;
    unsigned int unk020;
    unsigned int unk024;
    unsigned int unk028;
    unsigned int unk02C;
    unsigned int unk030;
    unsigned int unk034;
    unsigned int unk038;
    unsigned int unk03C;
    unsigned int unk040;
    unsigned int unk044;
    unsigned int unk048;
    unsigned int unk04C;
    unsigned int unk050;
    unsigned int unk054;
    unsigned int unk058;
    unsigned int unk05C;
    unsigned int unk060;
    unsigned int unk064;
    unsigned int unk068;
    unsigned int unk06C;
    unsigned int unk070;
    unsigned int unk074;
    unsigned int unk078;
    unsigned int unk07C;
    unsigned int unk080;
    unsigned int unk084;
    unsigned int unk088;
    unsigned int unk08C;
    unsigned int unk090;
    unsigned int unk094;
    unsigned int unk098;
    unsigned int unk09C;
    unsigned int unk0A0;
    unsigned int unk0A4;
    unsigned int unk0A8;
    unsigned int unk0AC;
    unsigned int unk0B0;
    unsigned int unk0B4;
    unsigned int unk0B8;
    unsigned int unk0BC;
    unsigned int unk0C0;
    unsigned int unk0C4;
    unsigned int unk0C8;
    unsigned int unk0CC;
    unsigned int unk0D0;
    unsigned int unk0D4;
    unsigned int unk0D8;
    unsigned int unk0DC;
    unsigned int unk0E0;
    unsigned int unk0E4;
    unsigned int unk0E8;
    unsigned int unk0EC;
    unsigned int unk0F0;
    unsigned int unk0F4;
    unsigned int unk0F8;
    unsigned int unk0FC;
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
    unsigned int unk1E4;
    unsigned int unk1E8;
    unsigned int unk1EC;
    unsigned int unk1F0;
    unsigned int unk1F4;
    unsigned int unk1F8;
    unsigned int unk1FC;
    unsigned int unk200;
    unsigned int unk204;
    unsigned int unk208;
    unsigned int unk20C;
    unsigned int unk210;
    unsigned int unk214;
    unsigned int unk218;
    unsigned int unk21C;
    unsigned int unk220;
    unsigned int unk224;
    unsigned int unk228;
    unsigned int unk22C;
    unsigned int unk230;
    unsigned int unk234;
    unsigned int unk238;
    unsigned int unk23C;
    unsigned int unk240;
    unsigned int unk244;
    unsigned int unk248;
    unsigned int unk24C;
    FUN_00a29550_stream* m_250;
};

// @fnv 0x00a29550
// src: GUESS 0x00a29550 (confidence: low)
// pdb: NiStreamSaveBinary<unsigned char> | BSValueNode.obj | debug, call graph, medium
// pdb params: kStream, value
int __cdecl Runtime_UpdateState_00a29550(int apOwner, int a2) {
    FUN_00a29550_stream* s = reinterpret_cast<FUN_00a29550_owner*>(apOwner)->m_250;
    FUN_00a29550_fn fn = s->m_0c;
    apOwner = 1;
    int r = fn(s, a2, 1, &apOwner, 1);
    s->m_04 += r;
    return r;
}

// @fnv 0x00a29660
void NiTrackStream::WriteColor(NiStream& stream, const TrackColorKey& key)
{
    WriteTime(stream, key.time);
    for (const float& component : key.color)
        Write(stream, component);
}

// Reconstruction of UpdateArrayElements (0x00a29e40, 189 bytes).
//
// The original does two things:
//
//  1) If the caller's "already initialised" flag is still zero it lazily
//     allocates one element of the game's FUN_00a29a70 object through the
//     global memory manager and hands the pointer back to the caller.
//     The allocation is the game's array-new support: the memory manager
//     returns 0x4c bytes (the 0x48 byte element plus a 4 byte element count
//     that is stored in front of the element) and the vector constructor
//     iterator then runs the element constructor on it.
//     The iterator is the non-EH four argument one (it pops its own
//     arguments), which is why the expansion is written out here instead of
//     using a `new[]` expression: with /EHsc the compiler would emit the
//     five argument EH flavour plus an exception handling frame.
//
//  2) It then walks the three parallel three-element groups of the object
//     (int at +0x14, int at +0x20, int at +0x30, int at +0x3c), and for every
//     group with a non-zero count it calls the handler taken from the table
//     at 0x011f3810 with (time, &value, &count), then writes the (possibly
//     modified) values back and clears the fourth group.

struct FNV_Inner { float v[4]; };

struct FNV_Obj {
    int       unk00;
    FNV_Inner inner;
    int       m14[3];
    int       m20[3];
    char      m2c[3];
    int       m30[3];
    int       m3c[3];
};

typedef bool (__cdecl *FNV_CbFn)(float, int*, int*);
extern FNV_CbFn g_fnv_cb_011f3810[];

// The game's vector constructor iterator: it calls the element constructor
// (a plain function pointer, the object pointer travels in ECX) once per
// element.  It pops its own four arguments.
extern "C" void __stdcall FNV_array_ctor_iterator(void* base, unsigned int size, unsigned int count, void* ctor);

// The element constructor of the allocated object.
extern "C" void __cdecl FNV_element_ctor(void* self);

// @fnv 0x00a29e40
// src: XBOX_RETAIL_PDB 0x00a29e40
// pdb: NiEulerRotKey::Insert | NiEulerRotKey.obj | retail, object-file gap fill, high
// pdb params: fTime, pkKeys, uiNumKeys
// pdb locals: bInsertedKey, pkEulerKey, i, uiNumFloatKeys, pkFloatKeys, eFloatType, fnInsert
bool NiEulerRotKey_Insert(float fTime, void** pkKeys, int* uiNumKeys)
{
    if (*uiNumKeys == 0) {
        FNV_Obj* p;
        void* block = g_memoryManager.Allocate(0x4c);
        if (block) {
            *(int*)block = 1;                      // element count cookie
            p = (FNV_Obj*)((char*)block + 4);       // the element itself
            FNV_array_ctor_iterator(p, 0x48, 1, (void*)&FNV_element_ctor);
        } else {
            p = 0;
        }
        *pkKeys = p;
        *uiNumKeys = 1;
    }
    FNV_Obj* arr = (FNV_Obj*)*pkKeys;
    char flag = 0;
    for (unsigned int i = 0; i < 3; i++) {
        unsigned char c = (unsigned char)i;
        int f = arr->m30[c];
        int n = arr->m14[c];
        if (n) {
            FNV_CbFn fn = g_fnv_cb_011f3810[arr->m20[c]];
            bool r = fn(fTime, &f, &n);
            if (r) flag = 1;
            arr->m14[c] = n;
            arr->m30[c] = f;
            arr->m3c[c] = 0;
        }
    }
    return flag;
}



class A29F00Stream {
public:
    int unk000;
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
    unsigned int m_uiFileVersion;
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
    int unk1E4;
    int unk1E8;
    int unk1EC;
    int unk1F0;
    int unk1F4;
    int unk1F8;
    int unk1FC;
    int unk200;
    int unk204;
    int unk208;
    int unk20C;
    int unk210;
    int unk214;
    int unk218;
    int unk21C;
    int unk220;
    int unk224;
    int unk228;
    int unk22C;
    int unk230;
    int unk234;
    int unk238;
    int unk23C;
    int unk240;
    int unk244;
    int unk248;
    NiBinaryStream* m_pUnderlyingStream;
};

template <class T>
inline void A29F00BinaryStreamLoad(NiBinaryStream& kIstr, T* pValue, unsigned int uiNumEls = 1)
{
    unsigned int uiSize = sizeof(T);
    kIstr.BinaryRead(pValue, uiNumEls * uiSize, &uiSize, 1);
}

template <class T>
inline void A29F00LoadBinary(A29F00Stream& kStream, T& value)
{
    A29F00BinaryStreamLoad(*kStream.m_pUnderlyingStream, &value);
}

typedef void* (__cdecl *A29F00LoadFunc)(A29F00Stream& kStream, unsigned int uiNumKeys);

extern unsigned char DAT_011f3758[];
extern A29F00LoadFunc DAT_011f3db0[];

class A29F00KeyData {
public:
    void NiEulerRotKey_RegisterSupportedFunctions(A29F00Stream& kStream);

    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    unsigned int m_auiNumKeys[3];
    unsigned int m_aeKeyType[3];
    unsigned char m_aucKeySize[4];
    void* m_ppKeyData[3];
};

// @fnv 0x00a29f00
// src: XBOX_RETAIL_PDB 0x00a29f00
// pdb: NiEulerRotKey::RegisterSupportedFunctions | NiEulerRotKey.obj | retail, object-file gap fill, high
// pdb params: eContent, eType
void A29F00KeyData::NiEulerRotKey_RegisterSupportedFunctions(A29F00Stream& kStream)
{
    if (kStream.m_uiFileVersion < 0x0A010068) {
        int iUnused;
        A29F00LoadBinary(kStream, iUnused);
    }

    for (unsigned int i = 0; i < 3; i++) {
        A29F00LoadBinary(kStream, m_auiNumKeys[i]);
        if (m_auiNumKeys[i] > 0) {
            unsigned int eType;
            A29F00LoadBinary(kStream, eType);
            m_aeKeyType[i] = eType;
            m_aucKeySize[i] = DAT_011f3758[eType];
            m_ppKeyData[i] = DAT_011f3db0[eType](kStream, m_auiNumKeys[i]);
        }
    }
}



struct A29FE0Context {
    int unk000;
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
    int unk1E4;
    int unk1E8;
    int unk1EC;
    int unk1F0;
    int unk1F4;
    int unk1F8;
    int unk1FC;
    int unk200;
    int unk204;
    int unk208;
    int unk20C;
    int unk210;
    int unk214;
    int unk218;
    int unk21C;
    int unk220;
    int unk224;
    int unk228;
    int unk22C;
    int unk230;
    int unk234;
    int unk238;
    int unk23C;
    int unk240;
    int unk244;
    int unk248;
    int unk24C;
    NiBinaryStream* m_pDataStream;
};

struct A29FE0Block {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    unsigned int m_auiCount[3];
    unsigned int m_auiType[3];
    int unk2C;
    void* m_apvData[3];
};

typedef void (*A29FE0LoadFunc)(A29FE0Context* pkContext, void* pvData, unsigned int ItemUpdateArray);
extern A29FE0LoadFunc g_apfnA29FE0Load[];

// Reads three count/type pairs from the stream and, for each nonzero count, reads its type and calls the matching loader with the data pointer.
// @fnv 0x00a29fe0
// src: XBOX_RETAIL_PDB 0x00a29fe0
// pdb: NiEulerRotKey::LoadBinary | NiEulerRotKey.obj | retail, object-file gap fill, high
// pdb params: stream
// pdb locals: iOrder, uiI, cf, eType
void NiEulerRotKey_LoadBinary(A29FE0Context* pkContext, A29FE0Block* pkBlock) {
    unsigned int* puiCount = pkBlock->m_auiCount;
    for (int i = 0; i < 3; i++, puiCount++) {
        pkContext->m_pDataStream->Write(puiCount, 4);
        if (*puiCount > 0) {
            pkContext->m_pDataStream->Write(puiCount + 3, 4);
            g_apfnA29FE0Load[puiCount[3]](pkContext, ((void**)puiCount)[7], *puiCount);
        }
    }
}

// @fnv 0x00a2a200
void __cdecl NiLinColorKey_Interpolate(float t, const char* first, const char* second, void* out)
{
    const auto& p = *reinterpret_cast<const TrackColorKey*>(first);
    const auto& q = *reinterpret_cast<const TrackColorKey*>(second);
    const float inverse = 1.f - t;
    float rgba[4];
    for (unsigned i = 0; i < 4; ++i)
        rgba[i] = q.color[i] * t + p.color[i] * inverse;
    std::memcpy(out, rgba, sizeof(rgba));
}


float __cdecl NiInterpScalar_Linear(float a, float b, float c);

// @fnv 0x00a2a560
// src: GAMEBRYO_LIB 0x00a2a560
// pdb: NiLinFloatKey::Interpolate | NiLinFloatKey.obj | retail, upstream name already matches, high
// pdb params: fTime, pKey0, pKey1, pResult
// pdb locals: pLin0, pLin1
void __cdecl NiLinFloatKey_Interpolate(float fTime, const NiPoint3* pKey0, const NiPoint3* pKey1, float* pResult) {
    float by = pKey1->y;
    float ay = pKey0->y;
    *pResult = NiInterpScalar_Linear(fTime, ay, by);
}

namespace fnv_00a2a5a0 {
struct Pool { void* Alloc(unsigned n); };
extern Pool DAT_011f6238;
struct Elem {
    int a; int b;
    void Init(int x);
    ~Elem();
    static void* operator new[](unsigned n) { return DAT_011f6238.Alloc(n); }
    static void operator delete[](void*) {}
};
// Allocates an array of n Elem objects and calls Init(x) on each element, returning the array.
// @fnv 0x00a2a5a0
// pdb: NiLinFloatKey::CreateFromStream | NiLinFloatKey.obj | retail, object-file run extension, low
// pdb params: stream, uiNumKeys
// pdb locals: pkLinFloatKeys, ui
Elem* CreateInitializedElems(int x, unsigned auiCount)
{
    Elem* r = new Elem[auiCount];
    for (unsigned i = 0; i < auiCount; i++) r[i].Init(x);
    return r;
}
}  // namespace fnv_00a2a5a0

// @fnv 0x00a2a7b0
void __cdecl NiTrackSampling::CopyBasicPosition(void* dest, const void* source)
{
    std::memmove(dest, source, sizeof(LinearPositionKey));
}

// Stores into kResult the difference of kKey1.m_kValue and kKey0.m_kValue; fTime is unused.
// @fnv 0x00a2a890
// src: GAMEBRYO_LIB 0x00a2a890
// pdb: NiLinPosKey::InterpolateD1 | NiLinPosKey.obj | debug, upstream name already matches, high
// pdb params: fTime, pKey0, pKey1, pResult
// pdb locals: pPosKey1, pPosKey0
void __cdecl NiLinPosKey_InterpolateD1(float, const NiAnimationKey* first, const NiAnimationKey* second, void* output)
{
    const auto& a = static_cast<const PositionKeyInterpolator*>(first)->GetPos();
    const auto& b = static_cast<const PositionKeyInterpolator*>(second)->GetPos();
    auto& result = *static_cast<NiPoint3*>(output);
    result.x = b.x - a.x;
    result.y = b.y - a.y;
    result.z = b.z - a.z;
}

// @fnv 0x00a2a8e0
void* __cdecl NiTrackSampling::LoadBasicPosition(NiStream& stream, unsigned count)
{
    return NiTrackStream::Load<LinearPositionKey>(stream, count, AllocateBasicPosition,
        [](NiStream& input, LinearPositionKey& key) {
            NiTrackStream::ReadPosition(input, key.time, key.pos.x, key.pos.y, key.pos.z);
        });
}

// MemoryManager and NiPoint3 are declared above.
extern MemoryManager g_memoryManager;
void* _memmove(void* d, const void* s, unsigned int n);

static bool InsertSimplePosition(float time, void** data, unsigned* count, NiAnimationKey::KeyType type)
{
    return NiTrackSampling::InsertKey<LinearPositionKey>(time, data, count,
        [=](LinearPositionKey* keys, unsigned i, const void* old, unsigned n) {
            const auto value = NiTrackSampling::Position(time, old, type, n, sizeof(LinearPositionKey));
            keys[i].time = time;
            std::memcpy(&keys[i].pos, &value, sizeof(keys[i].pos));
        });
}

// @fnv 0x00a2a940
bool __cdecl NiTrackSampling::InsertLinearPosition(float time, void** data, unsigned* count)
{
    return InsertSimplePosition(time, data, count, NiAnimationKey::LINKEY);
}

// @fnv 0x00a2ab90
void __cdecl NiLinRotKey_Interpolate(float t, const TimedRotationKey* first,
                                    const TimedRotationKey* second, NiQuaternion* out)
{
    out->Slerp(t, first->m_kRotationValue, second->m_kRotationValue);
}

// @fnv 0x00a2ae90
bool __cdecl NiTrackSampling::EqualTCBPosition(const void* left, const void* right)
{
    return NiNoInterp::EqualPrefix<sizeof(TCBPositionKey) / sizeof(float)>(left, right);
}

// @fnv 0x00a2af30
void* __cdecl NiTrackSampling::AllocateTCBPosition(unsigned count)
{
    return AllocateNumericKeys<TCBPositionKey>(count);
}

// @fnv 0x00a2af70
// src: GAMEBRYO_LIB 0x00a2af70
// pdb: NiTCBPosKey::Interpolate | NiTCBPosKey.obj | debug, upstream name already matches, high
// pdb params: fTime, pKey0, pKey1, pResult
// pdb locals: pTCBKey0
void __cdecl NiTCBPosKey_Interpolate(float time, const NiAnimationKey* first, const NiAnimationKey*, void* output)
{
    const auto& key = *reinterpret_cast<const TCBPositionKey*>(first);
    const auto value = key.value + (key.outTangent + (key.quadratic + key.cubic * time) * time) * time;
    std::memcpy(output, &value, sizeof(value));
}

// @fnv 0x00a2b050
void __cdecl NiTCBPosKey_InterpolateD1(float time, const NiAnimationKey* first, const NiAnimationKey*, void* output)
{
    const auto& key = *reinterpret_cast<const TCBPositionKey*>(first);
    const auto direction = key.quadratic * 2.f + key.cubic * (3.f * time);
    const auto result = key.outTangent + direction * time;
    std::memcpy(output, &result, sizeof(result));
}

// @fnv 0x00a2b130
// src: GAMEBRYO_LIB 0x00a2b130
void __cdecl NiTCBPosKey_InterpolateD2(float time, const NiAnimationKey* first, const NiAnimationKey*, void* output)
{
    const auto& key = *reinterpret_cast<const TCBPositionKey*>(first);
    const auto result = key.quadratic * 2.f + key.cubic * (6.f * time);
    std::memcpy(output, &result, sizeof(result));
}

// @fnv 0x00a2b980
void NiTrackStream::ReadTCBPosition(NiStream& stream, TCBPositionKey& key)
{
    ReadPosition(stream, key.time, key.value.x, key.value.y, key.value.z);
    Read(stream, key.tension);
    Read(stream, key.continuity);
    Read(stream, key.bias);
}

// @fnv 0x00a2ba10
void NiTrackStream::WriteTCBPosition(NiStream& stream, const TCBPositionKey& key)
{
    WritePosition(stream, key.time, key.value.x, key.value.y, key.value.z);
    Write(stream, key.tension);
    Write(stream, key.continuity);
    Write(stream, key.bias);
}

// @fnv 0x00a2bb00
void* __cdecl NiTrackSampling::LoadTCBPosition(NiStream& stream, unsigned count)
{
    return NiTrackStream::Load<TCBPositionKey>(stream, count, AllocateTCBPosition,
        NiTrackStream::ReadTCBPosition);
}

// @fnv 0x00a2bbf0
void __cdecl NiTrackSampling::CopyTCBRotation(void* dest, const void* source)
{
    std::memmove(dest, source, sizeof(TCBRotationKey));
}

// @fnv 0x00a2bc60
void __cdecl NiTCBRotKey_Interpolate(float t, const TimedRotationKey* first,
                                    const TimedRotationKey* second, NiQuaternion* out)
{
    const auto& p = *reinterpret_cast<const TCBRotationKey*>(first);
    const auto& q = *reinterpret_cast<const TCBRotationKey*>(second);
    // The first key contributes its outgoing control (+20h), the second its incoming (+30h).
    out->Squad(t, KeyQuaternion(p.rotation), KeyQuaternion(p.controls),
               KeyQuaternion(q.controls + 4), KeyQuaternion(q.rotation));
}

// @fnv 0x00a2bde0
bool __cdecl NiTrackSampling::EqualTCBRotation(const void* left, const void* right)
{
    return NiNoInterp::EqualPrefix<sizeof(TCBRotationKey) / sizeof(float)>(left, right);
}

// @fnv 0x00a2beb0
// src: XBOX_RETAIL_PDB 0x00a2beb0
// pdb: NiTCBRotKey::CalculateDVals | NiTCBRotKey.obj | retail, object-file run extension, high
// pdb params: pPrev, pNext
// pdb locals: mc, d1, Tout, Tin, pb, d0, logNext, pc, fInv, mb, adjVal, logPrev, mt
void TCBRotationKey::CalculateDVals(const TCBRotationKey& previous, const TCBRotationKey& next)
{
    const NiQuaternion current = KeyQuaternion(rotation);
    const NiQuaternion logPrev = NiQuaternion::Log(NiQuaternion::UnitInverse(KeyQuaternion(previous.rotation)) * current);
    const NiQuaternion logNext = NiQuaternion::Log(NiQuaternion::UnitInverse(current) * KeyQuaternion(next.rotation));

    const float invDelta = 1.f / (next.time - previous.time);
    const float mt = 1.f - tension, mc = 1.f - continuity, pc = 1.f + continuity;
    const float mb = 1.f - bias, pb = 1.f + bias;
    const float d0 = (time - previous.time) * invDelta;
    const float d1 = (next.time - time) * invDelta;
    const NiQuaternion out = logNext * (d0 * mt * mc * mb) + logPrev * (d0 * mt * pc * pb);
    const NiQuaternion in = logNext * (d1 * mt * pc * mb) + logPrev * (d1 * mt * mc * pb);
    StoreKeyQuaternion(controls, current * NiQuaternion::Exp((out - logNext) * .5f));
    StoreKeyQuaternion(controls + 4, current * NiQuaternion::Exp((logPrev - in) * .5f));
}

// @fnv 0x00a2c130
void __cdecl NiTrackSampling::FillTCBRotation(void* data, unsigned count, unsigned char stride)
{
    if (count < 2)
        return;
    FillRotations(data, count, stride);
    auto* keys = static_cast<TCBRotationKey*>(data);
    for (unsigned i = 0; i < count; ++i)
        keys[i].CalculateDVals(keys[i ? i - 1 : i], keys[i + 1 < count ? i + 1 : i]);
}

// @fnv 0x00a2c300
void NiTrackStream::ReadTCBRotation(NiStream& stream, TCBRotationKey& key)
{
    ReadFour(stream, key.time, key.rotation);
    Read(stream, key.tension);
    Read(stream, key.continuity);
    Read(stream, key.bias);
}

// @fnv 0x00a2c390
void NiTrackStream::WriteTCBRotation(NiStream& stream, TCBRotationKey& key)
{
    WriteRotation(stream, key.time, key.rotation);
    Write(stream, key.tension);
    Write(stream, key.continuity);
    Write(stream, key.bias);
}

// @fnv 0x00a2c490
void __cdecl NiTrackSampling::SaveTCBRotation(NiStream& stream, void* data, unsigned count)
{
    auto* keys = static_cast<TCBRotationKey*>(data);
    for (unsigned i = 0; i < count; ++i) {
        auto& key = keys[i];
        NiTrackStream::WriteTCBRotation(stream, key);
    }
}

struct ShapeValues {
    float initial;
    float start;
    float intermediateA;
    float intermediateB;
    float intermediateC;
    float end;
    float extent;
};
extern "C" float __cdecl func_0x00a42070(float input, float leftStart, float leftExtent, float rightStart, float rightEnd);

// @fnv 0x00a2c610
// src: GAMEBRYO_LIB 0x00a2c610
// pdb: NiTCBFloatKey::Interpolate | NiTCBFloatKey.obj | retail, upstream name already matches, high
// pdb params: fTime, pKey0, pKey1, pResult
// pdb locals: pTcb0, pTcb1
void __cdecl NiTCBFloatKey_Interpolate(float fTime, const ShapeValues* pKey0, const ShapeValues* pKey1, float* pResult) {
    const float rightStart = pKey1->start;
    const float leftStart = pKey0->start;
    *pResult = func_0x00a42070(fTime, leftStart, pKey0->extent, rightStart, pKey1->end);
}

namespace fnv_00a2c660 {
struct DynamicMemoryAllocator {
    void* Allocate(unsigned int auiSize);
    void Free(void* apPtr);
};

extern "C" DynamicMemoryAllocator DAT_011f6238;

struct Elem28 {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;

    static void* operator new[](unsigned int aSize) { return DAT_011f6238.Allocate(aSize); }
    static void operator delete[](void* apBlock) { DAT_011f6238.Free(apBlock); }
    ~Elem28() {}
};

// Allocates an array of count Elem28 objects using the custom allocator and returns the block pointer.
// @fnv 0x00a2c660
// pdb: NiTCBFloatKey::DeleteArray | NiTCBFloatKey.obj | debug, object-file run extension, low
// pdb params: pkKeyArray
// pdb locals: pkTCBFloatKeyArray
void* AllocateElem28Array(unsigned int count)
{
    return new Elem28[count];
}
}  // namespace fnv_00a2c660

// pdb: class Key, size 0x8 (here 0x1c), 2 members
struct Key {
    float t;
    float v;
    float a;
    float b;
    float c;
    float d;
    float e;
};

// src: GAMEBRYO_LIB 0x00a2c6a0
__declspec(noinline) void __cdecl NiTCBFloatKey_CalculateDVals(Key* result, float fValSub1, float fValPlus1, float fPreLen, float fNextLen) {
    result->a = fValSub1 * fPreLen;
    result->b = fValPlus1 * fNextLen;
}

// @fnv 0x00a2c7a0
// src: GAMEBRYO_LIB 0x00a2c7a0
// pdb: NiTCBFloatKey::FillDerivedVals | NiTCBFloatKey.obj | debug, upstream name already matches, high
// pdb params: pkKeys, uiNumKeys, ucSize
// pdb locals: pkTCBFloatKeys, uiNumKeysM1, uiNumKeysM2, uiI
void __cdecl NiTCBFloatKey_FillDerivedVals(Key* keys, unsigned int count) {
    if (count < 2) {
        return;
    }
    NiTCBFloatKey_CalculateDVals(keys, 2.0f * keys[0].v - keys[1].v, keys[1].v, 1.0f, 1.0f);
    unsigned int n = count - 1;
    if (n > 1) {
        Key* p = keys;
        unsigned int c = n - 1;
        do {
            Key* q = p + 1;
            NiTCBFloatKey_CalculateDVals(q, p->v, p[2].v, q->t - p->t, p[2].t - q->t);
            p = q;
        } while (--c != 0);
    }
    unsigned int i = count - 2;
    Key* last = keys + n;
    NiTCBFloatKey_CalculateDVals(last, keys[i].v, 2.0f * last->v - keys[i].v, 1.0f, 1.0f);
}


struct S_00a2c9d0_Owner {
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
    int unka0;
    int unka4;
    int unka8;
    int unkac;
    int unkb0;
    int unkb4;
    int unkb8;
    int unkbc;
    int unkc0;
    int unkc4;
    int unkc8;
    int unkcc;
    int unkd0;
    int unkd4;
    int unkd8;
    int unkdc;
    int unke0;
    int unke4;
    int unke8;
    int unkec;
    int unkf0;
    int unkf4;
    int unkf8;
    int unkfc;
    int unk100;
    int unk104;
    int unk108;
    int unk10c;
    int unk110;
    int unk114;
    int unk118;
    int unk11c;
    int unk120;
    int unk124;
    int unk128;
    int unk12c;
    int unk130;
    int unk134;
    int unk138;
    int unk13c;
    int unk140;
    int unk144;
    int unk148;
    int unk14c;
    int unk150;
    int unk154;
    int unk158;
    int unk15c;
    int unk160;
    int unk164;
    int unk168;
    int unk16c;
    int unk170;
    int unk174;
    int unk178;
    int unk17c;
    int unk180;
    int unk184;
    int unk188;
    int unk18c;
    int unk190;
    int unk194;
    int unk198;
    int unk19c;
    int unk1a0;
    int unk1a4;
    int unk1a8;
    int unk1ac;
    int unk1b0;
    int unk1b4;
    int unk1b8;
    int unk1bc;
    int unk1c0;
    int unk1c4;
    int unk1c8;
    int unk1cc;
    int unk1d0;
    int unk1d4;
    int unk1d8;
    int unk1dc;
    int unk1e0;
    int unk1e4;
    int unk1e8;
    int unk1ec;
    int unk1f0;
    int unk1f4;
    int unk1f8;
    int unk1fc;
    int unk200;
    int unk204;
    int unk208;
    int unk20c;
    int unk210;
    int unk214;
    int unk218;
    int unk21c;
    int unk220;
    int unk224;
    int unk228;
    int unk22c;
    int unk230;
    int unk234;
    int unk238;
    int unk23c;
    int unk240;
    int unk244;
    int unk248;
    NiBinaryStream* m_stream;
};
struct FUN_00a2c9d0_cls {
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    void LoadBaseAndMemberValue(S_00a2c9d0_Owner* owner);
    void LoadBaseAndThreeValues(S_00a2c9d0_Owner* owner);
};

// Calls FUN_00a26eb0, then reads three 4-byte values from owner->m_stream into unk08, unk0c and unk10.
// @fnv 0x00a2c9d0
// src: GUESS 0x00a2c9d0 (confidence: medium)
// pdb: NiTCBFloatKey::LoadBinary | NiTCBFloatKey.obj | retail, object-file run extension, low
// pdb params: stream
void FUN_00a2c9d0_cls::LoadBaseAndThreeValues(S_00a2c9d0_Owner* owner)
{
    LoadBaseAndMemberValue(owner);
    owner->m_stream->Read(&unk08, 4);
    owner->m_stream->Read(&unk0c, 4);
    owner->m_stream->Read(&unk10, 4);
}



struct FUN_00a2ca60_Obj {
    char _00[8];
    unsigned int m_08;
    unsigned int m_0c;
    unsigned int m_10;
};

void __cdecl WriteFloatToStream(NiStreamStandInW_blk_00a20000_o2* pkStream, FUN_00a2ca60_Obj* pkObj);

// Calls WriteFloatToStream, then writes the object's m_08, m_0c and m_10 fields to the stream.
// @fnv 0x00a2ca60
// src: GUESS 0x00a2ca60 (confidence: medium)
// pdb: NiTCBFloatKey::RegisterSupportedFunctions | NiTCBFloatKey.obj | retail, object-file run extension, low
// pdb params: eContent, eType
void __cdecl Object_WriteKeyFields(NiStreamStandInW_blk_00a20000_o2* pkStream, FUN_00a2ca60_Obj* pkObj)
{
    WriteFloatToStream(pkStream, pkObj);
    pkStream->m_pBackingStream->Write(&pkObj->m_08);
    pkStream->m_pBackingStream->Write(&pkObj->m_0c);
    pkStream->m_pBackingStream->Write(&pkObj->m_10);
}

struct KeyframeElement {
    float time;
    float value;
    float inTangent;
    float outTangent;
    float tension;
    float continuity;
    float bias;
    ~KeyframeElement();
    void LoadBaseAndThreeValues(void* context);
    static void* operator new[](unsigned int bytes) {
        return g_memoryManager.Allocate(bytes);
    }
};
// @fnv 0x00a2caf0
// pdb: NiTCBFloatKey::CreateFromStream | NiTCBFloatKey.obj | retail, object-file run extension, low
// pdb note: debug build links it to NiTCBFloatKey::LoadBinary
// pdb params: stream, uiNumKeys
// pdb locals: pkTCBFloatKeys, ui
KeyframeElement* __cdecl AllocateKeyframeElements(void* context, unsigned int count) {
    KeyframeElement* elements = new KeyframeElement[count];
    if (count > 0) {
        KeyframeElement* cursor = elements;
        do {
            cursor->LoadBaseAndThreeValues(context);
            ++cursor;
            --count;
        } while (count != 0);
    }
    return elements;
}

extern "C" void __cdecl Object_WriteKeyFields(void* a1, void* a2);

// Calls FUN_00a2ca60 for each of count elements, advancing a2 by 0x1c bytes per iteration.
// @fnv 0x00a2cb50
// src: GAMEBRYO_LIB 0x00a2cb50
// pdb: NiTCBFloatKey::SaveToStream | NiTCBFloatKey.obj | retail, upstream name already matches, high
// pdb params: stream, pkKeys, uiNumKeys
// pdb locals: pkTCBFloatKeys, ui
void __cdecl NiTCBFloatKey_SaveToStream(void* stream, void* pkKeys, unsigned int uiNumKeys)
{
    unsigned int n = uiNumKeys;
    if (n <= 0)
        return;
    do {
        Object_WriteKeyFields(stream, pkKeys);
        pkKeys = (char*)pkKeys + 0x1c;
        n = n - 1;
    } while (n != 0);
}

// @fnv 0x00a2cc40
void __cdecl NiTrackSampling::InterpolateStepBool(float t, const NiAnimationKey* left,
                                                 const NiAnimationKey* right, void* out)
{
    const auto* key = reinterpret_cast<const unsigned char*>(t < 1.f ? left : right);
    *static_cast<unsigned char*>(out) = key[4];
}

// @fnv 0x00a2cc60
void __cdecl NiTrackSampling::SaveStepBool(NiStream& stream, void* data, unsigned count)
{
    auto* keys = static_cast<TrackBoolKey*>(data);
    for (unsigned i = 0; i < count; ++i) {
        auto& key = keys[i];
        NiTrackStream::WriteBool(stream, key);
    }
}

// @fnv 0x00a2cc90
void* __cdecl NiTrackSampling::AllocateStepBool(unsigned count)
{
    return AllocateNumericKeys<TrackBoolKey>(count);
}

// @fnv 0x00a2cf20
void __cdecl NiStepRotKey_Interpolate(float t, const TimedRotationKey* first,
                                     const TimedRotationKey* second, NiQuaternion* out)
{
    std::memmove(out, &(t < 1.f ? first : second)->m_kRotationValue, sizeof(*out));
}

// The same PC routine is registered for STEP colors at 00A2D19F.
void __cdecl NiStepColorKey_Interpolate(float t, const char* first, const char* second, void* out)
{
    std::memmove(out, (t < 1.f ? first : second) + offsetof(TrackColorKey, color), sizeof(TrackColorKey::color));
}

struct FUN_00a2d200_arg
{
    unsigned int unk00;
    float m_04;
};

// Writes a->m_04 to *out when t is below 1.0, otherwise writes b->m_04.
// @fnv 0x00a2d200
// src: GAMEBRYO_LIB 0x00a2d200
// pdb: NiStepFloatKey::Interpolate | NiStepFloatKey.obj | debug, upstream name already matches, high
// pdb params: fTime, pkKey0, pkKey1, pvResult
// pdb locals: pkFloatKey0, pkFloatKey1
void NiStepFloatKey_Interpolate(float fTime, FUN_00a2d200_arg* pkKey0, FUN_00a2d200_arg* pkKey1, float* pvResult)
{
    if (fTime < 1.0f)
    {
        *pvResult = pkKey0->m_04;
    }
    else
    {
        *pvResult = pkKey1->m_04;
    }
}

namespace fnv_00a2d260 {
struct DynamicMemoryAllocator {
    void* Game_DoHeapAlloc(unsigned int auiSize);
    void MemoryManager_Deallocate(void* apMem);
};

extern "C" unsigned int DAT_011f6238;


struct KeyPair8 {
    float time;
    float value;

    ~KeyPair8() {}
    static void* operator new[](unsigned int aSize) { return reinterpret_cast<DynamicMemoryAllocator*>(&DAT_011f6238)->Game_DoHeapAlloc(aSize); }
};

void* _memmove(void* d, const void* s, unsigned int n);

// @fnv 0x00a2d260
bool InsertKeyPair(float afTime, KeyPair8** pKeys, unsigned int* pCount)
{
    unsigned int idx;
    KeyPair8* data = *pKeys;
    if (NiAnimationKey::FindKeyIndex(afTime, data, *pCount, idx, 8))
    {
        unsigned int newCount = *pCount + 1;
        KeyPair8* newData = new KeyPair8[newCount];
        
        _memmove(newData, data, idx * 8);
        if (*pCount > idx)
        {
            _memmove(newData + idx + 1, data + idx, (*pCount - idx) * 8);
        }

        float v = NiFloatKey::GetValueAtTime(afTime, data, NiAnimationKey::STEPKEY, *pCount, 8);
        KeyPair8* item = &newData[idx];
        item->time = afTime;
        item->value = v;

        (*pCount)++;
        if (data)
        {
            reinterpret_cast<DynamicMemoryAllocator*>(&DAT_011f6238)->MemoryManager_Deallocate((char*)data - 4);
        }
        *pKeys = newData;
        return true;
    }
    return false;
}
}  // namespace fnv_00a2d260

// @fnv 0x00a2d3f0
void __cdecl NiStepPosKey_Interpolate(float time, const NiAnimationKey* first, const NiAnimationKey* second, void* output)
{
    const auto* key = reinterpret_cast<const LinearPositionKey*>(time < 1.f ? first : second);
    std::memcpy(output, &key->pos, sizeof(key->pos));
}

// @fnv 0x00a2d690
void __cdecl NiTrackSampling::SaveBasicRotation(NiStream& stream, void* data, unsigned count)
{
    auto* keys = static_cast<BasicRotationKey*>(data);
    for (unsigned i = 0; i < count; ++i) {
        auto& key = keys[i];
        NiTrackStream::WriteRotation(stream, key.time, key.rotation);
    }
}

struct FNVRefObject {
    virtual void UnusedVirtual();
    virtual void DeleteThis();
    volatile long referenceCount;
};
struct FNVHolder {
    void* vtable;
    int unk04;
    int unk08;
    FNVRefObject* object;
    char* text;
    void ReleaseReference_00a2dd10();
};
// @fnv 0x00a2dd10
// src: GUESS 0x00a2dd10 (confidence: medium)
void FNVHolder::ReleaseReference_00a2dd10() {
    FnInterlockedDecrement decrement = DAT_00fdf1c4;
    FNVRefObject* held = object;
    if (held) {
        if (decrement((void*)&held->referenceCount) == 0)
            held->DeleteThis();
        object = 0;
    }
    if (text != ::NiGlobalStringTable::ms_pcEmptyString)
        decrement(text - 8);
    held = object;
    if (held && decrement((void*)&held->referenceCount) == 0)
        held->DeleteThis();
}

struct FUN_00a351d0_cls {
    void __thiscall CrossFadeTo(int a, float b, int c, float d, float e);
};

// Forwards the five arguments to self->CrossFadeTo.
// @fnv 0x00a2e1b0
void __stdcall CallFUN_00a351d0(FUN_00a351d0_cls* self, int aiArg1, float afArg2, int aiArg3, float afArg4, float afArg5)
{
    self->CrossFadeTo(aiArg1, afArg2, aiArg3, afArg4, afArg5);
}

extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(long volatile* plAddend);
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(long volatile* plAddend);
extern unsigned int DAT_011f36a8;
struct ObjA00a2;
extern ObjA00a2* DAT_011f36a4;
extern "C" void __cdecl FUN_00fdad30(void);
int __cdecl FUN_00ec658f(void (__cdecl* pfn)(void));

struct ObjA00a2 {
    long m_uiRefCount;
    virtual void v00();
    virtual void DeleteThis();
};

struct PtrA00a2 {
    ObjA00a2* m_pObject;
};

struct ArrA00a2 {
    void* m_vtbl;
    ObjA00a2** m_ppData;
    unsigned short unk08;
    unsigned short m_usMax;
    unsigned short m_usElementCount;

    void UpdateFields_00a2e680(unsigned int uiIndex, PtrA00a2& pSceneObject);
};

// @fnv 0x00a2e680
// src: GUESS 0x00a2e680 (confidence: low)
void ArrA00a2::UpdateFields_00a2e680(unsigned int uiIndex, PtrA00a2& aPtr)
{
    if (!(DAT_011f36a8 & 1)) {
        DAT_011f36a8 |= 1;
        DAT_011f36a4 = 0;
        FUN_00ec658f(FUN_00fdad30);
    }
    if (uiIndex >= m_usMax) {
        m_usMax = (unsigned short)(uiIndex + 1);
        if (aPtr.m_pObject != DAT_011f36a4) m_usElementCount += 1;
    } else if (aPtr.m_pObject != DAT_011f36a4) {
        if (m_ppData[uiIndex] == DAT_011f36a4) m_usElementCount += 1;
    } else {
        if (m_ppData[uiIndex] != DAT_011f36a4) m_usElementCount -= 1;
    }
    ObjA00a2** pSlot = &m_ppData[uiIndex];
    ObjA00a2* pOld = *pSlot;
    if (pOld != aPtr.m_pObject) {
        if (pOld) {
            if (InterlockedDecrement(&pOld->m_uiRefCount) == 0) pOld->DeleteThis();
        }
        ObjA00a2* pNew = aPtr.m_pObject;
        *pSlot = pNew;
        if (pNew) InterlockedIncrement(&pNew->m_uiRefCount);
    }
}

// Target object whose virtual slot 0xE0 (slot 56) is invoked for every entry.
class A30540Target {
public:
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
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56(int value);
};

struct A30540Entry {
    void* unk00;
    void* unk04;
    A30540Target* m_pFlagTarget;
    unsigned char m_uiFilterValue;
};

class FUN_00a30540_cls {
public:
    void* unk00;
    void* unk04;
    void* unk08;
    unsigned int m_uiItemCount;
    void* unk10;
    A30540Entry* m_pEntries;
    void NiControllerSequence_DetachInterpolators();
};

// @fnv 0x00a30540
// src: XBOX_PDB 0x00a30540
// pdb: NiControllerSequence::DetachInterpolators | NiControllerSequence.obj | retail, upstream name already matches, high
// pdb locals: ui, kItem
void FUN_00a30540_cls::NiControllerSequence_DetachInterpolators()
{
    for (unsigned int index = 0; index < m_uiItemCount; index++) {
        A30540Entry* entry = &m_pEntries[index];
        if (entry->m_pFlagTarget != 0) {
            entry->m_pFlagTarget->v56(entry->m_uiFilterValue);
        }
    }
}

extern "C" int __cdecl strcmp(const char* s1, const char* s2);

struct FUN_00a305e0_cls {
    const char* m_00;

    bool Equals(const char* other);
};

// Returns true if the stored string pointer matches other, or if both are non-null and strcmp reports them equal.
// @fnv 0x00a305e0
// pdb: NiShader::DynamicCast | NiD3DShaderFactory.obj | debug, object-file run extension, low
// pdb params: pkRTTI, pkObject
bool FUN_00a305e0_cls::Equals(const char* other)
{
    if (m_00 == other) {
        return true;
    }
    if (other == 0 || m_00 == 0) {
        return false;
    }
    return strcmp(m_00, other) == 0;
}

// FUN_00a3a730 : __thiscall, 27 bytes
//   mov edx, [esp+8]
//   mov eax, [ecx]
//   mov eax, [eax+0xa0]
//   push 1
//   push edx
//   mov edx, [esp+0xc]
//   push edx
//   push 0
//   call eax
//   ret 8
// Forwards two arguments to the virtual slot 0xa0 of this object.

#include "../../include/NiParallelUpdateQueue.h"

// @fnv 0x00a3a730
bool __fastcall NiParallelUpdateTaskManager_AddTask(unsigned char* manager, void*, NiTask* task, int priority)
{
    // The PC caller tests AL. This is the manager's queue slot, not
    // NiParticleSystem's separate task interface.
    using Submit = bool (__thiscall*)(void*, int, NiTask*, int, int);
    auto** table = *reinterpret_cast<void***>(manager);
    return reinterpret_cast<Submit>(table[40])(manager, 0, task, priority, 1);
}

#include "../../include/NiMemObject.h"


template <> inline NiPointer<NiFloatData>::NiPointer() { m_pObject = 0; }
template <> inline NiPointer<NiFloatData>::~NiPointer() { if (m_pObject != 0) m_pObject->DecRefCount(); }
inline NiFloatInterpolator::NiFloatInterpolator()
    : NiKeyBasedInterpolator(), m_fFloatValue(INVALID_FLOAT), m_spFloatData(), m_uiLastIdx(0) {}
// Allocates a NiFloatInterpolator via NiMemObject::operator new and placement-constructs it, returning null on allocation failure.
// @fnv 0x00a3c570
NiObject* __cdecl NiFloatInterpolator::CreateObject()
{
    void* storage = NiMemObject::operator new(sizeof(NiFloatInterpolator));
    return storage ? new (storage) NiFloatInterpolator : nullptr;
}

// @fnv 0x00a3d520
// pdb: NiColorKey::GetKeySize | NiColorData.obj | debug, object-file run extension, low
// pdb params: eType
int __cdecl AreFloatsEqual(const float* pfA, const float* pfB)
{
    if (*pfA == *pfB)
        return 1;
    return 0;
}

// @fnv 0x00a3da20
void NiTrackStream::ReadTime(NiStream& stream, float& time)
{
    Read(stream, time);
}

// @fnv 0x00a3da50
void NiTrackStream::WriteTime(NiStream& stream, const float& time)
{
    Write(stream, time);
}

__declspec(dllimport) long __stdcall InterlockedDecrement(volatile long*);

// @fnv 0x00a3dd40
NiPathInterpolator::~NiPathInterpolator()
{
    // Release in PC order, before the partial-length buffer and base object.
    if (m_spPathData)
        m_spPathData->DecRefCount();
    m_spPathData = nullptr;
    if (m_spPctData)
        m_spPctData->DecRefCount();
    m_spPctData = nullptr;
    _NiFree(m_pfPartialLength);
}

extern "C" float __cdecl func_0x00a42070(float input, float leftStart, float leftExtent, float rightStart, float rightEnd);

// @fnv 0x00a26fe0
// src: GAMEBRYO_LIB 0x00a26fe0
// pdb: NiBezFloatKey::Interpolate | NiBezFloatKey.obj | retail, upstream name already matches, high
// pdb params: fTime, pKey0, pKey1, pResult
// pdb locals: pBez1, pBez0
void __cdecl NiBezFloatKey_Interpolate(float fTime, const float* pKey0, const float* pKey1, float* pResult)
{
    float c2 = pKey1[2];
    float c1 = pKey1[1];
    float b3 = pKey0[3];
    float b1 = pKey0[1];
    *pResult = func_0x00a42070(fTime, b1, b3, c1, c2);
}

namespace fnv_00a29e00 {
typedef void (__cdecl *FUN_00a29e00_Callback)(int, int, unsigned char);

extern "C" FUN_00a29e00_Callback DAT_011f3780[];

// For each of 3 entries, if the target is nonzero, calls the callback from DAT_011f3780 indexed by slot with target, value and flag.
// @fnv 0x00a29e00
// src: XBOX_RETAIL_PDB 0x00a29e00
// pdb: NiEulerRotKey::FillDerivedVals | NiEulerRotKey.obj | retail, object-file gap fill, high
// pdb params: pkKeys, uiNumKeys, ucSize
// pdb locals: pkEulerKey, uiI, derived
void __cdecl NiEulerRotKey_FillDerivedVals(void* pData)
{
    unsigned int index = 0;
    unsigned char* base = static_cast<unsigned char*>(pData);
    int* entry = reinterpret_cast<int*>(base + 0x30);

    do {
        int target = *entry;

        if (target) {
            unsigned char flag = *(base + 0x2C + index);
            int value = entry[-7];
            int slot = entry[-4];
            FUN_00a29e00_Callback callback = DAT_011f3780[slot];

            callback(target, value, flag);
        }

        ++index;
        ++entry;
    } while (index < 3);
}
}  // namespace fnv_00a29e00

struct FloatKey {
    float time;
    float value;
    ~FloatKey() throw() {}
    static void* operator new[](unsigned int n) { return g_memoryManager.Allocate(n); }
};

void __cdecl FUN_00ec44d0(void* dst, const void* src, unsigned int count);

// @fnv 0x00a2a620
// src: GUESS 0x00a2a620 (confidence: medium)
// pdb: NiStepPosKey::Interpolate | NiStepPosKey.obj | debug, object-file run extension, low
// pdb params: fTime, pkKey0, pkKey1, pvResult
// pdb locals: pkPosKey1, pkPosKey0
bool __cdecl Object_ConstructObject_00a2a620(float t, FloatKey** pKeys, unsigned int* puiCount)
{
    FloatKey* old = *pKeys;
    unsigned int idx;
    if (NiAnimationKey::FindKeyIndex(t, old, *puiCount, idx, 8)) {
        unsigned int newCount = *puiCount + 1;
        FloatKey* dst = new FloatKey[newCount];
        FUN_00ec44d0(dst, old, idx * 8);
        if (*puiCount > idx) {
            FUN_00ec44d0(dst + idx + 1, (FloatKey*)old + idx, (*puiCount - idx) * 8);
        }
        float v = NiFloatKey::GetValueAtTime(t, old, NiAnimationKey::LINKEY, *puiCount, 8);
        FloatKey* key = &dst[idx];
        key->time = t;
        key->value = v;
        (*puiCount)++;
        if (old != 0) {
            g_memoryManager.Deallocate((char*)old - 4);
        }
        *pKeys = dst;
        return true;
    }
    return false;
}

// @fnv 0x00a2ab10
void __cdecl NiTrackSampling::CopyFourComponentKey(void* dest, const void* source)
{
    static_assert(sizeof(BasicRotationKey) == sizeof(TrackColorKey), "shared four-component key width");
    std::memmove(dest, source, sizeof(BasicRotationKey));
}

// @fnv 0x00a2b850
bool __cdecl NiTrackSampling::InsertTCBPosition(float time, void** data, unsigned* count)
{
    return InsertKey<TCBPositionKey>(time, data, count,
        [=](TCBPositionKey* keys, unsigned i, const void* old, unsigned n) {
            const auto value = Position(time, old, NiAnimationKey::TCBKEY, n, sizeof(TCBPositionKey));
            keys[i].time = time;
            keys[i].value = {value.x, value.y, value.z};
            keys[i].tension = keys[i].continuity = keys[i].bias = 0.0f;
        }, FillTCBPosition);
}

// @fnv 0x00a2d4a0
bool __cdecl NiTrackSampling::InsertStepPosition(float time, void** data, unsigned* count)
{
    return InsertSimplePosition(time, data, count, NiAnimationKey::STEPKEY);
}

// Scans the keys for the first whose time is not less than fTime, storing its index in uiIndex and returning false on an exact time match.
// @fnv 0x00a3d5d0
// NiAnimationKey::OkayToInsert. All key formats start with a float time.
bool NiAnimationKey::FindKeyIndex(float time, const void* keys, unsigned count, unsigned& index,
                                  unsigned char stride)
{
    const auto* bytes = static_cast<const unsigned char*>(keys);
    for (index = 0; index < count; ++index) {
        float current;
        std::memcpy(&current, bytes + index * stride, sizeof(current));
        if (!(current < time))
            return current > time;
    }
    return true;
}

// @fnv 0x00a27ee0
void __cdecl NiTrackSampling::FillBezierPosition(void* data, unsigned count, unsigned char)
{
    auto* keys = static_cast<BezierPositionKey*>(data);
    for (unsigned i = 1; i < count; ++i) {
        auto& a = keys[i - 1];
        const auto& b = keys[i];
        unsigned axisIndex = 0;
        for (auto axis : {&PointStorage::x, &PointStorage::y, &PointStorage::z}) {
            const float delta = b.pos.*axis - a.pos.*axis;
            const float out = a.out.*axis;
            const float in = b.in.*axis;
            a.extra[axisIndex] = 3.0f * delta - (in + 2.0f * out);
            a.extra[3 + axisIndex] = (in + out) - 2.0f * delta;
            ++axisIndex;
        }
    }
}

struct Elem00a2dd70 {
    int unk00;
    int unk04;
    FNVHolder holder;
};

struct Dtor00a2dd70 {
    int unk00;
    int unk04;
    FNVHolder holder;

    Dtor00a2dd70* FUN_00a2dd70(unsigned char acFlags);
};

// @fnv 0x00a2dd70
Dtor00a2dd70* Dtor00a2dd70::FUN_00a2dd70(unsigned char acFlags)
{
    if (acFlags & 2) {
        int count = ((int*)this)[-1];
        Elem00a2dd70* e = (Elem00a2dd70*)((char*)this + count * sizeof(Elem00a2dd70));
        char* base = (char*)this - 4;
        if (--count >= 0) {
            do {
                --e;
                FNVRefObject* o = e->holder.object;
                if (o != 0) {
                    if (InterlockedDecrement(&o->referenceCount) == 0) {
                        o->DeleteThis();
                    }
                    e->holder.object = 0;
                }
                if (e->holder.text != ::NiGlobalStringTable::ms_pcEmptyString) {
                    InterlockedDecrement((long*)(e->holder.text - 8));
                }
                o = e->holder.object;
                if (o != 0) {
                    if (InterlockedDecrement(&o->referenceCount) == 0) {
                        o->DeleteThis();
                    }
                }
            } while (--count >= 0);
        }
        if (acFlags & 1) {
            g_memoryManager.Deallocate(base);
        }
        return (Dtor00a2dd70*)base;
    }

    holder.ReleaseReference_00a2dd10();
    if (acFlags & 1) {
        g_memoryManager.Deallocate(this);
    }
    return this;
}

typedef void* (__cdecl* A29CF0CreateFn)(unsigned int uiNumKeys);
typedef void (__cdecl* A29CF0CopyFn)(void* pkNewKey, const void* pkOrigKey);
extern A29CF0CreateFn DAT_011f3930[];
extern A29CF0CopyFn DAT_011f39c0[];

// Copies three key arrays from pvSrc to pvDest, allocating each via the create function and copying elements with the copy function.
// @fnv 0x00a29cf0
// src: XBOX_RETAIL_PDB 0x00a29cf0
// pdb: NiEulerRotKey::Copy | NiEulerRotKey.obj | retail, object-file gap fill, high
// pdb params: pkNewKey, pkOrigKey
// pdb locals: pkNewEuler, pkOrigEuler, uiI, uiNumKeys, array, copy, uiJ
void __cdecl NiEulerRotKey_Copy(void* pkNewKey, void* pkOrigKey)
{
    A29F00KeyData* pkDest = (A29F00KeyData*)pkNewKey;
    A29F00KeyData* pkSrc = (A29F00KeyData*)pkOrigKey;
    for (unsigned int i = 0; i < 3; i++)
    {
        pkDest->m_auiNumKeys[i] = pkSrc->m_auiNumKeys[i];
        pkDest->m_aeKeyType[i] = pkSrc->m_aeKeyType[i];
        unsigned int uiNumKeys = pkSrc->m_auiNumKeys[i];
        if (uiNumKeys)
        {
            A29CF0CreateFn pfnCreateKey = DAT_011f3930[pkSrc->m_aeKeyType[i]];
            pkDest->m_ppKeyData[i] = pfnCreateKey(uiNumKeys);
            A29CF0CopyFn pfnCopyKey = DAT_011f39c0[pkSrc->m_aeKeyType[i]];
            for (unsigned int j = 0; j < uiNumKeys; j++)
                pfnCopyKey((char*)pkDest->m_ppKeyData[i] + j * pkDest->m_aucKeySize[i],
                    (char*)pkSrc->m_ppKeyData[i] + j * pkSrc->m_aucKeySize[i]);
        }
    }
}

// @fnv 0x00a2a1a0
bool __cdecl Object_CompareHelpers_Thunk(const void* left, const void* right)
{
    return NiNoInterp::EqualColor(left, right);
}

struct A2C550Key {
    float m_fTime;
    float m_fValue;
    float m_fValueX;
    float m_fValueY;
    float m_fValueZ;
    float m_fData6;
    float m_fData7;
};
// Compare the time/value pair, then the five additional fields.
// @fnv 0x00a2c550
// src: GUESS 0x00a2c550 (confidence: high)
bool Runtime_AreRecordsAndFloatFieldsEqual(const A2C550Key& kA, const A2C550Key& kB)
{
    if (!NiNoInterp::EqualFloat(&kA, &kB))
        return false;
    return kA.m_fValueX == kB.m_fValueX && kA.m_fValueY == kB.m_fValueY && kA.m_fValueZ == kB.m_fValueZ
        && kA.m_fData6 == kB.m_fData6 && kA.m_fData7 == kB.m_fData7;
}

// @fnv 0x00a2cfd0
void __cdecl NiTrackSampling::SaveColor(NiStream& stream, void* data, unsigned count)
{
    auto* keys = static_cast<TrackColorKey*>(data);
    for (unsigned i = 0; i < count; ++i) {
        auto& key = keys[i];
        NiTrackStream::WriteColor(stream, key);
    }
}

// @fnv 0x00a2d1d0
bool __cdecl Runtime_AreRecordsEqual_Thunk(const void* left, const void* right)
{
    return NiNoInterp::EqualFloat(left, right);
}


// STEP uses first minus second, the reverse of the linear position derivative.
// @fnv 0x00a2d420
// src: GAMEBRYO_LIB 0x00a2d420
// pdb: NiStepPosKey::InterpolateD1 | NiStepPosKey.obj | debug, upstream name already matches, high
void __cdecl NiStepPosKey_InterpolateD1(float, const NiAnimationKey* first, const NiAnimationKey* second, void* output)
{
    const auto& a = reinterpret_cast<const LinearPositionKey*>(first)->pos;
    const auto& b = reinterpret_cast<const LinearPositionKey*>(second)->pos;
    const PointStorage result{a.x - b.x, a.y - b.y, a.z - b.z};
    std::memcpy(output, &result, sizeof(result));
}

// @fnv 0x00a2d670
void __cdecl NiTrackSampling::FillLinearOrStepRotation(void* keys, unsigned count, unsigned char stride)
{
    NiTrackSampling::FillRotations(keys, count, stride);
}

// @fnv 0x00a2d680
bool __cdecl Object_ForwardCall_00a2d680(const void* left, const void* right)
{
    return NiNoInterp::EqualRotation(left, right);
}

#include "fnv_asm_helpers.h"   // project x87 helpers (fnv_SinCos, fnv_FloatToInt), kept last so earlier code is unchanged

// @fnv 0x00a2a7e0
bool __cdecl Object_AreDataEqual_Thunk(const void* left, const void* right)
{
    return NiNoInterp::EqualPosition(left, right);
}

struct FUN_00a31240_T {
    int unk00;
    int unk04;
    int unk08;
    unsigned char unk0C;
    unsigned char unk0D;
    FUN_00a31240_T& ComputeValue_00a31240();
};

extern "C" unsigned char DAT_01096968;

// @fnv 0x00a31240
// src: GUESS 0x00a31240 (confidence: low)
FUN_00a31240_T& FUN_00a31240_T::ComputeValue_00a31240() {
    this->unk00 = 0;
    this->unk04 = 0;
    this->unk08 = 0;
    this->unk0C = DAT_01096968;
    this->unk0D = 0xff;
    return *this;
}

namespace KeyTables {
typedef void* KeyFn;
extern KeyFn DAT_011f3d20[][6];
extern KeyFn DAT_011f3c90[][6];
extern KeyFn DAT_011f3c00[][6];
extern KeyFn DAT_011f3b70[][6];
extern KeyFn DAT_011f3ae0[][6];
extern KeyFn DAT_011f3780[][6];
extern KeyFn DAT_011f3810[][6];
}
// @fnv 0x00a27aa0
void __cdecl Object_SetKeyFunctionTable(int content, int type)
{
    const unsigned slot = content * FnvKeys::Modes + type;
    NiNoInterp::Set(slot, FnvKeys::Curvature, NiNoInterp::Curvature);
    NiNoInterp::Set(slot, FnvKeys::Interpolate, NiNoInterp::Position);
    NiNoInterp::Set(slot, FnvKeys::Derivative1, NiNoInterp::Position);
    NiNoInterp::Set(slot, FnvKeys::Derivative2, NiNoInterp::Position);
    NiNoInterp::Set(slot, FnvKeys::Equal, NiNoInterp::EqualPosition);
    NiNoInterp::Set(slot, FnvKeys::Fill, NiNoInterp::Fill);
    FnvKeys::registry.functions[FnvKeys::Insert][slot] = nullptr;
}


// @fnv 0x00a28ab0
// NiRotKey::FillDerivedVals for nonempty tracks. The next dot product uses the
// sign-adjusted predecessor; clamping W must wait until the sign pass is over.
void NiTrackSampling::FillRotations(void* keys, unsigned count, unsigned char stride)
{
    auto* bytes = static_cast<unsigned char*>(keys);
    const auto value = [bytes, stride](unsigned i) {
        return reinterpret_cast<NiQuaternion*>(bytes + i * stride + sizeof(float));
    };
    for (unsigned i = 1; i < count; ++i) {
        NiQuaternion& q = *value(i);
        if (NiQuaternion::Dot(q, *value(i - 1)) < 0.0f) {
            const NiQuaternion negated = q.Negate();
            q.m_fW = negated.m_fW;
            q.m_fX = negated.m_fX;
            q.m_fY = negated.m_fY;
            q.m_fZ = negated.m_fZ;
        }
    }
    for (unsigned i = 0; i < count; ++i) {
        float& w = value(i)->m_fW;
        if (w < -1.0f)
            w = -1.0f;
        else if (w > 1.0f)
            w = 1.0f;
    }
}

// @fnv 0x00a29470
unsigned char __cdecl NiTrackSampling::SampleBoolDefault(float time, const void* keys, unsigned type,
                                                        unsigned count, unsigned char stride)
{
    if (!count)
        return 0; // 011F367D, shared with the no-interpolation default.
    const auto* first = static_cast<const unsigned char*>(keys);
    const auto* last = first + (count - 1) * stride;
    if (time < BoolKeyTime(first))
        return first[4];
    if (time > BoolKeyTime(last))
        return last[4];
    unsigned cursor = 0;
    return SampleBool(time, keys, type, count, &cursor, stride);
}

// @fnv 0x00a298f0
// NiColorKey::GenInterpDefault: insertion alone clamps outside the track.
NiColorA NiTrackSampling::ColorClamped(float time, const void* keys, NiAnimationKey::KeyType type,
                                       unsigned count, unsigned char stride)
{
    if (!count)
        return NiColorA(0.f, 0.f, 0.f, 1.f); // FB4A50 copies opaque black to 011F3680.
    const auto* first = static_cast<const char*>(keys);
    const auto* last = first + (count - 1) * stride;
    float begin, end;
    std::memcpy(&begin, first, sizeof(begin));
    std::memcpy(&end, last, sizeof(end));
    if (time < begin || time > end) {
        NiColorA value;
        const auto* endpoint = time < begin ? first : last;
        std::memcpy(&value, endpoint + offsetof(TrackColorKey, color), sizeof(value));
        return value;
    }
    unsigned cursor = 0;
    return Color(time, keys, type, count, cursor, stride);
}

struct RotationChannels {
    int unk00, unk04, unk08, unk0c, unk10;
    void* keys[3];
    unsigned int counts[3];
    unsigned char types[3];
    unsigned char unk2f;
    unsigned int strides[3];
    unsigned int indices[3];
};
struct EulerQuat {
    float w, x, y, z;
    __forceinline void FromAngleAxesXYZ(float fAngleX, float fAngleY, float fAngleZ)
    {
        float fSinX, fCosX;
        fnv_SinCos(0.5 * fAngleX, fSinX, fCosX);
        float fSinY, fCosY;
        fnv_SinCos(0.5 * fAngleY, fSinY, fCosY);
        float fSinZ, fCosZ;
        fnv_SinCos(0.5 * fAngleZ, fSinZ, fCosZ);
        w = fCosX * (fCosZ * fCosY) + fSinX * (fSinZ * fSinY);
        x = fSinX * (fCosZ * fCosY) - fCosX * (fSinZ * fSinY);
        y = fCosX * (fSinY * fCosZ) + fSinX * (fSinZ * fCosY);
        z = fCosX * (fSinZ * fCosY) - fSinX * (fSinY * fCosZ);
    }
};
float InterpolateKey(float, unsigned int, unsigned int, void*, unsigned int*, unsigned char);
// @fnv 0x00a29b10
// src: GUESS 0x00a29b10 (confidence: low)
// pdb: NiEulerRotKey::Interpolate | NiEulerRotKey.obj | retail, object-file run extension, low
// pdb params: fTime, pkKey0, pkKey1, pkResult
// pdb locals: fsin2, pkEuler, fcos1, angles, fsin1, fcos2, fcos0, fsin0, i
void Runtime_ProcessEntries_00a29b10(float fTime, const void* pkKey0, const void* pkKey1, void* pvResult)
{
    RotationChannels* pkEuler = (RotationChannels*)pkKey0;
    float afAngle[3];
    for (unsigned int i = 0; i < 3; ++i) {
        if (!pkEuler->keys[i])
            afAngle[i] = 0.0f;
        else
            afAngle[i] = InterpolateKey(fTime, pkEuler->strides[i], pkEuler->counts[i], pkEuler->keys[i], &pkEuler->indices[i], pkEuler->types[i]);
    }
    ((EulerQuat*)pvResult)->FromAngleAxesXYZ(afAngle[0], afAngle[1], afAngle[2]);
}

typedef bool (__cdecl *CompareFn)(unsigned int, unsigned int);
extern CompareFn g_compareTable[];

struct CompareBlock {
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0C;
    unsigned int unk10;
    unsigned int m_cnt[3];
    unsigned int m_idx[3];
    unsigned char m_kPointB[3];
    unsigned char unk2F;
    unsigned int m_v[3];
};

// Returns true only when the three groups match in m_cnt, m_idx and the byte array, and each m_idx's g_compareTable function accepts all m_cnt value pairs.
// @fnv 0x00a29c20
// src: GAMEBRYO_LIB 0x00a29c20
// pdb: NiEulerRotKey::Equal | NiEulerRotKey.obj | retail, upstream name already matches, high
// pdb params: key0, key1
// pdb locals: euler1, euler0, uiI, equal, uiJ
bool NiEulerRotKey_Equal(const void* key0, const CompareBlock* key1)
{
    const CompareBlock* a = static_cast<const CompareBlock*>(key0);
    for (unsigned int i = 0; i < 3; i++) {
        if (a->m_cnt[i] != key1->m_cnt[i]) {
            return false;
        }
        if (a->m_idx[i] != key1->m_idx[i]) {
            return false;
        }
        if (a->m_kPointB[i] != key1->m_kPointB[i]) {
            return false;
        }
        if (a->m_cnt[i] > 0) {
            CompareFn fn = g_compareTable[a->m_idx[i]];
            for (unsigned int j = 0; j < a->m_cnt[i]; j++) {
                unsigned int uiRightValue = key1->m_kPointB[i] * j + key1->m_v[i];
                unsigned int uiLeftValue = a->m_kPointB[i] * j + a->m_v[i];
                if (!fn(uiLeftValue, uiRightValue)) {
                    return false;
                }
            }
        }
    }
    return true;
}

// Computes a linear interpolation between two keyframe vectors using factor t and stores the result in out.
// @fnv 0x00a2a7f0
// src: GAMEBRYO_LIB 0x00a2a7f0
// pdb: NiLinPosKey::Interpolate | NiLinPosKey.obj | debug, upstream name already matches, high
// pdb params: fTime, pKey0, pKey1, pResult
// pdb locals: pPosKey1, pPosKey0
void __cdecl NiLinPosKey_Interpolate(float time, const NiAnimationKey* first, const NiAnimationKey* second, void* output)
{
    const auto& a = static_cast<const PositionKeyInterpolator*>(first)->GetPos();
    const auto& b = static_cast<const PositionKeyInterpolator*>(second)->GetPos();
    auto& result = *static_cast<NiPoint3*>(output);
    const float weight = 1.0f - time;
    result.x = b.x * time + a.x * weight;
    result.y = b.y * time + a.y * weight;
    result.z = b.z * time + a.z * weight;
}

// @fnv 0x00a2b1d0
// src: GAMEBRYO_LIB 0x00a2b1d0
// pdb: NiTCBPosKey::CalculateDVals | NiTCBPosKey.obj | retail, upstream name already matches, high
// pdb params: ptSub1, ptPlus1, fPreLen, fNextLen
// pdb locals: homtomc, opc, diff2, omc, opb, diff1, omb, homt, fInv, homtopc
void TCBPositionKey::NiTCBPosKey_CalculateDVals(const A2B1D0Vec& ptSub1, const A2B1D0Vec& ptPlus1, float fPreLen, float fNextLen) {
    A2B1D0Vec vDeltaPrev = value - ptSub1;
    A2B1D0Vec vDeltaNext = ptPlus1 - value;
    float plusBias = 1.0f + bias;
    float minusBias = 1.0f - bias;
    float halfTension = (1.0f - tension) * 0.5;
    float plusContinuity = 1.0f + continuity;
    float a = halfTension * plusContinuity;
    float minusContinuity = 1.0f - continuity;
    float b = halfTension * minusContinuity;
    inTangent = vDeltaPrev * (b * plusBias) + vDeltaNext * (a * minusBias);
    float outNext = b * minusBias;
    A2B1D0Vec nextPart = vDeltaNext * outNext;
    float outPrev = a * plusBias;
    A2B1D0Vec prevPart = vDeltaPrev * outPrev;
    outTangent = prevPart + nextPart;
    float adjustment = 2.0 / (fPreLen + fNextLen);
    inTangent *= fPreLen * adjustment;
    outTangent *= fNextLen * adjustment;
}




// @fnv 0x00a2b410
void __cdecl NiTrackSampling::FillTCBPosition(void* data, unsigned count, unsigned char)
{
    if (count < 2)
        return;
    auto* keys = static_cast<TCBPositionKey*>(data);
    auto& first = keys[0];
    first.NiTCBPosKey_CalculateDVals(first.value * 2 - keys[1].value, keys[1].value, 1, 1);
    for (unsigned i = 1; i + 1 < count; ++i)
        keys[i].NiTCBPosKey_CalculateDVals(keys[i - 1].value, keys[i + 1].value,
            keys[i].time - keys[i - 1].time, keys[i + 1].time - keys[i].time);
    auto& last = keys[count - 1];
    const auto& prev = keys[count - 2].value;
    last.NiTCBPosKey_CalculateDVals(prev, last.value * 2 - prev, 1, 1);
    for (unsigned i = 1; i < count; ++i) {
        auto& a = keys[i - 1];
        auto& b = keys[i];
        const auto delta = b.value - a.value;
        a.quadratic = delta * 3 - (a.outTangent * 2 + b.inTangent);
        a.cubic = (a.outTangent + b.inTangent) - delta * 2;
    }
}

// @fnv 0x00a2ced0
void* __cdecl NiTrackSampling::AllocateStepColor(unsigned count)
{
    return AllocateNumericKeys<TrackColorKey>(count);
}

// @fnv 0x00a2d470
void __cdecl NiTrackSampling::SaveBasicPosition(NiStream& stream, void* data, unsigned count)
{
    auto* keys = static_cast<LinearPositionKey*>(data);
    for (unsigned i = 0; i < count; ++i) {
        auto& key = keys[i];
        NiTrackStream::WritePosition(stream, key.time, key.pos.x, key.pos.y, key.pos.z);
    }
}

// @fnv 0x00a359d0
NiObject* __cdecl BSMultiTargetTreadTransfController::CreateObject()
{
    return new BSMultiTargetTreadTransfController();
}

#include <math.h>
// @fnv 0x00a3e5f0
float NiPathInterpolator::PathSpeed(unsigned first, unsigned second, float time)
{
    return NiPathFrame::Speed(m_spPathData, first, second, time);
}

extern "C" double DAT_01011588;
extern "C" double DAT_01011590;

// Float TCB (Kochanek-Bartels) key.
struct FUN_00a2c6a0_Key {
    float time;        // +0x00
    float value;       // +0x04
    float tension;     // +0x08
    float continuity;  // +0x0c
    float bias;        // +0x10
    float ds;          // +0x14
    float dd;          // +0x18
};

// Computes the ds and dd tangent components for a keyframe from its bias, tension, continuity and neighbouring values.
// @fnv 0x00a2c6a0
// src: GAMEBRYO_LIB 0x00a2c6a0
// pdb: NiTCBFloatKey::CalculateDVals | NiTCBFloatKey.obj | debug, upstream name already matches, high
// pdb params: result, fValSub1, fValPlus1, fPreLen, fNextLen
// pdb locals: homtomc, opc, diff2, omc, opb, diff1, omb, homt, fInv, homtopc
void __cdecl NiTCBFloatKey_CalculateDVals(FUN_00a2c6a0_Key* result, float fValSub1, float fValPlus1, float fPreLen, float fNextLen)
{
    float fDeltaPrev = result->value - fValSub1;
    float fDeltaNext = fValPlus1 - result->value;
    float fOpBias = result->bias + 1.0f;
    float fOmBias = 1.0f - result->bias;
    float fOmTension = (1.0f - result->tension) * DAT_01011588;
    float fOpContinuity = result->continuity + 1.0f;
    float a = fOpContinuity * fOmTension;
    float fOmContinuity = 1.0f - result->continuity;
    float b = fOmTension * fOmContinuity;
    float adj = DAT_01011590 / (fPreLen + fNextLen);

    float ds = b * fOpBias * fDeltaPrev + a * fOmBias * fDeltaNext;
    result->ds = fPreLen * adj * ds;
    float dd = a * fOpBias * fDeltaPrev + b * fOmBias * fDeltaNext;
    result->dd = fNextLen * adj * dd;
}

namespace fnv_00a2aa50 {

// Stores function pointers into KeyTables arrays indexed by content and type.
// @fnv 0x00a2aa50
// src: GUESS 0x00a2aa50 (confidence: medium)
// pdb: NiLinPosKey::RegisterSupportedFunctions | NiLinPosKey.obj | retail, object-file run extension, low
// pdb params: eContent, eType
void NiLinPosKey_Interpolate_RegisterKeyTableHandlers(int content, int type)
{
    KeyTables::DAT_011f3d20[content][type] = (void*)&NiNoInterp::Curvature;
    KeyTables::DAT_011f3c90[content][type] = (void*)&NiLinPosKey_Interpolate;
    KeyTables::DAT_011f3c00[content][type] = (void*)&NiLinPosKey_InterpolateD1;
    KeyTables::DAT_011f3b70[content][type] = (void*)&::NiNoInterp::Position;
    KeyTables::DAT_011f3ae0[content][type] = (void*)&Object_AreDataEqual_Thunk;
    KeyTables::DAT_011f3780[content][type] = (void*)&NiNoInterp::Fill;
    KeyTables::DAT_011f3810[content][type] = (void*)&NiTrackSampling::InsertLinearPosition;
}
}  // namespace fnv_00a2aa50

// @fnv 0x00a2a1b0
void* __cdecl NiTrackSampling::AllocateLinearColor(unsigned count)
{
    return AllocateNumericKeys<TrackColorKey>(count);
}

// @fnv 0x00a2cc30
bool __cdecl NiBoolKey_Equal_ForwardCall_00a2cc30(const void* left, const void* right)
{
    return NiNoInterp::EqualBool(left, right);
}
