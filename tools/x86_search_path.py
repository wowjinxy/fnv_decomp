"""Win32 search path factory and the 00AA29D0 -> 00AA2820 path builder."""
from x86_doors import block, edit

SYSTEM = 'src/gamebryo2.2/corelibs/nisystem/'
FACTORY = '#include "fnv_win32_search_path.h"\n'
PATH = '#include "fnv_win32_filename.h"\n'


def search_path(text, path):
    if path == 'src/fallout/misc/main.cpp':
        text = edit(text, 'void __cdecl BSSearchPath_GetBSSearchPath();\n', '')
        text = edit(text, 'void __cdecl NiSearchPath_SetSearchPathCreateCallback(void(__cdecl*)());\n', '')
        text = edit(text, 'extern int DAT_011f6224;', 'FnvSearchFactory g_searchPathFactory = nullptr; // 011F6224')
        text = edit(text, 'NiSearchPath_SetSearchPathCreateCallback(int value)',
                    'NiSearchPath_SetSearchPathCreateCallback(FnvSearchFactory value)')
        return FACTORY + edit(text, 'DAT_011f6224 = value;', 'g_searchPathFactory = value;')
    if path == 'include/BSSearchPath.h':
        text = edit(text, '    void SetVptr00();\n    void* FUN_00b01480(unsigned int flags);\n', '')
        return edit(text, 'operator new(size_t uiSize);', 'operator new(size_t uiSize) noexcept;')
    if path == 'src/bssystem/bssearchpath_ob1_variant.cpp':
        text = block(text, 'struct MemMgrSP\n', '// @fnv 0x00b013f0', '''extern MemoryManager g_memoryManager;
void* BSSearchPath::operator new(size_t size) noexcept
{
    return g_memoryManager.Allocate(size);
}

''')
        return FACTORY + '#include "MemoryManager.h"\n' + edit(
            text, 'void* BSSearchPath_GetBSSearchPath()', 'NiSearchPath* BSSearchPath_GetBSSearchPath()')
    if path == 'src/bssystem/bssearchpath.cpp':
        # 00B01480 restores the base table and releases via 00AA4060 only
        # for flag bit 0. Use the MSVC deleting dtor and NiSearchPath delete.
        text = block(text, '// Calls FUN_00aa24f0,', '// 00B01C20,', '''BSSearchPath::~BSSearchPath() = default;
static_assert(sizeof(BSSearchPath) == 0x210);

''')
        text = edit(text, 'int __cdecl FUN_00ec65a6(char* dst, unsigned int size, const char* src);\n', '')
        return '#include <string.h>\n' + edit(text, 'FUN_00ec65a6(out,', 'strcpy_s(out,')
    if path == SYSTEM + 'console/nifilename_packet.h':
        return PATH + 'extern const char DAT_010a47b0[];\n'
    if path == SYSTEM + 'nisearchpath.cpp':
        text = block(text, 'extern void _fnv_StandardizeFilePath(', '// Copies pcFilePath', '''
// 00AA24D0 initializes only the cursor and the first byte of each path.
NiSearchPath::NiSearchPath() : m_uiNextPath(0)
{
    m_acFilePath[0] = 0;
    m_acReferencePath[0] = 0;
}
static_assert(sizeof(NiSearchPath) == 0x210);
static_assert(offsetof(NiSearchPath, m_uiNextPath) == 4);
static_assert(offsetof(NiSearchPath, m_acFilePath) == 8);
static_assert(offsetof(NiSearchPath, m_acReferencePath) == 0x10c);

''')
        text = block(text, 'int _strcpy_s(', '// Builds a full path', 'char DAT_011f6120[260] = {};\n')
        text = edit(text, '_fnv_CopyFilePath(', 'strncpy_s(')
        text = edit(text, '_fnv_StandardizeFilePath(', 'NiPath_Standardize(', 2)
        text = edit(text, 'inline void NiSearchPath::operator delete(', 'void NiSearchPath::operator delete(')
        return PATH + edit(text, 'kFullPath.NiFilename_GetFullPath(', 'kFullPath.BuildFullPath(')
    if path == 'src/gamebryo2.2/corelibs/nimain/niimageconverter.cpp':
        text = block(text, 'struct FileNameComponents\n{\n    FileNameComponents(const char* pcFullPath);',
                     'extern const char* DAT_011f4a78;', '')
        text = edit(text, 'strcpy_s(kName.m_acTail, 0x100, DAT_011f4a78);',
                    'kName.SetPlatformSubDir(DAT_011f4a78);')
        text = block(text, 'void __cdecl BuildFullPath(void);', '// Populates a buffer from pcPath,',
                     'extern char* DAT_011f4a78;\n')
        text = edit(text, '// Populates a buffer from pcPath, setting its extension from DAT_011f4a78 when that value is non-null.',
                    '// 00A768F5: the optional platform subdirectory is at +0x303.')
        text = edit(text, 'kFilename.SetExt(', 'kFilename.SetPlatformSubDir(')
        text = edit(text, '.NiFilename_GetFullPath(', '.BuildFullPath(', 2)
        text = edit(text, '_fnv_CopyFilePath(pcDest,', 'strncpy_s(pcDest,')
        return PATH + '#include "fnv_native_allocator.h"\n' + edit(text, '_NiMalloc(0x104)', '_NiMalloc_00aa1070(0x104)')
    if path == 'src/staging/blk_00a40000_o2.cpp':
        text = edit(text, 'extern "C" char* __cdecl _strcat_s(char* destination, unsigned int destinationSize, const char* source);\n', '')
        return '#include <string.h>\n' + edit(text, '_strcat_s(destination,', 'strcat_s(destination,')
    if path == 'src/staging/blk_00aa0000_o2.cpp':
        text = block(text, 'namespace fnv_00aa2820 {', '// @fnv 0x00aa2820', '')
        text = edit(text, '}  // namespace fnv_00aa2820\n', '')
        return PATH + edit(text, 'm_cDrive', 'm_acDriveLetter[0]', 3)
    return text
