"""Per-unit adapters for old compiler/library internals in the x64 overlay."""

from pathlib import PurePosixPath
import re


MMX_INTRINSICS = {
    '_mm_setzero_si64': 'mmx_zero',
    '_mm_set_pi32': 'mmx_set32',
    '_mm_add_pi16': 'mmx_add16',
    '_mm_sub_pi16': 'mmx_sub16',
    '_mm_cmpeq_pi16': 'mmx_eq16',
    '_mm_cmpgt_pi16': 'mmx_gt16',
    '_mm_and_si64': 'mmx_and',
    '_mm_unpacklo_pi16': 'mmx_unpack16',
    '_mm_unpacklo_pi32': 'mmx_unpack32',
    '_mm_srli_pi16': 'mmx_shift_right16',
    '_mm_slli_pi16': 'mmx_shift_left16',
    '_mm_srli_si64': 'mmx_shift_right64',
}
MMX_NAMES = re.compile(r'\b(?:' + '|'.join(MMX_INTRINSICS) + r')\b')


def replace_region(source, before, after, replacement):
    start = source.index(before)
    end = source.index(after, start) if after else len(source)
    return source[:start] + replacement + source[end:]


def port_insert_vector(source):
    # The old class copied VC9's vector implementation. Keep its game heap
    # ownership using a standard allocator and use the public insert API.
    return replace_region(source, 'namespace std {', 'void emit_insert(', '''template <class T> struct EngineAllocator
{
    using value_type = T;
    EngineAllocator() noexcept = default;
    template <class U> EngineAllocator(const EngineAllocator<U>&) noexcept {}
    T* allocate(size_t count)
    {
        if (count > max_size())
            throw std::bad_array_new_length();
        if (void* memory = DAT_011f6238.Allocate(static_cast<unsigned int>(count * sizeof(T))))
            return static_cast<T*>(memory);
        throw std::bad_alloc();
    }
    void deallocate(T* memory, size_t) noexcept { DAT_011f6238.Deallocate(memory); }
    size_t max_size() const noexcept { return 0xffffffffu / sizeof(T); }
};
template <class T, class U>
bool operator==(const EngineAllocator<T>&, const EngineAllocator<U>&) noexcept { return true; }
template <class T, class U>
bool operator!=(const EngineAllocator<T>&, const EngineAllocator<U>&) noexcept { return false; }

template <class T> class InsertVector : public std::vector<T, EngineAllocator<T>>
{
    using Base = std::vector<T, EngineAllocator<T>>;
public:
    inline void UpdateState_00abfa90(typename Base::const_iterator, typename Base::size_type, const T&);
};
using V = std::vector<El, EngineAllocator<El>>;

// @fnv 0x00abfa90
template <> void InsertVector<El>::UpdateState_00abfa90(V::const_iterator where, V::size_type count, const El& value)
{
    insert(where, count, value);
}

''')


def port_random_iterators(source):
    # Keep the old range validation and use the standard lifetime operation.
    source = re.sub(r'_SCL_SECURE_VALIDATE(?:_RANGE)?\(([^;]+)\);', r'if (!(\1)) std::abort();', source)
    source = replace_region(source, 'CopyElement* __cdecl RobertdaviesRandom_ProcessEntries_00b43230(',
                            '// @fnv 0x00b431e0', '')
    return '#include <cstdlib>\n#include <memory>\n' + re.sub(
        r'return RobertdaviesRandom_ProcessEntries_00b43230\(std::_Checked_base\(_First\)[^;]+;',
        'return std::uninitialized_copy(_First, _Last, _Dest);', source,
    )


def port_modern_dependencies(source, relative):
    if relative == 'src/staging/blk_00ee0000_o2.cpp':
        # PC 00ee6d8c/00ee6daa tail-jump to WSOCK32 ordinals 57/15, which
        # the native SDK supplies as these same Winsock C-linkage functions.
        entries = (
            ('gethostname', '__declspec(dllimport) int __stdcall gethostname(char* name, int namelen);',
             '    return gethostname(name, namelen);'),
            ('ntohs', '__declspec(dllimport) unsigned short __stdcall ntohs(unsigned short netshort);',
             '    return ntohs(netshort);'),
        )
        code = re.sub(r'/\*.*?\*/|//[^\n]*', '', source, flags=re.S)
        for api, declaration, call in entries:
            line = '\n' + declaration + '\n'
            if (source.count(line) != 1 or source.count('\n' + call + '\n') != 1
                    or len(re.findall(r'\b' + api + r'\b', code)) != 2):
                raise ValueError(f'Expected one original {api} declaration and forwarder in blk_00ee0000_o2.cpp')
            source = source.replace(line, '\nextern "C" ' + declaration + '\n')
        return source
    name = PurePosixPath(relative).name
    if relative == 'include/TESObjectWEAP.h':
        return source.replace('    enum SOUND_LEVEL;', '#ifndef SOUND_LEVEL\n    enum SOUND_LEVEL;\n#endif')
    if name == 'projectile.cpp':
        return source.replace('#define SOUND_LEVEL ProjectileWeaponSoundLevel', '#define SOUND_LEVEL _SoundLevel::Level')
    if name == 'archive.cpp':
        source = re.sub(r'(?<![:\w])((?:Enter|Leave)CriticalSection)\(&apArchive->m_kLock\.m_kCriticalSection\)',
                        r'fnv_00af7060::\1(&apArchive->m_kLock.m_kCriticalSection)', source)
        return re.sub(r'inline void\* operator new\(size_t, void\* memory\)\s*\{\s*return memory;\s*\}', '', source)
    if name == 'tile_ob1_variant_helpers_variant.cpp':
        return '#include <new>\n' + source.replace('operator new(sizeof(float),start+i);',
                                                  '::new (static_cast<void*>(start + i)) float;')
    if name == 'bgssaveloadinitialdata.cpp':
        return re.sub(r'(SaveData\(&\w+, )(sizeof\(\w+\))(, 0\))', r'\1static_cast<unsigned int>(\2)\3', source)
    if name == 'bipedanim.cpp':
        return re.sub(r'(?m)^\s*reinterpret_cast<TESFullName\*>\(&DAT_011c5d10\[aeBipedObject\]\)\s*'
                      r'->\*reinterpret_cast<void \(TESFullName::\*\)\(const char\*\)>'
                      r'\(&TESFullNameSetFullNameAccess::SetFullName\);', '', source)
    if name == 'navmesh_loadsave.cpp':
        return source.replace('fnv_00692950::operator new(', '::operator new(')
    if relative.endswith('/sky/sky.cpp'):
        return '#include <cmath>\n' + re.sub(r'struct std\s*\{\s*static float __cdecl abs\(float afValue\);\s*\};', '', source)
    if name == 'bstreemanager.cpp':
        return '#include <cmath>\n' + re.sub(r'namespace std\s*\{\s*double abs\(float\);\s*\}', '', source)
    if name == 'tesobject_ob1_nogf_variant.cpp':
        return port_insert_vector(source)
    if name == 'tesscriptfunctions.cpp':
        source = source.replace(
            'FUN_00ec43fb(reference, 0, &DAT_011841cc, &DAT_011846d4, 0)',
            'FUN_00ec43fb(reference, 0u, static_cast<const void*>(&DAT_011841cc),'
            ' static_cast<const void*>(&DAT_011846d4), 0u)',
        )
        return source.replace(
            '(NoRumorsActorAccess*)FUN_00ec43fb(thisObj, 0, &DAT_011841cc, &DAT_011846d4, 0)',
            '(NoRumorsActorAccess*)FUN_00ec43fb(static_cast<void*>(thisObj), 0,'
            ' static_cast<const void*>(&DAT_011841cc), static_cast<const void*>(&DAT_011846d4), 0)',
        )
    if name == 'nicontrollermanager.cpp':
        return source.replace('FUN_00aa1460(pThis, 0x7c)', 'FUN_00aa1460(pThis, size_t{0x7c})')
    if name == 'nid3dpass.cpp':
        marker = source.index('NiMemObject_ReleaseStorage_00aa1490(void* value, unsigned int size);')
        return source[:marker] + source[marker:].replace('NiMemObject_ReleaseStorage_00aa1490(base, 0x68)',
                                                        'NiMemObject_ReleaseStorage_00aa1490(base, 0x68u)')
    if name == 'nimemobject_o2_variant_iso_variant.cpp':
        return '#include <new>\n' + replace_region(source, '    // The exe keeps the size', '\n}',
            '''    if (stSizeInBytes > 0xffffffffu)
        throw std::bad_alloc();
    unsigned int stSize = stSizeInBytes ? static_cast<unsigned int>(stSizeInBytes) : 1;
    unsigned int alignment = alignof(void*);
    auto* allocator = NiMemDetail::NiMemManager::Get().m_pkAllocator;
    return allocator->vfn_04(stSize, alignment, NiMemDetail::NI_OPER_NEW_ARRAY, false, nullptr, -1, nullptr);''')
    if name in {'hkbasesystem.cpp', 'blk_00e40000_o2.cpp'}:
        return re.sub(r'(ResizeAudioStream\([^;\n]+, )sizeof\(T\)(\);)', r'\1static_cast<unsigned int>(sizeof(T))\2', source)
    if name.startswith(('hkgpconvexhull', 'hkkdtreebuilder', 'hkpsampledheightfieldshape')):
        return re.sub(r'inline float fabsf\([^{}]+\)\s*\{\s*return[^;]+;\s*\}', '', source)
    if name == 'hkpagent1nmachine.cpp':
        return source.replace('extern "C" LocalM128 _mm_setzero_ps(void);\n#endif',
                              'extern "C" LocalM128 _mm_setzero_ps(void);\n#else\n'
                              '#include <xmmintrin.h>\nusing LocalM128 = __m128;\n#endif')
    if name in {'hkp3axissweep.cpp', 'hkp3axissweep_gs_ehsc_nogs_noehsc_variant.cpp'}:
        source = MMX_NAMES.sub(lambda match: 'fnv_x64::' + MMX_INTRINSICS[match[0]], source)
        return '#include "fnv_x64_mmx.h"\n' + re.sub(r'\b_mm_empty\(\);', '', source)
    if name == 'hkpcompressedmeshshape.cpp':
        return source.replace('struct { ::hkVector4 v; };', 'QuadVector() : v() {}\n    ::hkVector4 v;')
    if name == 'hkplinearparametriccurve.cpp':
        return '#include <cstdlib>\n' + source
    if name == 'hkpphysicssystem.cpp':
        return source.replace('typedef unsigned int Size64;', 'using Size64 = size_t;')
    if name == 'frondengine_ob1_variant.cpp':
        return source.replace('std::bad_alloc(0)', 'std::bad_alloc()')
    if name == 'indexedgeometry_ob1_variant.cpp':
        return source.replace('operator new[](U32 ', 'operator new[](size_t ')
    if name == 'leafinfo_ob1_variant.cpp':
        return replace_region(source, 'template <>\n__forceinline std::vector<S00b3d1b0_Leaf>::iterator',
                              'struct S00b3d1b0_Obj', '')
    if name == 'robertdavies_random.cpp':
        return port_random_iterators(source)
    if name == 'projectedshadow_ob1_variant.cpp':
        return re.sub(r'(?m)^template <> std::(?:string& std::string::assign|_String_val)[^;]+;', '', source)
    if name == 'speedtreert_ob1_variant.cpp':
        source = re.sub(r'namespace std\s*\{\s*class bad_alloc\s*\{[^{}]+?\};\s*\}', '', source)
        source = re.sub(r'inline void\* operator new\(size_t, void\* p\)\s*\{\s*return p;\s*\}', '', source)
        source = re.sub(r'inline void operator delete\(void\*, void\*\)\s*\{\s*\}', '', source)
        return source.replace('std::bad_alloc(0)', 'std::bad_alloc()')
    if name == 'blk_006a0000_od.cpp':
        return re.sub(r'\((\w+->point)\.\*&NiPoint2::operator=\)\(([^;]+)\);', r'\1 = \2;', source)
    if name == 'blk_00ac0000_od_ob1_std_variant.cpp':
        return source.replace('>::_Mybase StringTree;', '> StringTree;').replace(
            'comp(key, _Key(where._Mynode()))', 'key_comp()(key, where->first)')
    if name == 'blk_00ac0000_od_ob1_variant.cpp':
        source = replace_region(source, '            char** _Pb = (char**)&_File->_base;', '\n        }\n        _Myfile',
            '''            char **_Pb = nullptr, **_Pn = nullptr;
            int* _Nr = nullptr;
            if (_get_stream_buffer_pointers(_File, &_Pb, &_Pn, &_Nr) == 0)
                _InitSB(_Pb, _Pn, _Nr, _Pb, _Pn, _Nr);''')
        source = source.replace('rstd::vector<StringList>::const_iterator, unsigned int,',
                                'rstd::vector<StringList>::const_iterator, rstd::vector<StringList>::size_type,')
        return re.sub(r'inline void __cdecl operator delete\(void\* p\)\s*'
                      r'\{\s*\(\(GvHeap\*\)&DAT_011f6238\)->MemoryManager_Deallocate\(p\);\s*\}', '', source)
    if name == 'blk_00ae0000_od.cpp':
        return re.sub(r'(_fnv_zlib_memset\(&\w+, 0, )(sizeof\(\w+\))', r'\1static_cast<unsigned int>(\2)', source)
    if name == 'blk_00b20000_od_ob1_rtm_variant.cpp':
        return replace_region(source, 'struct PointerVectorStorage', None, '''struct FUN_00b355d0 : std::vector<void*>
{
    FUN_00b355d0(const FUN_00b355d0& source);
};

// @fnv 0x00b355d0
FUN_00b355d0::FUN_00b355d0(const FUN_00b355d0& source)
    : std::vector<void*>(source, source.get_allocator())
{}
''')
    if name == 'blk_00b20000_od_ob1_variant_std_variant.cpp':
        source = replace_region(source, 'struct IntVectorAccess', '// @fnv 0x00b31270', '''class FUN_00b31270 : public std::vector<int>
{
public:
    FUN_00b31270();
};
''')
        return replace_region(source, 'FUN_00b31270::FUN_00b31270()', None,
                              'FUN_00b31270::FUN_00b31270() = default;\n}\n')
    if name == 'blk_00b80000_o2.cpp':
        return source.replace('_delete(void* p, size_t size);', '_delete(void* p, unsigned int size);')
    if name == 'blk_00c40000_od_ob1_variant.cpp':
        return re.sub(r'inline void\* operator new\(size_t, void\* pv\)\s*\{\s*return pv;\s*\}', '', source)
    if name == 'blk_00cc0000_od_o2_nood_variant_rtm_variant.cpp':
        source = re.sub(r'extern "C" __declspec\(dllimport\) int __stdcall IsBadWritePtr\(void\*,unsigned int\);', '', source)
        return source.replace(' __assume(!IsBadWritePtr(&stamp,sizeof(stamp)));', '')
    if name == 'blk_00d60000_od_o2_nood_variant.cpp':
        # There is just one union member: the workspace struct itself.
        return re.sub(r'union Workspace\s*\{\s*struct\s*\{([^}]+)\};\s*\}', r'struct Workspace\n        {\1}', source)
    if name == 'blk_00e60000_o2.cpp':
        return source.replace('piDst, piIndices, iNumIndices * sizeof(int)',
                              'piDst, piIndices, iNumIndices * static_cast<int>(sizeof(int))')
    return source
