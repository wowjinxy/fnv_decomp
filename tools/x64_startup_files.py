"""Native FileFinder, NiFile callback ABI, and the BSA startup path."""

import re

from x64_startup_objects import drop_functions


FILE_BASES = 'NiBinaryStream|NiFile|BSFile'


def drop_file_members(source, owners, members):
    return drop_functions(source, r'(?m)^[ \t]*(?:(?:inline|__forceinline|unsigned int|unsigned|bool|void\*|void|int|char\*|NiFile\*|'
                          r'__thiscall|__cdecl)\s+)*(?:' + owners + ')::(?:' + members +
                          r')\([^;{}]*\)\s*(?:const\s*)?\{')


NATIVE_STREAM_OVERLOADS = (
    r'(?m)^[ \t]*(?:(?:inline|__forceinline|FNV_FORCEINLINE|__cdecl|__thiscall)\s+)*'
    r'(?:unsigned int|unsigned|void)\s+NiBinaryStream::(?:'
    r'Binary(?:Read|Write)\([^;{}]+\)|'
    r'Read\(void\s*\*\s*\w*,[^;{}]+\)|'
    r'Write\(const\s+void\s*\*\s*\w*,\s*unsigned(?:\s+int)?\s+\w+\)|'
    r'Seek\(int\s+\w+,\s*int\s+\w+\))\s*\{'
)


def port_streams(source, path):
    if 'NiBinaryStream::' in source:
        source = drop_functions(source, NATIVE_STREAM_OVERLOADS)
    if path == 'include/NiFile.h':
        return source.replace('    virtual ~NiFile();', '''    NiFile();
    virtual ~NiFile();
    void Seek(int distance) override;
    void SetEndianSwap(bool swap) override;
    bool OpenNativeFile(const char* path, bool text, bool update);
    void CloseNativeFile();
    static NiFile* GetFile(const char*, int, unsigned int);
'''.rstrip()).replace('    static NiFile* __cdecl GetFile(const char* pcName, int eMode, unsigned int uiSize);\n', '')
    if path == 'include/Archive.h':
        return source.replace('    void* OpenFile(', '    ArchiveFile* OpenFile(')
    if path == 'include/ArchiveFile.h':
        return source.replace('    virtual void SetEndianSwap(bool bDoSwap);', '''    void SetEndianSwap(bool bDoSwap) override;
    void Seek(int offset, int origin) override;
    unsigned int GetSize() override;
    bool Open(bool, bool) override;
    bool Exist() override;
    unsigned int ReadRawData(void*, unsigned int) override;
    unsigned int WriteRawData(const void*, unsigned int) override;

protected:
    unsigned int storedLength;

public:''')
    if path == 'include/CompressedArchiveFile.h':
        source = source.replace('#include "ArchiveFile.h"', '#include "ArchiveFile.h"\n\nnamespace FnvStartup { struct ArchiveInflater; }')
        source = source.replace('    virtual void Seek(int aiByteCount, int aiSeekFlags);',
                                '    void Seek(int aiByteCount, int aiSeekFlags) override;\n'
                                '    unsigned int ReadRawData(void*, unsigned int) override;')
        return source[:source.index('    void* m_pArchiveStream;')] + 'private:\n    FnvStartup::ArchiveInflater* inflater;\n};\n'
    if path == 'src/bssystem/bsfile.cpp':
        return drop_file_members(source, 'BSFile', '~BSFile|Open|AttachFileStream|Read|Close|Write|SetEndianSwap|GetSize|GetFilePosition')
    if path == 'src/bssystem/console/bsfile_console.cpp':
        return drop_file_members(source, 'BSFile', 'BSFile|Read|Seek')
    if path == 'src/fallout_shared/magic/alchemyitem.h':
        return drop_file_members(source, 'BSFile', 'GetFileSize')
    if path == 'src/gamebryo2.2/corelibs/nisystem/console/nifile_console.cpp':
        return drop_file_members(source, 'NiFile', '~NiFile|Flush')
    if path == 'src/gamebryo2.2/corelibs/nisystem/nifile.cpp':
        return drop_file_members(source, 'NiFile', 'GetFile')
    if path == 'src/gamebryo2.2/corelibs/nisystem/nifile_iso_variant.cpp':
        return drop_functions(source, r'(?m)^(?:extern "C" )?(?:void|NiFile\*|bool) __cdecl '
                              r'NiFile_(?:DefaultFile(?:Create|Access)Func|SetFile(?:Create|Access)Func|Access)'
                              r'\([^;{}\n]+\)\n\{')
    return source


def port_main_files(prefix, body):
    # PC 0x0086bce0 passes a path string, not an integer. Use the native
    # FileFinder owner rather than binding the legacy singleton or shell.
    start = prefix.index('struct Dummy_0086bce0\n')
    end = prefix.index('void __cdecl BSSearchPath_GetBSSearchPath();', start)
    prefix = prefix[:start] + '''// @fnv 0x0086bce0
void __cdecl FileFinder_AddPath_0(const char* path)
{
    FnvStartup::RegisterSearchPath(path);
}

''' + prefix[end:]
    prefix = prefix.replace('int __cdecl FileFinder_AddPath_0(...);\n', '')
    prefix = prefix.replace('    void BSFileCache_SetFileCacheList(const char*, const char*);\n', '')
    prefix = prefix.replace('    void Object_AdvanceStateAtOffset5C_0086bda0();\n', '')
    prefix = prefix.replace('Receiver86* __cdecl FUN_00aff100();', '')
    prefix = prefix.replace('int __cdecl BSFileCache_SetFileCacheList(...);', '')
    prefix = prefix.replace('int __cdecl Object_AdvanceStateAtOffset5C_0086bda0(...);', '')
    prefix = prefix.replace('namespace fnv_00876d20 { void SetupArchiveSettings_AndLoadBSAs(); }', '')
    body = body.replace('FUN_00aff100()->BSFileCache_SetFileCacheList(g_011dee78.FUN_00403df0(), g_011ded2c.FUN_00403df0());',
                        'BSFileCache::GetRandomGenerator().SetFileCacheList(g_011dee78.String(), g_011ded2c.String());')
    body = body.replace('FUN_00aff100()->Object_AdvanceStateAtOffset5C_0086bda0();',
                        'BSFileCache::GetRandomGenerator().ForcePauseForStartup();')
    body = body.replace('((Manager86*)FUN_00aff100())->Stop();', 'BSFileCache::GetRandomGenerator().vf02();')
    body = body.replace('                Receiver86* fileAllocation4;\n', '')
    body = body.replace('                Receiver86* fileSystem2;\n', '')
    start = body.index('                fileAllocation4 = (Receiver86*)operator new(16);')
    end = body.index('                MessageHandler_Init(', start)
    body = body[:start] + '''                if (!FnvStartup::InitializeFileFinder(g_011dece4.String(), *g_011dee6c.Int(), false))
                {
                    ::MessageBoxA(nullptr, "Could not initialize the game data directory.", str_0104df38, MB_OK | MB_ICONERROR);
                    return 1;
                }
                FileFinder_AddPath_0(UNK_0105bb14);
''' + body[end:]
    body = body.replace('                fnv_00876d20::SetupArchiveSettings_AndLoadBSAs();',
                        '                if (!FnvStartup::MountStartupArchives())\n'
                        '                    return 1;')
    return prefix, body


def port_find_single_file_staging(source):
    # PC 00b01510 and 00b01af0 perform the same successful-search/close check.
    # The original virtual getter is slot six, returns the pathname, and takes
    # no argument. The early push in 00b01510 is the SDK's find-data argument.
    old_import = 'extern "C" __declspec(dllimport) int __stdcall FindFirstFileA(const char* pattern);'
    old_getter = '    virtual int vfn_6(char* data);'
    archive = 'bool FUN_00b01510_cls::Archive_PlatformGetLastWriteTime(int apResult)\n{'
    old_cast = 'typedef int(__stdcall* FindFirstFileAFn)(const char* pattern, _WIN32_FIND_DATAA* findData);'
    old_finder = 'bool __cdecl FileFinder_PlatformFindSingleFile(const char* apSearchName)\n{'
    if any(source.count(text) != 1 for text in (old_import, old_getter, archive, old_cast, old_finder)):
        raise ValueError('PC file-search staging anchors have changed')
    start = source.index(archive)
    end = source.index('\n}', start) + 2
    if 'FindFirstFileA((const char*)vfn_6(data))' not in source[start:end]:
        raise ValueError('PC archive search body has changed')
    source = source[:start] + archive + '\n    return FileFinder_PlatformFindSingleFile(vfn_6());\n}' + source[end:]
    source = source.replace(old_getter, '    virtual char* vfn_6();')
    source = source.replace(old_import, 'bool __cdecl FileFinder_PlatformFindSingleFile(const char*);')
    start = source.index(old_cast)
    finder = source.index(old_finder, start)
    end = source.index('\n}', finder) + 2
    if '((FindFirstFileAFn)(FindFirstFileA1Fn)&FindFirstFileA)' not in source[finder:end]:
        raise ValueError('PC single-file search body has changed')
    return source[:start] + source[end:]


def port_files(source, path):
    source = port_streams(source, path)
    if path == 'include/BSFileCache.h':
        return source.replace('    static BSFileCache& GetRandomGenerator();',
                              '''    static BSFileCache& GetRandomGenerator();
    static void SetFileCacheList(const char* essential, const char* unessential);
    void ForcePauseForStartup();''')
    if path == 'src/bssystem/bsfilecache.cpp':
        start = source.index('extern int DAT_011ad028;')
        end = source.index('struct FUN_00b01020_Holder', start)
        return source[:start] + '''const char* BSFileCache::sEssentialFileCacheList = nullptr;
const char* BSFileCache::sUnessentialFileCacheList = nullptr;

// 0x00b012f0 copies the string pointers, not the string contents.
void BSFileCache::SetFileCacheList(const char* essential, const char* unessential)
{
    sEssentialFileCacheList = essential;
    sUnessentialFileCacheList = unessential;
}

// 0x0086bda0: force-pause an active or paused cache during startup.
void BSFileCache::ForcePauseForStartup()
{
    if (eFileCacheState == FILE_CACHING_IN_PROGRESS || eFileCacheState == FILE_CACHING_PAUSED)
        eFileCacheState = FILE_CACHING_FORCE_PAUSED;
}

''' + source[end:]
    if path == 'src/bssystem/filefinder_filefinder_decls.h':
        source = source.replace('#include "../../include/BSFile.h"', '#include "../../include/BSFile.h"\n#include "fnv_loose_files.h"')
        source = '#include "fnv_archive_selection.h"\n' + source
        source = source.replace('    unsigned int FileFinder_LookForFile(char*, unsigned int, unsigned int);',
                                '''    unsigned int FileFinder_LookForFile(char*, unsigned int, unsigned int);
    bool Initialize(const char* directory, int logging);
    void AddPath(const char* path);
#if defined(_M_IX86)
    void ClearSearchPaths() { loose.ClearSearchPaths(); }
#endif
    bool FindLoose(const char* path, char (&resolved)[260], bool direct, bool search) const;
    const std::string& BaseDirectory() const { return loose.BaseDirectory(); }
    std::vector<std::string> FindPluginArchiveNames(const char* plugin, bool hasMasters) const;
private:
    FnvStartup::LooseFilePaths loose;
    int fileLogging = 0;''')
        return source
    if path == 'src/staging/blk_00b00000_od.cpp':
        return port_find_single_file_staging(source)
    if path == 'src/bssystem/filefinder.cpp':
        old_finder = 'bool __cdecl FileFinder_PlatformFindSingleFile(const char*);'
        if source.count(old_finder) != 1:
            raise ValueError('PC single-file search declaration has changed')
        # Move the existing PC 00b01af0 provider to the SDK-clean FileFinder TU.
        source = source.replace(old_finder, '''// @fnv 0x00b01af0
bool __cdecl FileFinder_PlatformFindSingleFile(const char* apSearchName)
{
    WIN32_FIND_DATAA findData;
    const HANDLE handle = ::FindFirstFileA(apSearchName, &findData);
    bool found;
    if (handle != INVALID_HANDLE_VALUE)
    {
        found = true;
        ::FindClose(handle);
    }
    else
    {
        found = false;
    }
    return found;
}''')
        start = source.index('// Returns the file location from g_fileFinder')
        end = source.index('int __cdecl _sprintf_s', start)
        source = source[:start] + 'extern bool DAT_011acdf8, DAT_011acdf9;\n' + source[end:]
        source = source.replace('bool __cdecl TESRenderer_GetFullScreen();', 'unsigned char TESRenderer_GetFullScreen();')
        source = source.replace('void __cdecl strcat_s(char*, size_t, const char*);', '')
        source = source.replace('char* __cdecl strstr(const char*, const char*);', '')
        return drop_file_members(source, 'BSFile', 'operator new')
    if path == 'src/bsmenu/menu.cpp':
        source = drop_file_members(source, 'BSFile', 'Good|IsGood|BinaryRead|operator new')
        return ('#include "fnv_file_finder.h"\n' +
                source.replace('FileFinder::GetFile(', 'FnvStartup::OpenGameFile(')
                      .replace('OpenGameFile("Data\\\\Menus\\\\master_menu_file.txt", 0, 0x4000, 4)',
                               'OpenGameFile("Data\\\\Menus\\\\master_menu_file.txt", 0, 0x4000)')
                      .replace('FileFinder_GetFile_("DATA\\\\FINAL_MASTER_XML.DAT", 0, 0)',
                               'FnvStartup::OpenGameFile("DATA\\\\FINAL_MASTER_XML.DAT", 0, 0)'))
    if path == 'src/fallout_shared/modelloader.cpp':
        return ('#include "fnv_file_finder.h"\n' + source.replace(
            'static_cast<BSFile*>(ArchiveManager_GetFileByFileEntry(aeArchiveTypeIndex, reinterpret_cast<int>(pFileEntry), -1, 0))',
            'FnvStartup::OpenQueuedArchiveFile(aeArchiveTypeIndex, pFileEntry, 0xffffffffu)'))
    if path == 'src/staging/blk_00ae0000_od.cpp':
        # FileFinder owns the typed bridge now (not a second void dispatcher).
        start = source.index('void __cdecl FileFinder_GetFile_(const char* apPath, int b, unsigned int c)\n{')
        end = source.index('\n}', start) + 2
        return source[:start] + source[end:]
    if path == 'src/bssystem/archive.cpp':
        return port_native_archive_members(port_native_archive_lookup(port_archive_setup(source)))
    if path == 'src/staging/blk_00460000_od.cpp':
        original = ('    if (xFileExist("Update.bsa", qpTd, 1, -1))\n'
                    '        xLoadArchive("Update.bsa", 0, 0);')
        if original not in source:
            raise ValueError('Update.bsa mount in BuildFileList has changed')
        return '#include "fnv_file_finder.h"\n' + source.replace(original, '    FnvStartup::MountUpdateArchive();', 1)
    if path == 'src/fallout_shared/tesdatahandler.cpp':
        return port_compiled_archives(source)
    if path == 'src/fallout/misc/main.cpp':
        start = source.index('namespace fnv_00876d20 {')
        end = source.index('}  // namespace fnv_00876d20', start) + len('}  // namespace fnv_00876d20')
        return '#include "BSFileCache.h"\n' + source[:start] + source[end:]
    return source


ARCHIVE_STREAM_FILES = {
    'src/bssystem/archive.cpp',
    'src/bssystem/bsfile.cpp',
    'src/bssystem/console/bsfile_console.cpp',
    'src/bssystem/filefinder.cpp',
    'src/bsmenu/menu.cpp',
    'src/fallout_shared/magic/alchemyitem_h_unit.cpp',
    'src/fallout_shared/modelloader.cpp',
    'src/gamebryo2.2/corelibs/nisystem/nifile.cpp',
    'src/gamebryo2.2/corelibs/nisystem/nifile_iso_variant.cpp',
    'src/gamebryo2.2/corelibs/nisystem/console/nifile_console.cpp',
    'src/gamebryo2.2/corelibs/nisystem/nibinarystream.cpp',
}

STREAM_HEADER_USERS = {
    'nibinaryloadsave.h',
    'nibinaryloadsave_decls.h',
    'nipsysmodifier_decls.h',
    'nitimecontroller.h',
    'nidefaultavobjectpalette_decls.h',
    'nibooldata_decls.h',
    'nifloatinterpolator.h',
}


def uses_archive_stream_overlay(root, path):
    """Select the named stream units and their matching inline copies."""
    if path in ARCHIVE_STREAM_FILES:
        return True
    if not path.endswith('.cpp'):
        return False
    source = (root / path).read_text(encoding='latin1')
    return bool(re.search(NATIVE_STREAM_OVERLOADS, source) or any(header in source for header in STREAM_HEADER_USERS))


def port_compiled_archives(source):
    start = source.index('bool TESDataHandler::CompileFiles(bool abDownloadedContentOnly)')
    mounted = source.index('    for (pDeckList = 0; pDeckList < ((LC3_DH*)this)->uiCompiledCount; pDeckList++)\n'
                           '    {\n        void* F;', start)
    construct = source.index('    DataHandler_DisableAssignFormIDs(true);', mounted)
    tail = source.index('\n    return true;\n}', construct)
    read_archive_list = '''    for (pDeckList = 0; pDeckList < iNumCompile; ++pDeckList)
    {
        AutoMemContext archiveContext((MEM_CONTEXT)0x13, true, __FILE__, 0x1532);
        auto* plugin = pFileIndex[pDeckList];
        // 0x008256d0 tests the master-list head and its next link for emptiness
        // in the PC build. Do not interpret either pointer as a 32-bit field.
        FnvStartup::MountPluginArchives(plugin->GetName(),
            plugin->listMasters.m_item || plugin->listMasters.m_pkNext);
    }
'''
    body = source[start:mounted] + read_archive_list + source[construct:tail]
    for old, native in {
        'uiCompiledCount': 'iNumCompile', 'compiledFiles': 'pFileIndex', 'm_pActiveFile': 'pActiveFile',
        'u208': 'iNextID', 'b618': 'bMasterSave', 'b619': 'bSaveLoadGame', 'b61a': 'bSaveLoad',
    }.items():
        body = body.replace('((LC3_DH*)this)->' + old, native)
    return '#include "fnv_file_finder.h"\n' + source[:start] + body + source[tail:]


def port_native_archive_members(source):
    # The matching source keeps its retail layout checks; the established
    # native stream projection owns storedLength and one ArchiveInflater pointer.
    for name, retail32, retail64, native32, native64 in (
        ('ArchiveFile', '0x160', '0x188', '0x164', '0x190'),
        ('CompressedArchiveFile', '0x178', '0x1a8', '0x168', '0x198'),
    ):
        prefix = f'static const bool {name}LayoutMatches = sizeof({name}) == (sizeof(void*) == 4 ? '
        retail = prefix + f'{retail32} : {retail64});'
        native = prefix + f'{native32} : {native64});'
        check = f'typedef char _sizecheck_{name}[{name}LayoutMatches ? 1 : -1];'
        if source.count(retail) != 1 or source.count(check) != 1:
            raise ValueError(f'Unexpected matching {name} layout check')
        source = source.replace(retail, native, 1)

    # 0x00afbfe0 is the old retail compressed-file destructor shell. Native
    # CompressedArchiveFile::~CompressedArchiveFile releases its sole inflater;
    # do not emit a second incompatible retail-field lifetime path.
    legacy = '''void FUN_00afbfe0_shell::DestroyCompressedArchiveFile()
{
    ZlibStream* pzstream;
    *(int**)this = &DAT_010a464c;
    if (m_pArchiveStream != 0)
    {
        pzstream = reinterpret_cast<ZlibStream*>(m_pArchiveStream);
        _inflateEnd(pzstream);
        void* p1 = pzstream;
        g_memoryManager._DeallocateAlias(p1);
    }
    if (m_pCompressedBuffer != 0)
    {
        void* p2 = m_pCompressedBuffer;
        g_memoryManager._DeallocateAlias(p2);
    }
    ::FUN_00afb520(this);
}
'''
    if source.count('void FUN_00afbfe0_shell::DestroyCompressedArchiveFile()') != 1 or source.count(legacy) != 1:
        raise ValueError('Unexpected matched 0x00afbfe0 compressed destructor shell')
    source = source.replace(legacy, '\n' * legacy.count('\n'), 1)

    source = drop_file_members(source, 'NiBinaryStream', 'BinaryRead')
    source = drop_file_members(source, 'BSFile', 'BinaryRead|Read|SetBufferSize')
    source = drop_file_members(source, 'CompressedArchiveFile|ArchiveFile', 'SetEndianSwap|Seek|~ArchiveFile')
    source = drop_file_members(source, 'Archive', '~Archive')
    source = drop_file_members(source, 'DecompReadFile', 'CompressedArchiveFile_ReadF')
    start = source.index('namespace fnv_00afc430 {')
    end = source.index('}  // namespace fnv_00afc430', start)
    segment = source[start:end].replace('extern unsigned int DAT_011f8164;', '')
    segment = segment.replace('DAT_011f8164', '::DAT_011f8164')
    source = source[:start] + segment + source[end:]
    source = drop_file_members(source, 'Archive', 'Lock|Unlock')
    source = drop_file_members(source, 'FUN_0044fae0_CriticalSection', '~FUN_0044fae0_CriticalSection')
    source = drop_functions(source, r'(?m)^unsigned int __fastcall Archive_GetRuntimeID\([^\n]+\)\n\{')
    source += '''
unsigned int __fastcall Archive_GetRuntimeID(const char* storage)
{
    return reinterpret_cast<const Archive*>(storage)->m_uiID;
}
'''
    start = source.index('namespace fnv_00af7eb0 {')
    end = source.index('namespace fnv_00af94c0 {', start)
    source = source[:start] + source[end:]
    for scope in ('fnv_00af6340', 'fnv_00af5320', 'fnv_00af5700'):
        start = source.index('namespace ' + scope + ' {')
        end = source.index('}  // namespace ' + scope, start)
        source = source[:start] + source[end + len('}  // namespace ' + scope):]
    return source


def port_archive_setup(source):
    source = drop_functions(source, r'(?m)^(?:bool|void) (?:__cdecl )?'
                            r'(?:ArchiveManager_FindFile|ArchiveManager_Init|ArchiveManager_SetInvalidation|'
                            r'ArchiveManager_SetStartupFinished|ArchiveManager_SetCheckRuntimeCollisions|'
                            r'Archive_UpdateState_00af44f0|SetRetainStringAndOffsetTables|ClearArchiveTables)'
                            r'\([^;{}]*\)\s*\{')
    source = source.replace('extern "C" int __cdecl strcpy_s(char*, unsigned int, const char*);',
                            'extern "C" int __cdecl strcpy_s(char*, size_t, const char*);')
    source = drop_functions(source, r'(?m)^bool __cdecl ArchiveManager_OpenMasterArchives\(\)\n\{')
    source = source.replace('    return (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 0x10));',
                            '    return m_uiBufferAllocSize;')
    source = source.replace('extern "C" unsigned int __cdecl strlen(const char*);', '')
    return '''#include <string>
#include <stdio.h>
#include <string.h>
#include "fnv_file_finder.h"
#include "fnv_native_archive_decls.h"
#include "fnv_setting_globals.h"
class Archive;
void ArchiveManager_LoadInvalidationFile(const char*);
void ArchiveManager_Init(bool, const char*, const char*, unsigned);
void ArchiveManager_SetInvalidation(bool, const char*);
void SetRetainStringAndOffsetTables(int, int, int);
void ArchiveManager_SetCheckRuntimeCollisions(bool);
extern unsigned int DAT_011f8164;
char* BSUtilities_GetLocalAppDataPath();
''' + source + '''
bool FnvStartup::MountStartupArchives()
{
    ::ArchiveManager_Init(::g_011dee3c.GetBoolValue(), ::g_011c4030.String(), ::g_011deb94.String(), 0x200000);
    ::ArchiveManager_SetCheckRuntimeCollisions(::g_011debdc.GetBoolValue());
    ::SetRetainStringAndOffsetTables(*::g_011deb24.Int(), *::g_011deaa0.Int(), *::g_011dec40.Int());
    ::ArchiveManager_SetInvalidation(::g_011dec4c.GetBoolValue(), ::g_011dec68.String());
    char plugins[260];
    const char* local = ::BSUtilities_GetLocalAppDataPath();
    return ArchiveManager_OpenMasterArchives(local && sprintf_s(plugins, "%sPlugins.txt", local) > 0 ? plugins : nullptr);
}
'''


def port_native_archive_lookup(source):
    # Keep callers on the real entry points, but don't pass widened pointers
    # through the integer signatures used by the x86 matching recipe.
    start = source.index('namespace fnv_00af5fa0 {')
    end = source.index('namespace fnv_00af7e80 {', start)
    source = source[:start] + source[end:]

    start = source.index('namespace fnv_00af4be0 {\nstruct MemoryManagerAllocHelper')
    end = source.index('}  // namespace fnv_00af4be0', start) + len('}  // namespace fnv_00af4be0')
    source = source[:start] + source[end:]
    start = source.index('void __cdecl ArchiveManager_LoadInvalidationFile(const char* apFileName)\n{')
    end = source.index('\nstruct ArcInflateReadState', start)
    source = source[:start] + source[end:]
    return source
