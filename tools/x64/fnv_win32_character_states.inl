#include "fnv_win32_character_state.h"
#include "hkMemoryRouter.h"
#include <cstring>

class S_00cd3c20_Obj;
void __stdcall bhkCharacterStateClimbing_Update(S_00cd3c20_Obj*);
struct PhysicsDataBlock;
struct Vector4Data;

// PC RTTI at the 010C4944 and 010C496C tables. Slots 4/5 are CD3B00
// and CD3B10 (ret 16), slots 6/7 both C6C760 (ret 12).
class FnvSimpleCharacterState : public hkReferencedObject {
public:
    static void operator delete(void* block) noexcept {
        unsigned short bytes;
        std::memcpy(&bytes, static_cast<unsigned char*>(block) + sizeof(hkBaseObject), sizeof(bytes));
        hkMemoryRouter::getInstance().heap().blockFree(block, bytes);
    }
    virtual int stateId() const = 0;
    virtual void enter(hkpCharacterContext&, int, const PhysicsDataBlock&, Vector4Data&) {}
    virtual void leave(hkpCharacterContext&, int, const PhysicsDataBlock&, Vector4Data&) {}
    virtual void change(hkpCharacterContext*, const PhysicsDataBlock&, Vector4Data&) {}
    virtual void update(hkpCharacterContext*, const PhysicsDataBlock&, Vector4Data&) {}
    virtual void updateController(void* controller) = 0;
};

// These constructors must be user-provided, not "= default": value
// initialization would otherwise zero the size written by operator new
// at +4 before hkReferencedObject initializes the count at +6.
class bhkCharacterStateClimbing final : public FnvSimpleCharacterState {
public:
    bhkCharacterStateClimbing() {}
    int stateId() const override { return 3; } // A6A000
    void updateController(void* controller) override {
        bhkCharacterStateClimbing_Update(static_cast<S_00cd3c20_Obj*>(controller));
    }
};

class bhkCharacterStateFlying final : public FnvSimpleCharacterState {
public:
    bhkCharacterStateFlying() {}
    int stateId() const override { return 4; } // E9ECC0
    void updateController(void*) override {} // A89AF0: ret 4
};
static_assert(sizeof(bhkCharacterStateClimbing) == 8 && sizeof(bhkCharacterStateFlying) == 8);

// The remaining five PC tables use the same transition slots. Slot 8
// takes a full controller, not the embedded hkpCharacterContext.
class bhkCharacterStateOnGround final : public FnvSimpleCharacterState {
public:
    bhkCharacterStateOnGround() : stopVertical(true) {} // 00CD47E0
    bool stopVertical;
    int stateId() const override { return 0; }
    void updateController(void* controller) override;
};

class bhkCharacterStateInAir final : public FnvSimpleCharacterState {
public:
    bhkCharacterStateInAir() : m_vScale(2000.0f) {} // 00CD3F90, from 01013970
    float m_vScale;
    int stateId() const override { return 2; }
    void updateController(void* controller) override;
};

class bhkCharacterStateSwimming final : public FnvSimpleCharacterState {
public:
    bhkCharacterStateSwimming() {}
    int stateId() const override { return 5; }
    void updateController(void* controller) override;
};

class bhkCharacterStateJumping final : public FnvSimpleCharacterState {
public:
    bhkCharacterStateJumping() {}
    int stateId() const override { return 1; }
    void updateController(void* controller) override;
};

class bhkCharacterStateProjectile final : public FnvSimpleCharacterState {
public:
    bhkCharacterStateProjectile() {}
    int stateId() const override { return 6; }
    void updateController(void* controller) override;
};
static_assert(sizeof(bhkCharacterStateOnGround) == 12 && offsetof(bhkCharacterStateOnGround, stopVertical) == 8);
static_assert(sizeof(bhkCharacterStateInAir) == 12 && offsetof(bhkCharacterStateInAir, m_vScale) == 8);
static_assert(sizeof(bhkCharacterStateSwimming) == 8 && sizeof(bhkCharacterStateJumping) == 8);
static_assert(sizeof(bhkCharacterStateProjectile) == 8);
