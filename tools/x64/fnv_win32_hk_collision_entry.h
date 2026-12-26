#pragma once
struct S_00dcdd80_Collidable {
    int words[4];
    signed char m_iOwnerOffset;
    char unknown[7];
    signed char m_type;
    void* getOwner() { return reinterpret_cast<char*>(this) + m_iOwnerOffset; }
    hkpEntity* entity() { return m_type == 1 ? static_cast<hkpEntity*>(getOwner()) : nullptr; }
};

struct ContactManagerView {
    void** table;
    char pad[0x1c];
    unsigned char* ids;
    int idCount;
    char pad28[0x14];
    hkpSimpleContactConstraintAtom* atom;

    int type() {
        using Getter = int (__thiscall*)(ContactManagerView*);
        return reinterpret_cast<Getter>(table[13])(this);
    }
};
struct S_00dcdd80_Item {
    int unk00, unk04;
    ContactManagerView* manager;
    int unk0C;
    S_00dcdd80_Collidable* unk10;
    S_00dcdd80_Collidable* bodyB;
};
static_assert(offsetof(S_00dcdd80_Collidable, m_type) == 0x18);
static_assert(offsetof(ContactManagerView, ids) == 0x20);
static_assert(offsetof(ContactManagerView, atom) == 0x3c);
static_assert(offsetof(S_00dcdd80_Item, manager) == 8);
static_assert(offsetof(S_00dcdd80_Item, bodyB) == 0x14);
