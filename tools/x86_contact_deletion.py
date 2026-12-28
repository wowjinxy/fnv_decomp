"""Win32: the contact viewer owns its scalar deleting destructor and adjustors."""
from hashlib import sha256

from x86_island_viewer import CONTACT


PROCESS = 'src/staging/blk_00d60000_o2.cpp'
POST = 'src/staging/blk_00de0000_o2.cpp'

# DE2A40 in the viewer owner calls the real destructor. Its primary table
# gets D68910; MSVC emits the three other entries for the secondary tables.
STAGING = {
    PROCESS: (
        ('namespace fnv_00d68910 {',
         'extern hkClass hkpConstraintInstanceSmallArraySerializeOverrideTypeClass;',
         '6956856925f3c68d54f0849f0c87f85ee73f7d54e52e49e08436d10244616268'),
        ('// sub ecx,8; jmp target  ==  MSVC adjustor thunk: Derived overrides',
         'struct Node_d6c580',
         'a7f2d15f8a243f0187b2d370e5c9fd6960291985fcde42b6b6f330820591b8b0'),
    ),
    POST: (
        ('// sub ecx,0x28; jmp target  ==  MSVC adjustor thunk: Derived overrides',
         'namespace fnv_00dfed30 {',
         '1fe481c7363b3deafffd09a1284bf35fa310ceb99aae049886f0e521882990cc'),
    ),
}


def contact_deletion(text, path):
    if path == CONTACT:
        if 'this->hkpContactPointViewer::~hkpContactPointViewer();' not in text:
            raise ValueError('Check DE2A40 contact viewer destructor ownership')
        return text + '''
// D68830 (-8), D68900 (-20h), DE3040 (-28h) all forward to D68910.
static_assert(sizeof(hkpContactPointViewer) == 0x34);
static_assert(offsetof(hkpContactPointViewer, contacts) == 0x24);
static_assert(offsetof(hkpContactPointViewer, m_limit) == 0x2c);
static_assert(offsetof(hkpContactPointViewer, m_color) == 0x30);
'''
    for begin, end, digest in STAGING.get(path, ()):
        first = text.index(begin)
        last = text.index(end, first)
        if sha256(text[first:last].encode()).hexdigest() != digest:
            raise ValueError('Recheck contact viewer staging definitions: ' + path)
        text = text[:first] + text[last:]
    return text
