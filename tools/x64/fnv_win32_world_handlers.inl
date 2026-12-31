#include "fnv_win32_world_walk.h"

// C68900 always passes two pointers, caller clean-up, and ignores EAX.
// Keep a uniform function type at the indirect call. Some recovered
// implementations have just one parameter or return a value.
namespace FnvWorldWalk {
void __cdecl Add(NiCollisionObject* object, CollisionObjectCountContext* data)
{
    bhkWorld_AddObject(reinterpret_cast<ControlledObj*>(object), reinterpret_cast<UpdateData*>(data));
}

template<class Object, class Arg, class Result, Result(__cdecl* Method)(Object*, Arg*)>
static void __cdecl Apply(NiCollisionObject* object, CollisionObjectCountContext* data)
{
    Method(reinterpret_cast<Object*>(object), reinterpret_cast<Arg*>(data));
}

template<class Object, void(__cdecl* Method)(Object*)>
static void __cdecl ApplyObject(NiCollisionObject* object, CollisionObjectCountContext*)
{
    Method(reinterpret_cast<Object*>(object));
}

CollisionObjectCountCallback handlers[18] = {
    Add,                                                                    // C66FF0
    ApplyObject<FUN_00c67110_s, bhkWorld_RemoveObject>,                      // C67110
    ApplyObject<FUN_00c66250_cls, bhkWorld_NI2HKObject>,                     // C66250
    Apply<unsigned short, unsigned, void, SetFlagFromField>,                 // C66260
    ApplyObject<FUN_00c671f0_Obj, ReleaseOwnerReference>,                     // C671F0
    Apply<FUN_00c66280_obj, FUN_00c66280_arg, int, CallVirtualWithArg>,       // C66280
    Apply<void, void, bool, bhkWorld_DebugDisplayObject>,                    // C662B0
    Apply<C67240WorldObject, C67240Params, void, ApplyLayerToRefObject>,     // C67240
    Apply<C67260CollisionObject, C67260Context, void, CountEntityAndClearRecurse>,
    Apply<EntityRef_c672, MotionParams_c672, void, bhkWorld_ChangeLayerObject>,
    ApplyObject<PhysOwner, bhkWorld_FixedToKeyframedObject>,                 // C689C0
    Apply<C67320Source, C67320Params, void, bhkWorld_ShiftPosition>,          // C67320
    Apply<FUN_00c671b0_source, FUN_00c671b0_state, void, SetEnabledOnDispatcherObject>,
    Apply<FUN_00c662d0_Obj, Param2Struct, void, DispatchOnParamFlag>,         // C662D0
    Apply<FUN_00c67130_First, FUN_00c67130_Second, void, SetEnabledFromFlag>,
    Apply<BhkPhysRecord, BhkPhysParam, void, SetBodyFloat94>,                 // C67150
    Apply<FUN_00c67180_Owner, FUN_00c67180_Arg, void, SetTargetFloat>,        // C67180
    Apply<Fnv68990Holder, Fnv68990Arg, void, SetFlaggedBit40>,                // C68990
};
static_assert(sizeof(handlers) == 0x48);
}
