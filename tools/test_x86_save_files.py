"""Win32 legacy save transfers through the native BSFile and Gamebryo callbacks."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import compile_allocator, compile_global_new, compile_support, is_native_image
from test_vector_checks import release_image
from test_x86_actor_stop import method, source
from x64_sources import prepare_selected_tree
from x86_doors import SHARED


def run():
    manager = source(SHARED + 'tessaveloadgame.cpp')
    interface = source('src/fallout/interface/interface.cpp')
    flow = '\n'.join(line for line in interface.splitlines() if line.startswith('void __cdecl ProgramFlow('))
    if flow.count('{}') != 2:
        raise ValueError('Expected the two PC ProgramFlow signatures')
    sequence = source(SHARED + 'bsanimgroupsequence.cpp')
    lists = (ROOT / 'src/bscore/bssimplelist.inl').read_text(encoding='latin1')
    lists = lists[lists.index('// @fnv 0x0096a2d0'):lists.index('template class BSSimpleList<InventoryStackRecord*>')]
    scalar = source('src/staging/blk_00a40000_o2.cpp')
    cache = source('src/gamebryo2.2/corelibs/nimain/nigpuprogramcache.cpp')
    reader = source('src/gamebryo2.2/corelibs/nimain/niddsreader.cpp')
    # Only instantiate lock storage. No image-reader vtable or format
    # globals are required to exercise these four generated bodies.
    locks = [method(reader, signature).replace(owner, 'ReaderLock')
             for owner, signature in [('NiImageReader', 'inline NiImageReader::NiImageReader()'),
                                      ('NiDDSReader', 'inline void NiDDSReader::Lock()'),
                                      ('NiDDSReader', 'inline void NiDDSReader::Unlock()'),
                                      ('NiImageReader', 'NiImageReader::~NiImageReader()')]]
    operations = [
        method(source('src/staging/blk_00a80000_o2.cpp'), 'void FnvTga::ReadPalette('),
        method(scalar, 'void __cdecl ReadStreamBool('),
        method(scalar, 'void __cdecl NiStreamLoadBinary_00a575b0('),
        method(cache, 'void __cdecl AdvancePosition(NiBinaryStream* apState,'),
        method(source(SHARED + 'tesfile.cpp'), 'int __fastcall BSFile_Tell(char* _this)'),
        next(line for line in manager.splitlines() if line.startswith('bool TESSaveLoadGame::GetLoading()')),
        method(source(SHARED + 'tesfile.cpp'), 'int BSFile::NiBinaryStream_Write('),
        method(manager, 'unsigned TESSaveLoadGame::WriteFile('),
        method(manager, 'void TESSaveLoadGame::SaveBuffer('),
        method(manager, 'void* TESSaveLoadGame::CreateBuffer('),
        method(manager, 'void TESSaveLoadGame::DestroyBuffer('),
        method(source('src/staging/blk_00840000_od.cpp'), 'unsigned int TESSaveLoadGame::ReadFile('),
        method(source(SHARED + 'tesscript.cpp'), 'void TESSaveLoadGame::LoadBuffer('),
        method(manager, 'void TESSaveLoadGame::ResetVersions('),
        method(manager, 'void TESSaveLoadGame::ResetCurrentVersion('),
        method(source(SHARED + 'tesobjectrefr.cpp'), 'bool TESSaveLoadGame::GetRevertBefore('),
        method(source(SHARED + 'tesform.cpp'), 'unsigned char TESSaveLoadGame::GetCurrentVersion()'),
        method(source(SHARED + 'tesaiform.cpp'), 'void __thiscall FUN_0047f8c0_shell::TESAIForm_LoadGame('),
        method(source(SHARED + 'tesvalueform_od_variant.cpp'), 'void TESValueForm::LoadGame_0048ea10('),
        method(sequence, 'unsigned short BSAnimGroupSequence_GetSequenceSaveSize('),
        method(sequence, 'void BSAnimGroupSequence::SaveGameTES_004efb20('),
        method(sequence, 'float BSAnimGroupSequence::GetScaledTime('),
        method(sequence, 'void BSAnimGroupSequence::LoadGame_004efbc0('),
    ]
    arrays = manager[manager.index('namespace fnv_00861d10 {'):manager.index('}  // namespace fnv_00861d10')]
    code = r'''
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include "fnv_image_reader_lock.h"
#include <thread>
#include <cassert>
#include <cfloat>
#include <cstdlib>
#include <cstdio>
#include "MemoryManagerGlobals.h"
#include "MEM_CONTEXT.h"
#include "AutoMemContext.h"
#include "fnv_native_allocator.h"
#include "fnv_native_binary_stream.inl"
#include "fnv_native_file_streams.inl"
#include "fnv_file_origin.h"
#include "fnv_ni_stream_reads.h"
#include "fnv_tga_palette.h"
static_assert(FnvFileOrigin::End == SEEK_END);
static_assert(FnvFileOrigin::Begin == SEEK_SET && FnvFileOrigin::Current == SEEK_CUR);
#include "fnv_native_legacy_stream.inl"
#include "fnv_worldspace_access.inl"
#include "fnv_terrain_root.inl"
#include "fnv_numeric_array.inl"
static_assert(offsetof(TESSaveLoadGame, m_iSimulationFileSize) == 0x94);
static_assert(offsetof(TESSaveLoadGame, m_cMajorVersion) == 0x74);
static_assert(offsetof(TESSaveLoadGame, m_cMinorVersion) == 0x75);
static_assert(offsetof(TESSaveLoadGame, m_cCurrentVersion) == 0x80);
''' + lists + r'''
TESSaveLoadGame::TESSaveLoadGame() {}
TESSaveLoadGame::~TESSaveLoadGame() {}
TESSaveLoadGame* g_TESSaveLoadGame;
// Isolated receiver fixture: no grids, renderer or loaded area. Only the
// production accessors are under test, not startup or reference handling.
template<> NiPointer<LoadedAreaBound>::NiPointer() : m_pObject(nullptr) {}
template<> NiPointer<LoadedAreaBound>::~NiPointer() { assert(!m_pObject); }
TES::TES(const char*, NiNode*, NiNode*, Sky*, NiNode*) : pWorldSpace(nullptr) {}
TES::~TES() = default;
bool TES::GetMapNameForLocation(BSStringT<char>*, NiPoint3, TESWorldSpace*) { std::abort(); }
// Only exercise successful allocations.
const char DAT_010804c8[] = __FILE__;
const char DAT_01080750[] = "Could not create save buffer, out of memory.";
#include "fnv_program_flow.h"
// Exercise serialization and the inactive-state return, not animation playback.
const float DAT_01023850 = FLT_MAX;
struct BSAnimGroupSequence {
    float m_fSequenceOffset;
    unsigned m_eAnimationState;
    float m_fLastTime, m_fWeightAdjustedLastTime, m_fDestinationFrame, m_fStartTime, m_fEndTime;
    void SaveGameTES_004efb20(float);
    void LoadGame_004efbc0(float);
    float GetScaledTime(float);
    float ComputeScaledTime_00a30970(float, bool) { std::abort(); }
};
struct FUN_0047f8c0_shell {
    unsigned char bytes[12];
    void TESAIForm_LoadGame(unsigned, unsigned);
};
struct TESValueForm {
    unsigned prefix, iValue;
    void LoadGame_0048ea10(unsigned, unsigned);
};
struct ReaderLock {
    unsigned char before[128];
    alignas(CRITICAL_SECTION) unsigned char m_kReadCriticalSection[128];
    ReaderLock();
    ~ReaderLock();
    void Lock();
    void Unlock();
};
static_assert(offsetof(ReaderLock, m_kReadCriticalSection) == 0x80);
static_assert(sizeof(FnvImageLock) == 24);
''' + '\n'.join(locks + operations) + '\n' + arrays + r'''
// Observe the two optional statistics calls without needing the menu.
unsigned statCount;
void FUN_008558a0::SetExtraDataString(int bytes, const char* text) {
    assert(statCount < 2 && bytes == (statCount ? 12 : 16));
    assert(!strcmp(text, statCount ? "WorldSpace ID Array(2)" : "Numeric ID Array(3)"));
    ++statCount;
}
int (_sprintf_s)(char* dst, int size, const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    int n = vsprintf_s(dst, size, fmt, args);
    va_end(args);
    return n;
}
}

static unsigned step;
static unsigned __cdecl ReadCache(NiBinaryStream* self, void* dst, unsigned bytes,
                                  unsigned* width, unsigned count)
{
    const unsigned sizes[] = {0, 5, 1, 4, 4};
    const unsigned offsets[] = {0, 0, 5, 6, 10};
    assert(step < 5 && count == 1 && bytes == sizes[step]);
    assert(*width == (step >= 3 ? 4 : 1) && self->GetPosition() == offsets[step]);
    const unsigned got = step == 4 ? 2 : bytes;
    if (got) memset(dst, step == 2 ? 1 : 0x5a, got);
    ++step;
    return got;
}

static void CheckCacheReads()
{
    NiBinaryStream stream;
    stream.m_pfnRead = ReadCache;
    char signature[6]{};
    AdvancePosition(&stream, signature, 0);
    AdvancePosition(&stream, signature, 5);
    assert(!strcmp(signature, "ZZZZZ"));
    bool flag = false;
    ReadStreamBool(stream, flag);
    assert(flag);
    unsigned version = 0;
    NiStreamLoadBinary_00a575b0(stream, version);
    assert(version == 0x5a5a5a5a);
    version = 0x12340000;
    NiStreamLoadBinary_00a575b0(stream, version);
    assert(version == 0x12345a5a && stream.GetPosition() == 12 && step == 5);
}

static unsigned paletteBytes;
static unsigned __cdecl PaletteInput(NiBinaryStream*, void* dst, unsigned bytes,
                                     unsigned* width, unsigned count)
{
    const unsigned char source[] = {0x1f, 0xfc, 0x80, 0xfe, 0x23, 0x45, 0x67, 0x89};
    assert(bytes == paletteBytes && bytes <= sizeof(source) && count == 1 && *width == 1);
    memcpy(dst, source, bytes);
    return bytes;
}

static void CheckPalette()
{
    NiBinaryStream stream;
    stream.m_pfnRead = PaletteInput;
    unsigned inSize = 0, colors = 0;
    unsigned char *in = nullptr, *out = nullptr;
    auto read = [&](unsigned short n, unsigned char depth, unsigned bytes) {
        const auto before = stream.GetPosition();
        paletteBytes = bytes;
        FnvTga::ReadPalette(&stream, n, depth, inSize, in, colors, out);
        assert(stream.GetPosition() == before + bytes);
    };
    read(1, 8, 1);
    assert(colors == 1 && inSize == 4 && !memcmp(out, "\x1f\x1f\x1f\xff", 4));
    read(2, 24, 6);
    assert(colors == 2 && inSize == 8 && !memcmp(out, "\x80\xfc\x1f\xff\x45\x23\xfe\xff", 8));
    auto* input = in;
    auto* output = out;
    read(2, 32, 8);
    assert(!memcmp(out, "\x80\xfc\x1f\xfe\x67\x45\x23\x89", 8));
    for (unsigned depth : {15u, 16u}) {
        read(1, static_cast<unsigned char>(depth), 2);
        assert(!memcmp(out, "\xf8\x00\xf8\xff\x67\x45\x23\x89", 8));
    }
    read(1, 12, 0); // No conversion for an unsupported palette depth.
    assert(!memcmp(out, "\xf8\x00\xf8\xff", 4));
    assert(in == input && out == output && colors == 2 && inSize == 8);
    _NiFree_00aa10f0(in);
    g_memoryManager.Deallocate(out);
}

int main() {
    {
        ReaderLock reader;
        auto available = [&] {
            bool got = false;
            std::thread other([&] {
                auto* cs = reinterpret_cast<CRITICAL_SECTION*>(reader.m_kReadCriticalSection);
                got = TryEnterCriticalSection(cs) != 0;
                if (got) LeaveCriticalSection(cs);
            });
            other.join();
            return got;
        };
        reader.Lock();
        reader.Lock();
        assert(!available());
        reader.Unlock();
        assert(!available());
        reader.Unlock();
        assert(available());
    }
    CheckPalette();
    CheckCacheReads();
    using namespace fnv_00861d10;
    SaveLoadNumericIDArrays manager;
    g_TESSaveLoadGame = &manager;
    unsigned loading = 7, saving = 9;
    manager.m_pCurrentlySavingFormHeader = reinterpret_cast<unsigned>(&saving);
    manager.m_pCurrentlyLoadingFormHeader = reinterpret_cast<unsigned>(&loading);
    TES world(nullptr, nullptr, nullptr, nullptr, nullptr);
    assert(!world.GetParentWorldSpace());
    alignas(16) unsigned char token[16] = {};
    auto* space = reinterpret_cast<TESWorldSpace*>(token);
    world.pWorldSpace = space;
    world.pInteriorCell = reinterpret_cast<TESObjectCELL*>(token + 4);
    world.pSky = reinterpret_cast<Sky*>(token + 8);
    assert(world.GetInteriorCell() == reinterpret_cast<TESObjectCELL*>(token + 4));
    assert(world.GetSky() == reinterpret_cast<Sky*>(token + 8));
    world.pInteriorCell = nullptr;
    world.pSky = nullptr;
    assert(!world.GetSky() && !world.GetInteriorCell());
    alignas(16) unsigned char terrain[sizeof(BGSTerrainManager)]{};
    auto* lod = reinterpret_cast<BGSTerrainManager*>(terrain);
    terrain[8] = 1;
    assert(!lod->GetHasLOD());
    lod->pRootNode = reinterpret_cast<BGSTerrainNode*>(token);
    assert(lod->GetHasLOD());
    assert(world.GetParentWorldSpace() == space);
    assert(manager.GetLoadingFormHeader() == &loading);
    assert(manager.GetSavingFormHeader() == &saving);
    manager.m_pCurrentlyLoadingFormHeader = 0;
    assert(!manager.GetLoadingFormHeader());
    assert(manager.m_pCurrentlySavingFormHeader == reinterpret_cast<unsigned>(&saving));
    manager.m_pCurrentlySavingFormHeader = 0;
    assert(!manager.GetSavingFormHeader());
    assert(world.GetParentWorldSpace() == space);
    world.pWorldSpace = nullptr;
    assert(!world.GetParentWorldSpace());
    unsigned evaluations = 0;
    for (int i = 0; i != 1024; ++i) {
        ProgramFlow();
        ProgramFlow(nullptr);
        ProgramFlow("save %s %u", "entry", ++evaluations);
    }
    assert(evaluations == 1024);
    assert(strlen(SaveMessages::SizeWithForm) == 81 && strlen(SaveMessages::Size) == 48);
    assert(strlen(SaveMessages::WriteWithForm) == 78 && strlen(SaveMessages::Write) == 45);
    for (auto message : {SaveMessages::SizeWithForm, SaveMessages::WriteWithForm}) {
        assert(strstr(message, "for form %08X %s with flags %08X"));
        ProgramFlow(message, 3, 10u, "test", 4u, 10, "test.cpp");
    }
    for (auto message : {SaveMessages::Size, SaveMessages::Write}) {
        assert(!strstr(message, "for form"));
        ProgramFlow(message, 3, 10, "test.cpp");
    }
    {
        AutoMemContext outer(23);
        for (unsigned size : {1u, 37u, 65536u}) {
            void* base = manager.CreateBuffer(size);
            assert(base && manager.m_pBuffer == base && FnvMemory::Size(base) >= size);
            assert(FnvMemory::Context() == 23);
            memset(base, 0x59, size);
            char* initial = manager.GetCurrentPosition();
            assert(initial == base && manager.GetCurrentPosition() == initial);
            char value = 0;
            manager.TESSaveLoadGame_LoadGameDataOLD(&value, 1);
            assert(value == 0x59 && manager.m_pBuffer == static_cast<char*>(base) + 1);
            assert(manager.GetCurrentPosition() == initial + 1);
            manager.DestroyBuffer(base);
            assert(manager.GetCurrentPosition() == nullptr);
            assert(!manager.m_pBuffer && !FnvMemory::Size(base) && FnvMemory::Context() == 23);
        }
    }
    for (unsigned bits : {0u, 1u, 0x100u, 0x80000000u, 0xffffffffu}) {
        memcpy(&manager.m_iRevertState, &bits, 4);
        assert(manager.GetRevertBefore() == (bits == 0));
        assert(!memcmp(&manager.m_iRevertState, &bits, 4));
        assert(!manager.GetLoading());
    }
    for (unsigned flags = 0; flags < 16; ++flags) {
        char data[] = {1,2,3,4,5,6,7,8,9,10};
        manager.m_pBuffer = data;
        FUN_0047f8c0_shell ai;
        memset(&ai, 0xa5, sizeof(ai));
        ai.TESAIForm_LoadGame(flags, ~flags);
        const unsigned n = flags & 8 ? 5 : 0;
        for (unsigned i = 0; i < sizeof(ai); ++i)
            assert(ai.bytes[i] == ((i >= 4 && i < 4+n) ? data[i-4] : 0xa5));
        assert(manager.m_pBuffer == data + n);
        TESValueForm value{1234, 5678};
        value.LoadGame_0048ea10(flags, ~flags);
        assert(value.prefix == 1234);
        assert(flags & 2 ? !memcmp(&value.iValue, data+n, 4) : value.iValue == 5678);
        assert(manager.m_pBuffer == data + n + (flags & 2 ? 4 : 0));
    }
    manager.m_bUseNumericIDArray = true;
    for (unsigned n = 0; n < 256; ++n) {
        manager.m_cMajorVersion = 0x42;
        manager.m_cMinorVersion = static_cast<unsigned char>(n);
        manager.ResetCurrentVersion();
        assert(manager.GetCurrentVersion() == n && manager.m_cMajorVersion == 0x42);
        BSAnimGroupSequence seq{3.25f, 0, 6.5f, 7.0f, 8.25f}, loaded{};
        char record[26];
        memset(record, 0xa5, sizeof(record));
        manager.m_pBuffer = record + 1;
        const unsigned size = n < 0x71 ? 24 : 20;
        assert(BSAnimGroupSequence_GetSequenceSaveSize() == size);
        seq.SaveGameTES_004efb20(4.0f);
        assert(manager.m_pBuffer == record + size + 1);
        assert(record[0] == char(0xa5) && record[1 + size] == char(0xa5));
        if (n < 0x71) {
            assert(!memcmp(record + 1, record + 9, 4));
            float second = 10.0f;
            memcpy(record + 9, &second, 4);
        }
        manager.m_pBuffer = record + 1;
        loaded.LoadGame_004efbc0(4.0f);
        assert(manager.m_pBuffer == record + 1 + size);
        assert(loaded.m_fSequenceOffset == (n < 0x71 ? 6.0f : 3.25f));
        assert(loaded.m_fLastTime == 6.5f && loaded.m_fWeightAdjustedLastTime == 7.0f);
        assert(loaded.m_fDestinationFrame == 8.25f && !loaded.m_eAnimationState);
        assert(loaded.m_fStartTime == -FLT_MAX && loaded.m_fEndTime == -FLT_MAX);
        manager.ResetVersions();
        assert(!manager.m_cMajorVersion && manager.m_cMinorVersion == 125);
        assert(manager.GetCurrentVersion() == n && manager.m_bUseNumericIDArray);
    }
    manager.ResetCurrentVersion();
    assert(manager.GetCurrentVersion() == 125);
    FUN_008558a0 stats;
    manager.m_pSaveLoadStats = &stats;
    manager.m_iSimulationFileSize = 13;
    NumericIdStorage forms(3, 1), worlds(2, 1);
    manager.m_pNumericIDArray = &forms;
    manager.m_pWorldSpaceIDArray = &worlds;
    forms.SetAt(0, 0);
    forms.SetAt(1, 0x01020304);
    forms.SetAt(2, 0x00004567);
    worlds.SetAt(0, 0);
    worlds.SetAt(1, 0xff000003);
    const unsigned expected[] = {3,0,0x01020304,0x4567,2,0,0xff000003};
    char prefix[] = "abc";
    {
        BSFile file("record.bin", true, 0, false);
        manager.SaveBuffer(&file, prefix, 3);
        manager.TESSaveLoadGame_SaveNumericIDArrays(&file);
        assert(file.GetPosition() == 3 + sizeof(expected));
        assert(manager.m_iSimulationFileSize == 13 && statCount == 2);
    }
    {
        FILE* in = fopen("record.bin", "rb");
        unsigned char wire[4 + sizeof(expected)];
        assert(in && fread(wire, 1, sizeof(wire), in) == sizeof(wire) - 1);
        assert(!memcmp(wire, prefix, 3) && !memcmp(wire + 3, expected, sizeof(expected)));
        fclose(in);
    }
    {
        BSFile file("record.bin", false, 0, false);
        unsigned char buffer[sizeof(expected) + 2];
        char tag[3];
        assert(manager.ReadFile(&file, tag, 3) == 3 && !memcmp(tag, prefix, 3));
        memset(buffer, 0xa5, sizeof(buffer));
        manager.LoadBuffer(&file, buffer + 1, sizeof(expected) + 1);
        assert(!memcmp(buffer + 1, expected, sizeof(expected)));
        assert(buffer[0] == 0xa5 && buffer[sizeof(expected) + 1] == 0xa5);
        assert(file.GetPosition() == 3 + sizeof(expected));
        assert(manager.ReadFile(&file, tag, 3) == 0 && file.GetPosition() == 3 + sizeof(expected));
        auto tell = [&]() { return BSFile_Tell(reinterpret_cast<char*>(&file)); };
        file.Seek(3, FnvFileOrigin::Begin);
        assert(tell() == 3);
        file.Seek(20, FnvFileOrigin::Current);
        assert(tell() == 23);
        file.Seek(0, FnvFileOrigin::Begin);
        assert(tell() == 0);
        NiBinaryStream& input = file;
        input.Seek(3, FnvFileOrigin::Current);
        unsigned first = 0;
        NiStreamLoadBinary_00a575b0(input, first);
        assert(first == expected[0] && input.GetPosition() == 7 && tell() == 7);
        input.Seek(12, FnvFileOrigin::Current);
        assert(tell() == 19);
        file.Seek(3, FnvFileOrigin::End);
        assert(tell() == sizeof(expected));
        file.Seek(0, FnvFileOrigin::End);
        assert(tell() == 3 + sizeof(expected));
        file.m_iBufferSize = 0;
        assert(tell() == 0);
        file.m_iBufferSize = 17;
        assert(tell() == 17);
        file.m_iBufferSize = -1;
        assert(tell() == 3 + sizeof(expected));
        // ArchiveFile's underlying seek is qualified, not a BSFile
        // virtual seek. Raw reads likewise only advance the NiFile cursor.
        const unsigned end = file.GetPosition();
        file.NiFile::Seek(-3, FnvFileOrigin::Current);
        assert(file.GetPosition() == end - 3 && file.m_uiFilePos == end - 3);
        assert(file.m_uiBufferSize == end);
        unsigned char tail[5] = {0, 0, 0, 0xfa, 0xfb};
        assert(file.NiFile::FileRead(tail, 5) == 3);
        assert(!memcmp(tail, reinterpret_cast<const char*>(expected) + sizeof(expected) - 3, 3));
        assert(tail[3] == 0xfa && tail[4] == 0xfb && file.m_uiFilePos == end);
        assert(file.GetPosition() == end - 3 && file.m_uiBufferSize == end);
        file.Seek(3, FnvFileOrigin::Begin);
        assert(file.GetPosition() == 3 && file.m_uiFilePos == 3 && file.m_uiBufferSize == 3);
    }
    BSFile partial(nullptr, true, 0, false);
    partial.m_pfnWrite = [](NiBinaryStream*, const void* data, unsigned n, unsigned* sizes, unsigned count) {
        assert(n == 3 && !memcmp(data, "abc", 3) && count == 1 && *sizes == 1);
        return 2u;
    };
    partial.m_uiAbsoluteCurrentPos = 47;
    assert(manager.WriteFile(&partial, prefix, 3) == 2 && partial.GetPosition() == 49);
    manager.SaveBuffer(&partial, prefix, 3);
    assert(partial.GetPosition() == 51);
}
'''
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-save-files-') as tmp:
        out = Path(tmp)
        generated = out / 'generated'
        prepare_selected_tree(ROOT, generated, [], 'x86')
        includes = generated / 'include'
        allocator = compile_allocator(cl, env, out, generated)
        operators = compile_global_new(cl, env, out, generated)
        oei = compile_support(cl, env, out, 'fnv_native_oei_io', (includes,), cxx=True,
                              options=('/std:c++17', '/Zc:sizedDealloc-'))
        cpp = out / 'files.cpp'
        cpp.write_text(code, encoding='ascii')
        provider = out / 'flow.cpp'
        provider.write_text('#include "fnv_save_messages.inl"\n' + flow + '\n', encoding='ascii')
        for opt in ('Od', 'O2'):
            image = out / (opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(includes), '/Zc:sizedDealloc-', '/FI' + str(includes / 'fnv_x64.h'),
                            str(allocator), str(operators), str(oei), str(cpp), str(provider), '/Fe:' + str(image),
                            '/link', '/INCREMENTAL:NO', '/MACHINE:X86'], cwd=tmp, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise RuntimeError('Expected a Win32 file test')
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: image locks, palette, ProgramFlow, save messages, buffers, revert, flags, versions, BSFile and short I/O passed')


if __name__ == '__main__':
    run()
