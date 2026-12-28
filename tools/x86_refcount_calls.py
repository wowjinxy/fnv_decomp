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


def native_refcounts(text, path):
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
