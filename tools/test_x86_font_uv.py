"""Exercise the generated font coordinate writes and both font lookups."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_curve_owners import definition


def run():
    font = source('src/bsmenu/font.cpp')
    writes = [line for line in font.splitlines() if line.strip().startswith('SetFontUV(')]
    reads = [line for line in font.splitlines() if 'FontMgrInstance()->pFont[' in line]
    assert len(writes) == 16 and len(reads) == 2
    tile = source('src/bsmenu/tileimage.cpp')
    corners = [line for line in tile.splitlines() if 'extraBuffer_tjnslw[' in line and '.x =' in line]
    lookup = source('src/bsmenu/tiletext.cpp')
    selection, = [line for line in lookup.splitlines() if 'Font* fontA = data ?' in line]
    assert len(corners) == 4
    text = r'''
#include <cassert>
#include "NiPoint2.h"
struct FontCharacterInfo { float m_fGlyphExtent, m_fVerticalOffset; };
struct Data { FontCharacterInfo* pFontLetters; float fBaseLine; };
struct Font { Data* pFontData; };
struct Manager { Font* pFont[8]; } manager;
Manager* FontMgrInstance() { return &manager; }
struct Item { int m_iType, cChar; };
struct Bounds { float m_fMinimumU, m_fMaximumU, m_fMinimumV, m_fMaximumV; };
struct Image { Bounds m_kTextureCoordinates; } image{{0.25f,0.5f,0.125f,0.75f}};
Image& Icon(int i) { assert(i==7); return image; }
struct Texture {
    unsigned GetWidth() { return 256; }
    unsigned GetHeight() { return 64; }
};
void verify(const NiPoint2* p, float u, float v) { assert(p->x==u && p->y==v); }
'''
    text += definition(font, 'static void SetFontUV(')
    text += '\nFont* selectFont(Manager* data, int entry) {\n' + selection + '\n    return fontA;\n}\n'
    text += r'''
int main() {
    FontCharacterInfo letters[]={{2,1},{10,2}};
    Data data{letters, 7.5f};
    Font f{&data};
    for(int index=0;index<8;++index) {
        manager.pFont[index]=&f;
        assert(!selectFont(nullptr,index) && selectFont(&manager,index)==&f);
        Item item{index,1};
        Item* pItem=&item;
        int m_1c=0;
'''
    text += '\n'.join(reads)
    text += r'''
        assert(pLetter==letters+1 && m_1c==15);
        manager.pFont[index]=nullptr;
    }
    struct { float fU0,fV0,fU1,fV1,fU2,fV2,fU3,fV3; } glyph{1,2,3,4,5,6,7,8};
    auto* apLetter=&glyph;
    NiPoint2 arr[6];
    arr[0].x=31; arr[5].y=32;
    auto pUVsA=arr+1, texCoords2=arr+1, pkUVs5=arr+1;
    auto extraBuffer_tjnslw=arr+1;
    int aiIconIndex=7;
    Texture texture;
    auto pkTexture3=&texture;
    int iWidth=32, iHeight=16;
    float fScale=2;
'''
    expected = (
        ((1,2), (5,6), (3,4), (7,8)),
        ((.25,.125), (.25,.75), (.5,.125), (.5,.75)),
        ((0,0), (0,1), (1,0), (1,1)),
        ((0,0), (0,.5), (.25,0), (.25,.5)),
    )
    writes.extend(corners)
    for group, pairs in enumerate((*expected, expected[2])):
        text += '\n'.join(writes[group*4:group*4+4]) + '\n'
        for i, (x,y) in enumerate(pairs, 1):
            text += f'    verify(arr+{i}, {x}, {y});\n'
    text += '    assert(arr[0].x==31 && arr[5].y==32);\n}\n'
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-font-') as tmp:
        cpp = Path(tmp) / 'font_uv.cpp'
        cpp.write_text(text, encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(ROOT / 'include'), str(cpp), '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=tmp, env=env, check=True)
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: font slots, glyph, icon and scaled image UVs passed')


if __name__ == '__main__':
    run()
