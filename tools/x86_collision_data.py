"""Win32 NiCollisionData: recover the registered type, not a second Node."""
from x86_collision_stream import DATA, SHAPES
from x86_collision_tables import OWNER
from x86_doors import block, edit

BASE = 'src/gamebryo2.2/corelibs/nimain/nicollisionobject.cpp'
TYPES = 'src/generated/global_object_initializers_o2.cpp'
HAVOK = 'src/staging/blk_00c60000_o2.cpp'
REGISTRATION = 'const NiRTTI NiCollisionData::ms_RTTI(g_0126fab4_arg0, &NiCollisionObject::ms_RTTI);'


def collision_data(text, path):
    if path == 'include/NiCollisionObject.h':
        # 0109E174 slots 38/39 are ret 4 and ret 8, not no-arg calls.
        text = edit(text, '    NiCollisionObject(void*);\n', '')
        text = edit(text, 'virtual void vf38();', 'virtual void InitializeCollision(void*);')
        return edit(text, 'virtual void vf39();', 'virtual void UpdateCollisionVersion(unsigned, unsigned);')
    if path == 'include/NiCollisionData.h':
        text = edit(text, '    NiCollisionData();', '''    static const NiRTTI ms_RTTI;
    NiCollisionData();
    void Unk25() override;
    void InitializeCollision(void*) override;
    void UpdateCollisionVersion(unsigned, unsigned) override;''')
        for old in ('void* DestroyIfFlagged(unsigned int);', 'void NiCollisionData_dtor();',
                    'void SetSceneGraphObject(NiAVObject* pkSceneObject);', 'void FUN_00a81100(StrArr*);',
                    'void GetViewerStrings_00ead870(StrArr*);'):
            text = edit(text, '    ' + old + '\n', '')
        return text
    if path == TYPES:
        return '#include "NiCollisionData.h"\n#include "fnv_win32_collision_tables.h"\n' + edit(
            text, 'GlobalObjectO2_00a7b610 NiCollisionData_ms_RTTI(g_0126fab4_arg0, g_0126fab4_arg1);',
            REGISTRATION)
    if path == HAVOK:
        # C6B950 also passes the scene object to A810D0. Keep its own
        # vtable, flags and global counter, not NiCollisionData's.
        return edit(text, 'FUN_00c6b950(void* a) : NiCollisionObject(a)',
                    'FUN_00c6b950(void* a) : NiCollisionObject(static_cast<NiAVObject*>(a))')
    if path == BASE:
        text = block(text, 'extern const char* g_pcA81100Name;', '// @fnv 0x00a81100', '''
#include "NiRTTI.h"
#include "NiViewerStrings.h"

void NiCollisionObject::InitializeCollision(void*) {} // 4534F0
void NiCollisionObject::UpdateCollisionVersion(unsigned, unsigned) {} // 8D0600

''')
        return edit(text, 'g_pcA81100Name', 'NiCollisionObject::ms_RTTI.m_pcName', 2)
    if path == SHAPES:
        return block(text, 'namespace sead090 {', '// @fnv 0x00eaff20',
                     '#include "fnv_win32_collision_factory.inl"\n\n')
    if path == OWNER:
        return edit(text, 'Runtime_CreateNode', 'NiCollisionData_CreateObject', 2)
    if path != DATA:
        return text

    text = block(text, 'extern void* NiCollisionData_ms_RTTI;', 'extern "C" void* __cdecl _NiMalloc(',
                 '#include "fnv_win32_collision_data.inl"\n\n')
    text = block(text, 'extern "C" void* _NiPoint3_ZERO;', '// @fnv 0x00eace50', '')
    text = edit(text, 'void __fastcall AssignFromSource(NiCollisionData* self, void*, void* pSource)\n{',
                'void NiCollisionData::InitializeCollision(void* pSource)\n{\n    auto* self = this;')
    text = edit(text, 'void __fastcall UpdateCollideState(NiCollisionData* self, void*, unsigned int arg, unsigned int arg2)\n{',
                'void NiCollisionData::UpdateCollisionVersion(unsigned arg, unsigned arg2)\n{\n    auto* self = this;')
    text = block(text, 'void __cdecl _delete(void*, unsigned int);', '// @fnv 0x00ead610', '')
    text = block(text, 'struct Helper38\n', '#include "fnv_win32_processor.h"', '')
    text = block(text, 'struct FUN_00ead2b0_node\n', 'extern NiRTTI g_NiTriShapeRTTI;', '')
    text = block(text, 'void __cdecl LoadCollisionObject();', '// @fnv 0x00ead670', '')
    text = block(text, 'void __fastcall LoadCollisionData(', '    if (GetFileVersion(stream)',
                 'void NiCollisionData::LoadBinary(NiStream& stream)\n{\n    NiCollisionObject::LoadBinary(stream);\n')
    text = block(text, 'void __cdecl SaveCollisionObject();', '// @fnv 0x00ead7b0', '')
    text = block(text, 'void __fastcall SaveCollisionData(', '    SaveBinaryValue(kStream,',
                 'void NiCollisionData::SaveBinary(NiStream& kStream)\n{\n    NiCollisionObject::SaveBinary(kStream);\n')
    start = text.index('void NiCollisionData::LoadBinary(')
    end = text.index('// @fnv 0x00eada20', start)
    text = text[:start] + text[start:end].replace('self->', '') + text[end:]
    # EADA20 uses the same AA13E0 allocation and EACD60 constructor,
    # followed by its own (unconditional) clone registration.
    text = edit(text, 'void* __cdecl Object_DispatchCommandFour(unsigned int);',
                'NiObject* __cdecl NiCollisionData_CreateObject();')
    text = block(text, '    NiCollisionData* result;', '    CloneCollisionData(result, arg);',
                 '    auto* result = static_cast<NiCollisionData*>(NiCollisionData_CreateObject());\n')
    text = edit(text, 'char* NiViewerStrings_NiGetViewerString_Title(char* pcText);', '')
    text = edit(text, 'void __cdecl AddCollisionObjectViewerStrings();', '')
    text = block(text, '    ((void (__thiscall*)(NiCollisionData*, StrArr*))AddCollisionObjectViewerStrings)',
                 '    // The original callers', '''    NiCollisionObject::AddViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
''')
    return text
