// @fnv 0x00e5c6b0
int hkxAttributeGroup::getBoolValue(const char* name, bool warn, unsigned char* out) const {
    if (auto* b = findBool(name)) {
        *out = *HkAttributes::samples<unsigned char>(b);
        return 0;
    }
    if (auto* i = findInt(name)) {
        *out = *HkAttributes::samples<int>(i) != 0;
        return 0;
    }
    if (warn) reportMissing("Bool attribute ", name, 50);
    return 1;
}

// @fnv 0x00e5c7a0
int hkxAttributeGroup::getIntValue(const char* name, bool warn, unsigned* out) const {
    auto* i = findInt(name);
    if (!i) {
        if (auto* b = findBool(name)) {
            *out = *HkAttributes::samples<unsigned char>(b) != 0;
            return 0;
        }
        i = findEnum(name);
    }
    if (i) {
        *out = *HkAttributes::samples<unsigned>(i);
        return 0;
    }
    if (warn) reportMissing("Integer attribute ", name, 90);
    return 1;
}

// @fnv 0x00e5c8a0
int hkxAttributeGroup::getUnsignedValue(const char* name, bool warn, unsigned* out) const {
    return getIntValue(name, warn, out);
}

// @fnv 0x00e5c8b0
int hkxAttributeGroup::getStringValue(const char* name, bool warn, const char** out) const {
    if (auto* s = findString(name)) {
        *out = HkAttributes::samples<hkStringPtr>(s)->cString();
        return 0;
    }
    if (auto* e = findEnum(name)) {
        const HkAttributes::Enum* table;
        std::memcpy(&table, reinterpret_cast<const char*>(e) + 0x20, sizeof(table));
        table->findValue(*HkAttributes::samples<int>(e), out);
        return 0; // E5C90D ignores lookup failure and leaves out untouched.
    }
    if (warn) reportMissing("String attribute ", name, 128);
    return 1;
}

// @fnv 0x00e5c9b0
int hkxAttributeGroup::getFloatValue(const char* name, bool warn, float* out) const {
    if (auto* f = findFloat(name)) {
        *out = *HkAttributes::samples<float>(f);
        return 0;
    }
    if (warn) reportMissing("Float attribute ", name, 145);
    return 1;
}
