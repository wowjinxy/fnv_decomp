#!/usr/bin/env python3
"""Run the port's terrain texture and component string methods on Win32."""
from pathlib import Path
from tempfile import TemporaryDirectory
import subprocess

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_pass_pool import section
from x64_sources import prepare_selected_tree

SHADER = 'src/bsshader/bsshaderpplightingproperty.cpp'
SPEC = 'src/fallout_shared/tesland_iso_variant.cpp'
LAND = 'src/fallout_shared/tesland_od_variant.cpp'
SET = 'src/fallout_shared/bgstextureset.cpp'
TEXTURE = 'src/fallout_shared/testexture.cpp'
STRINGS = 'src/bscore/bsstring.cpp'


def fixture():
    return '\n'.join((
        section(SHADER, 'inline void NiTexture::IncRefCount()', 'inline void NiTexture::DecRefCount()', end=' }'),
        section(SHADER, 'struct TexFormat_b68660', 'struct TexData_b68660', end='\n};'),
        section(SHADER, 'void BSShaderPPLightingProperty::SetForLandscapeTextures('),
        section(SHADER, 'void BSShaderPPLightingProperty::SetLandscapeTextureSet('),
        section(SPEC, 'void BSShaderPPLightingProperty::SetLandscapeSpecularExponents('),
        section(LAND, 'static void SetLandTextures('),
        section('include/BSStringReads.inl', 'template <class T> inline const T* BSStringT<T>::String() const'),
        section(STRINGS, 'unsigned int __cdecl BSMAX(unsigned int auiFirst,'),
        section(STRINGS, 'namespace {\nenum', 'template BSStringT<char>& BSStringT<char>::operator=(', end=';'),
        section(TEXTURE, 'char* TESTexture::GetTextureResourceName()', end='}'),
        section(TEXTURE, 'void TESTexture::SetTexture('),
        section(SET, 'static TESTexture* TextureForShaderSlot('),
        section(SET, 'const char* BGSTextureSet::GetTexture('),
        section(SET, 'void BGSTextureSet::GetTexture('),
        section(SET, 'void BGSTextureSet::SetTexture('),
    ))


def run():
    compiler, env = find_msvc('x86')
    runtime = ROOT / 'tools/x64'
    with TemporaryDirectory(prefix='fnv-landscape-') as temp:
        out = Path(temp)
        env.update(TMP=temp, TEMP=temp)
        prepare_selected_tree(ROOT, out, [SHADER, SPEC, LAND, SET, TEXTURE, STRINGS], 'x86')
        (out / 'landscape_bodies.inl').write_text(fixture(), encoding='latin1')
        # Keep each getter in a separate translation unit to catch a TU-local fallback.
        readers = []
        for component, method in (('TESFullName', 'GetFullName'), ('TESSoundFile', 'GetSoundFile')):
            source = f'src/fallout_shared/{component.lower()}.cpp'
            reader = out / (component + '.cpp')
            reader.write_text(f'#include "{component}.h"\n#include "FormComponentString.h"\n' +
                              section(source, f'char* {component}::{method}()', end='}'), encoding='latin1')
            readers.append(str(reader))
        for opt in ('Od', 'O2'):
            exe = out / ('landscape_' + opt + '.exe')
            subprocess.run([
                compiler, '/nologo', '/MT', '/' + opt, '/EHsc', '/std:c++17', '/UNDEBUG',
                '/FI' + str(out / 'include/fnv_x64.h'), '/I' + temp, '/I' + str(out / 'include'),
                '/I' + str(runtime), str(runtime / 'landscape_smoke.cpp'), *readers,
                str(runtime / 'fnv_native_allocator.cpp'), str(runtime / 'fnv_native_global_new.cpp'),
                '/Fe:' + str(exe), '/link', '/INCREMENTAL:NO', '/MACHINE:X86',
            ], cwd=out, env=env, check=True)
            if not is_native_image(exe, 'x86'):
                raise RuntimeError('Expected a Win32 terrain test')
            subprocess.run([exe], cwd=out, env=env, check=True, timeout=30)


if __name__ == '__main__':
    run()
