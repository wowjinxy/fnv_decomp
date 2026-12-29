// File/allocator objects are those used by the Win32 game. Isolate the methods
// under test from unrelated unresolved members of the large archive/shader TUs.
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <mutex>
#include <memory>
#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiPointer.h"
#undef FNV64_NIPOINTER_INLINE_BODIES
#include "Archive.h"
#include "ArchiveFile.h"
#include "fnv_file_origin.h"
#include "MemoryManager.h"
#include "fnv_file_finder.h"
#include "fnv_bsa_record.h"
#include "fnv_native_allocator.h"
#include "filefinder_filefinder_decls.h"
#include "archive_lookup.h"
#include "bsrandom.h"
#include "fnv_native_nirefobject.inl"

extern MemoryManager g_memoryManager;
void ArchiveManager_Init(bool, const char*, const char*, unsigned);
void ArchiveManager_SetCheckRuntimeCollisions(bool);
void SetRetainStringAndOffsetTables(int, int, int);
void ClearArchiveTables();
// Only this static function is needed; do not initialize Direct3D.
struct BSShader { static void __cdecl GetShaderPath(const char*, char*); };
char DAT_011f9308[260] = "D:\\Data\\Shaders\\";
#include "system_bodies.inl"

#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr, "Failed at line %d: %s\n", __LINE__, #expr); std::exit(1); } } while (0)

static void writeArchive()
{
    using namespace FnvStartup;
    // Uncompressed PC v104 archive: two shader entries with different payloads.
    const unsigned header[] = {0x415342, 104, 36, 3, 1, 2, 8, 12, 32};
    const auto folder = BsaHashName("shaders");
    const BsaRecord directory{unsigned(folder), unsigned(folder >> 32), 2, 36 + 16 + 12};
    std::ofstream output("fixture.bsa", std::ios::binary);
    output.write(reinterpret_cast<const char*>(header), sizeof(header));
    output.write(reinterpret_cast<const char*>(&directory), sizeof(directory));
    output.put(8).write("shaders", 8);
    unsigned offset = 36 + 16 + 1 + 8 + 32 + 12;
    for (const char* stem : {"a", "b"})
    {
        const auto hash = BsaHashName(stem, ".pso");
        const BsaRecord file{unsigned(hash), unsigned(hash >> 32), 5, offset};
        output.write(reinterpret_cast<const char*>(&file), sizeof(file));
        offset += 5;
    }
    output.write("a.pso\0b.pso", 12).write("alphabeta!", 10);
    CHECK(output.good());
}

static void checkTime(const char* name, const char* physical)
{
    WIN32_FILE_ATTRIBUTE_DATA attributes{};
    CHECK(GetFileAttributesExA(physical, GetFileExInfoStandard, &attributes));
    FILETIME time{};
    CHECK(FileFinder_GetFileTime_Thunk(name, time));
    CHECK(!CompareFileTime(&time, &attributes.ftLastWriteTime));
}

static void readEntry(const char* name, const char* expected)
{
    std::unique_ptr<BSFile> file(FileFinder::GetFile(name, NiFile::READ_ONLY, 0x4000, 32));
    CHECK(file && file->IsGood() && file->GetSize() == 5);
    char bytes[5];
    CHECK(file->Read(bytes, sizeof(bytes)) == sizeof(bytes));
    CHECK(!memcmp(bytes, expected, sizeof(bytes)));
}

static void checkOffsetReads(Archive* owner, unsigned offset)
{
    ArchiveFile entry("shaders\\a.pso", owner, offset, 5u, 0);
    CHECK(entry.IsGood() && owner->BSFile::Open(false, false));
    CHECK(owner->BSFile::GetSize() == offset + 10);
    owner->BSFile::Seek(0, SEEK_END);
    const auto savedCapacity = owner->m_uiBufferAllocSize;
    auto* savedBuffer = owner->m_pBuffer;
    owner->m_uiBufferAllocSize = 0;
    owner->m_uiBufferReadSize = owner->m_uiPos = 0;
    char dest[] = "-----";
    CHECK(entry.ReadAtOffset(dest + 1, 3, 1u) == 3 && !strcmp(dest, "-lph-"));
    CHECK(owner->m_uiFilePos == offset + 4 && !owner->m_uiBufferReadSize);
    CHECK(entry.ReadAtOffset(dest + 1, 3, 4u) == 1 && !strcmp(dest, "-aph-"));
    CHECK(owner->m_uiFilePos == offset + 5);

    char cache[8] = {};
    owner->m_pBuffer = cache;
    owner->m_uiBufferAllocSize = sizeof(cache);
    CHECK(entry.ReadAtOffset(dest + 1, 2, 0u) == 2 && !strcmp(dest, "-alh-"));
    CHECK(owner->m_uiBufferReadSize == 2 && !memcmp(cache, "al", 2));
    dest[1] = dest[2] = '?';
    CHECK(entry.ReadAtOffset(dest + 1, 2, 0u) == 2 && !strcmp(dest, "-alh-"));
    CHECK(owner->m_uiFilePos == offset + 2);
    CHECK(entry.ReadAtOffset(dest + 1, 3, 1u) == 3 && !strcmp(dest, "-lph-"));
    CHECK(owner->m_uiFilePos == offset + 4 && owner->m_uiBufferSize == offset + 4);
    CHECK(owner->m_uiBufferReadSize == 2 && !memcmp(cache, "ph", 2));
    owner->m_pBuffer = savedBuffer;
    owner->m_uiBufferAllocSize = savedCapacity;
    owner->m_uiBufferReadSize = owner->m_uiPos = 0;
}

static void checkArchive(bool keep)
{
    SetRetainStringAndOffsetTables(keep, keep, keep);
    ArchiveManager_SetCheckRuntimeCollisions(keep);
    CHECK(FnvStartup::MountArchiveFile("fixture.bsa"));
    auto owner = FnvStartup::FindArchiveOwner("shaders\\a.pso", 32);
    CHECK(owner && owner->HasNameTable() == keep);
    CHECK(!strcmp(owner->Archive_GetFileString(0, 0), "a.pso"));
    CHECK(!strcmp(owner->Archive_GetFileString(0, 1), "b.pso"));
    CHECK(!owner->Archive_GetFileString(0, 2));
    CHECK(!owner->Archive_GetFileString(1, 0));
    char name[260] = "shaders\\b.pso";
    CHECK(g_fileFinder->GetFileLocation(name, name, 6, 0xffffffffu) == FileFinder::ARCHIVE);
    readEntry(name, "beta!");
    readEntry("shaders\\a.pso", "alpha");
    checkTime(name, "fixture.bsa");
    FILETIME time{1, 1};
    CHECK(!FileFinder::GetFileTime(name, time, 8) && !time.dwLowDateTime && !time.dwHighDateTime);
    CHECK(!ArchiveManager_GetRandomFileNameForDirectory("*.pso", name, 32));
    CHECK(!ArchiveManager_GetRandomFileNameForDirectory("shaders\\*.pso", name, 8));
    CHECK(ArchiveManager_GetRandomFileNameForDirectory("Data\\shaders\\*.pso", name, 0xffff));
    CHECK(!strcmp(name, "shaders\\a.pso") || !strcmp(name, "shaders\\b.pso"));

    auto& first = owner->pDirectories[0].m_pFiles[0];
    const unsigned offset = first.m_uiFileOffset;
    checkOffsetReads(owner.operator->(), offset);
    first.m_uiFileOffset |= FnvStartup::BsaInvalidated;
    CHECK(!InvalidateFileInArchives("shaders\\a.pso"));
    CHECK(first.m_uiFileOffset == (offset | FnvStartup::BsaInvalidated));
    first.m_uiFileOffset = offset;
    CHECK(InvalidateFileInArchives("Data\\Shaders\\A.PSO"));
    CHECK(!InvalidateFileInArchives("shaders\\a.pso"));
    CHECK(!FileFinder_GetFileTime_Thunk("shaders\\a.pso", time));
    CHECK(!FnvStartup::OpenGameFile("shaders\\a.pso", NiFile::READ_ONLY, 0));
    readEntry("shaders\\b.pso", "beta!");
    ClearArchiveTables();
    CHECK(!DAT_011f8160 && owner->FileName()[0]);
}

// Observe publication without constructing renderer state.
static unsigned published;
void SubObj::FUN_00a642a0(Rec* key, Rec* value)
{
    CHECK(key == value && !strcmp(key->name, "example"));
    ++published;
}

static void package(unsigned count, unsigned lastSize, bool terminated)
{
    constexpr unsigned payload[] = {1, 2};
    const ChunkHeader header{100, count, 2 * (sizeof(Rec) + sizeof(payload))};
    std::ofstream file("fixture.sdp", std::ios::binary);
    file.write(reinterpret_cast<const char*>(&header), sizeof(header));
    Rec record{"example", sizeof(payload)};
    for (unsigned i = 0; i != 2; ++i)
    {
        if (i)
        {
            record.bytes = lastSize;
            if (!terminated)
                memset(record.name, 'x', sizeof(record.name));
        }
        file.write(reinterpret_cast<const char*>(&record), sizeof(record));
        file.write(reinterpret_cast<const char*>(payload), sizeof(payload));
    }
    CHECK(file.good());
}

int main()
{
    // Exercise native writes, then the 0x00AA1570 raw read and its cursor.
    {
        NiFile file;
        const unsigned char payload[] = {0, 0x84, 0xff, 0};
        file.m_eMode = NiFile::WRITE_ONLY;
        CHECK(file.OpenNativeFile("niwrite.bin", false, false));
        CHECK(file.FileWrite(payload, 0) == 0 && file.m_uiFilePos == 0);
        CHECK(file.FileWrite(payload, 1) == 1 && file.m_uiFilePos == 1);
        CHECK(file.FileWrite(payload + 1, 3) == 3 && file.m_uiFilePos == sizeof(payload));
        file.CloseNativeFile();
        file.m_eMode = NiFile::READ_ONLY;
        CHECK(file.OpenNativeFile("niwrite.bin", false, false));
        CHECK(!file.FileWrite(payload, 1) && !file.m_uiFilePos);
        unsigned char copy[sizeof(payload)]{};
        CHECK(file.FileRead(copy, sizeof(copy)) == sizeof(copy));
        CHECK(!std::memcmp(copy, payload, sizeof(copy)));
    }
    CHECK(ArchiveManager_GetArchiveTypeFromFileName("water.PSO") == 32);
    CHECK(ArchiveManager_GetArchiveTypeFromFileName("idle.kf") == 1);
    CHECK(ArchiveManager_GetArchiveTypeFromFileName("lib.h") == 32);
    CHECK(ArchiveManager_GetArchiveTypeFromFileName(".h") == 32);
    CHECK(ArchiveManager_GetArchiveTypeFromFileName("test.tex") == 128);
    CHECK(ArchiveManager_GetArchiveTypeFromFileName("file.xyz") == 0x100);
    CHECK(ArchiveManager_GetArchiveTypeFromFileName("") == 0x100);
    CHECK(ArchiveManager_GetArchiveTypeFromFileName(nullptr) == 0x100);
    char path[260];
    BSShader::GetShaderPath("water\\surface.pso", path);
    CHECK(!strcmp(path, "D:\\Data\\Shaders\\water\\surface.pso"));
    BSShader::GetShaderPath("other.vso", path);
    CHECK(!strcmp(path, "D:\\Data\\Shaders\\other.vso"));
    BSShader::GetShaderPath(nullptr, path);
    CHECK(!path[0]);
    const std::string longPath = std::string(247, 'x') + "\\test.vso";
    BSShader::GetShaderPath(longPath.c_str(), path);
    CHECK(!path[0]);
    FnvStartup::DestroyFileFinder();
    CHECK(!g_fileFinder && !FnvStartup::InitializeFileFinder("missing-base", 0, false));
    CHECK(!g_fileFinder && FnvStartup::InitializeFileFinder(".", 0, false));
    CHECK(CreateDirectoryA("finder-extra", nullptr));
    std::ofstream("finder-extra\\probe.dat", std::ios::binary).put('X');
    FnvStartup::RegisterSearchPath("finder-extra");
    auto* finder = g_fileFinder;
    CHECK(FnvStartup::ResolveLooseFile("probe.dat", path, 2));
    CHECK(!FnvStartup::InitializeFileFinder("missing-base", 0, true));
    CHECK(finder == g_fileFinder && FnvStartup::ResolveLooseFile("probe.dat", path, 2));
    FnvStartup::DestroyFileFinder();
    FnvStartup::DestroyFileFinder();
    CHECK(!g_fileFinder && !FnvStartup::ResolveLooseFile("probe.dat", path, 2) && !path[0]);
    CHECK(FnvStartup::InitializeFileFinder(".", 0, false));
    CHECK(!FnvStartup::ResolveLooseFile("probe.dat", path, 2));
    CHECK(FnvStartup::ResolveLooseFile("niwrite.bin", path, 0));
    ArchiveManager_Init(true, "", "", 0x200000);
    writeArchive();
    const auto live = NiRefObject::ms_lObjectCount;
    for (bool keep : {false, true})
    {
        checkArchive(keep);
        CHECK(NiRefObject::ms_lObjectCount == live);
    }
    FUN_00b7fe40_cls shader{};
    CHECK(!shader.LoadFromReader("absent.sdp"));
    package(1, 8, true);
    CHECK(!shader.LoadFromReader("fixture.sdp"));
    package(2, 12, true);
    CHECK(!shader.LoadFromReader("fixture.sdp"));
    package(2, 8, false);
    CHECK(!shader.LoadFromReader("fixture.sdp"));
    CHECK(!published && !shader.m_04);
    package(2, 8, true);
    checkTime("fixture.sdp", "fixture.sdp");
    CHECK(shader.LoadFromReader("fixture.sdp") && shader.m_04 && published == 2);
    CHECK(!shader.LoadFromReader("fixture.sdp") && published == 2);
    g_memoryManager.Deallocate(shader.m_04);
    FnvStartup::DestroyFileFinder();
    CHECK(!g_fileFinder);
    std::puts("Win32 System: file writes, loose and archived times, cached/uncached names, random selection, invalidation, reads and shader package validation passed");
}
