"""Round-trip the Win32 persistent texture factories through the native NIF registry."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import compile_allocator
from test_vector_checks import release_image
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x64_sources import prepare_selected_tree
from x86_persistent_textures import MAIN, STAGE, DX


def run():
    native = ROOT / 'tools/x64'
    image = (native / 'fnv_native_nisourcetexture.inl').read_text()
    check('source_texture_dispatch', DISPATCH + '\n'.join(
        method(image, 'void NiSourceTexture::Unk_' + slot + '()') for slot in ('23', '24')))
    factory = source(STAGE + 'blk_00a80000_o2.cpp')
    loader = source(MAIN + 'nipersistentsrctexturerendererdata.cpp')
    binary = (native / 'fnv_native_binary_stream.inl').read_text()
    pixel = (native / 'fnv_native_pixel_stream.inl').read_text()
    texture = (native / 'fnv_native_nitexture.inl').read_text()
    arrays = (native / 'fnv_native_tes_array.inl').read_text()
    renderer = (native / 'fnv_native_dx9_renderer.inl').read_text()
    assert renderer.index('!renderer->CreateErrorShader()') < renderer.index('FnvTextures::RegisterDX9Loader();')
    assert 'FnvTextures::RestoreDefaultLoader();' in method(renderer, 'NiDX9Renderer::~NiDX9Renderer()')
    assert 'FnvTextures::RegisterDX9Loader();' in source(DX + 'niconsolerenderer.cpp')
    assert '#include "fnv_win32_texture_loaders.inl"' in source(DX + 'niconsoletexturedata.cpp')
    stage = 'namespace fnv_00a982d0 {'
    code = '\n'.join([
        PREFIX,
        arrays[:arrays.index('template<class T, class Alloc>')],
        binary[binary.index('NiBinaryStream::NiBinaryStream()'):binary.index('void NiBinaryStream::Seek(int offset')],
        binary[binary.index('unsigned NiBinaryStream::BinaryRead('):],
        source(MAIN + 'niviewerstrings.cpp'),
        source(MAIN + 'nipixelformat.inl'),
        texture[texture.index('NiTexture::RendererData::~RendererData()'):],
        pixel[:pixel.index('unsigned NiPixelData::CalculateMipmapLevels(')],
        factory[factory.index(stage):factory.index('}  // namespace fnv_00a982d0') + 1],
        loader[loader.index('#include "fnv_win32_texture_loaders.h"'):loader.index('namespace fnv_00e75a70 {')],
        '#include "fnv_win32_texture_loaders.inl"',
        '#include "persistent_texture_smoke.inl"',
    ])
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='persistent-') as folder:
        work = Path(folder)
        tree = work / 'sources'
        prepare_selected_tree(ROOT, tree, [], 'x86')
        allocator = compile_allocator(cl, env, work, tree)
        (work / 'textures.cpp').write_text(code, encoding='latin1')
        streams = [native / ('fnv_native_nistream' + suffix + '.cpp') for suffix in ('', '_load', '_strings')]
        images = []
        try:
            for mode in ('Od', 'O2'):
                exe = work / (mode + '.exe')
                images.append(exe)
                subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/Zc:sizedDealloc-', '/' + mode,
                                '/Gy', '/I' + str(tree / 'include'), '/FI' + str(tree / 'include/fnv_x64.h'),
                                'textures.cpp', *streams, allocator, '/Fe:' + str(exe), '/link', '/OPT:REF'],
                               cwd=work, env=env, check=True)
                subprocess.run([exe], cwd=work, env=env, timeout=20, check=True)
                print('Win32', mode, 'persistent texture NIF round trip passed', flush=True)
        finally:
            for image in images:
                if image.exists():
                    release_image(image, timeout=60)


PREFIX = r'''
#define FNV64_NIPOINTER_INLINE_BODIES
#define FNV64_NITARRAY_INLINE_BODIES
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <intrin.h>
#include <algorithm>
#include "fnv_native_nirtti.inl"
#include "fnv_native_nirefobject.inl"
#include "fnv_native_string_table.inl"
#include "fnv_native_niobject.inl"
#include "fnv_native_nistream.h"
#include "fnv_native_nipixelformat.inl"
#include "fnv_native_palette.inl"
#include "NiPersistentSrcTextureRendererData.h"
#include "NiFile.h"
NiRenderer* NiRenderer::ms_pRenderer = nullptr;
// Fail immediately on an unexpected disk access or pre-10.3 NIF conversion.
NiFile* NiFile::GetFile(const char*, OpenMode, unsigned) { std::abort(); }
void ConvertLegacyPixelFormat(NiPixelFormat&, NiPixelFormat::Format, unsigned char, unsigned*) { std::abort(); }
'''


DISPATCH = r'''
#include <cassert>
#include <cstring>
static int opens, closes, reloads, finishes;
static bool consume, fail;
struct NiFile {
    enum OpenMode { READ_ONLY };
    virtual ~NiFile() { ++closes; }
    static NiFile* GetFile(const char* name, OpenMode mode, unsigned size) {
        assert(!std::strcmp(name, "source.dds") && mode == READ_ONLY && size == 0x8000);
        ++opens;
        return fail ? nullptr : new NiFile;
    }
};
struct NiSourceTexture;
struct Hooks {
    unsigned char DegradePriorityRange[4]{};
    virtual void ReloadFromSource(NiSourceTexture&);
    virtual void FinishSourceLoad(NiSourceTexture&);
};
struct NiSourceTexture {
    Hooks* m_pkRendererData = nullptr;
    NiFile* m_pFile = nullptr;
    struct Name { const char* m_kHandle; };
    virtual Name GetPath() const { return {"source.dds"}; }
    void Unk_23();
    void Unk_24();
};
void Hooks::ReloadFromSource(NiSourceTexture& source) {
    assert(source.m_pFile && source.m_pkRendererData == this);
    ++reloads;
    if (consume) {
        delete source.m_pFile;
        source.m_pFile = nullptr;
    }
}
void Hooks::FinishSourceLoad(NiSourceTexture& source) {
    assert(!source.m_pFile && source.m_pkRendererData == this);
    ++finishes;
}
int main() {
    NiSourceTexture s;
    s.Unk_23();
    s.Unk_24();
    Hooks hooks;
    s.m_pkRendererData = &hooks;
    for (unsigned state = 0; state < 256; ++state) {
        hooks.DegradePriorityRange[3] = static_cast<unsigned char>(state);
        consume = state == 3;
        s.Unk_23();
        s.Unk_24();
        assert(!s.m_pFile);
        assert(opens == (state >= 2) + (state >= 3));
        assert(closes == opens && reloads == opens && finishes == (state >= 4));
    }
    fail = true;
    hooks.DegradePriorityRange[3] = 2;
    s.Unk_23();
    assert(!s.m_pFile && opens == 3 && closes == 2 && reloads == 2 && finishes == 1);
}
'''


if __name__ == '__main__':
    run()
