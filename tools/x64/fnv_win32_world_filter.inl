#include "fnv_win32_world_walk.h"
#include "fnv_setting_globals.h"
#include "bhkNiCollisionObject.h"

TESObjectREFR* TESObjectREFR_FindReferenceFor3D(NiAVObject*);

namespace FnvWorldWalk {
void __cdecl Add(NiCollisionObject*, CollisionObjectCountContext*);

static void SkipAdd(NiAVObject* node, CollisionObjectCountContext* data)
{
    node->SetBit(false, 2u);
    node->SetBit(false, 4u);
    node->SetBit(true, 0x10u);
    data->bRecurse = false;
}

// @fnv 0x005764f0
void __cdecl FilteredAddObject(NiCollisionObject* collision, CollisionObjectCountContext* data)
{
    if (*g_011ca394.Bool())
    {
        SkipAdd(collision->m_pkSceneObject, data);
        return;
    }
    if (*g_011ca3ec.Bool() && collision)
    {
        auto* node = collision->m_pkSceneObject;
        auto* ref = TESObjectREFR_FindReferenceFor3D(node);
        if (ref && ref->GetObjectReference() &&
            TESContainer::IsValidContainerType(static_cast<unsigned char>(ref->GetObjectReference()->GetFormType())))
        {
            // Unlike a portable light, a fixed light must still enter the world.
            if (ref->GetObjectReference()->GetFormType() == 0x1e)
            {
                auto* light = static_cast<TESObjectLIGH*>(ref->GetObjectReference());
                if (light && !light->GetCanCarry())
                {
                    Add(collision, data);
                    return;
                }
            }
            SkipAdd(node, data);
            return;
        }
    }
    // C66FF0 directly: dispatching through handlers[0] would recurse.
    Add(collision, data);
}
}

namespace FnvStartup {
void InstallWorldActivationCallback()
{
    FnvWorldWalk::SetHandler(0, FnvWorldWalk::FilteredAddObject);
}
}
