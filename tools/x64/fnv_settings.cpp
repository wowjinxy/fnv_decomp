#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

#include "BSSimpleList.h"
#include "INISettingCollection.h"
#include "INIPrefSettingCollection.h"
#include "NiTPrimitiveArray.h"
#include "SettingT.h"
#include "fnv_startup_settings.h"
#include "fnv_game_settings.inl"

#include <cctype>
#include <cerrno>
#include <climits>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>

void* _NiMalloc_00aa1070(unsigned int);
void _NiFree_00aa10f0(void*);

namespace {
enum class Collection { Main, Prefs, Renderer, Registry, Game };
bool CatalogIsPref(const Setting*);
void AppendSettingViewerLine(NiTPrimitiveArray<char*>* target, const char* key, const char* value)
{
    // The viewer frees these strings and the NiTArray's storage with NiFree.
    unsigned slot = 0;
    while (slot < target->m_usSize && target->m_pBase[slot])
        ++slot;
    if (slot == target->m_usMaxSize)
    {
        if (slot == USHRT_MAX)
            return;
        unsigned capacity = slot + (target->m_usGrowBy ? target->m_usGrowBy : 1);
        if (capacity > USHRT_MAX)
            capacity = USHRT_MAX;
        auto** values = static_cast<char**>(_NiMalloc_00aa1070(capacity * sizeof(char*)));
        if (!values)
            return;
        std::memset(values, 0, capacity * sizeof(char*));
        if (target->m_pBase)
        {
            std::memcpy(values, target->m_pBase, slot * sizeof(char*));
            _NiFree_00aa10f0(target->m_pBase);
        }
        target->m_pBase = values;
        target->m_usMaxSize = static_cast<unsigned short>(capacity);
    }
    const size_t bytes = strlen(key) + strlen(value) + 4;
    if (bytes > UINT_MAX)
        return;
    auto* line = static_cast<char*>(_NiMalloc_00aa1070(static_cast<unsigned int>(bytes)));
    if (line)
    {
        sprintf_s(line, bytes, "%s = %s", key, value);
        target->m_pBase[slot] = line;
        ++target->m_usESize;
        if (slot >= target->m_usSize)
            target->m_usSize = static_cast<unsigned short>(slot + 1);
    }
}

bool StringKey(const char* key)
{
    return key && (key[0] == 's' || key[0] == 'S');
}

bool EquivalentKey(const char* left, const char* right)
{
    return left && right && _stricmp(left, right) == 0;
}
}

// 0x00404920/0x00404950. The upper-case S marks a heap-owned key followed
// by its string in the same allocation. Keep the native allocator paired here.
Setting::Setting() : uValue{}, pKey(nullptr) {}
Setting::Setting(const char* key, int value) : uValue{}, pKey(key)
{
    if (key && key[0] == 'b')
        uValue.b = value != 0;
    else
        uValue.i = value;
}
Setting::Setting(const char* key, float value) : uValue{}, pKey(key) { uValue.f = value; }
Setting::Setting(const char* key, char* value) : Setting(key, static_cast<const char*>(value)) {}
Setting::Setting(const char* key, const char* value) : uValue{}, pKey(nullptr)
{
    if (key && key[0] == 'S' && value)
    {
        // A borrowed key may also arrive with an ownership prefix. Make a
        // copy before storing it so it can be destroyed with every other S key.
        const size_t keyBytes = strlen(key) + 1;
        const size_t valueBytes = strlen(value) + 1;
        char* data = new char[keyBytes + valueBytes];
        memcpy(data, key, keyBytes);
        memcpy(data + keyBytes, value, valueBytes);
        pKey = data;
        uValue.str = data + keyBytes;
        return;
    }
    pKey = key && key[0] == 'S' ? nullptr : key;
    uValue.str = value;
}
Setting::~Setting()
{
    if (pKey && *pKey == 'S')
        delete[] pKey;
}

bool Setting::IsPrefSetting() { return static_cast<const Setting&>(*this).IsPrefSetting(); }
bool Setting::IsPrefSetting() const { return CatalogIsPref(this); }
const char* Setting::Name() { return pKey; }
// PC 0x004c69f0 delegates to the string field reader at 0x00403df0.
const char* Setting::GetString() { return String(); }
const char* Setting::String() { return uValue.str; }
const char* Setting::FUN_00403df0() { return GetString(); }
const char* Setting::FUN_004c69f0() { return GetString(); }
int* Setting::Int() { return &uValue.i; }
int* Setting::Setting_Int() { return Int(); }
float* Setting::Float() { return &uValue.f; }
float* Setting::GetFloat() { return Float(); }
float* Setting::Setting_Float_00403e20() { return Float(); }
#if defined(_M_IX86)
// PC 00408D60: optional receivers use a writable, reset-on-miss byte.
// Keep the nullable entry static; a null C++ member call is not valid.
bool* Setting::GetBoolValueAddress(Setting* setting)
{
    static bool missing;
    if (setting)
        return &setting->uValue.b;
    missing = false;
    return &missing;
}
bool* Setting::Bool() { return GetBoolValueAddress(this); }
#else
bool* Setting::Bool() { return &uValue.b; }
#endif
bool* Setting::FUN_00408d60() { return Bool(); }
bool Setting::GetBoolValue() { return *Bool(); }
unsigned* Setting::GetPtr() { return &uValue.u; }
unsigned Setting::GetUInt() { return uValue.u; }
bool Setting::IsFlagSet_00403e60(unsigned bits) { return (GetUInt() & bits) != 0; }
void Setting::ProcessAndReturnValue_0045ce80(int value) { uValue.i = value; }

// 0x00c33170. Copy the new value before releasing any storage it aliases.
Setting& Setting::SetStringAndPromoteKeyOwnership(const char* value)
{
    if (!value || !pKey)
    {
        uValue.str = nullptr;
        return *this;
    }
    const size_t keyBytes = strlen(pKey) + 1;
    const size_t valueBytes = strlen(value) + 1;
    char* data = new (std::nothrow) char[keyBytes + valueBytes];
    if (!data)
        return *this;
    memcpy(data, pKey, keyBytes);
    memcpy(data + keyBytes, value, valueBytes);
    data[0] = 'S';
    if (pKey[0] == 'S')
        delete[] pKey;
    pKey = data;
    uValue.str = data + keyBytes;
    return *this;
}

template <> BSSimpleList<Setting*>::BSSimpleList() : m_item(nullptr), m_pkNext(nullptr) {}
template <> BSSimpleList<Setting*>::~BSSimpleList() {}
template <> Setting*& BSSimpleList<Setting*>::GetItem() { return m_item; }
template <> BSSimpleList<Setting*>* BSSimpleList<Setting*>::GetNext() { return m_pkNext; }

template <> SettingCollectionList<Setting>::SettingCollectionList() : m_settings(nullptr) {}
template <> SettingCollectionList<Setting>::~SettingCollectionList()
{
    while (m_settings)
    {
        auto* next = m_settings->m_pkNext;
        delete m_settings;
        m_settings = next;
    }
}
template <> BSSimpleList<Setting*>* SettingCollectionList<Setting>::Head() { return m_settings; }
template <> BSSimpleList<Setting*>* SettingCollectionList<Setting>::Next(BSSimpleList<Setting*>* node)
{
    return node ? node->m_pkNext : nullptr;
}
template <> bool SettingCollectionList<Setting>::Get(const char* key, Setting*& result)
{
    for (auto* node = m_settings; node; node = node->m_pkNext)
        if (EquivalentKey(node->m_item->pKey, key))
        {
            result = node->m_item;
            return true;
        }
    result = nullptr;
    return false;
}
template <> Setting* SettingCollectionList<Setting>::GetPtr(const char* key)
{
    Setting* result;
    Get(key, result);
    return result;
}
template <> void SettingCollectionList<Setting>::Add(Setting* setting)
{
    if (!setting || !setting->pKey || GetPtr(setting->pKey))
        return;
    auto* node = new BSSimpleList<Setting*>();
    node->m_item = setting;
    node->m_pkNext = m_settings;
    m_settings = node;
}
template <> void SettingCollectionList<Setting>::Remove(Setting* setting)
{
    auto** link = &m_settings;
    while (*link && (*link)->m_item != setting)
        link = &(*link)->m_pkNext;
    if (*link)
    {
        auto* node = *link;
        *link = node->m_pkNext;
        delete node;
    }
}

namespace {
struct ProfileKey {
    char section[64];
    char name[64];
    char kind;
};

// 0x00c43e00: keys use "name:section", with MAIN for unqualified names.
bool SplitKey(const Setting& setting, ProfileKey& key, const char* path)
{
    if (!setting.pKey || !setting.pKey[0])
        return false;
    const char* colon = strchr(setting.pKey, ':');
    const size_t nameLength = colon ? static_cast<size_t>(colon - setting.pKey) : strlen(setting.pKey);
    if (!nameLength || nameLength >= sizeof(key.name) ||
        strcpy_s(key.section, colon && colon[1] ? colon + 1 : "MAIN"))
        return false;
    memcpy(key.name, setting.pKey, nameLength);
    key.name[nameLength] = 0;
    key.kind = key.name[0] == 'S' ? 's' : key.name[0];
    key.name[0] = key.kind;
    if (key.kind == 's' && _stricmp(key.section, "LANGUAGE") == 0)
    {
        char language[48];
        const DWORD length = ::GetPrivateProfileStringA("General", "sLanguage", "ENGLISH",
            language, sizeof(language), path);
        if (length >= sizeof(language) - 1 || strcat_s(key.section, language))
            return false;
    }
    return true;
}

bool FormatValue(const Setting& setting, char kind, char (&formatted)[256], const char*& value)
{
    value = formatted;
    switch (kind)
    {
    case 's': value = setting.uValue.str ? setting.uValue.str : ""; return true;
    case 'b': return sprintf_s(formatted, "%d", setting.uValue.b ? 1 : 0) >= 0;
    case 'c': return sprintf_s(formatted, "%d", static_cast<int>(setting.uValue.c)) >= 0;
    case 'h': return sprintf_s(formatted, "%u", static_cast<unsigned>(setting.uValue.h)) >= 0;
    case 'i': return sprintf_s(formatted, "%d", setting.uValue.i) >= 0;
    case 'u': return sprintf_s(formatted, "%u", setting.uValue.u) >= 0;
    case 'f': return sprintf_s(formatted, "%.4f", static_cast<double>(setting.uValue.f)) >= 0;
    case 'r':
    case 'a':
    {
        const unsigned v = setting.uValue.u;
        if (kind == 'r')
            return sprintf_s(formatted, "%u,%u,%u", v >> 24, (v >> 16) & 255, (v >> 8) & 255) >= 0;
        return sprintf_s(formatted, "%u,%u,%u,%u", v >> 24, (v >> 16) & 255, (v >> 8) & 255, v & 255) >= 0;
    }
    default: return false;
    }
}

bool ReadValue(Setting& setting, char kind, const char* value)
{
    char* end = nullptr;
    errno = 0;
    switch (kind)
    {
    case 's':
        setting.SetStringAndPromoteKeyOwnership(value);
        return setting.uValue.str && strcmp(setting.uValue.str, value) == 0;
    case 'r':
    case 'a':
    {
        unsigned r, g, b, a = 255;
        int consumed = 0;
        const int fields = kind == 'r' ? sscanf_s(value, " %u , %u , %u %n", &r, &g, &b, &consumed)
                                      : sscanf_s(value, " %u , %u , %u , %u %n", &r, &g, &b, &a, &consumed);
        if (fields != (kind == 'r' ? 3 : 4) || value[consumed] || r > 255 || g > 255 || b > 255 || a > 255)
            return false;
        setting.uValue.u = (r << 24) | (g << 16) | (b << 8) | a;
        return true;
    }
    default:
        break;
    }
    const auto valid = [&] {
        if (end == value || errno == ERANGE)
            return false;
        while (std::isspace(static_cast<unsigned char>(*end)))
            ++end;
        return *end == '\0';
    };
    if (kind == 'f')
    {
        const float number = std::strtof(value, &end);
        if (!valid() || !std::isfinite(number))
            return false;
        setting.uValue.f = number;
    }
    else if (kind == 'u' || kind == 'h')
    {
        const char* start = value;
        while (std::isspace(static_cast<unsigned char>(*start)))
            ++start;
        const unsigned long number = std::strtoul(value, &end, 10);
        if (*start == '-' || !valid() || (kind == 'h' && number > UCHAR_MAX))
            return false;
        if (kind == 'u')
            setting.uValue.u = number;
        else
            setting.uValue.h = static_cast<unsigned char>(number);
    }
    else
    {
        const long number = std::strtol(value, &end, 10);
        if (!valid())
            return false;
        if (kind == 'b')
            setting.uValue.b = number != 0;
        else if (kind == 'c' && number >= CHAR_MIN && number <= CHAR_MAX)
            setting.uValue.c = static_cast<char>(number);
        else if (kind == 'i')
            setting.uValue.i = number;
        else
            return false;
    }
    return true;
}
}

INISettingCollection::INISettingCollection() = default;
INISettingCollection::~INISettingCollection() = default;
INIPrefSettingCollection::INIPrefSettingCollection() = default;
INIPrefSettingCollection::~INIPrefSettingCollection() = default;
void INISettingCollection::Add(Setting* setting) { SettingCollectionList<Setting>::Add(setting); }
void INISettingCollection::Remove(Setting* setting) { SettingCollectionList<Setting>::Remove(setting); }
void INIPrefSettingCollection::Add(Setting* setting) { INISettingCollection::Add(setting); }
void INIPrefSettingCollection::Remove(Setting* setting) { INISettingCollection::Remove(setting); }

unsigned INISettingCollection::GetViewerStrings(NiTPrimitiveArray<char*>* strings)
{
    // Gamebryo owns the viewer's buffer/string allocator. Keep that adapter
    // out of the settings I/O and do not exchange CRT allocations with it.
    unsigned count = 0;
    for (auto* node = Head(); node; node = Next(node))
    {
        char text[256];
        const char* value = nullptr;
        Setting& setting = *node->m_item;
        const char kind = setting.pKey[0] == 'S' ? 's' : setting.pKey[0];
        if (strings && FormatValue(setting, kind, text, value))
            AppendSettingViewerLine(strings, setting.pKey, value);
        ++count;
    }
    return count;
}

bool INISettingCollection::SetFilePath(const char* path)
{
    if (!path || !path[0])
        return false;
    char absolute[260];
    const DWORD length = ::GetFullPathNameA(path, sizeof(absolute), absolute, nullptr);
    return length && length < sizeof(absolute) && !strcpy_s(m_path, absolute);
}

bool INISettingCollection::Open(bool write)
{
    if (m_open || !m_path[0])
        return false;
    const DWORD attributes = ::GetFileAttributesA(m_path);
    if (attributes == INVALID_FILE_ATTRIBUTES)
    {
        const DWORD error = ::GetLastError();
        if (!write || error != ERROR_FILE_NOT_FOUND)
            return false;
    }
    else if (attributes & FILE_ATTRIBUTE_DIRECTORY)
        return false;
    m_open = true;
    m_writable = write;
    return true;
}
bool INISettingCollection::Close()
{
    m_open = false;
    m_writable = false;
    return true;
}

bool INISettingCollection::ReadSetting(Setting& setting)
{
    const bool wasOpen = m_open;
    if (!wasOpen && !Open(false))
        return false;
    ProfileKey key{};
    bool ok = SplitKey(setting, key, m_path);
    if (ok)
    {
        // A sentinel distinguishes a missing entry from an explicitly empty string.
        constexpr char missing[] = "\x1f";
        char value[1024];
        const DWORD count = ::GetPrivateProfileStringA(key.section, key.name, missing, value, sizeof(value), m_path);
        ok = count < sizeof(value) - 1 && (strcmp(value, missing) == 0 || ReadValue(setting, key.kind, value));
    }
    if (!wasOpen)
        Close();
    return ok;
}
bool INISettingCollection::WriteSetting(Setting& setting)
{
    const bool wasOpen = m_open;
    if ((!wasOpen && !Open(true)) || (wasOpen && !m_writable))
        return false;
    ProfileKey key{};
    char formatted[256];
    const char* value = nullptr;
    const bool ok = SplitKey(setting, key, m_path) && FormatValue(setting, key.kind, formatted, value) &&
        ::WritePrivateProfileStringA(key.section, key.name, value, m_path) != FALSE;
    if (!wasOpen)
        Close();
    return ok;
}

bool INISettingCollection::ReadAllSettings()
{
    const bool wasOpen = m_open;
    if (!wasOpen && !Open(false))
        return false;
    bool success = true;
    for (auto* node = Head(); node; node = Next(node))
        success = ReadSetting(*node->m_item) && success;
    if (!wasOpen)
        Close();
    return success;
}
bool INISettingCollection::WriteAllSettings()
{
    const bool wasOpen = m_open;
    if ((!wasOpen && !Open(true)) || (wasOpen && !m_writable))
        return false;
    bool success = true;
    for (auto* node = Head(); node; node = Next(node))
        success = WriteSetting(*node->m_item) && success;
    if (!wasOpen)
        Close();
    return success;
}

// 0x005e0200 / 0x005e01b0: retain the last path for per-value access/shutdown.
void INISettingCollection::j_ReadSettingsFromFile_SettingCollection_VSetting_QEAA_NPEBD_Z(const char* path)
{
    if (SetFilePath(path))
        ReadAllSettings();
}
bool INISettingCollection::WriteSettingsToFile(const char* path)
{
    return SetFilePath(path) && WriteAllSettings();
}

namespace {
// Read in the game's x86 registry view so an existing sBasePath is visible.
bool ReadRegistryString(const char* path, Setting& setting) noexcept
{
    if (!path || !StringKey(setting.pKey))
        return false;
    HKEY keyHandle;
    if (::RegOpenKeyExA(HKEY_LOCAL_MACHINE, path, 0, KEY_QUERY_VALUE | KEY_WOW64_32KEY, &keyHandle) != ERROR_SUCCESS)
        return false;
    char key[64];
    char value[MAX_PATH]{};
    DWORD size = sizeof(value);
    DWORD kind = 0;
    bool ok = false;
    if (!strcpy_s(key, setting.pKey))
    {
        key[0] = 's';
        ok = ::RegQueryValueExA(keyHandle, key, nullptr, &kind, reinterpret_cast<BYTE*>(value), &size) == ERROR_SUCCESS &&
            kind == REG_SZ && size > 0 && size <= sizeof(value) && value[size - 1] == '\0';
        if (ok)
            ok = ReadValue(setting, 's', value);
    }
    ::RegCloseKey(keyHandle);
    return ok;
}
}

template <> INISettingCollection* SettingT<INISettingCollection>::GetCollection()
{
    static INISettingCollection main;
    return &main;
}
template <> INIPrefSettingCollection* SettingT<INIPrefSettingCollection>::GetCollection()
{
    static INIPrefSettingCollection preferences;
    return &preferences;
}
template <> SettingT<INIPrefSettingCollection>::~SettingT() { GetCollection()->Remove(this); }

INISettingCollection& FnvStartup::RendererSettings()
{
    static INIPrefSettingCollection renderer;
    return renderer;
}
bool FnvStartup::WritePreferences() noexcept
{
    // 0x005e01b0 originally writes only the preference collection here.
    return SettingT<INIPrefSettingCollection>::GetCollection()->WriteAllSettings();
}

#define FNV_SETTING(address, collection, key, value) Setting g_##address(key, value);
#include "fnv_settings_catalog.inl"
#undef FNV_SETTING

namespace {
struct Registration {
    Setting* setting;
    Collection group;
};
constexpr Registration catalog[] = {
#define FNV_SETTING(address, collection, key, value) {&g_##address, Collection::collection},
#include "fnv_settings_catalog.inl"
#undef FNV_SETTING
};
bool CatalogIsPref(const Setting* setting)
{
    for (const auto& entry : catalog)
        if (setting == entry.setting)
            return entry.group == Collection::Prefs || entry.group == Collection::Renderer;
    return false;
}

struct RegisterCatalog {
    RegisterCatalog()
    {
        for (const auto& entry : catalog)
        {
            switch (entry.group)
            {
            case Collection::Main: SettingT<INISettingCollection>::GetCollection()->Add(entry.setting); break;
            case Collection::Prefs: SettingT<INIPrefSettingCollection>::GetCollection()->Add(entry.setting); break;
            case Collection::Renderer: FnvStartup::RendererSettings().Add(entry.setting); break;
            case Collection::Game: GameSettingCollection::Instance()->Add(entry.setting); break;
            case Collection::Registry: break;
            }
        }
    }
} registerCatalog;
}

bool FnvStartup::ReadRegistrySettings(const char* path) noexcept
{
    return ReadRegistryString(path, g_011dece4);
}
