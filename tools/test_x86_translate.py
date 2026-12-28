"""PC 00440460: copy exactly 12 bytes; no dependency on matrix or world state."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_scene_lock import AV


def run():
    check('translate', r'''
#include <cassert>
#include <cstddef>
#include <cstring>
#include "NiPoint3.h"
struct NiTransform {
    float rotation[9];
    NiPoint3 m_Translate;
    float scale;
};
class NiAVObject {
public:
    unsigned char prefix[0x34];
    NiTransform m_kLocal, world;
    void NiAVObject_SetTranslate(const NiPoint3&);
};
''' + method(source(AV), 'void NiAVObject::NiAVObject_SetTranslate(const NiPoint3& position)') + r'''
int main()
{
    NiAVObject obj;
    memset(&obj, 0x5A, sizeof(obj));
    unsigned char expected[sizeof(obj)];
    memcpy(expected, &obj, sizeof(obj));
    const unsigned patterns[][3] = {
        {0x3F800000, 0xC0200000, 0x41140000},
        {0x80000000, 0x7FC01234, 0x00000001}
    };
    for (const auto& words : patterns)
    {
        NiPoint3 p;
        memcpy(&p, words, 12);
        memcpy(expected + 0x58, words, 12);
        obj.NiAVObject_SetTranslate(p);
        assert(!memcmp(expected, &obj, sizeof(obj)));
        obj.NiAVObject_SetTranslate(obj.m_kLocal.m_Translate);
        assert(!memcmp(expected, &obj, sizeof(obj)));
    }
}
''', headers=('include/NiPoint3.h',))


if __name__ == '__main__':
    run()
