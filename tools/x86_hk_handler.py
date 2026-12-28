"""Use the real server process handler layout for all three deleting entries."""
from x86_doors import edit


HANDLER = 'src/havok/common/visualize/hkserverprocesshandler.cpp'
DELETE = '''    // 00D61260 reads the unsigned word verbatim, not getAllocatedSize().
    // MSVC supplies the scalar flag check and the two interface adjustments.
    static void operator delete(void* memory) noexcept
    {
        unsigned short size;
        std::memcpy(&size, static_cast<unsigned char*>(memory) + 4, sizeof size);
        hkMemoryRouter::getInstance().heap().blockFree(memory, size);
    }
'''
CHECK = '''static_assert(offsetof(FUN_00d610e0, m_memSizeAndFlags) == 4);
static_assert(offsetof(FUN_00d610e0, m_14) == 0x14);
static_assert(offsetof(FUN_00d610e0, m_38) == 0x38);
static_assert(offsetof(FUN_00d610e0, m_44) == 0x44);
static_assert(sizeof(FUN_00d610e0) == 0x50);
'''


def handler_deletion(text, path):
    if path != HANDLER:
        return text
    start = text.index('struct FUN_00d61260_Class\n')
    end = text.index('extern int DAT_01268fb8;', start)
    text = text[:start] + text[end:]
    start = text.index('// Adjustor thunk: sub ecx,0x0c; jmp FUN_00d61260')
    end = text.index('namespace fnv_00d60f30 {', start)
    if text[start:end].count('// @fnv ') != 2 or '// @fnv 0x00d61230' not in text[start:end]:
        raise ValueError('unexpected handler adjustor layout')
    text = text[:start] + text[end:]
    dtor = '    virtual ~FUN_00d610e0() throw();\n'
    text = edit(text, dtor, dtor + DELETE)
    anchor = '// Destructor: deletes every element of m_38'
    return '#include <cstring>\n' + edit(text, anchor, CHECK + '\n' + anchor)
