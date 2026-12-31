"""Win32 converter dispatch: test the generated bodies with file/reader probes."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_converter import CONVERTER, DEV


def run():
    unit = source(CONVERTER)
    dev = source(DEV)
    filename = source('src/gamebryo2.2/corelibs/nisystem/console/nifilename.cpp')
    assert 'DAT_0109d9c4' not in dev and 'InitializeConverterBase' not in dev
    assert 'struct ImageOwner' not in unit and 'struct NiImageConverter2' not in unit
    check('converter_dispatch', '\n'.join([
        SETUP,
        method(filename, 'FileNameComponents::FileNameComponents('),
        method(unit, 'bool NiImageConverter::ReadFileWithReader('),
        method(unit, 'NiPixelData* NiImageConverter::ReadImage('),
        method(dev, 'bool NiDevImageConverter::IsSupportedFormat('),
        TEST,
    ]))


SETUP = r'''
#include <cassert>
#include "fnv_win32_filename.h"
struct NiPixelData {} pixels, target;
struct NiPixelFormat { int id; };
static int opens, closes, headers, reads, mode;
static const char* path = "fwd/path.test.nif";
static bool readOk = true;

struct NiFile {
    enum Mode { READ_ONLY };
    bool good;
    ~NiFile() { ++closes; }
    explicit operator bool() const { return good; }
    static NiFile* GetFile(const char* name, Mode access, unsigned size) {
        assert(name == path && access == READ_ONLY && size == 0x8000);
        ++opens;
        return mode == 1 ? nullptr : new NiFile{mode == 0};
    }
};
struct Reader {
    bool CanReadFile(const char* ext) const { return !strcmp(ext, ".nif"); }
    bool ReadHeader(NiFile& file, unsigned& w, unsigned& h, NiPixelFormat& fmt,
                    bool& mips, unsigned& faces) {
        assert(file);
        ++headers;
        w = 24; h = 86; fmt.id = 9; mips = true; faces = 6;
        return readOk;
    }
    NiPixelData* ReadImage(NiFile* file, NiPixelData* dest) {
        assert(file && *file && dest == &target);
        ++reads;
        return readOk ? &pixels : nullptr;
    }
};
struct NiImageConverter {
    Reader m_reader;
    bool ReadFileWithReader(const char*, NiPixelFormat&, bool&, unsigned&, unsigned&, unsigned&);
    NiPixelData* ReadImage(const char*, NiPixelData*, NiFile*);
};
struct NiDevImageConverter {
    int attempts = 0;
    bool IsSupportedDestinationFormat(const NiPixelFormat& f) { ++attempts; return f.id == 1; }
    bool IsSupportedSourceFormat(const NiPixelFormat& f) { ++attempts; return f.id == 2; }
    bool IsSupportedFormat(const NiPixelFormat&);
};
'''


TEST = r'''
int main() {
    NiImageConverter base;
    NiPixelFormat fmt{0};
    unsigned w = 1, h = 2, faces = 3;
    bool mips = false;
    auto header = [&](const char* name) {
        return base.ReadFileWithReader(name, fmt, mips, w, h, faces);
    };
    assert(!header("no.test") && !base.ReadImage("no.test", &target, nullptr));
    assert(!base.ReadImage("no.test", &target, new NiFile{true}));
    assert(!opens && closes == 1 && !headers && !reads);
    mode = 1;
    assert(!header(path) && !base.ReadImage(path, &target, nullptr));
    assert(opens == 2 && closes == 1 && !headers && !reads);
    mode = 2;
    assert(!header(path) && !base.ReadImage(path, &target, nullptr));
    assert(!base.ReadImage(path, &target, new NiFile{false}));
    assert(opens == 4 && closes == 4 && !headers && !reads);
    assert(w == 1 && h == 2 && faces == 3 && !mips && !fmt.id);
    mode = 0;
    assert(header(path) && w == 24 && h == 86 && faces == 6 && mips && fmt.id == 9);
    assert(base.ReadImage(path, &target, nullptr) == &pixels);
    assert(base.ReadImage(path, &target, new NiFile{true}) == &pixels);
    assert(opens == 6 && closes == 7 && headers == 1 && reads == 2);
    readOk = false;
    assert(!header(path) && !base.ReadImage(path, &target, new NiFile{true}));
    assert(opens == 7 && closes == 9 && headers == 2 && reads == 3);
    NiDevImageConverter dev;
    assert(dev.IsSupportedFormat({1}) && dev.attempts == 1);
    assert(dev.IsSupportedFormat({2}) && dev.attempts == 3);
    assert(!dev.IsSupportedFormat({3}) && dev.attempts == 5);
}
'''


if __name__ == '__main__':
    run()
