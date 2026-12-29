"""Win32 chargen menu cameras: preserve the two original CRT owner slots."""
from x86_book_instances import BOOK, TESTER, VIGOR_FACTORY, BOOK_FACTORY
from x86_doors import block, edit
from x86_media_access import GLOBALS, GLOBAL_HEADER

HEADER = '#include "fnv_win32_book_cameras.h"\n'


def book_cameras(text, path):
    if path in (GLOBALS, GLOBAL_HEADER):
        for address in ('011da2f4', '011daa9c'):
            text = edit(text, f'GlobalObject_00633c90 g_{address}', f'NiPointer<NiCamera> g_{address}')
        return HEADER + text if path == GLOBAL_HEADER else text
    if path == VIGOR_FACTORY:
        text = block(text, 'struct NodePtr\n', 'LoveTesterMenu* DAT_011da2c8 = nullptr;', '')
        text = edit(text, 'extern NodePtr g_011da2f4;\n', '')
        text = edit(text, 'g_011da2f4 = DAT_011da2c8->InitCamera();',
                    'g_011da2f4 = static_cast<NiCamera*>(DAT_011da2c8->InitCamera());')
    elif path == BOOK_FACTORY:
        text = block(text, 'struct BookNodePointer\n', '// Creates the SPECIAL book menu from its XML', '')
        text = edit(text, 'DAT_011daa9c.FUN_0066b0d0(DAT_011daa38->InitCamera());',
                    'g_011daa9c = static_cast<NiCamera*>(DAT_011daa38->InitCamera());')
        text = edit(text, 'void* SPECIALBookMenu::InitCamera()\n{',
                    'void* SPECIALBookMenu::InitCamera()\n{\n    static_assert(sizeof(FUN_00a712f0) == 0x114);')
    elif path == BOOK:
        text = edit(text, 'extern GlobalObject_00633c90 g_011daa9c;\n', '')
        text = edit(text, '((GO*)&g_011daa9c)->operator=(0);', 'g_011daa9c = nullptr;')
        text = edit(text, '((BookScene*)((RawBookPtr*)&g_011daa9c)->Modelloader_GetReferencedThis())',
                    'reinterpret_cast<BookScene*>(g_011daa9c.m_pObject)')
    elif path == TESTER:
        # 007916D3 calls this camera factory on the published tester. Keep
        # its own frustum scale (0.65), distinct from the book's 0.15.
        text = block(text, 'struct SurgeryCameraMenu\n', '// Allocates and configures a new camera object',
                     '}  // namespace fnv_007945f0\n')
        text = edit(text, 'FUN_00a712f0* SurgeryCameraMenu::LoveTesterMenu_InitCamera()\n{',
                    'void* LoveTesterMenu::InitCamera()\n{\n    using namespace fnv_007945f0;\n'
                    '    static_assert(sizeof(FUN_00a712f0) == 0x114);')
        text = edit(text, '    return k;\n}\n}  // namespace fnv_007945f0', '    return k;\n}')
        text = block(text, 'struct ResetString\n', '#include "Tile.h"', '')
        text = edit(text, 'extern Flt DAT_011da2f4;\n', '')
        text = edit(text, 'extern Flt DAT_011daa9c;\n', '')
        text = edit(text, '((ResetString*)&DAT_011da2f4)->FUN_0066b0d0(0);', 'g_011da2f4 = nullptr;')
        text = edit(text, '!(unsigned int)DAT_011da2f4', '!g_011da2f4.m_pObject')
        text = edit(text, '(unsigned int)DAT_011da2f4', 'reinterpret_cast<unsigned>(g_011da2f4.m_pObject)')
        text = edit(text, '((CameraRay*)DAT_011da2f4.operator unsigned int())',
                    'reinterpret_cast<CameraRay*>(g_011da2f4.m_pObject)', 2)
        text = edit(text, 'if (!DAT_011daa38 || !DAT_011daa9c)', 'if (!DAT_011daa38 || !g_011daa9c.m_pObject)')
        text = edit(text, 'unsigned int scene = DAT_011daa9c;',
                    'unsigned int scene = reinterpret_cast<unsigned>(g_011daa9c.m_pObject);')
    else:
        return text
    return HEADER + text
