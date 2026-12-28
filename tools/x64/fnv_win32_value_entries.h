#pragma once

// Receivers point at a secondary component, not the start of the form.
struct MiscValueEntry {
    void Save(unsigned);
    unsigned short SaveSize(unsigned);
    void Load(unsigned, unsigned);
};
struct AmmoValueEntry {
    unsigned short SaveSize(unsigned);
    void Load(unsigned, unsigned);
    void Save(unsigned);
};
struct ArmorValueEntry {
    unsigned short SaveSize(unsigned);
    void Load(unsigned, unsigned);
    void Save(unsigned);
};
struct BookValueEntry {
    void Load(unsigned, unsigned);
    void Save(unsigned);
};
struct ItemModValueEntry {
    unsigned short SaveSize(unsigned);
    void Load(unsigned, unsigned);
    void Save(unsigned);
};
struct WeaponValueEntry {
    void Save(unsigned);
    unsigned short SaveSize(unsigned);
    void Load(unsigned, unsigned);
};
// The other +78 entries forward to base-only implementations.
struct FormOnlyEntry78 {
    void Load(unsigned, unsigned);
    void Save(unsigned);
    unsigned short SaveSize(unsigned);
};
