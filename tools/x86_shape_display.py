"""Win32 hkpShapeDisplayViewer: world, property and geometry ownership."""
from x86_doors import block, edit

SHAPE = 'src/havok/physics/utilities/visualdebugger/viewer/collide/hkpshapedisplayviewer.cpp'

MAPS = '''
    FUN_00cb18f0_t geometry;
    FUN_00cb18f0_t users;
'''
RELEASE = '''        auto& map = self->users;
        FUN_00cb1930_t view{reinterpret_cast<int*>(map.m_uiStandInValue),
                            map.m_iValueAfterStandIn, map.m_iPairCount};
        unsigned count = static_cast<unsigned>(view.LookupHashEntry(iResult, 0)) - 1;
        if (count == 0) {
            self->geometry.hkMapBase_unsigned_long_unsigned_long_hkMapOperations_unsigned_long_remove(iResult);
            map.hkMapBase_unsigned_long_unsigned_long_hkMapOperations_unsigned_long_remove(iResult);
        } else {
            map.insert(hkMemoryRouter::getInstance().heap(), iResult, static_cast<int>(count));
        }
'''
CHECKS = '''
static_assert(sizeof(DisplayPrimary) == 0x28);
static_assert(offsetof(DisplayPrimary, m_display) == 0x18);
static_assert(offsetof(AudioNodeSub, geometry) == 0x14 && offsetof(AudioNodeSub, users) == 0x20);
static_assert(offsetof(AudioNodeSub, m_bPlayed) == 0x39);
static_assert(offsetof(AudioNodeSub, m_pItemLists) == 8);
static_assert(offsetof(AudioParam, m_i08) == 8 && offsetof(AudioParam, m_i10) == 0x10);
'''


def display(text, path):
    if path != SHAPE:
        return text
    text = '#include "fnv_win32_hk_sections.h"\n' + text
    text = edit(text, 'extern int g_D661D0Value;', '')
    text = edit(text, '    return g_D661D0Value;', '    return DAT_01268fe0;')
    text = edit(text, '    int FindItemIndex(int);\n', '')
    text = edit(text, 'int result = pOwner->FindItemIndex(arg);',
                'int result = reinterpret_cast<FUN_00d655e0_class*>(pOwner)->FindItemIndex(arg);')
    text = edit(text, '            return entity->getProperty(0x1134).m_ptr;', '''
            return reinterpret_cast<void*>(reinterpret_cast<S_00c6d840*>(entity)->FindEntry(0x1134, 0).m_kPointA);''')
    text = edit(text, '// @fnv 0x00d66180', '''static_assert(offsetof(D66180Entity, m_kProperties) == 0x78 && sizeof(D66180Property) == 16);
static_assert(offsetof(S_00c6d840, m_entries) == 0x78 && sizeof(S_00c6d840_Entry) == 16);
static_assert(offsetof(S_00c6d840_Entry, m_uiFilterValue) == 8);
static_assert(offsetof(FUN_00d655e0_class, items30) == 0x30);
// @fnv 0x00d66180''')
    text = edit(text, 'virtual void FUN_v5(void* a, void* b, int c);',
                'virtual void FUN_v5(void* a, int tag, int c);')
    text = block(text, 'struct Singleton\n', 'struct Shell\n', '')
    text = edit(text, 'g_01268fe0, *(int*)nItem', 'DAT_01268fe0, *(int*)nItem')
    text = block(text, '    Singleton* holder = hkMemoryRouter_getInstance();',
                 '    int iCapacity = arr->', '    auto& allocator = hkMemoryRouter::getInstance().heap();\n')
    text = edit(text, 'hkArrayUtil__reserve(pContext, arr,', 'hkArrayUtil::_reserve(allocator, arr,')
    text = block(text, '// The channel that owns a playback buffer.', 'struct AudioItemList\n', '')
    text = block(text, '    AudioChannel m_channel;\n', '    int unk2c;\n', MAPS)
    text = block(text, 'struct FUN_00d655e0_Q :', '// @fnv 0x00d65640', CHECKS)
    text = edit(text, 'FUN_00d655e0_Q*', 'FUN_00d655e0_class*', 2)
    text = block(text, '        int iCount = self->m_buffer.LookupHashEntry', '    }\n\n    int i = pItems->find', RELEASE)
    return text
