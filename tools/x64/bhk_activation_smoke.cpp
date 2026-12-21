// PC 00C6A270. Record only the BSX lookup and the call into the scene walker.
#if !defined(_M_IX86) || defined(NDEBUG)
#error Requires Win32 and enabled assertions
#endif
#include <cassert>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include "NiAVObject.h"
#include "BSXFlags.h"
#include "bhkWorldActivate.h"
#include "bhk_activation_body.inl"

static_assert(sizeof(BSXFlags) == 0x10 && offsetof(BSXFlags, m_iValue) == 0xc);
static_assert(sizeof(CollisionObjectCountContext) == 0x1c);
static_assert(offsetof(CollisionObjectCountContext, pCurrentObject) == 0);
static_assert(offsetof(CollisionObjectCountContext, bRecurse) == 4);
static_assert(offsetof(CollisionObjectCountContext, uiTraversalFlags) == 8);
static_assert(offsetof(CollisionObjectCountContext, uiActivate) == 0xc);

namespace {
template<class T> struct Storage {
    alignas(T) unsigned char bytes[sizeof(T)]{};
    T* get() { return reinterpret_cast<T*>(bytes); }
};
Storage<NiAVObject> root;
Storage<BSXFlags> flags;
BSXFlags* extra;
unsigned lookups, walks;
bool expectedActivate, expectedRecurse;

void Callback(NiCollisionObject*, CollisionObjectCountContext*)
{
    assert(false && "Only the walker should invoke the callback");
}
}

extern "C" {
CollisionObjectCountCallback DAT_011afeb8;
}

void* __cdecl GetExtraDataChecked(NiAVObject* object)
{
    assert(object == root.get() && !walks);
    ++lookups;
    return extra;
}

void bhkWorld_DoObjectRec(NiAVObject* object, CollisionObjectCountContext* context,
                          CollisionObjectCountCallback callback)
{
    assert(object == root.get() && callback == Callback && context);
    assert(!context->pCurrentObject && context->bRecurse == expectedRecurse);
    assert(context->uiTraversalFlags == 12 && context->uiActivate == unsigned(expectedActivate));
    ++walks;
}

static void Check(NiAVObject* object, BSXFlags* state, bool force, bool accepted)
{
    extra = state;
    const auto beforeRoot = root;
    const auto beforeFlags = flags;
    for (bool installed : {false, true})
        for (bool activate : {false, true})
            for (bool recurse : {false, true})
            {
                auto callback = installed ? Callback : nullptr;
                DAT_011afeb8 = callback;
                expectedActivate = activate;
                expectedRecurse = recurse;
                lookups = walks = 0;
                assert(bhkWorld_Activate(object, activate, recurse, force) == accepted);
                assert(lookups == unsigned(object && !force));
                assert(walks == unsigned(accepted && installed));
                assert(DAT_011afeb8 == callback);
                assert(!std::memcmp(root.bytes, beforeRoot.bytes, sizeof(root.bytes)));
                assert(!std::memcmp(flags.bytes, beforeFlags.bytes, sizeof(flags.bytes)));
            }
}

int main()
{
    flags.get()->m_iValue = 2;
    Check(nullptr, flags.get(), false, false);
    Check(nullptr, flags.get(), true, false);
    Check(root.get(), nullptr, false, false);
    Check(root.get(), nullptr, true, true);
    Check(root.get(), flags.get(), false, true);
    flags.get()->m_iValue = ~2;
    Check(root.get(), flags.get(), false, false);
    Check(root.get(), flags.get(), true, true);
    flags.get()->m_iValue = -1;
    Check(root.get(), flags.get(), false, true);
    std::puts("Win32 bhkWorld activation: BSX gate, force, callback and traversal packet passed");
}
