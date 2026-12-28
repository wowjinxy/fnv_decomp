"""Win32 all-contact collector: constructor, contact table, lifetime and callers."""
from x86_doors import edit, block

CAMERA = 'src/fallout_shared/havok/cameracaster.cpp'
HIT = 'src/staging/blk_00620000_od.cpp'
MOVEMENT = 'src/staging/blk_00c60000_od_o2_nood_variant_rtm_variant.cpp'
PROXY = 'src/havok/physics/utilities/charactercontrol/characterproxy/hkpcharacterproxy'
CONTACT = 'src/havok/physics/collide/query/collector/pointcollector/hkpallcdpointcollector.cpp'
HEADER = 'include/hkpAllCdPointCollector.h'
SORT = 'src/staging/blk_009a0000_o2_od_oy_noo2_variant.cpp'
COMPARE = 'src/staging/blk_009a0000_od.cpp'
ORDER = '#include "fnv_win32_contact_sort.h"\n'
QUICK = 'hkAlgorithm_quickSortRecursive_hkpRootCdPoint_hkAlgorithm_less_hkpRootCdPoint'


def all_contacts(text, path):
    if path == SORT:
        text = block(text, 'typedef __m128 ContactVector369;', '// @fnv 0x009b2ed0', ORDER)
        # 621C40 performs no stores; 6212C0 copies both vectors, roots,
        # shape keys and all eight elements of each path.
        text = edit(text, 'FUN_00621c40', 'RootContact289', 5)
        text = edit(text, 'pivot.InitializeFields_006212c0(base[(lo + hi) >> 1]);',
                    'pivot = base[(lo + hi) >> 1];')
        return edit(text, '''                temp.InitializeFields_006212c0(*high);
                high->InitializeFields_006212c0(*low);
                low->InitializeFields_006212c0(temp);''', '''                temp = *high;
                *high = *low;
                *low = temp;''')
    if path == COMPARE:
        text = edit(text, 'void __cdecl ' + QUICK + '(void*, int, int, ByteTag);', ORDER)
        text = edit(text, QUICK + '(p, start, i, tag);',
                    QUICK + '(static_cast<RootContact289*>(p), start, i, Predicate369{tag});')
        text = block(text, 'namespace fnv_009b3100 {', 'struct SFTX\n', '''// @fnv 0x009b3100
static float ContactDistance(const RootContact289& contact)
{
    return contact.normal.w;
}

''')
        return block(text, 'struct S_9b3080_Bool\n', 'struct WeapStub;', '''// @fnv 0x009b30b0
static bool ContactLess(const RootContact289& a, const RootContact289& b)
{
    return ContactDistance(a) < ContactDistance(b);
}

// @fnv 0x009b3080
int Predicate369::CompareBool(const RootContact289& a, const RootContact289& b) const
{
    return ContactLess(a, b) ? 1 : 0;
}

''')
    if path == HEADER:
        # The primary table is delete, add event, reset, add root contact.
        text = edit(text, '    void FUN_006211b0();', '    static void operator delete(void*);')
        return text
    if path == PROXY + '.cpp':
        return block(text, '__declspec(nothrow) __forceinline ContactArray289::ContactArray289()',
                     'struct Query289 {', '')
    if path == PROXY + '_gs_nogs_variant.cpp':
        return block(text, '__declspec(nothrow) inline ContactArray289::ContactArray289()',
                     'struct Bool197\n', '')
    if path == HIT:
        text = block(text, 'struct FUN_00620ff0\n', 'struct FUN_006268b0\n',
                     '#include "hkpAllCdPointCollector.h"\n')
        text = edit(text, '    FUN_00620ff0 m_pHeadNode;\n    FUN_00633c90 m_iSecondInteger;',
                    '    hkpAllCdPointCollector m_pHeadNode;\n    void* m_iSecondInteger;')
        # 633C90(0) just stores the null pointer and skips the increment.
        return edit(text, '// Constructs the object by initialising its two members',
                    'static_assert(offsetof(FUN_006268b0, m_iSecondInteger) == 0x3a0);\n'
                    '// Constructs the object by initialising its two members')
    if path == MOVEMENT:
        text = edit(text, 'extern void* DAT_0104da28;', '')
        text = block(text, 'void DestroyCdPointCollector();',
                     '// The shared collector still returns', '')
        return edit(text, '''        CdPointCollectorStorage collectorStorage;
        hkpAllCdPointCollector& collector = collectorStorage.Get();''',
                    '        hkpAllCdPointCollector collector;')
    if path == CAMERA:
        text = block(text, 'namespace fnv_00621170 {', '}  // namespace fnv_00621170',
                     '''#include "hkMemoryRouter.h"
// @fnv 0x00621170
void hkpAllCdPointCollector::operator delete(void* p)
{
    if (p)
        hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkpAllCdPointCollector));
}
''')
        text = edit(text, '}  // namespace fnv_00621170', '')
        text = block(text, 'void __fastcall hkArrayBase_hkpRootCdBodyPair_clear(void*);',
                     'struct Cnt621210\n', '''// @fnv 0x00621120
void hkpAllCdPointCollector::reset()
{
    m_hits.count = 0;
    hkpCdPointCollector::reset();
}

''')
        text = block(text, 'void __cdecl Cameracaster_UpdateState_00621170(void*);',
                     '// @fnv 0x00621140', '')
        text = edit(text, '''    FUN_006211b0();
    if (aiFlags & 1)
        Cameracaster_UpdateState_00621170(this);''',
                    '''    this->hkpAllCdPointCollector::~hkpAllCdPointCollector();
    if (aiFlags & 1)
        hkpAllCdPointCollector::operator delete(this);''')
        start = text.index('struct Base_620ff0\n')
        if not text.rstrip().endswith('FUN_006211b0_cls::~FUN_006211b0_cls()\n{}'):
            raise ValueError('Review camera collector tail')
        return text[:start] + '''
static_assert(sizeof(RootContact289) == 0x70);
static_assert(offsetof(ContactArray289, local) == 0x10);
static_assert(offsetof(hkpAllCdPointCollector, m_hits) == 0x10);
static_assert(sizeof(hkpAllCdPointCollector) == 0x3a0);
static_assert(alignof(hkpAllCdPointCollector) == 16);

ContactArray289::ContactArray289() : data(local), count(0), capacity(0x80000008u) {}
ContactArray289::~ContactArray289()
{
    hkMemoryAllocator& heap = hkMemoryRouter::getInstance().heap();
    count = 0;
    if (!(capacity & 0x80000000u))
        heap.bufFree(data, (capacity & 0x3fffffffu) * sizeof(RootContact289));
    data = nullptr;
    capacity = 0x80000000u;
}

// @fnv 0x00620ff0
hkpAllCdPointCollector::hkpAllCdPointCollector()
{
    reset();
}

// @fnv 0x006211b0
hkpAllCdPointCollector::~hkpAllCdPointCollector() throw() {}
'''
    if path == CONTACT:
        text = block(text, 'struct FUN_00caba90_array\n', 'struct ByteTag\n', '''#include "hkpAllCdPointCollector.h"
#include "hkArray.h"
#include "hkMemoryRouter.h"

static RootContact289& NextContact(ContactArray289& hits)
{
    hkMemoryAllocator& heap = hkMemoryRouter::getInstance().heap();
    if (unsigned(hits.count) == (hits.capacity & 0x3fffffffu))
        hkArrayUtil::_reserveMore(heap, &hits, sizeof(RootContact289));
    return hits.data[hits.count++];
}

// @fnv 0x00caba90
void hkpAllCdPointCollector::AddCdPoint(const void* event)
{
    NextContact(m_hits) = *static_cast<const RootContact289*>(event);
}

''')
        text = block(text, 'struct ByteTag\n', 'struct S_00cab970_Cd\n', ORDER + '''// @fnv 0x00cabad0
void hkpAllCdPointCollector::sortHits()
{
    Predicate369 kTag{};
    if (m_hits.count > 1)
        hkAlgorithm_quickSortRecursive_hkpRootCdPoint_hkAlgorithm_less_hkpRootCdPoint(
            m_hits.data, 0, m_hits.count - 1, kTag);
}

''')
        text = block(text, 'struct S_00cab970_Src\n', '__forceinline void S_00cab970_Path(',
                     '''struct S_00cab970_Src
{
    Vec289 a, b;
    S_00cab970_Cd* bodyA;
    S_00cab970_Cd* bodyB;
};
static_assert(offsetof(S_00cab970_Src, bodyA) == 0x20);
static_assert(offsetof(S_00cab970_Src, bodyB) == 0x24);
static_assert(offsetof(S_00cab970_Cd, parent) == 0x0c);
static_assert(offsetof(RootContact289, rootA) == 0x20 && offsetof(RootContact289, rootB) == 0x48);
''')
        text = edit(text, 'S_00cab970_Cd*& rootOut,', 'void*& rootOut,')
        if not text.rstrip().endswith('entry.keyB, entry.keysB);\n}'):
            raise ValueError('Review changed contact tail')
        return text[:text.index('struct S_00cab970_Cls\n')] + '''// @fnv 0x00cab970
void hkpAllCdPointCollector::AddCdPoint(const ContactPointPair& pair)
{
    const auto& event = reinterpret_cast<const S_00cab970_Src&>(pair);
    RootContact289& entry = NextContact(m_hits);
    entry.position = event.a;
    entry.normal = event.b;
    S_00cab970_Path(event.bodyA, entry.rootA, entry.shapeKeyA, entry.pathA);
    S_00cab970_Path(event.bodyB, entry.rootB, entry.shapeKeyB, entry.pathB);
}
'''
    return text
