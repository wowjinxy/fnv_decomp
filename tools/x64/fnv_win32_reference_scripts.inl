#include "Script.h"
#include "TESActorBase.h"
#include "TESObjectCONT.h"
#include "ExtraActivateRefChildren.h"
#include "GameTimerRecordGlobals.h"

static_assert(offsetof(MobileObject, pCurrentProcess) == 0x68);
static_assert(offsetof(TESObjectREFR, m_Extra) == 0x44);
static_assert(sizeof(ReferenceFloatEntry) == 8 && offsetof(ReferenceFloatEntry, m_fDelay) == 4);
static_assert(offsetof(ExtraActivateRefChildren, ChildList) == 0xC);
static_assert(offsetof(ExtraActivateRefChildren, f) == 0x14);

// @fnv 0x0055d310
TESContainer* __fastcall TESObjectREFR_HasContainer(TESObjectREFR* reference)
{
    if (!reference->GetObjectReference())
        return nullptr;
    switch (static_cast<const TESForm&>(*reference->GetObjectReference()).GetFormType())
    {
    case 0x2a:
    case 0x2b:
        return static_cast<TESActorBase*>(reference->GetObjectReference());
    case 0x1b:
        return static_cast<TESObjectCONT*>(reference->GetObjectReference());
    default:
        return nullptr;
    }
}

// @fnv 0x00565870
bool TESObjectREFR::TESObjectREFR_RunScript()
{
    if (static_cast<const TESForm&>(*this).IsDeleted() || !GetObjectReference())
        return false;
    bool invalidate = false;
    switch (static_cast<const TESForm&>(*GetObjectReference()).GetFormType())
    {
    case 0x2a:
    case 0x2b:
    {
        auto* mobile = static_cast<MobileObject*>(this);
        if (mobile->pCurrentProcess && !mobile->GetCurrentProcessLevel() && !GetNiNode())
            return false;
        [[fallthrough]];
    }
    case 0x1b:
        if (::TESObjectREFR_HasContainer(this))
            if (auto* inventory = InventoryChanges::CreateForReference(this))
                invalidate = inventory->RunScripts(this);
        break;
    }
    if (auto* script = GetExtraData()->ExtraDataList_GetScript())
    {
        auto* locals = GetExtraData()->ExtraDataList_GetScriptLocals();
        if (script->Run(this, locals, static_cast<TESObjectREFR*>(nullptr), false))
            invalidate = true;
        else if (locals)
            MarkAsModified(CHANGE_SCRIPT_VARIABLES);
        if (GetExtraData()->GetExtraData(0x75) && !IsMobileObject())
            vfn_140();
    }
    return invalidate;
}

// @fnv 0x0056a380
bool TESObjectREFR::UpdateChildActivates()
{
    const auto children = [this]() {
        return static_cast<ExtraActivateRefChildren*>(GetExtraData()->GetExtraData(0x54));
    };
    const float delta = ::g_timeGlobal.fDelta;
    auto* list = children();
    auto* node = list ? &list->ChildList : nullptr;
    auto* timer = children();
    const float current = timer ? timer->f : -1.f;
    float next = current + delta;
    bool pending = false;
    for (; node && (node->m_item || node->m_pkNext); node = node->m_pkNext)
    {
        auto* entry = node->m_item;
        if (entry->m_fDelay > current)
        {
            if (entry->m_fDelay <= next)
                entry->m_pFourthReference->Activate(this, false, static_cast<TESBoundObject*>(nullptr), 1);
            else
                pending = true;
        }
    }
    if (!pending)
    {
        MarkAsUnmodified(0x04000000);
        next = 0.f;
    }
    // The callbacks above may replace the extra. 0041EFF0 looks it up again.
    if (auto* target = children())
        target->f = next;
    return pending;
}
