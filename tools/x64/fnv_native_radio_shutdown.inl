// PC 00832010. List nodes and the objects stored in them have different
// lifetimes. Only the first two lists own objects; the third holds IDs.
#include "fnv_native_radio_lists.h"
#include "fnv_native_radio_list_ops.inl"
#include "fnv_native_conversation.h"

void FalloutRadio_Shutdown()
{
    DAT_011dd436 = 1;
    FalloutRadio::RefreshRadioReceivers(true);
    for (auto* node = &DAT_011dd554; node && !node->IsEmpty(); node = node->GetNext())
    {
        auto& current = node->GetItem()->station.conversation;
        if (current)
        {
            delete current;
            current = nullptr;
        }
        node->GetItem()->FalloutRadio_FORadioStation_ScalarDtor(true);
    }
    DAT_011dd554.RemoveAll();
    for (auto* node = &DAT_011dd58c; node && !node->IsEmpty(); node = node->GetNext())
        if (auto* receiver = node->GetItem())
            receiver->FalloutRadio_FORadioReceiver_ScalarDtor(true);
    DAT_011dd58c.RemoveAll();
    DAT_011dd59c.RemoveAll();
}
