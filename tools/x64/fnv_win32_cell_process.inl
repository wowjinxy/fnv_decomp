// 96E150 has one caller, 54AF40. The cell lock protects traversal; the
// process update lock is only attempted when removing an existing process.
static_assert(offsetof(ProcessLists, m_kMobileObjectProcessList) == 4);
static_assert(offsetof(ProcessLists, kUpdateLock) == 0x10320);
static_assert(offsetof(MobileObject, pCurrentProcess) == 0x68);
static_assert(offsetof(BaseProcess, m_eProcessType) == 0x28);
static_assert(sizeof(BSSimpleList<TESObjectREFR*>) == 8);
static_assert(offsetof(BSSimpleList<TESObjectREFR*>, m_pkNext) == 4);

// @fnv 0x0045cd60
PROCESS_TYPE BaseProcess::GetProcessLevel()
{
    return m_eProcessType;
}

// @fnv 0x00931e80
void MobileObject::ClearCurrentProcess()
{
    delete pCurrentProcess;
    pCurrentProcess = nullptr;
}

namespace {
bool ChangeMobileProcess(MobileObject* object)
{
    // MobileObject 931880 and Actor 8860D0 return AL. The matching
    // Unk_98 declaration is void and cannot convey the restart result.
    using Change = bool (__thiscall*)(MobileObject*);
    return reinterpret_cast<Change>((*reinterpret_cast<void***>(object))[0x260 / sizeof(void*)])(object);
}
}

// @fnv 0x0096e150
void ProcessLists::ChangeProcessLevel(BSSimpleList<TESObjectREFR*>* head, bool enabled)
{
    auto* node = head;
    while (node && node->m_item)
    {
        MobileObject* object = node->m_item->IsMobileObject()
            ? static_cast<MobileObject*>(node->m_item) : nullptr;
        node = node->m_pkNext;
        if (!object)
            continue;
        if (!enabled)
        {
            AddMobileObjectToList(object);
            continue;
        }
        const TESForm& form = *object;
        if (form.IsDeleted() || form.GetDisabled())
        {
            if (object->GetCurrentProcess() && kUpdateLock.BSSpinLock_TryLock())
            {
                m_kMobileObjectProcessList.RemoveActor(object, object->GetCurrentProcessLevel());
                object->ClearCurrentProcess();
                kUpdateLock.Unlock();
            }
        }
        else if (object != ::_g_thePlayer && object->GetCurrentProcess() && !ChangeMobileProcess(object))
        {
            // The virtual call can delete the object and invalidate the saved successor.
            node = head;
        }
    }
}
