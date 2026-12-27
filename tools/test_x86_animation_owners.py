"""Run the surviving Win32 animation helpers on isolated data."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import find_msvc
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_variant_helpers import SPLINE, WAVELET, KNOT_SPAN, BLOCK_INFO, PRELOAD, definition


def run():
    wave = source(WAVELET + '.cpp')
    code = r'''
#include <cassert>
#include <cstddef>
#include <xmmintrin.h>
using hkUint8 = unsigned char;
float DAT_01012068 = 1.f;
__m128 DAT_010c71b0;
// Data-only fixture: the helper does not invoke any virtual methods.
struct hkaWaveletCompressedAnimation {
    unsigned char pad[0x54];
    unsigned m_blockIndexIdx, m_blockIndexSize, m_quantizedDataIdx, m_quantizedDataSize;
    struct { hkUint8* m_data; } m_dataBuffer;
};
static_assert(offsetof(hkaWaveletCompressedAnimation, m_dataBuffer)==0x64);
'''
    code += definition(source(SPLINE + '.cpp'), KNOT_SPAN) + '\n'
    for item in ('struct DestWrapPre {', 'struct InfoE2FB {', 'class HostE2FB :'):
        code += definition(wave, item) + ';\n'
    code += definition(wave, PRELOAD) + '\n' + definition(wave, BLOCK_INFO)
    code += r'''
int main() {
    hkUint8 k[] = {0,0,0,9,9,15,50,50,50};
    for (int i=-256; i<512; ++i) {
        unsigned v = i & 255;
        assert(FindKeyInterval(5,2,i,k) == (v<9 ? 2 : v<15 ? 4 : 5));
    }
    alignas(16) unsigned offsets[48] = {0,0,0,19,48};
    HostE2FB h{};
    h.m_dataBuffer.m_data = reinterpret_cast<hkUint8*>(offsets);
    h.m_blockIndexIdx=8;
    h.m_blockIndexSize=3;
    h.m_quantizedDataSize=64;
    for (unsigned pad=0; pad<16; ++pad) {
        h.m_quantizedDataIdx=32+pad;
        for (unsigned i=0; i<3; ++i) {
            InfoE2FB info;
            h.hkaWaveletCompressedAnimation_getBlockDataAndSize(i,&info);
            unsigned start = reinterpret_cast<unsigned>(offsets)+32+pad+offsets[2+i];
            unsigned end = reinterpret_cast<unsigned>(offsets)+32+pad+(i==2 ? 64 : offsets[3+i]);
            assert(unsigned(info.m_iFirstValue)==(start & ~15u));
            assert(info.m_bFlag==start%16);
            assert(info.m_uiLogicalSize==int(((end+15)/16-start/16)*16));
        }
    }
    alignas(16) float out[28]{};
    out[0]=5; out[24]=9;
    DAT_010c71b0=_mm_setr_ps(0,0,0,1);
    sse_preload_quad(0,0,0,out);
    assert(out[0]==5);
    sse_preload_quad(0,0,2,out);
    for (int i=0; i<24; ++i) assert(out[i]==float(i%12>=7));
    assert(out[24]==9);
}
'''
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-animation-') as tmp:
        cpp = Path(tmp) / 'animation.cpp'
        cpp.write_text(code, encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            str(cpp), '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=tmp, env=env, check=True)
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: interval, wavelet blocks and preload passed')


if __name__ == '__main__':
    run()
