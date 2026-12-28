#pragma once
namespace FnvCharacter {
struct ControllerDeletion {
    void destruct();
    void* destroy(unsigned flags);
};
struct ContextDeletion { void* destroy(unsigned flags); };
struct ListenerDeletion { void* destroy(unsigned flags); };
}
