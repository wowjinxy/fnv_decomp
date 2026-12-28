"""Connect the PC's heap and 32-bit atomic refcount calls by verified receiver."""
from x86_doors import block, edit

STAGE = 'src/staging/blk_'
CORE = 'src/gamebryo2.2/corelibs/'
DEALLOCATIONS = {
    'src/fallout_shared/tessaveloadgame.cpp': ('this',),  # C3E410
    STAGE + '00c40000_od.cpp': ('V_k', 'pObject'),       # C42338, C42360
    STAGE + '00c40000_od_ob1_variant.cpp': ('r', 'pairs'),  # C42138, C42160
}


def native_heap(text, path):
    # 011F6238 -> 00AA4060. MemoryManager::Deallocate delegates to
    # FnvMemory::Free; keep each caller's flags, loops and virtual calls.
    if path not in DEALLOCATIONS:
        return text
    if path == STAGE + '00c40000_od.cpp':
        decl = 'struct SpawnHeap_cls { void __thiscall MemoryManager_Deallocate(void* apMem); };'
    else:
        decl = 'struct SpawnHeap_cls\n{\n    void __thiscall MemoryManager_Deallocate(void* apMem);\n};'
    text = edit(text, decl, '')
    for ptr in DEALLOCATIONS[path]:
        text = edit(text, f'reinterpret_cast<SpawnHeap_cls*>(&DAT_011f6238)->MemoryManager_Deallocate({ptr})',
                    f'FnvMemory::Free({ptr})')
    if path == STAGE + '00c40000_od_ob1_variant.cpp':  # FreeShapeArray, C40A58
        text = edit(text, '((SpawnHeap_cls*)&DAT_011f6238)->MemoryManager_Deallocate(memory);',
                    'FnvMemory::Free(memory);')
    return '#include "fnv_native_allocator.h"\n' + text


def atomic(text, operand, increment=False, count=1):
    target = 'Increment' if increment else 'Decrement'
    old = 'DAT_00fdf1c0' if increment else 'DAT_00fdf1c4'
    return edit(text, f'{old}({operand})',
                f'_Interlocked{target}(reinterpret_cast<volatile long*>({operand}))', count)


ANIMATION = CORE + 'nianimation/'


def texture_and_task_counts(text, path):
    if path == ANIMATION + 'nimultitargettransformcontroller_noehsc_variant.cpp':
        # 00A30160: retain each blend interpolator in the new array.
        text = edit(text, 'extern void(__stdcall* DAT_00fdf1c0)(void*);',
                    'static_assert(sizeof(FUN_00a409b0_class) == 0x30);')
        text = edit(text, '        void(__stdcall * fn)(void*) = DAT_00fdf1c0;\n', '')
        return edit(text, 'fn((char*)m_pkBlendInterpolators + 4 + i * 0x30);',
                    '_InterlockedIncrement(reinterpret_cast<volatile long*>(\n'
                    '                reinterpret_cast<char*>(m_pkBlendInterpolators) + 4 + i * sizeof(FUN_00a409b0_class)));')
    if path == STAGE + '00a40000_o2.cpp':
        # 00A5D4E0 decrements the live object count. 00A5FE30 and
        # 00A5FF10 distinguish the string header from the parent object.
        text = edit(text, 'extern char DAT_011f4400;', '')
        text = edit(text, 'FnvWin32InterlockedDecrement((long volatile*)&DAT_011f4400);',
                    '_InterlockedDecrement(reinterpret_cast<volatile long*>(&::NiRefObject::ms_lObjectCount));')
        text = edit(text, 'extern void(__stdcall* DAT_00fdf1c0)(void*);', '')
        text = edit(text, 'extern void(__stdcall* DAT_00fdf1c4)(void*);', '')
        text = edit(text, '        void(__stdcall * release)(void*) = DAT_00fdf1c4;\n', '')
        text = atomic(text, 'value - 8', increment=True)
        for arg in ('*fixed', 'value'):
            text = edit(text, f'release({arg} - 8);',
                        f'_InterlockedDecrement(reinterpret_cast<volatile long*>({arg} - 8));')
        text = block(text, 'typedef long(__stdcall* RefCounter)(volatile long*);', 'struct RefCounted\n{', '')
        text = edit(text, '    RefCounter release = DAT_00fdf1c4;',
                    '    static_assert(offsetof(Texture, m_pParent) == 0x3c);')
        text = edit(text, 'release((volatile long*)((char*)previous + 4))',
                    '_InterlockedDecrement((volatile long*)((char*)previous + 4))')
        text = edit(text, 'release((volatile long*)(value - 8));',
                    '_InterlockedDecrement((volatile long*)(value - 8));')
        return edit(text, 'DAT_00fdf1c0((volatile long*)((char*)parent + 4));',
                    '_InterlockedIncrement((volatile long*)((char*)parent + 4));')
    if path == STAGE + '00b60000_o2.cpp':
        # 00B66850 and 00B669F0. The B61Loaded task is instead retained
        # via 00B60280 at +8. Its GetObject result uses +4 (00B60750).
        text = edit(text, 'extern long volatile DAT_011f4400;', '')
        text = edit(text, 'extern volatile long DAT_011f4400;', '')
        text = edit(text, 'extern void(__stdcall* DAT_00fdf1c4)(void*);', '')
        text = edit(text, 'DAT_00fdf1c4((void*)&DAT_011f4400);', 'FnvWin32InterlockedDecrement(&DAT_011f4400);')
        text = edit(text, '&DAT_011f4400)', 'reinterpret_cast<volatile long*>(&::NiRefObject::ms_lObjectCount))', 2)
        text = block(text, '//   call dword ptr [0x00fdf1c0]', 'struct FUN_00b60750_owner',
                     '//   call InterlockedIncrement on the returned object at +4.\n')
        text = edit(text, 'extern void(__stdcall* DAT_00fdf1c0)(void*);',
                    'static_assert(offsetof(FUN_00b60750_owner, unk250) == 0x250);\n'
                    'static_assert(offsetof(FUN_00b60750_owner, unk258) == 0x258);')
        text = edit(text, 'DAT_00fdf1c0((void*)&m_ref);',
                    'static_assert(offsetof(FnvB60280Ref, m_ref) == 8);\n        _InterlockedIncrement(&m_ref);')
        return atomic(text, '(char*)block + 4', increment=True)
    if path == STAGE + '00ca0000_o2.cpp':
        # 00CA47A0 reference pair; 00CBA110 name storage; 00CAC4B0
        # attaches the proxy's shape, not the world object itself.
        text = edit(text, 'extern int(__stdcall* DAT_00fdf1c4)(void*);', '', 2)
        text = edit(text, 'extern void(__stdcall* DAT_00fdf1c0)(void*);', '')
        text = atomic(text, '(char*)p + 4')
        text = atomic(text, '(char*)m_iWordAt00 + 4', increment=True)
        text = atomic(text, '(char*)p - 8')
        return atomic(text, '&pkHolder->m_pkShape->m_iRefCount', increment=True)
    return text


def interlocked_owners(text, path):
    if path == 'src/bssystem/archive.cpp':
        # 00AFD230 first clears the word. Keep the PC's guarded +158
        # subobject retain, not an unconditional increment on the archive.
        text = edit(text, 'extern void(__stdcall* DAT_00fdf1c0)(int);', '')
        return edit(text, 'DAT_00fdf1c0(v + 4);', '_InterlockedIncrement(reinterpret_cast<volatile long*>(v + 4));')
    if path == 'src/bsshader/bsshaderpplightingproperty.cpp':
        text = block(text, '// @fnv 0x00b67260', 'struct NewObj\n{', '')
        # The landscape setter 00B68660 still uses SmartPtr_00b67200.
        return block(text, 'struct Container_00b67200\n{',
                     'void __cdecl __Dummy_00b6fef0(void*, unsigned int);',
                     '#include "fnv_win32_lighting_textures.inl"\n\n')
    if path == 'src/fallout_shared/bgsprimitive_ob1_variant.cpp':
        # 00F2EC28 -> 0045CEC0 -> 00401970 releases the member at +104.
        # The constructor's increment is not the destructor's operation.
        text = edit(text, 'extern int(__stdcall* DAT_00fdf1c0)(long*);', '')
        text = block(text, 'struct RefObject\n{', 'static __forceinline void Dead2()', '')
        text = edit(text, '    RefObject* object;', '    NiRefObject* object;')
        text = edit(text, 'NodePointer(RefObject* p = 0)', 'NodePointer(NiRefObject* p = 0)')
        text = edit(text, '    NodePointer& FUN_0066b0d0(RefObject*);', '''    // 0066B0D0 releases while the old object is still visible.
    NodePointer& operator=(NiRefObject* next)
    {
        if (object != next) {
            if (object)
                object->DecRefCount();
            object = next;
            if (object)
                object->IncRefCount();
        }
        return *this;
    }''')
        text = edit(text, '    node.FUN_0066b0d0(0);', '    node = nullptr;')
        return edit(text, 'extern void* DAT_0101e82c;',
                    'static_assert(offsetof(FUN_00c4f8e0, node) == 0x104 && sizeof(NodePointer) == 4);')
    if path == ANIMATION + 'nibsplinetransforminterpolator.cpp':
        text = edit(text, 'extern long(__stdcall* g_pfnInterlockedIncrement)(long volatile* value);', '')
        text = edit(text, '    long(__stdcall * pfnInterlockedIncrement)(long volatile*) = g_pfnInterlockedIncrement;\n', '')
        return edit(text, 'pfnInterlockedIncrement((long volatile*)', '_InterlockedIncrement((long volatile*)', 2)
    if path == ANIMATION + 'nifloatinterpolator.cpp':
        text = edit(text, 'extern void(__stdcall* FUN_00fdf1c0)(int);', '')
        return edit(text, 'FUN_00fdf1c0(arg + 4);',
                    '_InterlockedIncrement(reinterpret_cast<volatile long*>(arg + 4));')
    if path == ANIMATION + 'nipoint3interpcontroller.cpp':
        text = edit(text, 'extern void(__stdcall* FUN_00fdf1c0)(void*);', '')
        return edit(text, 'FUN_00fdf1c0((void*)((unsigned char*)pkBoolData + 4));',
                    '_InterlockedIncrement(reinterpret_cast<volatile long*>(static_cast<char*>(pkBoolData) + 4));')
    if path == ANIMATION + 'nimorphdata.cpp':
        text = edit(text, 'extern void* DAT_00fdf1c4;', '')
        text = edit(text, 'typedef int(__stdcall* ReleaseFn_b9415)(int p);', '')
        text = edit(text, '    ReleaseFn_b9415 pfnRelease = (ReleaseFn_b9415)DAT_00fdf1c4;\n', '')
        text = edit(text, 'pfnRelease((int)&pRefItem->m_uiRefCount)',
                    '_InterlockedDecrement(reinterpret_cast<volatile long*>(&pRefItem->m_uiRefCount))')
        return edit(text, 'pfnRelease((int)self->m_kName.m_kHandle - 8);',
                    '_InterlockedDecrement(reinterpret_cast<volatile long*>(self->m_kName.m_kHandle - 8));')
    if path == STAGE + '00ae0000_od.cpp':
        text = edit(text, 'extern int(__stdcall* FUN_00fdf1c4)(char*);', '')
        return edit(text, 'FUN_00fdf1c4(p + 4)', '_InterlockedDecrement(reinterpret_cast<volatile long*>(p + 4))')
    if path == STAGE + '00ec0000_od_ob1_variant.cpp':
        text = edit(text, 'extern "C" __declspec(dllimport) void __stdcall FUN_00fdf1c0(void*);', '')
        text = edit(text, 'struct MovieSemaphore\n{\n    int unk00;', 'struct MovieSemaphore\n{\n    long signals;')
        return edit(text, 'FUN_00fdf1c0(semaphore);', '_InterlockedIncrement(&semaphore->signals);')
    if path == STAGE + '00e60000_o2.cpp':
        # 00E7D1B0, 00E7DBC0, 00E7D4E0 and 00E7D620 all push 011F4400.
        text = edit(text, 'extern void*(__stdcall* DAT_00fdf1c4)(void*);', '')
        text = edit(text, 'extern long(__stdcall* DAT_00fdf1c0)(void*);', '')
        text = edit(text, 'extern long volatile DAT_011f4400;', '', 2)
        text = edit(text, 'extern volatile long DAT_011f4400;', '', 2)
        text = edit(text, 'DAT_00fdf1c4((void*)&DAT_011f4400);', 'FnvWin32InterlockedDecrement(&DAT_011f4400);')
        text = edit(text, '&DAT_011f4400)', 'reinterpret_cast<volatile long*>(&::NiRefObject::ms_lObjectCount))', 4)
        text = atomic(text, '&m_lRefCount', increment=True)
        return atomic(text, '&m_lRefCount')
    if path == STAGE + '00e80000_o2.cpp':
        # 00E88B00 reads +74 again after the +F8 cleanup. The +10F8
        # object has a separate stdcall release through vtable slot 2.
        text = edit(text, 'extern int DAT_00fdf1c4;', '')
        text = edit(text, 'typedef int (__stdcall *S_00e88b00_AllocFn)(void*);', '')
        text = edit(text, '    S_00e88b00_AllocFn fn = (S_00e88b00_AllocFn)DAT_00fdf1c4;', '''    static_assert(offsetof(FUN_00e88b00_Class, unk74) == 0x74);
    static_assert(offsetof(FUN_00e88b00_Class, unkf8) == 0xf8);
    static_assert(offsetof(FUN_00e88b00_Class, unk100) + offsetof(S_00e88b00_Range, unk10f0) == 0x10f0);
    static_assert(offsetof(FUN_00e88b00_Class, unk10f8) == 0x10f8);''')
        for p, count in (('p', 2), ('q', 1)):
            text = edit(text, f'fn((void*)((char*){p} + 4))',
                        f'_InterlockedDecrement(reinterpret_cast<volatile long*>(reinterpret_cast<char*>({p}) + 4))',
                        count)
        text = edit(text, 'extern int DAT_011f4400;', '')
        text = edit(text, 'extern volatile long DAT_011f4400;', '', 3)
        text = edit(text, 'extern long DAT_011f4400[];   // global live object counter', '')
        text = edit(text, 'fn((void*)&DAT_011f4400);', 'FnvWin32InterlockedDecrement(&DAT_011f4400);')
        text = edit(text, '&DAT_011f4400[0]', '&DAT_011f4400')
        return edit(text, '&DAT_011f4400)', 'reinterpret_cast<volatile long*>(&::NiRefObject::ms_lObjectCount))', 4)
    return text


def native_refcounts(text, path):
    text = texture_and_task_counts(text, path)
    text = interlocked_owners(text, path)
    text = native_heap(text, path)
    # KERNEL32 entries 00FDF1C0/4. A string's count is two words before
    # its bytes. NiRefObject instead uses +4 and dispatches on zero.
    if path == CORE + 'nianimation/nifloatsextradatapoint3controller.cpp':
        text = edit(text, 'extern "C" void (__stdcall* DAT_00fdf1c4)(void*);', '')
        return atomic(text, 'p - 8')
    if path == CORE + 'nimain/nidefaultavobjectpalette.cpp':
        text = edit(text, 'extern "C" void(__stdcall* DAT_00fdf1c4)(void*);', '')
        text = edit(text, 'extern "C" void(__stdcall* DAT_00fdf1c0)(void*);', '')
        text = edit(text, '            void(__stdcall * deallocate)(void*) = DAT_00fdf1c4;\n', '')
        text = edit(text, 'deallocate(key - 8);', '_InterlockedDecrement(reinterpret_cast<volatile long*>(key - 8));', 2)
        text = edit(text, 'DAT_00fdf1c0((long*)fresh - 2)', '_InterlockedIncrement((long*)fresh - 2)')
        return edit(text, 'DAT_00fdf1c4((long*)', '_InterlockedDecrement((long*)', 7)
    if path == CORE + 'niparticle/nipsysmodifier.cpp':
        text = edit(text, 'extern "C" void(__stdcall* DAT_00fdf1c0)(char*);', '')
        text = edit(text, 'extern "C" void(__stdcall* DAT_00fdf1c4)(char*);', '')
        text = atomic(text, 'pNewName - 8', increment=True)
        return atomic(text, 'modifier->m_kName.m_kHandle - 8')
    if path == STAGE + '009e0000_o2.cpp':
        # Three separate stdcall tail jumps: +14, +10 and +44 in bytes.
        text = block(text, 'extern void** DAT_00fdf1c0;', '}  // namespace fnv_009fa180', '''
long __stdcall Object_UpdateFields_009fa040(char* object)
{
    return _InterlockedIncrement(reinterpret_cast<volatile long*>(object + 0x14));
}
namespace fnv_009fa180 {
long __stdcall Object_ForwardCall_009fa180(char* object)
{
    return _InterlockedIncrement(reinterpret_cast<volatile long*>(object + 0x10));
}
''')
        text = block(text, 'typedef int(__stdcall* FUN_009fa5d0_fp)(int);',
                     'int __stdcall Runtime_UpdateState_009fcf10(int a, int b, int c);', '''
long __stdcall Runtime_UpdateState_009fa5d0(char* object)
{
    return _InterlockedIncrement(reinterpret_cast<volatile long*>(object + 0x44));
}

''')
        text = edit(text, 'extern void*(__stdcall* DAT_00fdf1c4)(int*);', '')
        text = edit(text, 'extern int(__stdcall* DAT_00fdf1c4)(int*);', '')
        text = atomic(text, 'p')
        return atomic(text, '&DAT_011f3298')
    if path == STAGE + '00c20000_o2.cpp':
        text = edit(text, 'extern "C" void(__stdcall* DAT_00fdf1c0)(void*);', '')
        text = edit(text, 'extern "C" void(__stdcall* DAT_00fdf1c4)(void*);', '')
        text = atomic(text, 'edi - 8', increment=True)
        text = atomic(text, 'm_38 - 8')
        text = edit(text, 'typedef int(__stdcall* HostRefFn)(void*);', '')
        text = edit(text, '    HostRefFn release = (HostRefFn)DAT_00fdf1c4;\n', '')
        text = edit(text, 'release((char*)data - 8);',
                    '_InterlockedDecrement(reinterpret_cast<volatile long*>(static_cast<char*>(data) - 8));')
        return edit(text, 'release((char*)obj + 4)',
                    '_InterlockedDecrement(reinterpret_cast<volatile long*>(&obj->m_iObjectReferenceCount))')
    if path == STAGE + '00c40000_od.cpp':
        text = edit(text, 'extern "C" void* DAT_00fdf1c4;', '')
        return edit(text, 'reinterpret_cast<int (__stdcall *)(void*)>(DAT_00fdf1c4)(\n'
                    '                reinterpret_cast<char*>(p) + 4)',
                    '_InterlockedDecrement(reinterpret_cast<volatile long*>(reinterpret_cast<char*>(p) + 4))')
    if path == STAGE + '00c60000_od_o2_nood_variant.cpp':
        text = edit(text, 'extern "C" long(__stdcall* DAT_00fdf1c4)(long*);', '')
        return edit(text, 'DAT_00fdf1c4((long*)(m_kHandle - 8))',
                    '_InterlockedDecrement(reinterpret_cast<volatile long*>(const_cast<char*>(m_kHandle) - 8))')
    if path == STAGE + '00c60000_od_ob1_variant.cpp':
        text = edit(text, 'extern "C" int(__stdcall* DAT_00fdf1c0)(void*);', '')
        text = edit(text, 'extern "C" int(__stdcall* DAT_00fdf1c4)(void*);', '')
        text = atomic(text, '&m_uiRefCount', increment=True)
        return atomic(text, '&m_uiRefCount')
    if path == STAGE + '00c80000_o2.cpp':
        text = edit(text, 'typedef void(__stdcall* DecCallback)(void* arg);\nextern "C" DecCallback DAT_00fdf1c0;',
                    'static_assert(sizeof(DecEntry) == 16);')
        text = edit(text, '    DecCallback fn = DAT_00fdf1c0;\n', '')
        return edit(text, 'fn((void*)&it->m_08->unk04);',
                    '_InterlockedIncrement(reinterpret_cast<volatile long*>(&it->m_08->unk04));')
    if path == STAGE + '00e80000_o2.cpp':
        text = edit(text, 'extern "C" void (__stdcall* DAT_00fdf1c0)(void*);', '')
        text = edit(text, 'extern "C" void (__stdcall* DAT_00fdf1c4)(void*);', '')
        text = atomic(text, 'v - 8', increment=True)
        return atomic(text, '*slot - 8')
    return text
