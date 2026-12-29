"""Win32 ownership of shared startup and teardown state."""
from x86_doors import block, edit

FACE = 'src/fallout_shared/facegen/bsfacegenmanager.cpp'
MAIN = 'src/fallout/misc/main.cpp'


def manager_slots(text, path):
    if path == MAIN:
        # 0086BD00 and its local scalar delete now live with the native
        # 00AFDC60 owner in fnv_file_finder.inc, not a second global slot.
        text = block(text, 'struct FUN_0086bd40_class\n', 'extern "C" void __cdecl Deallocate(void*);', '')
        text = block(text, 'extern FUN_0086bd40_class* DAT_011f81dc;', 'struct UpdateInfo\n', '')
        text = edit(text, 'void Object_UpdateFields_0086bd00();\n', '')
        return edit(text, '                Object_UpdateFields_0086bd00();',
                    '                FnvStartup::DestroyFileFinder();')
    if path == FACE:
        return edit(text, 'extern BSFaceGenManager* DAT_011d59e8;', '''// 006519F0 publishes after construction; 00651AB0 clears after destruction.
static_assert(sizeof(BSFaceGenManager) == 0x11a4);
static_assert(offsetof(BSFaceGenManager, m_pModelCache) == 0x1194);
static_assert(offsetof(BSFaceGenManager, m_spAlpha) == 0x1198);
static_assert(offsetof(BSFaceGenManager, m_spBaseTexture) == 0x119c);
static_assert(offsetof(BSFaceGenManager, m_spDetailTexture) == 0x11a0);
BSFaceGenManager* DAT_011d59e8 = nullptr;''')
    return text
