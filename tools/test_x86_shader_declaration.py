"""Win32 PC shader declaration slots, D3D vertex elements and staged uploads."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import compile_allocator
from test_vector_checks import release_image
from test_x86_actor_stop import method, source
from test_x86_shader_packing import packing_sources
from x64_sources import prepare_selected_tree
from x86_shader_packing import CONSOLE

DECL = CONSOLE + 'niconsoleshaderdeclaration.cpp'
DATA = CONSOLE + 'nigeometrybufferdata.cpp'


def declaration_fixture():
    native = ROOT / 'tools/x64'
    arrays = (native / 'fnv_native_tes_array.inl').read_text()
    body = '\n'.join([
        PREFIX,
        arrays[:arrays.index('template<class T, class Alloc>')],
        source('src/gamebryo2.2/corelibs/nimain/niviewerstrings.cpp'),
        method(source(DATA), 'void __fastcall SetVertexDeclaration('),
        '#include "fnv_native_dx9_vertex_buffers.inl"',
        '#include "fnv_win32_shader_packing.inl"',
        'extern unsigned DAT_0126f508[17];',
        packing_sources(),
    ])
    return body


def run(tree=None):
    body = '\n'.join([
        declaration_fixture(),
        method(source(DATA), 'void __fastcall SetGeometryGroupIndex('),
        method(source(CONSOLE + 'niconsolevbmanager.cpp'), 'void __stdcall CopyStridedElements('),
        'namespace BSStageState { unsigned maxBlendStages = 2; }',
        '#include "fnv_win32_vertex_upload.inl"',
        '#include "fnv_native_pointer_pool.inl"',
        '#include "fnv_native_dx9_index_buffers.inl"',
        '#include "fnv_win32_precache.inl"',
        '#include "fnv_win32_precache_upload.inl"',
        '#define FNV_TEST_FIXED_VERTEX',
        '#include "declaration_smoke.inl"',
    ])
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='declaration-') as folder:
        work = Path(folder)
        if tree is None:
            tree = work / 'sources'
            prepare_selected_tree(ROOT, tree, [DECL, DATA], 'x86')
        allocator = compile_allocator(cl, env, work, tree)
        (work / 'test.cpp').write_text(body, encoding='latin1')
        images = []
        try:
            for mode in ('Od', 'O2'):
                exe = work / (mode + '.exe')
                images.append(exe)
                subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/Gy', '/bigobj', '/std:c++17',
                                '/Zc:sizedDealloc-', '/' + mode, '/I' + str(tree / 'include'),
                                '/I' + str(tree), '/FI' + str(tree / 'include/fnv_x64.h'),
                                'test.cpp', tree / DECL, allocator, '/Fe:' + str(exe), '/link', '/OPT:REF'],
                               cwd=work, env=env, check=True)
                subprocess.run([exe], cwd=work, env=env, timeout=20, check=True)
                print('Win32', mode, 'shader declaration and buffer upload passed', flush=True)
        finally:
            for image in images:
                if image.exists():
                    release_image(image, timeout=60)


PREFIX = r'''
#define FNV64_NIPOINTER_INLINE_BODIES
#define FNV64_NITARRAY_INLINE_BODIES
#include <cassert>
#include <cstdlib>
#include <cstdio>
#include <intrin.h>
#include <algorithm>
#include <d3d9.h>
#include "fnv_asm_helpers.h"
#include "fnv_native_nirtti.inl"
#include "fnv_native_nirefobject.inl"
#include "fnv_native_niobject.inl"
#include "src/gamebryo2.2/corelibs/niconsolerenderer/nigeometrybufferdata.h"
#include "src/gamebryo2.2/corelibs/niconsolerenderer/nishaderregisterstream.h"
#include "NiDX9Renderer.h"
#include "fnv_win32_geometry_groups.h"
#include "BSFaceGenModel.h"
NiObjectGroup* NiStream::GetObjectGroup(unsigned) { std::abort(); }
NiPoint2* NiGeometryData::NiGeometryData_GetTextureSet(unsigned short) { std::abort(); }
bool BSFaceGenModel::NiAdditionalGeometryData_GetDataStream(int, void*, void*, void*, void*, void*, void*)
{ std::abort(); }
'''


if __name__ == '__main__':
    run()
