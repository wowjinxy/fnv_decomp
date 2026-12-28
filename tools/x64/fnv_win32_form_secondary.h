#pragma once
// Layout-only receivers for the three distinct PC secondary entries.
// These are not interchangeable constructors or owners of any storage.
struct ConstructibleModelEntry {
    void* Destroy(unsigned flags);
};
struct MovableStaticModelEntry {
    void* Destroy(unsigned flags);
};
struct IngredientMagicEntry {
    bool InverseFlagOne();
    void setAutoCalc(bool value);
};

struct ActorSpellEntry {
    unsigned short SaveSize(unsigned);
    void Save(unsigned);
    void Load(unsigned, unsigned);
};
struct ActorAIEntry {
    unsigned short SaveSize(unsigned);
    void Save(unsigned);
    void Load(unsigned, unsigned);
};
