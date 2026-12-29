#include "fnv_win32_ui_queries.h"

// @fnv 0x0054c740
// Loaded scenes own two *different* lists (00544CE0). Their native
// vectors are already in the PC's prepend order. Do not walk +4C/+54
// as linked lists in the native scene or assume +C4 in TESObjectCELL.
bool TESObjectCELL::RunScripts(bool ignore3D, bool /*ignoreActors*/)
{
    const ScopedCellReferences lock(*this);
    auto visit = [ignore3D](TESObjectREFR* ref) {
        if (!ref || !(ignore3D || ref->Get3D() || static_cast<const TESForm&>(*ref).GetDisabled()))
            return false;
        return ref->TESObjectREFR_RunScript() && !ignore3D;
    };

    if (loadedData)
    {
        auto* scene = loadedData;
        for (size_t i = 0; i < scene->scripted.size(); ++i)
        {
            if (visit(scene->scripted[i]))
                return true;
        }
    }
    else if (ignore3D)
    {
        for (auto* node = &references; node; )
        {
            auto* ref = node->m_item;
            node = node->m_pkNext; // advance before dispatch, including null entries
            visit(ref);
        }
    }
    if (loadedData && !Interface_IsInMenuMode())
    {
        // Erasing the head promotes the next entry; a middle erase
        // likewise leaves its successor at the same index.
        auto& active = loadedData->activating;
        for (size_t i = 0; i < active.size(); )
        {
            if (active[i]->UpdateChildActivates())
                ++i;
            else
                active.erase(active.begin() + i);
        }
    }
    return false;
}
