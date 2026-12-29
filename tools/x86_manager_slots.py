"""Win32 ownership of shared startup and teardown state."""
from x86_doors import edit

FACE = 'src/fallout_shared/facegen/bsfacegenmanager.cpp'


def manager_slots(text, path):
    if path == FACE:
        return edit(text, 'extern BSFaceGenManager* DAT_011d59e8;', '''// 006519F0 publishes after construction; 00651AB0 clears after destruction.
static_assert(sizeof(BSFaceGenManager) == 0x11a4);
static_assert(offsetof(BSFaceGenManager, m_pModelCache) == 0x1194);
static_assert(offsetof(BSFaceGenManager, m_spAlpha) == 0x1198);
static_assert(offsetof(BSFaceGenManager, m_spBaseTexture) == 0x119c);
static_assert(offsetof(BSFaceGenManager, m_spDetailTexture) == 0x11a0);
BSFaceGenManager* DAT_011d59e8 = nullptr;''')
    return text
