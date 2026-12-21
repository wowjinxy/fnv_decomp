#!/usr/bin/env python3
"""Exercise Win32 cell water names, noise textures, image resolution and ownership."""

from pathlib import Path
from tempfile import TemporaryDirectory
import subprocess

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_pass_pool import section
from x64_sources import prepare_selected_tree

TES = 'src/fallout_shared/tes.cpp'
CELL = 'src/staging/blk_00440000_od.cpp'
WATER = 'src/fallout_shared/teswaterform.cpp'
TEXTURE = 'src/fallout_shared/testexture.cpp'
HANDLER = 'src/fallout_shared/tesdatahandler.cpp'
STRINGS = 'src/bsmenu/tile3d.cpp'
SHADER = 'src/bsshader/bsshaderpplightingproperty.cpp'
PREFS = 'src/bsshader/bsshadermanager_nogf_variant.cpp'
FINDER = 'src/bssystem/filefinder_filefinder_decls.h'


def fixture():
    # Extract from the same x86 source transforms used by the object build.
    return '\n'.join((
        section(PREFS, 'NiTexture::TextureFormatPreferences DAT_011a9598 =', end='\n};'),
        section(SHADER, 'inline void NiTexture::IncRefCount()', 'inline void NiTexture::DecRefCount()', end='}'),
        section('tools/x64/fnv_native_nisourcetexture.inl', 'void NiSourceTexture::IncRefCount()',
                'void NiSourceTexture::DecRefCount()', end='}'),
        section('tools/x64/fnv_settings.cpp', 'bool* Setting::Bool()', end='}'),
        section(HANDLER, 'BSSimpleList<TESWaterForm*>* TESDataHandler::GetTESWaterFormList()', end='}'),
        section('include/BSStringReads.inl', 'template <class T> inline const T* BSStringT<T>::String() const'),
        section(STRINGS, 'template <class T> inline unsigned int BSStringT<T>::Length() const'),
        section(TEXTURE, 'char* TESTexture::GetTextureResourceName()', end='}'),
        section(TEXTURE, 'unsigned int TESTexture::GetTextureNameLength()', end='}'),
        section(CELL, 'const char* TESObjectCELL::GetWaterNoiseTextureName()', end='}'),
        section(TES, 'TESWaterSystem* TES::GetWaterSystem()', end='}'),
        section(TES, 'void TESWaterSystem::SetWaterNoiseTexture(NiSourceTexture*', end='}'),
        section(WATER, 'unsigned int TESWaterForm::GetNoiseTextureNameLength()', end='}'),
        section(WATER, 'char const* TESWaterForm::GetNoiseTextureName() const', end='}'),
        section(WATER, 'void TESWaterForm::SetTexture(NiTexture*', end='}'),
        section(TES, 'template <>\nvoid TES::CreateTextureImage<NiPointer<NiSourceTexture>>('),
        section(TES, 'void TES::PreloadPlaceableWaterNoiseTextures()'),
    ))


def run():
    compiler, env = find_msvc('x86')
    runtime = ROOT / 'tools/x64'
    with TemporaryDirectory(prefix='fnv-water-preload-') as temp:
        out = Path(temp)
        env.update(TMP=temp, TEMP=temp)
        prepare_selected_tree(ROOT, out, [TES, CELL, WATER, TEXTURE, HANDLER, STRINGS, SHADER, PREFS, FINDER], 'x86')
        (out / 'water_preload_bodies.inl').write_text(fixture(), encoding='latin1')
        for opt in ('Od', 'O2'):
            exe = out / ('water_preload_' + opt + '.exe')
            print(f'Win32 water preload /{opt}', flush=True)
            subprocess.run([
                compiler, '/nologo', '/MT', '/' + opt, '/EHsc', '/std:c++17', '/UNDEBUG',
                '/FI' + str(out / 'include/fnv_x64.h'), '/I' + temp, '/I' + str(out / 'include'),
                '/I' + str(runtime), str(runtime / 'water_preload_smoke.cpp'),
                str(runtime / 'fnv_native_allocator.cpp'), str(runtime / 'fnv_native_global_new.cpp'),
                '/Fe:' + str(exe), '/link', '/INCREMENTAL:NO', '/MACHINE:X86',
            ], cwd=out, env=env, check=True)
            if not is_native_image(exe, 'x86'):
                raise RuntimeError('Expected a Win32 water preload test')
            subprocess.run([exe], cwd=out, env=env, check=True, timeout=30)


if __name__ == '__main__':
    run()
