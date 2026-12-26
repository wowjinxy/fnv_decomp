"""Win32 Havok object copier, its relocation frame and pointer tables."""
DEEP = 'src/havok/common/serialize/copier/hkdeepcopier_ehsc_noehsc_variant.cpp'
COPIER = 'src/havok/common/serialize/copier/hkobjectcopier.cpp'
ARCHIVE = 'src/havok/common/base/system/io/oarchive/hkoarchive.cpp'


def port_hk_deep(source, path):
    def change(old, new):
        nonlocal source
        if source.count(old) != 1:
            raise ValueError(f'{path}: expected one {old!r}')
        source = source.replace(old, new)

    def span(first, last, replacement=''):
        begin = source.index(first)
        change(source[begin:source.index(last, begin)], replacement)

    if path == 'include/hkOArchive.h':
        change('    virtual ~hkOArchive() throw();', '''    virtual ~hkOArchive() throw();
    static void operator delete(void*) noexcept;
    hkBool isOk() const;''')
    elif path == ARCHIVE:
        span('struct FUN_00d607e0_object\n', '// @fnv 0x00d60a00', '#include "fnv_win32_hk_oarchive.inl"\n\n')
    elif path == COPIER:
        span('struct FUN_00e03120 {', '// pdb: structure Writer,', '#include "fnv_win32_hk_copier.inl"\n\n')
        span('int __cdecl FUN_00e03360_ext1(', '// @fnv 0x00e03e20')
        change('objectCopierPadUp(value, 2);', 'objectCopierPadUp(reinterpret_cast<hkStreamWriter*>(value), 2);')
        span('struct Scratch16 {', '// Calls FUN_00e036b0')
        change('    Scratch16 scratch;\n', '')
        change('    scratch.hkOArchive_ctor(dataOut, static_cast<unsigned int>(m_flag14));',
               '    Scratch16 scratch{{original, hkBool(m_flag14 != 0)}};')
        span('    unsigned char* status = scratch.ForwardValueToObject', '\n}', '    return !scratch.archive.isOk();')
        change('VObj* original = reinterpret_cast<VObj*>(dataOut);',
               'hkStreamWriter* original = reinterpret_cast<hkStreamWriter*>(dataOut);')
        span('struct MemRouter\n', 'struct DiagnosticWriter {')
    elif path == DEEP:
        span('inline void* operator new(', 'template <class T> __forceinline void hkConstructWithCopy', '''#include "fnv_win32_hk_copier.h"
#include "fnv_win32_hk_byte_array.inl"
#include "fnv_win32_hk_relocation.h"
#include "fnv_win32_hk_pack.h"
#include "fnv_win32_hk_sections.h"
#include "hkClass.h"
#include "hkOstream.h"
#include <new>

''')
        span('#include "../../../../../include/hkArray.h"', 'template <class T> __forceinline void hkArrayBase<T>::_pushBack')
        change('ResizeAudioStream(&alloc, this, sizeof(T));', 'hkArrayUtil::_reserveMore(alloc, this, sizeof(T));')
        change('ResizeAudioStream(&alloc, &a, sizeof(T));', 'hkArrayUtil::_reserveMore(alloc, &a, sizeof(T));')
        span('struct hkBoolRet\n', 'struct VtableClassReg\n')
        # Both registries are borrowed interfaces. Only slot +10 is known;
        # no implementation or instance belongs to this translation unit.
        first = source.index('struct VtableClassReg\n')
        slots = source[first:source.index('struct PtrMapBase\n', first)]
        if slots.count('virtual ') != 10:
            raise ValueError('Unexpected registry slots')
        change(slots, slots.replace(');', ') = 0;'))
        span('struct PtrMapBase\n', 'struct LocalFixup\n', '''// CB1930 reads a snapshot of the table header and never mutates it.
static int copyOffset(const FUN_00cb18f0_t& map, const void* key, int missing) {
    FUN_00cb1930_t view{reinterpret_cast<int*>(map.m_uiStandInValue),
                       map.m_iValueAfterStandIn, map.m_iPairCount};
    return view.LookupHashEntry(reinterpret_cast<int>(key), missing);
}

struct CopiedOffsets : FUN_00cb18f0_t {
    CopiedOffsets() : FUN_00cb18f0_t{0, 0, -1} {
        rehash(hkMemoryRouter::getInstance().heap(), 8);
    }
    ~CopiedOffsets() { release(hkMemoryRouter::getInstance().heap()); }
};

''')
        change('    ~RelocInfo();', '    ~RelocInfo() { fnvHkReleaseRelocations(this); }')
        # E028E0 already releases all four lanes. Do not run owning array
        # destructors again afterwards.
        for kind in ('LocalFixup', 'TypedPointerRecord', 'FinishFixup', 'ImportFixup'):
            change(f'hkArray<{kind}>', f'hkArrayBase<{kind}>')
        span('struct OArchive\n', 'struct PendingCopy\n', '''static_assert(sizeof(RelocInfo) == 52 && offsetof(RelocInfo, m_kNodePool) == 48);
static_assert(sizeof(TypedPointerRecord) == 16 && offsetof(RelocInfo, m_pGlobal) == 12);

''')
        source = source.replace('const ClassInfo', 'const hkClass')
        change('PtrMap* previousCopies', 'FUN_00cb18f0_t* previousCopies')
        change('OArchive dataOut(buffer);', 'hkOstream dataOut(buffer);')
        change('PtrMap doneObjects;', 'CopiedOffsets doneObjects;')
        change('ObjCopier copier(g_hostLayoutRules_e4afe0, g_hostLayoutRules_e4afe0, flags);',
               'FUN_00e04920_cls copier(fnvHkHostLayout, fnvHkHostLayout, flags);')
        change('doneObjects.insert(obj, buffer.getSize());',
               'doneObjects.insert(hkMemoryRouter::getInstance().heap(), reinterpret_cast<int>(obj), buffer.getSize());')
        change('pClassInfo->FUN_00d46d40()', 'pClassInfo->getName()')
        change('copier.hkObjectCopier_copyObject(obj, *pClassInfo, dataOut.GetStreamWriter(), *pClassInfo, reloc);',
               '''copier.hkObjectCopier_copyObject(reinterpret_cast<unsigned>(obj), reinterpret_cast<unsigned>(pClassInfo),
            reinterpret_cast<unsigned>(dataOut.m_writer), reinterpret_cast<unsigned>(pClassInfo),
            reinterpret_cast<unsigned>(&reloc));''')
        change('previousCopies->FindValueForKey(ptr, 0)', 'copyOffset(*previousCopies, ptr, 0)')
        change('!doneObjects.contains(ptr)', 'doneObjects.FindSlot(reinterpret_cast<int>(ptr)) > doneObjects.m_iPairCount')
        change('AllocateWithHeader(GetRouter()->heap(), buffer.getSize())',
               'hkMemoryRouter::easyAlloc(hkMemoryRouter::getInstance().heap(), buffer.getSize())')
        change('doneObjects.FindValueForKey(ptr, -1)', 'copyOffset(doneObjects, ptr, -1)')
        change('previousCopies->insert(records[i].m_object, (int)(versioned + records[i].m_offset));',
               '''previousCopies->insert(hkMemoryRouter::getInstance().heap(), reinterpret_cast<int>(records[i].m_object),
                                       reinterpret_cast<int>(versioned + records[i].m_offset));''')
    return source
