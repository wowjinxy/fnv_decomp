#pragma once
#include "hkReferencedObject.h"
#include "hkMemoryRouter.h"
#include "hkArray.h"

// Original callback/type pairs. Not the native boot registry of std::functions.
struct hkPairDDFB { void* object; void* key; };
struct S_00ddfcd0_RefObj : hkReferencedObject {};
class hkOwnerDDFB : public S_00ddfcd0_RefObj {
public:
    hkArrayBase<hkPairDDFB> pairs;
    void AddPairIfKeyAbsent(void* object, void* key);
};

struct S_00ddfcd0_Obj final : hkOwnerDDFB {
    ~S_00ddfcd0_Obj() override;
    static void operator delete(void* p) noexcept;
};
static_assert(sizeof(hkPairDDFB) == 8 && offsetof(hkPairDDFB, key) == 4);
static_assert(offsetof(hkOwnerDDFB, pairs) == 8);
static_assert(sizeof(S_00ddfcd0_Obj) == 0x14);
S_00ddfcd0_RefObj* hkpUserShapeDisplayBuildercreate();
