#include "../../include/BSStringT.h"

// src/staging/blk_00820000_od_decl_variant.cpp - declaration variant unit created 2026-10-24 by decl_variants.py for paused function 0x0083d8b0: the skeleton of src/staging/blk_00820000_od.cpp
// with declarations corrected to what the original code does (layout_support.h: BSStringT(); ~BSStringT(); -> BSStringT(); BSStringT(const BSStringT&); ~BSStrin). Move the function to its real unit once
// that unit declares it this way.

// src/staging/blk_00820000_od.cpp - STAGING unit created 2026-10-16 by stage_units.py for functions with no attributed unit
// (128 KB address window, od code style). Not a real source path: move functions to their real units once identified.
#include <windows.h>
// Keep the legacy support enum separate from the shared MagicCaster enum.
#include "../../include/layout_support_decl_blk_00820000_od.h"
#include "../../include/ActiveEffect.h"
#include "../../include/Actor.h"
#include "../../include/BGSLoadFormBuffer.h"
#include "../../include/BGSLoadGameBuffer.h"
#include "../../include/BGSSaveFormBuffer.h"
#include "../../include/BSAudio.h"
// The former list stand-in bound its destructor to 0x008373f0, the float-list destructor in falloutradio.
#include "../../include/BSSimpleList.h"
#include "../../include/BSSoundHandle.h"
#include "../../include/CBSAStream.h"
#include "../../include/EffectSetting.h"
#include "../../include/GO.h"
#include "../../include/MagicProjectile.h"
#include "../../include/MobileObject.h"
#include "../../include/RecursiveLock.h"
#include "../../include/SL.h"
#include "../../include/TESForm.h"
#include "../../include/TESIdleForm.h"
#include "../../include/TESObject.h"
#include "../../include/TESObjectREFR.h"
#include "../../include/TESQuest.h"
#include "../../include/TESSound.h"
#include "../../include/TESTopic.h"
#include "../../include/TESTopicInfo.h"
struct FUN_00821620_Class
{
    void __thiscall BoltShaderProperty_SetBoltsRadius(float value);
};
struct FUN_00821680_Class
{
    float TESObjectWEAP_GetFiringRumbleRightMotorStrength() const;
};
struct FUN_008216a0_class
{
    float GetValue() const;
};
struct FUN_00824080_Class
{
    bool IsFlag200Set();
};
struct FUN_00827200_class
{
    void __thiscall _ref_006815c0();
    void __thiscall FUN_00cb26e0(int);
    FUN_00827200_class* __thiscall hkQuaternion_hkQuaternion(int a);
};
extern int DAT_0107ca44;
void __cdecl InitArray(int);
struct FUN_0082ee80_class
{
    int* m_p;
    void InitArray(int);
    FUN_0082ee80_class* InitializeWithGlobal(int a);
};
extern "C" void* DAT_0107cb6c;
struct FUN_0082f140_class
{
    void SetVirtualTable_0082f140();
};
void __fastcall NiCriticalSection_Lock(void*);
struct FUN_0082f190_class
{
    void CBSAStream_Lock();
};
void __fastcall NiCriticalSection_Lock(void*);
struct FUN_0082f520Class
{
    void* p;
    void* __thiscall ProcessAndReturnValue_0082f520(void* v);
};
struct FUN_00831e00_class
{
    int __thiscall IsFlagSet();
};
extern "C" void __stdcall ReceiveConnection(int, int, int);
struct FUN_00831f40_Class
{
    void ReceiveConnection_Thunk(int a, int b);
};
struct FUN_008321c0_Class
{
    int m_kPointA;
    int m_kPointB;
    int m_iThirdValue;
    int m_iFourthElementInteger;
    void FUN_00836030();
    void ForwardCall_008321c0();
};
struct FUN_00836240
{
    void LoadGame(BGSLoadFormBuffer*);
};
struct FUN_00836630
{
    void FalloutRadio_FORadioStation_LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
};
extern int DAT_011a1888[];
extern int DAT_011dd87c[];
int __cdecl ImpactMixer_GetMaterialSoundName(int index);
extern "C" void __cdecl ImpactMixer_InitFootsteps();
extern unsigned char DAT_011dd85c;
void ResetFootstepSounds();
extern "C" void* DAT_0107d9c4;
struct FUN_0083b5e0_class
{
    void* m_ptr;
    void InitBuffer(int);
    void* NiTPointerMap_int_unsigned_int_NiTPointerMap(int a);
};
struct S7010
{
    unsigned int Length();
};
struct FUN_0083dea0_class
{
    unsigned int TESTopic_HasDummyPrompt();
};
extern "C" void* __cdecl _NiFreeAlias(void*);
extern void* DAT_0107ca64;
struct FUN_0082efb0
{
    void SetVtableAndProcessState_0082efb0();
};
struct FUN_00438690
{
    ~FUN_00438690();
};
struct FUN_00822630
{
    ~FUN_00822630();
};
struct FUN_008224b0_Class
{
    FUN_00822630 a;
    int pad[3];
    FUN_00438690 b;
    ~FUN_008224b0_Class();
};
void* __cdecl _NiMalloc(unsigned int);
void* __cdecl memset(void*, int, size_t);
struct FUN_0082eee0_class
{
    void* __thiscall InitArray(int size);
};
void __cdecl Deallocate(void*);
struct FUN_00831f80_class
{
    void __thiscall SetVtableAndProcessState_00831fb0();
    void* __thiscall FUN_00831f80(unsigned int flags);
};
extern int DAT_0107cd54;
extern int DAT_0107cd6c;
extern int DAT_0107cdac;
extern "C" void __fastcall FUN_009fdc10(void*);
struct FUN_00831fb0_class
{
    void* vtbl;
    int a;
    int b;
    int c;
    int d;
    void __thiscall SetVtableAndProcessState_00831fb0();
};
struct FUN_00836600_class
{
    void __thiscall RadioEntry_Save(BGSLoadFormBuffer* buffer);
    void __thiscall RadioEntry_Data_Save(BGSLoadFormBuffer* buffer);
};
struct FUN_00837280_Class
{
    char RadioConvTask_GetFileIndex();
};
void __cdecl Deallocate(void*);
struct FUN_0083b740_Class
{
    void* __thiscall FUN_0083b740(unsigned int flags);
    void __thiscall SetVtableAndProcessState_0083b710();
};
struct FUN_0083b770
{
    BSSoundHandle a;
    BSSoundHandle b;
    FUN_0083b770();
};
// pdb: class Date, size 0x4 (here 0x1), 2 members
struct Date
{
    ~Date();
};
struct FUN_0083b7d0
{
    Date a;
    int b;
    int c;
    Date d;
    ~FUN_0083b7d0();
};
void __cdecl Deallocate(void*);
struct FUN_0083c750_class
{
    void __thiscall FUN_0083c750();
    void* __thiscall FUN_0083c720(unsigned int flags);
};
TESForm* __cdecl ref_004839c0(TESForm* p);
struct FUN_0083d0d0_Class
{
    void RefreshObjectRef(int a);
};
// pdb: structure WeatherEntry, size 0xc, 3 members
struct WeatherEntry
{
    int pWeather; // src: XBOX_RETAIL_PDB +0x0 (old: a)
    int uiChance; // src: XBOX_RETAIL_PDB +0x4 (old: b)
    int pChanceVar; // src: XBOX_RETAIL_PDB +0x8 (old: c)
    WeatherEntry();
};
struct G2
{
    void AddHead(WeatherEntry**);
};
struct FUN_00824290_class
{
    void __thiscall AddWeatherEntry(int a, int b, int c);
};
bool GetSoundLoopPoints(TESSound* self, int* outA, int* outB);
struct SndItem
{
    TESObject* obj;
    BSSoundHandle first;
    BSSoundHandle second;
    bool active;
};
int __fastcall FNV_GetFormType(TESForm*);
struct ContNode
{
    SndItem** ref_006815c0();
};
bool __fastcall FUN_008256d0(ContNode*);
ContNode* __fastcall FUN_00726070(ContNode*);
struct Q
{
    ~Q();
};
struct S_00836470
{
    Q* m_p;
    int m_iWordAt04;
    unsigned int m_uiCommandId;
    int m_uiItemCount;
    int m_10;
    int m_14;
    ContNode m_kNode;
    void UpdateSoundItems(int);
};
void* __cdecl operator new(size_t);
TESForm* __cdecl GetFormByID(unsigned int formID);
struct FUN_0083d1e0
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
    FUN_0083d1e0();
    void DialogueResponse_LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
};
struct DialogueResponseList
{
    FUN_0083d1e0* item;
    DialogueResponseList* next;
    void AddTail(FUN_0083d1e0* const& data);
};
struct DialogueItem_shell
{
    DialogueResponseList responses;
    unsigned int unk08;
    TESTopicInfo* topicInfo;
    TESTopic* topic;
    TESQuest* quest;
    unsigned int speaker;
    FUN_0083d1e0* GetResponseByIndex(short id);
    void FUN_0083c8a0(FUN_0083d1e0* response);
    void DialogueItem_LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
};
struct ListX
{
    ~ListX();
};
struct FUN_00836030_class
{
    Q* a;
    Q* b;
    int pad[4];
    ListX c;
    ~FUN_00836030_class();
};
struct FUN_00822a40_Class
{
    int* vtbl;
    unsigned char flag4;
    unsigned char flag5;
    SL sl;

    FUN_00822a40_Class();
};
extern int DAT_0107bc28;
struct FUN_0080d930
{
    ~FUN_0080d930();
};
struct FUN_00825740 : FUN_0080d930
{
    ~FUN_00825740();
};
struct BE
{
    void* vtable;
    void* field_04;
    void* field_08;

    BE(unsigned char value);
    ~BE();
};
struct BCaster_S
{
    void* vtable;
    void* field_04;
    void* field_08;

    BCaster_S();
    ~BCaster_S();
};
extern int DAT_0107be2c;
extern int DAT_0107be80;
extern int _data_011c16bc;
struct FUN_00825a10 : BE
{
    BCaster_S m_caster;
    int m_18;
    int m_1c;
    int m_20;

    FUN_00825a10();
};
extern int DAT_0107bf1c;
struct MagicCaster;
struct MagicItem;
struct EffectItem;
struct FUN_008260b0 : ActiveEffect
{
    FUN_008260b0(MagicCaster* caster, MagicItem* item, EffectItem* effect);
};
struct FUN_0082b370
{
    unsigned char _pad[0x4c];
    FUN_0082b370(int a, int b, int c);
};
FUN_0082b370* CreateFUN0082b370(int a, int b, int c);
struct FUN_0082cf80
{
    unsigned char m_data[0x48];
    __fastcall FUN_0082cf80(int, int, int);
};
void* __cdecl VampirismEffect_Instantiate(int apCaster, int apSpell, int apEffect);
struct GlobalObject_0082ee80
{
    ~GlobalObject_0082ee80();
    GlobalObject_0082ee80* __thiscall FUN_0082eeb0(unsigned int flags);
};
struct FUN_0082efb0_Ext : FUN_0082efb0
{
    FUN_0082efb0* FUN_0082efe0(unsigned int flags);
};
struct FUN_0082f160_class : public FUN_0082f140_class
{
    void* __thiscall FUN_0082f160(unsigned int flags);
};
void __cdecl Deallocate(void*);
struct FUN_0082f260_class
{
    void __thiscall FUN_0082f260();
    void* __thiscall FUN_0082f210(unsigned int flags);
};
struct FUN_00831de0_Class
{
    char m_00[0x14];
    FUN_00831e00_class m_14;
    int ForwardToMember();
};
typedef void(__stdcall* FUN_00831eb0_callback)(void*, int, int);
void __stdcall BSSimpleList_UpdateState_00831eb0(void* object, int a, int b);
struct FUN_00831ee0_class
{
    virtual void FUN_00831ee0_virtual0();
    virtual void __stdcall FUN_00831ee0_virtual1();
};
void __stdcall Object_UpdateFields_00831ee0(void* p);
struct GlobalObject_0083b5e0
{
    ~GlobalObject_0083b5e0();
    void* __thiscall FUN_0083b610(unsigned int flags);
};

TESForm* __cdecl _ref_004839c0(unsigned int formID);
struct FUN_0083d740_Class
{
    void __thiscall DialogueResponse_LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};
struct Str6a70
{
    Str6a70& __thiscall operator=(char const*);
};
TESForm* __cdecl _ref_004839c0(unsigned int formID);
extern void* _DAT_01183028;
struct FUN_0083fbe0_Class
{
    void __thiscall ExtraInfoGeneralTopic_Data_LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};
// FUN_00822440 - 0x00822440, 99 bytes.
//
// The constructor of the game class that owns
//   +0x00  BSSimpleArray<void*, 0xEAA>   (vftable 0x0107b84c, ctor 0x00822600,
//                                          dtor 0x00822630)
//   +0x10  BSSimpleArray<int, 0xEAA>     (vftable 0x01016024, ctor 0x00438660,
//                                          dtor 0x00438690)
//   +0x20  int                           (zeroed by the constructor)
//
// The class itself is NOT polymorphic: the original's constructor never writes
// a vftable pointer of its own, the vtable at +0x00 comes from the
// BSSimpleArray<void*> MEMBER constructor at 0x00822600.  The matching
// destructor is 0x008224b0; it destroys the members in reverse order
// (0x00438690 at +0x10 first, then 0x00822630 at +0x00).
//
// The original's code:
//   push ebp / mov ebp,esp / push -1 / push __ehhandler$ / mov eax,fs:[0] /
//   push eax / push ecx / mov eax,[__security_cookie] / xor eax,ebp /
//   push eax / lea eax,[ebp-0xc] / mov fs:[0],eax
//   mov  [ebp-0x10],ecx                 ; the /Od home slot of `this`
//   mov  ecx,[ebp-0x10] / call 0x822600 ; BSSimpleArray<void*> ctor
//   mov  dword ptr [ebp-4],0           ; EH state variable
//   mov  ecx,[ebp-0x10] / add ecx,0x10 / call 0x438660 ; BSSimpleArray<int> ctor
//   mov  eax,[ebp-0x10] / mov dword ptr [eax+0x20],0
//   mov  dword ptr [ebp-4],-1          ; EH state variable
//   mov  eax,[ebp-0x10] / mov ecx,[ebp-0xc] / mov fs:[0],ecx /
//   pop ecx / mov esp,ebp / pop ebp / ret
//
// The class name has to carry the FUN_00822440 tag (the constructor's mangled
// name is the only symbol the checker can find), so the destructor is DECLARED
// but never defined: an undefined destructor is never emitted into the object
// file, which keeps exactly ONE defined function symbol carrying the tag.
// Stand-in for BSSimpleArray<void*, 0xEAA>.
struct FnvSimpleArrayPtr
{
    void** m_ppVirtualMethodTable;
    void* m_pBuffer;
    unsigned int m_uiLogicalSize;
    unsigned int m_iReservedSize;
    FnvSimpleArrayPtr();
    ~FnvSimpleArrayPtr();
};
// Stand-in for BSSimpleArray<int, 0xEAA>.
struct FnvSimpleArrayInt
{
    void** m_ppVirtualMethodTable;
    int* m_pBuffer;
    unsigned int m_uiLogicalSize;
    unsigned int m_iReservedSize;
    FnvSimpleArrayInt();
    ~FnvSimpleArrayInt();
};
struct FUN_00822440_Class
{
    FnvSimpleArrayPtr m_arrPtr;  // +0x00
    FnvSimpleArrayInt m_arrInt;  // +0x10
    int m_unk20;                 // +0x20
    FUN_00822440_Class();
    ~FUN_00822440_Class();
};
struct PrimaryBase_b5774
{
    virtual ~PrimaryBase_b5774();
    unsigned int unk04;
    unsigned int unk08;
};
struct SecondaryBase_b5774
{
    virtual void Vslot00()
    {}
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0C;
    unsigned int unk10;
    ~SecondaryBase_b5774();
};
struct GlobalMgr_b5774
{
    bool TESDataHandler_GetClearingData();
};
extern GlobalMgr_b5774* DAT_011c3f2c;
struct Holder_b5774
{
    void Release();
};
class FUN_00825b60 : public PrimaryBase_b5774, public SecondaryBase_b5774
{
  public:
    Holder_b5774* m_20;
    virtual ~FUN_00825b60();
    void Cleanup();
};
struct S_00825ea0_A
{
    unsigned char unk04;
    int unk08;
    S_00825ea0_A(unsigned char c);
    virtual ~S_00825ea0_A();
};
struct S_00825ea0_B
{
    unsigned char unk04;
    unsigned char unk05;
    int unk08;
    int unk0c;
    S_00825ea0_B();
    virtual ~S_00825ea0_B();
};
struct S_00825ea0_P
{
    int unk00;
    int unk04;
    S_00825ea0_P();
};
struct FUN_00825ea0 : S_00825ea0_A, S_00825ea0_B
{
    int unk1c;
    S_00825ea0_P unk20;
    FUN_00825ea0();
    virtual ~FUN_00825ea0();
};
struct DataHandler
{
    TESSound* LookupSound(unsigned int aiSearchID);
};
extern DataHandler* g_dataHandler;
int strcpy_s(char* dest, size_t size, const char* src);
unsigned int __cdecl SoundFlagsToAudioFlags(unsigned int flags);
bool GetSoundPathAndFlags(unsigned int formID, char* path, unsigned int* flags, TESSound** outSound);
struct Base_82efb0
{
    virtual ~Base_82efb0();
};
struct FUN_0082ef50 : public Base_82efb0
{
    void RemoveAll();
    virtual ~FUN_0082ef50();
};
extern "C" void __cdecl FUN_00406d30(char*, unsigned int, const char*);
extern "C" void* __cdecl FUN_00afdf20(const char*, int, int, int);
struct FNVHandle
{
    virtual ~FNVHandle();
    bool TESAnimGroup_GetDecal();
};
struct FUN_0082f240
{
    FUN_0082f240();
    virtual ~FUN_0082f240();
};
struct FUN_0044fae0
{
    FUN_0044fae0();
    ~FUN_0044fae0();
    unsigned int state00;
    unsigned int state04;
    unsigned int state08;
    unsigned int state0c;
    unsigned int state10;
    unsigned int state14;
    unsigned int state18;
    unsigned int state1c;
    unsigned int state20;
};
struct FUN_0082f010 : FUN_0082f240
{
    char path[0x104];
    FNVHandle* handle;
    FUN_0044fae0 lock;
    unsigned __int64 counter;
    FUN_0082f010(const char* pathName);
    virtual ~FUN_0082f010();
};
extern int DAT_010a2480;
struct ProbeTarget
{
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14(int a, int b);
    bool TESAnimGroup_GetDecal();
};
class FUN_0082f310_cls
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
    ProbeTarget* m_108;
    unsigned int unk10C;
    unsigned int unk110;
    unsigned int unk114;
    unsigned int unk118;
    unsigned int unk11C;
    unsigned int unk120;
    unsigned int unk124;
    __int64 m_128;
    __int64 m_130;

  public:
    int CBSAStream_Seek(__int64 value);
};
struct StreamLock
{
    void* m_cs;
    StreamLock(void* cs);
    ~StreamLock();
};
struct StreamFile
{
    bool IsValid();
    unsigned int Read(void* buffer, unsigned int size);
};
struct ArchiveStream
{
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
    StreamFile* file;
    int lock;
    int unk110;
    int unk114;
    int unk118;
    int unk11C;
    int unk120;
    int unk124;
    __int64 size;
    __int64 pos;
    int CBSAStream_Read(void* buffer, unsigned int count, int unused, unsigned int* bytesRead);
};
// FUN_0082f6c0 @ 0x0082f6c0 (size 150)
// Base-object destructor of a thread-like class: clears the "running" flag bit,
// signals the object at +0x34, waits for the worker thread to leave, closes its
// handle, then runs the base class destructor.
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
void __cdecl BSSleep(int auiMSec);
struct FUN_00aa63c0
{
    virtual ~FUN_00aa63c0();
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
};
struct FUN_0082f6c0 : FUN_00aa63c0
{
    void* unk30;
    int unk34;
    int unk38;
    unsigned int unk3C;

    void CopyAndSleep(void* arg);
    virtual ~FUN_0082f6c0();
};
extern unsigned int DAT_011dd1f4;
void __cdecl FormHeapFreeAndLog_00401030(unsigned int p);
struct FUN_0082f9c0_obj
{
    virtual int unk00(int a);
};
void __cdecl FalloutAudioMedia_Shutdown();
int __stdcall Runtime_ReturnZero(int unused);
// PlayWeaponSound v2 (worker11): pack types reused; extra callees via shell classes
struct Entry
{
    BSSoundHandle ch0;
    BSSoundHandle ch1;
    void* f18;
    unsigned int f1c;
    float f20;
    bool __thiscall FUN_00ad8ce0();
};
struct BSAudioShell
{
    NiPoint3 __thiscall BSAudio_GetListenerPosition();
    BSSoundHandle __thiscall BSAudio_GetSoundHandleByFilename(const char* name);
};
struct Weap
{
    TESSound* __thiscall TESObjectWEAP_GetAttackSound(bool v);
    void* __thiscall GetPointerByFlag(bool v);
    TESSound* __thiscall GetValueByFlag(bool v);
};
struct VObj1d0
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
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void* VCall1d0();
};
struct VObj148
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
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void* VCall148();
};
struct ProcResult
{
    bool __thiscall HasEffect(int v);
};
struct Cell
{
    bool __thiscall FUN_00425fd0();
    bool __thiscall FUN_00454b10();
};
struct Player
{
    Cell* __thiscall FUN_008d6f30();
    VObj148* __thiscall FUN_008d8520();
};
struct ListObj
{
    NiPoint3* __thiscall NiAVObject_GetWorldTranslate();
};
struct SettingObj
{
    float* __thiscall Setting_Float_00403e20();
};
bool __cdecl ImpactMixer_GetGunshotsInitialized();
bool __fastcall PlayerCharacter_IsActually3rdPerson(void* p);
void* __cdecl BSAudio_QInstance();
unsigned int __cdecl Cmd_GetSessionTime_Execute();
bool __cdecl FUN_0082eca0(void* snd, NiPoint3 pos, float v);
extern Player* DAT_011dea3c;
extern NiPoint3 DAT_011f426c;
extern const float DAT_01016970;
extern SettingObj DAT_011dd008;
extern SettingObj DAT_011dd034;
extern SettingObj DAT_011dd0ac;
extern SettingObj DAT_011dcff4;
extern Entry DAT_011dd9e8[20];
void __cdecl ImpactMixer_PlayGunshot(Weap* a0, VObj1d0* a1, ListObj* aOriginNode, bool abPlayer);
class B3B6B0MapBase
{
  public:
    virtual ~B3B6B0MapBase();

    void RemoveAll();

    unsigned int m_uiHashSize;
    void** m_ppkHashTable;
    unsigned int m_uiCount;
};
class FUN_0083b6b0 : public B3B6B0MapBase
{
  public:
    virtual ~FUN_0083b6b0();
};
struct FUN_0083da30_cls
{
    int m_00;

    int ApplyMaskedOffset(int aValue);
};
struct EffectTime
{
    unsigned int unk00, unk04, unk08, unk0C, unk10, unk14, unk18, unk1C, unk20, unk24, unk28, unk2C, unk30, unk34;
    float time38;
    unsigned int unk3C, unk40, unk44;
    float time48;
    void AdvanceParticleTimes(float);
};
struct EffectHandle
{
    EffectTime* Modelloader_GetReferencedThis();
};
struct SpellTimes
{
    float FUN_009a7c40();
    float NiPSysSpawnModifier_GetLifeSpan();
};
struct EffectCollection
{
    unsigned int unk00, unk04, unk08, unk0C, unk10, unk14, unk18, unk1C, unk20, unk24, unk28, unk2C;
    unsigned int FUN_0044ddc0();
    EffectHandle* BSSimpleArray_NiAVObject_1024_GetAt(unsigned int);
};
float BSMAX_00404010(float, float);
struct FUN_008216c0_shell
{
    unsigned int unk00, unk04, unk08, unk0C, unk10, unk14, unk18, unk1C, unk20, unk24;
    bool reset;
    unsigned int unk2C;
    SpellTimes* spell;
    float time;
    EffectCollection effects;
    EffectHandle active;
    void MagicShaderHitEffect_ResetAlphaTimer();
};
// Minimal declarations for the process list and its polymorphic entries.
#include "../../include/MobileObjectProcessArray.h"
struct ProcessRegistry
{
    MobileObjectProcessArray* FUN_00717e50();
};
extern ProcessRegistry DAT_011e0e80;
extern Actor* g_thePlayer;
struct CasterUpdate : BE, BCaster_S
{
    void UpdateCasters();
};
unsigned int __cdecl GetFlagMask(unsigned int auiFlags);
unsigned int __cdecl ApplySoundFormToGameSound(BSSoundHandle* apSound, void* apForm, unsigned int* apFlags);
class Thread82F
{
  public:
    virtual void vfn00();
    virtual void vfn04();
    virtual void vfn08();
    virtual void vfn0C();
    virtual void vfn10();
    virtual void vfn14();
    virtual void vfn18();
    virtual unsigned int GetPosition();

    bool IsRunning();
};
class Stream82F
{
  public:
    unsigned __int64 GetStreamPosition(unsigned __int64* puiPosition);

    void* m_ppVirtualMethodTable;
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
    Thread82F* m_pBackgroundLoadThread;
    int unk10C;
    int unk110;
    int unk114;
    int unk118;
    int unk11C;
    int unk120;
    int unk124;
    unsigned __int64 m_uiPosition;
};
struct AudGuid
{
    unsigned long d0;
    unsigned long d1;
    unsigned long d2;
    unsigned long d3;
};
extern "C" __declspec(dllimport) long __stdcall CoInitializeEx(void* reserved, unsigned long flags);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long ms);
struct IAudUnk
{
    virtual long __stdcall QueryInterface(const AudGuid& iid, void** out);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
};
struct IAudGraph : IAudUnk
{
    virtual long __stdcall AddFilter(IAudUnk* filter, const wchar_t* name);
};
struct IAudBuilder : IAudUnk
{
    virtual long __stdcall v0C();
    virtual long __stdcall v10();
    virtual long __stdcall v14();
    virtual long __stdcall v18();
    virtual long __stdcall v1C();
    virtual long __stdcall v20();
    virtual long __stdcall v24();
    virtual long __stdcall v28();
    virtual long __stdcall v2C();
    virtual long __stdcall Render(IAudUnk* pin);
};
struct IAudDispatch : IAudUnk
{
    virtual long __stdcall d0C();
    virtual long __stdcall d10();
    virtual long __stdcall d14();
    virtual long __stdcall d18();
};
struct IAudBasicAudio : IAudDispatch
{
    virtual long __stdcall put_Volume(long volume);
};
struct IAudControl : IAudDispatch
{
    virtual long __stdcall Run();
    virtual long __stdcall Pause();
    virtual long __stdcall Stop();
};
struct IAudPosition : IAudDispatch
{
    virtual long __stdcall get_Duration(double* len);
    virtual long __stdcall put_CurrentPosition(double t);
    virtual long __stdcall get_CurrentPosition(double* t);
};
struct IAudEvent : IAudDispatch
{
    virtual long __stdcall e1C();
    virtual long __stdcall GetEvent(long* code, long* p1, long* p2, long timeout);
    virtual long __stdcall e24();
    virtual long __stdcall e28();
    virtual long __stdcall e2C();
    virtual long __stdcall FreeEventParams(long code, long p1, long p2);
};
struct AudMediaType
{
    AudGuid majortype;
    AudGuid subtype;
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
    AudMediaType();
    ~AudMediaType();
};
struct AudReader
{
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
    AudReader(char* path);
    virtual ~AudReader();
    bool IsOpen();
};
struct AudPinBase
{
    virtual void p00();
    int unk04;
    int unk08;
};
struct AudPin : AudPinBase, IAudUnk
{
};
struct AudFilterBase
{
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0C();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual AudPin* GetPin(int index);
    int unk04;
    int unk08;
};
struct AudFilter : AudFilterBase, IAudUnk
{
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
    int unk1E0;
    int unk1E4;
    AudFilter(AudReader* reader, AudMediaType* mt, long* hr);
};
struct AudSetting
{
    int* Get();
};
struct AudTimer
{
    unsigned int GetTime();
    bool IsPaused();
    void Reset();
};
AudTimer* __cdecl AudGetTimer();
unsigned int __cdecl AudMin(unsigned int a, unsigned int b);
void __cdecl AudLock();
void __cdecl AudUnlock();
void __cdecl AudStrCpy(char* dst, unsigned int size, const char* src);
void __cdecl AudPrint(const char* fmt, ...);
int __cdecl AudStrStr(char* s, const char* sub);
float __cdecl AudTargetVolume(int type, float value);
float __cdecl AudToDecibel(float value);
extern AudSetting DAT_011dcfd4;
extern int DAT_011dd370;
extern double DAT_01032980;
extern void* DAT_011dd3b0;
extern unsigned char DAT_011dd312;
extern AudGuid DAT_0107cae8;
extern AudGuid DAT_0107caf8;
extern AudGuid DAT_0107cb18;
extern AudGuid DAT_01093c0c;
extern AudGuid DAT_01093b5c;
extern AudGuid DAT_0107cad8;
extern AudGuid DAT_0107caa8;
extern AudGuid DAT_0107cac8;
extern AudGuid DAT_0107cab8;
extern float DAT_011dd300;
extern float DAT_011dd304;
extern float DAT_011dd308;
extern float DAT_011dd30c;
extern char DAT_011dd310;
extern int DAT_011dd314;
extern unsigned int DAT_011dd318;
extern unsigned int DAT_011dd31c;
extern unsigned int DAT_011dd320;
extern unsigned int DAT_011dd324;
extern unsigned int DAT_011dd328;
extern unsigned int DAT_011dd32c;
extern unsigned int DAT_011dd330;
extern int DAT_011dd334;
extern char DAT_011dd0f0[];
extern float DAT_011dd338;
extern float DAT_011dd33c;
extern float DAT_011dd340;
extern float DAT_011dd344;
extern char DAT_011dd311;
extern int DAT_011dd348;
extern unsigned int DAT_011dd34c;
extern unsigned int DAT_011dd350;
extern unsigned int DAT_011dd354;
extern unsigned int DAT_011dd358;
extern unsigned int DAT_011dd35c;
extern unsigned int DAT_011dd360;
extern unsigned int DAT_011dd364;
extern int DAT_011dd368;
extern char DAT_011dd1f8[];
int __cdecl FalloutAudioMedia_ThreadProc(int* input);
struct FUN_00831f10_Target
{
    virtual void unk00();
    virtual void unk04();
    virtual void __stdcall unk08();
};
void __stdcall CallVirtualOnContainedNode(char* a1);
struct SoundEntry
{
    TESSound* form;
};
struct SoundListNode
{
    SoundEntry** Data();
    SoundListNode* Next();
};
struct SoundQueue
{
    void SaveGame(BGSSaveFormBuffer* buffer);
};
struct SoundTimer
{
    SoundQueue* m_queue;
    int unk04;
    unsigned int m_uiStartTime;
    int m_fAnimationDuration;
    unsigned char m_flag10;
    unsigned char m_flag11;
    int unk14;
    SoundListNode m_kNode;
    void RadioEntry_Data_Save(BGSSaveFormBuffer* buffer);
};

// These declarations name the existing BSStringT ABI accessors omitted from
// the supplied class declaration; they add no storage or replacement bodies.
struct StringAccess530
{
    unsigned int BSStringT_char_Length();
    char* ApplyMaskedOffset(unsigned int);
};
struct BraceString530 : BSStringT<char>
{
    BSStringT<char> BSStringT_char_RemoveCurlyContent();
};
// @fnv 0x0083d8b0
// src: COMMUNITY 0x0083d8b0
// pdb: BSStringT<char>::RemoveCurlyContent | DialogueResponse.obj | retail, call graph, high
// pdb locals: destiter, sCulled, chariter, bInCurlys
BSStringT<char> BraceString530::BSStringT_char_RemoveCurlyContent()
{
    unsigned int output6 = 0;  // next output character
    int depth_ = 0;            // nesting depth
    unsigned int index4;       // input character index
    BSStringT<char> result;
    result.Set(String(), 0);
    for (index4 = 0; index4 < ((StringAccess530*)this)->BSStringT_char_Length(); ++index4)
    {
        if (String()[index4] == '{')
        {
            ++depth_;
        }
        else if (String()[index4] == '}')
        {
            depth_ = depth_ == 0 ? 0 : depth_ - 1;
        }
        if (depth_ == 0)
        {
            if (String()[index4] != '}')
            {
                *((StringAccess530*)&result)->ApplyMaskedOffset(output6) = String()[index4];
                ++output6;
            }
        }
    }
    if (output6 < ((StringAccess530*)&result)->BSStringT_char_Length())
    {
        *((StringAccess530*)&result)->ApplyMaskedOffset(output6) = 0;
    }
    result.SetLength(output6);
    return result;
}
