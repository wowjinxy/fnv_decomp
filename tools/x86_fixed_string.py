"""Win32 fixed-string reads, assignment and reference-count ownership."""
from x86_curve_owners import definition
from x86_doors import block, edit

GET = 'NiFixedString::operator const char*() const'
ASSIGN = 'NiFixedString& NiFixedString::operator=(const char* '
COPY = 'NiFixedString::NiFixedString(const NiFixedString& '
MAIN = 'src/gamebryo2.2/corelibs/nimain/'
ANIMATION = 'src/gamebryo2.2/corelibs/nianimation/'
RENDER = 'src/gamebryo2.2/corelibs/niconsolerenderer/'
INLINE_READERS = {
    'src/fallout_shared/bgsdecalmanager_ob1_variant.cpp',
    'src/staging/blk_00c60000_od_ob1_variant.cpp',
    ANIMATION + 'bslookiknote.cpp', ANIMATION + 'nicontrollersequence.cpp',
    RENDER + 'nid3dgpuprogramcache.cpp', RENDER + 'nid3dhlslpixelshader.cpp',
    RENDER + 'nid3dshader.cpp', RENDER + 'nid3dshaderconstantmap.cpp',
    MAIN + 'niextradata.cpp', MAIN + 'nigpuprogramcache.cpp',
    MAIN + 'niobjectnet.cpp', MAIN + 'nishaderconstantmap.cpp',
    MAIN + 'nisingleshadermaterial.cpp', MAIN + 'niviewerstrings_od_variant_ob1_variant.cpp',
}
INLINE_ASSIGNMENTS = {
    ANIMATION + 'nicontrollersequence.cpp', ANIMATION + 'nifloatsextradatacontroller.cpp',
    RENDER + 'nid3dgpuprogramcache.cpp', MAIN + 'nishaderconstantmap.cpp',
    MAIN + 'nitexturingproperty.cpp',
}
COPY_USERS = {
    'src/gamebryo2.2/corelibs/niparticle/nipsysmodifier.cpp',
    'src/fallout/ai/actor.cpp', 'src/fallout_shared/globalfunc.cpp',
    'src/fallout_shared/tesanimgroup.cpp', RENDER + 'nid3dhlslpixelshader.cpp',
    MAIN + 'nigpuprogramcache.cpp', MAIN + 'nimaterial.cpp',
    MAIN + 'nishaderfactory.cpp',
}
MORPH = 'src/gamebryo2.2/corelibs/nianimation/nigeommorphercontroller_od_variant_o2_nood_variant.cpp'


def fixed_string(text, path):
    if path == ANIMATION + 'niactormanager_packet.h':
        text = block(text, 'class ActorManagerPacket\n', 'extern char* DAT_011f3ec4;', '''#pragma once
#include "NiFixedString.h"

class ActorManagerPacket
{
    static NiFixedString endKey;   // 011F3EC0
    static NiFixedString startKey; // 011F3EC4
public:
    static void NiActorManager__SDMInit();
    static void NiActorManager__SDMShutdown();
};
''')
        return edit(text, 'extern char* DAT_011f3ec4;', '')
    if path == ANIMATION + 'niactormanager.cpp':
        text = edit(text, '// @fnv 0x00a421c0', '''NiFixedString ActorManagerPacket::endKey;
NiFixedString ActorManagerPacket::startKey;

// @fnv 0x00a421c0''')
        return block(text, '    char* old = DAT_011f3ec0;', '\n}', '''    FnvAssignFixedString(endKey, "end");
    FnvAssignFixedString(startKey, "start");''')
    if path == MAIN + 'nistream.cpp':
        text = block(text, 'extern int(__stdcall* DAT_00fdf1c4)(void*);', '// @fnv 0x00a42230',
                     '#include "../nianimation/niactormanager_packet.h"\n')
        return block(text, 'void __cdecl ClearGlobalStrings()', '\n}', '''void ActorManagerPacket::NiActorManager__SDMShutdown()
{
    FnvAssignFixedString(endKey, nullptr);
    FnvAssignFixedString(startKey, nullptr);''')
    if path == ANIMATION + 'nianimationsdm.cpp':
        text = edit(text, 'void __cdecl ClearGlobalStrings();', '#include "niactormanager_packet.h"')
        text = edit(text, 'void NiActorManager__SDMInit();\n', '')
        text = edit(text, '        NiActorManager__SDMInit();', '        ActorManagerPacket::NiActorManager__SDMInit();')
        return edit(text, '    ClearGlobalStrings();', '    ActorManagerPacket::NiActorManager__SDMShutdown();')
    if path in INLINE_READERS:
        prefix = '__forceinline ' if path == RENDER + 'nid3dshaderconstantmap.cpp' else 'inline '
        body = definition(text, prefix + GET)
        if body.split('{', 1)[1].split() != ['return', 'm_kHandle;', '}']:
            raise ValueError('Unexpected fixed-string read: ' + path)
        text = edit(text, body, '')
    if path in INLINE_ASSIGNMENTS:
        text = edit(text, definition(text, 'inline ' + ASSIGN), '')
    if path == 'src/unmapped/nitarray.cpp':
        return edit(text, definition(text, 'inline __declspec(nothrow) ' + COPY), '')
    if path == 'src/bsmenu/tile3d.cpp':
        text = edit(text, definition(text, 'inline ' + GET), '')
        return edit(text, '(unsigned int)(const char*)kName',
                    '(unsigned int)NiGlobalStringTable::GetString(kName.m_kHandle)')
    if path == 'src/bsmenu/tileimage.cpp':
        text = edit(text, definition(text, 'inline ' + ASSIGN), '')
        return edit(text, 'path = (const char*)acTexturePath;',
                    'FnvAssignFixedString(path, acTexturePath);')
    if path == 'src/fallout_shared/modelloader.cpp':
        return edit(text, 'return fnv_0043b1b0::NiGlobalStringTable_GetString(this);',
                    'return NiGlobalStringTable::GetString(m_kHandle);')
    if path == MORPH:
        return edit(text, definition(text, GET), '')
    if path == 'src/fallout_shared/tesmodeltextureswap.cpp':
        text = edit(text, 'NiGlobalStringTable_IncRefCount(other);',
                    'NiGlobalStringTable::IncRefCount(const_cast<GlobalStringHandle&>(other.m_kHandle));')
        return edit(text, 'm_kHandle != EmptyFS.m_kHandle', 'm_kHandle != NiGlobalStringTable::ms_pcEmptyString')
    if path in COPY_USERS:
        return '#define FNV_X86_EXTERNAL_FIXED_COPY\n' + text
    if path == MAIN + 'nifixedstring.inl':
        body = definition(text, ASSIGN)
        return edit(text, body, body[:body.index('{')] + '''{
    return FnvAssignFixedString(*this, pcString);
}''')
    if path == 'include/NiFixedString.h':
        body = definition(text, 'inline ' + COPY)
        text = edit(text, body, '#ifndef FNV_X86_EXTERNAL_FIXED_COPY\n' + body + '\n#endif')
        # A2E750: acquire before releasing. The sentinel tested by
        # DecRefCount and the original EmptyFS both map to 0109B220.
        return text + '''
inline NiFixedString& FnvAssignFixedString(NiFixedString& target, const char* text)
{
    char* old = target.m_kHandle;
    if (old != text)
    {
        target.m_kHandle = NiGlobalStringTable::AddString(text);
        NiGlobalStringTable::DecRefCount(old);
    }
    return target;
}
'''
    return text
