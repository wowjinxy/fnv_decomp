"""PC file cache vtables 010A47CC and 010A483C; never use the console layout."""

from x86_doors import block, edit
from x86_system_callback import CACHE

WINDOWS = 'src/bssystem/bssearchpath.cpp'
AUTO = 'src/bssystem/bsfilecache_ob1_variant.cpp'
STAGING = 'src/staging/blk_00b00000_od.cpp'

# The base and Win32 slots have identical stack cleanup and results except
# for slot 1. Keep them separate: they have distinct PC targets through 13.
# These are the observed Windows behaviours, not a simulation of DVD caching.
BASE = '''
// 00B01020, 00B01310: MSVC emits the deleting destructor and flags test.
BSFileCache::~BSFileCache() = default;
extern MemoryManager g_memoryManager;
void BSFileCache::operator delete(void* memory) noexcept
{
    g_memoryManager.Deallocate(memory);
}

// 010A47CC, slots 1..15 in order.
void BSFileCache::vf01(int) {}                         // 00AA4A50
void BSFileCache::vf02() {}                            // 00AA7830
int BSFileCache::vf03(const char*, unsigned) { return 0; } // 00B01340
void BSFileCache::vf04(int) {}                         // 00AA4A50
int BSFileCache::vf05(int) { return 0; }               // 00AA7890
void BSFileCache::vf06(void*, int) {}                  // 00B02710
bool BSFileCache::vf07(void*) { return false; }        // 00B01350
void BSFileCache::vf08(int) {}                         // 00AA4A50
void BSFileCache::vf09() {}                            // 00AA7830
void BSFileCache::vf10(int) {}                         // 00AA4A50
void BSFileCache::vf11(int, int, int, int) {}          // 00B01360
void BSFileCache::vf12() {}                            // 00AA7830
bool BSFileCache::vf13(void*) { return false; }        // 00B01350
void BSFileCache::vf14() {}                            // 00AA7830
void BSFileCache::ClearPointerAt60()                   // 00B01370
{
    hFileCachingThreadHandle = nullptr;
}

'''

OVERRIDES = '''    ~BSWin32FileCache() override;
    void vf01(int) override;
    void vf02() override;
    int vf03(const char*, unsigned) override;
    void vf04(int) override;
    int vf05(int) override;
    void vf06(void*, int) override;
    bool vf07(void*) override;
    void vf08(int) override;
    void vf09() override;
    void vf10(int) override;
    void vf11(int, int, int, int) override;
    void vf12() override;
    bool vf13(void*) override;'''

PLATFORM = '''
// 00B01C20, 00B01D20: restore the base vptr without freeing static storage.
BSWin32FileCache::~BSWin32FileCache() = default;
static_assert(sizeof(BSWin32FileCache) == 0x64);
static_assert(offsetof(BSWin32FileCache, bCacheDriveAvailable) == 0x45);

// 010A483C. Slots 14 and 15 use the base entries.
void BSWin32FileCache::vf01(int value)                 // 00B01C40
{
    bCacheDriveAvailable = static_cast<unsigned char>(value);
}
void BSWin32FileCache::vf02() {}                       // 00B01C60
int BSWin32FileCache::vf03(const char*, unsigned) { return 0; } // 00B01C70
void BSWin32FileCache::vf04(int) {}                    // 00B01C80
int BSWin32FileCache::vf05(int) { return 0; }          // 00B01C90
void BSWin32FileCache::vf06(void*, int) {}             // 00B01CA0
bool BSWin32FileCache::vf07(void*) { return false; }   // 00B01CB0
void BSWin32FileCache::vf08(int) {}                    // 00B01CC0
void BSWin32FileCache::vf09() {}                       // 00B01CD0
void BSWin32FileCache::vf10(int) {}                    // 00B01CE0
void BSWin32FileCache::vf11(int, int, int, int) {}     // 00B01CF0
void BSWin32FileCache::vf12() {}                       // 00B01D00
bool BSWin32FileCache::vf13(void*) { return false; }   // 00B01D10

'''


def file_cache(text, path):
    if path == 'include/BSFileCache.h':
        text = edit(text, '    bool bCacheDriveAvailable;', '    unsigned char bCacheDriveAvailable;')
        return edit(text, '    virtual ~BSFileCache();',
                    '    virtual ~BSFileCache();\n    static void operator delete(void*) noexcept;')
    if path == 'include/BSWin32FileCache.h':
        return edit(text, '    virtual ~BSWin32FileCache();\n    virtual int vf05(int arg);', OVERRIDES)
    if path == CACHE:
        text = block(text, 'struct FUN_00b01020\n', 'struct Unk00b01040', '')
        return block(text, 'struct FUN_00b01020_Holder', 'extern "C" __declspec(dllimport) void __stdcall Sleep', BASE)
    if path == WINDOWS:
        return '#include <cstddef>\n' + block(text, 'struct FUN_00b01c40_shell',
                                             'int __cdecl FUN_00ec65a6(', PLATFORM)
    if path == STAGING:
        return block(text, 'struct FUN_00b01020\n', 'extern int DAT_010a4880;', '')
    if path == AUTO:
        # 00B01220 and 00B012A0 each refetch the 00AFF100 singleton.
        text = edit(text, 'BSFileCache* FUN_00aff100();\n', '', 2)
        return edit(text, '= FUN_00aff100();', '= &BSFileCache::GetRandomGenerator();', 5)
    return text
