"""Use the PC scrap manager for 866A90 pass 1 and both constructor paths."""
from x86_doors import block, edit
from x86_memory_level import APP

DECLS = 'src/bscore/scrapheap_decls.h'
OWNER = 'src/bscore/scrapheap.cpp'
REMOVE = 'src/staging/blk_00aa0000_od.cpp'
INIT = 'src/staging/blk_00aa0000_od_ob1_variant.cpp'
HEADER = '#include "fnv_win32_scrap_manager.h"\n'


def scrap_manager(text, path):
    if path == DECLS:
        return block(text, '// pdb: class ScrapHeapManager,', 'extern MemoryManager g_memoryManager;', HEADER)
    if path == APP:
        text = block(text, '// pdb: class ScrapHeapManager,', 'void SetTlsFlag(', HEADER)
        return edit(text, 'ScrapHeapManager::Instance().ScrapHeapManager_FreeAllBuffers();',
                    'ScrapHeapManager::Instance().FreeAllBuffers();')
    if path == 'src/bscore/memorymanager.cpp':
        # The native allocator owns ~MemoryManager. Do not retain a second
        # inline shutdown with an incompatible pointee and delete expression.
        return block(text, 'struct FUN_00aa5950_s\n', 'extern MemoryPool* DAT_011f67b8', '')
    if path == INIT:
        text = block(text, 'struct ScrapHeapEntry\n', 'struct FUN_00aa5ff0_Class', HEADER)
        text = edit(text, '    static void ScrapHeapManager_Init();\n', '')
        return edit(text, '    ScrapHeapManager_Init();', '    ::ScrapHeapManager::Init();')
    if path == REMOVE:
        text = block(text, 'struct ScrapHeapEntry\n', 'struct FUN_00aa5ff0_Class', HEADER + REMOVE_ENTRY)
        return text
    if path != OWNER:
        return text
    text = block(text, '// Zeroes the int fields at offsets 0x200,', 'struct FUN_00aa5e90_dummy', LIFETIME)
    text = buffer_methods(text)
    text = block(text, 'namespace fnv_00aa58d0 {', 'struct FUN_00aa55e0_s', '')
    text = block(text, 'struct FUN_00aa58b0_holder\n', '// Frees every buffer in the entries array,', '')
    return edit(text, 'void FUN_00aa5c80_shell::ScrapHeapManager_FreeAllBuffers()',
                'void ScrapHeapManager::FreeAllBuffers()')


def buffer_methods(text):
    # AA5E30 commits the next range. AA5E90 decommits the previous tail.
    text = block(text, 'struct FUN_00aa5e90_dummy', 'struct FUN_00aa54a0_s', '''
// @fnv 0x00aa5e90
void ScrapHeapManager::FreeTailOfBlock(char* base, unsigned committed, unsigned bytes)
{
    VirtualFree(base + committed - bytes, bytes, 0x4000);
}

''')
    for address in ('59b0', '5b70', '5e30', '5ec0'):
        text = block(text, f'struct FUN_00aa{address}_shell : public ScrapHeapManager',
                     f'// @fnv 0x00aa{address}', '')
    text = edit(text, 'FUN_00aa59b0_shell::ScrapHeapManager_RequestBuffer(unsigned int* ariRequestedInitialSize)',
                'ScrapHeapManager::RequestBuffer(unsigned int& ariRequestedInitialSize)')
    text = edit(text, '*ariRequestedInitialSize', 'ariRequestedInitialSize', 5)
    text = edit(text, 'FUN_00aa5b70_shell::ScrapHeapManager_ReleaseBuffer(', 'ScrapHeapManager::ReleaseBuffer(')
    text = edit(text, 'FUN_00aa5e30_shell::CommitMemory(', 'ScrapHeapManager::ExpandBuffer(')
    text = edit(text, 'ReleaseBufferContents(', 'ExpandBuffer(', 2)
    return edit(text, 'FUN_00aa5ec0_shell::ScrapHeapManager_AllocateBuffer(', 'ScrapHeapManager::AllocateBuffer(')


REMOVE_ENTRY = '''
// @fnv 0x00aa5f50
void ScrapHeapManager::RemoveEntry(unsigned index)
{
    --count;
    totalSize -= entries[index].size;
    if (index < count)
        entries[index] = entries[count];
}

'''


LIFETIME = '''
// Scratch arrays in fnv_native_allocator.h use a separate opaque
// ScrapHeapBuffer. Only the aligned game heap is needed here.
namespace FnvMemory {
void* Allocate(size_t bytes, size_t alignment) noexcept;
void Free(void* memory) noexcept;
}

static ScrapHeapManager* DAT_011f63b4;

void* ScrapHeapManager::operator new(size_t size) noexcept
{
    return FnvMemory::Allocate(size, alignof(ScrapHeapManager));
}
void ScrapHeapManager::operator delete(void* storage) noexcept
{
    FnvMemory::Free(storage);
}

// @fnv 0x00aa5860
ScrapHeapManager::ScrapHeapManager() : count(0), totalSize(0) {}

// @fnv 0x00aa58b0
ScrapHeapManager::~ScrapHeapManager() { FreeAllBuffers(); }

// @fnv 0x00aa58d0
void ScrapHeapManager::Init()
{
    DAT_011f63b4 = new ScrapHeapManager;
}

// @fnv 0x00866d10
ScrapHeapManager& ScrapHeapManager::Instance()
{
    if (!DAT_011f63b4)
        DAT_011f63b4 = new ScrapHeapManager;
    return *DAT_011f63b4;
}

// @fnv 0x00aa5950
void ScrapHeapManager_Shutdown()
{
    delete DAT_011f63b4;
    DAT_011f63b4 = nullptr;
}

// @fnv 0x00aa5f30
void ScrapHeapManager::FreeBuffer(char* buffer, unsigned)
{
    VirtualFree(buffer, 0, 0x8000);
}

'''
