"""Exercise Win32 mapped fixed-string methods against the native string table."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_curve_owners import definition
from x86_fixed_string import ANIMATION, ASSIGN, COPY, GET, MAIN
from x86_pair_owners import DICT, SHADERS, SKIN, STAGING
from x86_scene_defaults import EFFECT, MAP_NAMES, TEXTURE, SHUTDOWN
from x64_sources import port_source


def extra_data_tags():
    from x86_tes_tags import OWNERS, READERS
    parts = [definition(source('src/staging/blk_004a0000_od.cpp'),
                        'void* NiFixedString::NiFixedString_ScalarDtor(unsigned int flags)')]
    for path, (slot, address) in OWNERS.items():
        unit = source(path)
        decl, = (l for l in unit.splitlines() if l.startswith('NiFixedString* DAT_' + slot + ' ='))
        init, = (l for l in unit.splitlines() if l.startswith('void ') and l.endswith('_InitSDM()'))
        kill, = (l for l in unit.splitlines() if l.startswith('void ') and l.endswith('_' + address + '()'))
        parts.extend([decl, definition(unit, init), definition(unit, kill)])
    parts.append(definition(source('src/fallout_shared/bgsaddonnode.cpp'),
                            'const NiFixedString& BGSAddonNodeSoundHandleExtra_Tag()'))
    for path, (_, _, _, getter) in READERS.items():
        parts.append(definition(source(path), 'const NiFixedString& __cdecl ' + getter + '()\n{'))
    parts.append(r'''
void CheckTags() {
    for (int cycle = 0; cycle < 2; ++cycle) {
        BSFaceGenAnimationData_InitSDM();
        BSFaceGenModelExtraData_InitSDM();
        BSFaceGenBaseMorphExtraData_InitSDM();
        BGSAddonNodeSoundHandleExtra_InitSDM();
        assert(live == 4);
        auto verify = [](const NiFixedString& tag, NiFixedString* slot, const char* expected) {
            assert(&tag == slot && !strcmp(tag.m_kHandle, expected));
            assert(StringRecord(tag.m_kHandle)->refs == 1);
        };
        verify(Get_Ni_FAD(), DAT_011d5744, "FAD");
        verify(BSFaceGenModelExtraData_GetTag(), DAT_011d5b50, "FMD");
        verify(BSFaceGenBaseMorphExtraData_GetTag(), DAT_011d5b8c, "FOD");
        verify(BGSAddonNodeSoundHandleExtra_Tag(), DAT_011c8058, "ASH");
        {
            NiFixedString held(Get_Ni_FAD());
            for (int pass = 0; pass < 2; ++pass) {
                Object_UpdateFields_00649ec0();
                NiFixedString_UpdateState_0065c5f0();
                Object_UpdateFields_006627e0();
                Object_UpdateFields_004f9360();
                assert(!DAT_011d5744 && !DAT_011d5b50 && !DAT_011d5b8c && !DAT_011c8058);
                NiGlobalStringTable_FreeUnusedStrings();
                assert(live == 1 && StringRecord(held.m_kHandle)->refs == 1);
            }
        }
        NiGlobalStringTable_FreeUnusedStrings();
        assert(!live);
    }
}
''')
    return '\n'.join(parts)


def shader_tables(header, shader):
    import hashlib
    import json
    import re

    # A9C2A0: first 20 inline IDs, then A9BDA0 constructor arguments.
    entries = re.findall(r'ShaderConstantMapEntry\((\d+), NiFixedString\("([^"]+)"\)\)', shader)
    assert len(entries) == 161
    assert hashlib.sha256(json.dumps(entries, separators=(',', ':')).encode()).hexdigest() == (
        '169d6bcc266ec7fd29d864e809b6b6b14e72d4a47cc92bc355d8fb332d22f6be')
    sdm = source(MAIN + 'nimainsdm.cpp')
    assert sdm.count('NiShaderConstantMap::InitializeNames();') == 1
    assert sdm.count('NiShaderConstantMap::ShutdownNames();') == 1
    assert 'DestroyPairArrays' not in source(STAGING) + sdm
    text = 'struct NiShaderConstantMap {\n' + definition(header, '    class ShaderConstantMapEntry') + ';\n'
    text += header[header.index('    static void InitializeNames();'):header.index('    NiGPUProgram__ProgramType m_eProgramType')]
    text += r'''};
using Map = NiShaderConstantMap;
static char* sharedName;
struct ArrayAllocator {
    void* raw[2];
    unsigned allocations, frees;
    void* Allocate(size_t size) {
        assert(allocations < 2 && size == 4 + 8 * (allocations ? 25 : 136));
        return raw[allocations++] = malloc(size);
    }
    void Deallocate(void* p) {
        assert(frees < 2 && p == raw[1-frees]);
        assert(Map::ms_pkShaderConstantMap && bool(Map::ms_pkConstantMap) == !frees);
        assert(StringRecord(sharedName)->refs == 1 - (int)frees);
        ++frees;
        free(p);
    }
} g_memoryManager;
'''
    text += shader[shader.index('inline unsigned int NiAtomicIncrement('):
                   shader.index('inline NiFixedString::NiFixedString()')]
    text += shader[shader.index('inline NiFixedString& NiFixedString::operator=(const NiFixedString& text)'):
                   shader.index('extern "C" int strcpy_s')]
    text += shader[shader.index('// PC 011F6024/28'):shader.index('// Copies key into name,')]
    text += 'static const struct { unsigned id; const char* name; } expected[] = {\n'
    text += ''.join(f'    {{{id_}, "{name}"}},\n' for id_, name in entries)
    return text + r'''};
void CheckShaderNames() {
    for(int cycle=0;cycle<2;++cycle) {
        g_memoryManager = {};
        Map::InitializeNames();
        assert(live == 157 && g_memoryManager.allocations == 2 && !g_memoryManager.frees);
        assert(Map::ms_uiShaderConstantMapEntryCount == 136 && Map::ms_uiConstantMapEntryCount == 25);
        for (unsigned i=0; i<161; ++i) {
            auto& entry = i<136 ? Map::ms_pkShaderConstantMap[i] : Map::ms_pkConstantMap[i-136];
            assert(entry.m_uiConstantID == expected[i].id);
            assert(!strcmp(entry.m_kConstantName.m_kHandle, expected[i].name));
        }
        sharedName = Map::ms_pkShaderConstantMap[0].m_kConstantName.m_kHandle;
        assert(sharedName == Map::ms_pkConstantMap[0].m_kConstantName.m_kHandle);
        assert(StringRecord(sharedName)->refs == 2);
        Map::ShutdownNames();
        assert(!Map::ms_pkShaderConstantMap && !Map::ms_pkConstantMap);
        assert(Map::ms_uiShaderConstantMapEntryCount == 136 && Map::ms_uiConstantMapEntryCount == 25);
        Map::ShutdownNames();
        assert(g_memoryManager.frees == 2);
        NiGlobalStringTable_FreeUnusedStrings();
        assert(!live);
    }
}
'''


def run():
    cl, env = find_msvc('x86')

    def native(path):
        return port_source((ROOT / path).read_text(encoding='latin1'), path, 'x86')

    with TemporaryDirectory(prefix='fnv-fixed-') as tmp:
        out = Path(tmp)
        for name in ('NiFixedString.h', 'NiGlobalStringTable.h'):
            (out / name).write_text(native('include/' + name), encoding='latin1')
        text = r'''
#include <cassert>
#include <cstdlib>
#define FNV_X86_EXTERNAL_FIXED_COPY
#include "NiFixedString.h"
#include "fnv_native_string_table.inl"
int live;
void* _NiMalloc_00aa1070(unsigned n) { ++live; return malloc(n); }
void _NiFree_00aa10f0(void* p) { --live; free(p); }
'''
        text += definition(source('src/fallout_shared/modelloader.cpp'), GET) + '\n'
        swap = source('src/fallout_shared/tesmodeltextureswap.cpp')
        text += definition(swap, COPY) + '\n'
        text += definition(swap, 'int NiFixedString::IsNotEmpty() const') + '\n'
        text += definition(native(MAIN + 'nifixedstring.inl'), ASSIGN) + '\n'
        # Run the actual map name assignments, lookup and clear loop without
        # constructing the renderer or the separately tested default property.
        maps, shutdown = source(TEXTURE), source(SHUTDOWN)
        assert maps.count(MAP_NAMES) == 1 and 'DAT_011f49b0' not in shutdown
        text += '#include <cstring>\n'
        text += definition(source('src/gamebryo2.2/corelibs/nisystem/console/nisystem.cpp'), 'int NiStricmp(') + '\n'
        text += definition(shutdown, 'inline void NiFixedString::Clear()') + '\n'
        text += 'struct NiTexturingProperty { static NiFixedString ms_kTextureMapNames[10]; static void InitNames(); };\n'
        text += MAP_NAMES + '\n'
        init = definition(maps, 'void NiTexturingProperty::InitializePoint3()')
        text += 'void NiTexturingProperty::InitNames() {\n' + init[init.index('    ms_kTextureMapNames[0]'):] + '\n'
        clear = definition(shutdown, 'void NiTexturingProperty__SDMShutdown()')
        text += 'void ClearNames() {\n' + clear[clear.index('    for (auto& name'):] + '\n'
        text += definition(maps, 'inline bool MapNameEqual(') + '\n'
        text += definition(maps, 'bool FindTextureMapIndexByName(') + '\n'
        effect = source(EFFECT)
        text += '''
struct NiTextureEffect {
    static void InitializePoint3();
    static void ShutdownNames();
protected:
    static NiFixedString ms_kTextureEffectNames[4];
};
'''
        text += effect[effect.index('NiFixedString NiTextureEffect::ms_kTextureEffectNames'):
                       effect.index('extern int NiTextureEffect_ms_RTTI;')]
        text += definition(effect, 'void NiTextureEffect::ShutdownNames()') + '\n'
        text += definition(effect, 'struct TexTypeAccess : NiTextureEffect') + ';\n'
        text += definition(effect, 'bool FixedSame(') + '\n'
        text += definition(effect, 'bool FindTexTypeIndex(') + '\n'
        manager = source(ANIMATION + 'niactormanager.cpp')
        anim = source(ANIMATION + 'nianimationsdm.cpp')
        assert anim.count('ActorManagerPacket::NiActorManager__SDMInit();') == 1
        assert anim.count('ActorManagerPacket::NiActorManager__SDMShutdown();') == 1
        (out / 'niactormanager_packet.h').write_text(
            native(ANIMATION + 'niactormanager_packet.h'), encoding='latin1')
        text += manager[manager.index('#include "niactormanager_packet.h"'):manager.index('struct NodeA2')]
        text += definition(source(MAIN + 'nistream.cpp'), 'void ActorManagerPacket::NiActorManager__SDMShutdown()') + '\n'
        shader = source(SHADERS)
        assert 'Pair::Pair()' not in source(STAGING)
        assert 'Pair::Pair()' not in source(SKIN)
        assert 'ms_uiShaderConstantMapEntryCount = 136;' in shader
        assert 'ms_uiConstantMapEntryCount = 25;' in shader
        text += shader_tables(native('include/NiShaderConstantMap.h'), shader)
        text += definition(source(DICT), 'struct InfoX') + ';\n'
        text += extra_data_tags()
        text += r'''
int main() {
    CheckShaderNames();
    CheckTags();
    ActorManagerPacket::NiActorManager__SDMShutdown();
    for (int i = 0; i < 2; ++i) {
        ActorManagerPacket::NiActorManager__SDMInit();
        ActorManagerPacket::NiActorManager__SDMInit();
        assert(live == 2);
        {
            NiFixedString end("end"), start("start");
            assert(live == 2);
            for (char* handle : {end.m_kHandle, start.m_kHandle})
                assert(StringRecord(handle)->refs == 2);
            ActorManagerPacket::NiActorManager__SDMShutdown();
            ActorManagerPacket::NiActorManager__SDMShutdown();
            NiGlobalStringTable_FreeUnusedStrings();
            for (char* handle : {end.m_kHandle, start.m_kHandle})
                assert(StringRecord(handle)->refs == 1);
        }
        NiGlobalStringTable_FreeUnusedStrings();
        assert(!live);
    }
    const char* effects[] = {"ProjectedLight", "ProjectedShadow", "EnvironmentMap", "FogMap"};
    for (unsigned keep = 0; keep < 4; ++keep) {
        NiTextureEffect::InitializePoint3();
        NiTextureEffect::InitializePoint3();
        assert(live == 4);
        unsigned id = 99;
        for (unsigned i = 0; i < 4; ++i) {
            auto& name = TexTypeAccess::Str(i);
            assert(!strcmp(name.m_kHandle, effects[i]));
            assert(StringRecord(name.m_kHandle)->refs == 1);
            assert(FindTexTypeIndex(name, id) && id == i);
        }
        {
            NiFixedString mixed("foGmaP"), missing("other");
            id = 99;
            assert(FindTexTypeIndex(mixed, id) && id == 3);
            assert(!FindTexTypeIndex(missing, id) && id == 3);
        }
        {
            NiFixedString held(TexTypeAccess::Str(keep));
            NiTextureEffect::ShutdownNames();
            NiTextureEffect::ShutdownNames();
            for (unsigned i = 0; i < 4; ++i) assert(!TexTypeAccess::Str(i).m_kHandle);
            NiGlobalStringTable_FreeUnusedStrings();
            assert(live == 1 && StringRecord(held.m_kHandle)->refs == 1);
            assert(!strcmp(held.m_kHandle, effects[keep]));
        }
        NiGlobalStringTable_FreeUnusedStrings();
        assert(!live);
    }
    const char* expected[] = {"Base", "Dark", "Detail", "Gloss", "Glow", "Bump",
                              "Normal", "Parallax", "Decal", "Shader"};
    auto& names = NiTexturingProperty::ms_kTextureMapNames;
    static_assert(sizeof(names) == 40);
    for (int round = 0; round < 2; ++round) {
        NiTexturingProperty::InitNames();
        NiTexturingProperty::InitNames();
        assert(live == 10);
        for (unsigned i = 0; i < 10; ++i) {
            assert(!strcmp(names[i].m_kHandle, expected[i]));
            assert(StringRecord(names[i].m_kHandle)->refs == 1);
            unsigned id = 99;
            assert(FindTextureMapIndexByName(&names[i], &id) && id == i);
        }
        {
            NiFixedString mixed("pArAlLaX"), missing("NotAMap"), kept(names[0]);
            unsigned id = 99;
            assert(FindTextureMapIndexByName(&mixed, &id) && id == 7);
            assert(!FindTextureMapIndexByName(&missing, &id) && id == 7);
            ClearNames();
            ClearNames();
            for (auto& name : names) assert(!name.m_kHandle);
            NiGlobalStringTable_FreeUnusedStrings();
            assert(live == 3 && StringRecord(kept.m_kHandle)->refs == 1);
            assert(!strcmp(kept.m_kHandle, "Base"));
        }
        NiGlobalStringTable_FreeUnusedStrings();
        assert(!live);
    }
    {
        InfoX info;
        assert(!info.m_08.a && !info.m_08.b);
        info.m_08.b=7;
        InfoX other(info);
        assert(!other.m_08.a && other.m_08.b==7);
        NiShaderConstantMap::ShaderConstantMapEntry shader[136], constants[25];
        for (auto& e : shader) assert(e.m_uiConstantID==0 && !e.m_kConstantName.IsNotEmpty());
        for (auto& e : constants) assert(e.m_uiConstantID==0 && !e.m_kConstantName.IsNotEmpty());
        assert(!live);
        shader[135].m_kConstantName="projection";
        constants[24].m_kConstantName="projection";
        assert(live==1 && StringRecord(shader[135].m_kConstantName.m_kHandle)->refs==2);
    }
    NiGlobalStringTable_FreeUnusedStrings();
    assert(!live);
    {
        NiFixedString empty;
        NiFixedString copy(empty);
        assert(!copy.IsNotEmpty() && !static_cast<const char*>(copy));
        const char* name = "Vault";
        NiFixedString a(name);
        char* handle = a.m_kHandle;
        NiFixedString b(a);
        assert(static_cast<const char*>(b)==handle && StringRecord(handle)->refs==2);
        assert(&a.operator=(static_cast<const char*>(handle)) == &a);
        assert(StringRecord(handle)->refs==2);
        b = name;
        assert(StringRecord(handle)->refs==2 && b.m_kHandle==handle);
        b = "Door";
        assert(StringRecord(handle)->refs==1 && live==2);
        FnvAssignFixedString(b, nullptr);
        assert(!b.IsNotEmpty());
        NiGlobalStringTable_FreeUnusedStrings();
        assert(live==1 && StringRecord(handle)->refs==1);
    }
    NiGlobalStringTable_FreeUnusedStrings();
    assert(!live);
}
'''
        cpp = out / 'fixed.cpp'
        cpp.write_text(text, encoding='ascii')
        for opt in ('Od', 'O2'):
            image = out / (opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + tmp, '/I' + str(ROOT / 'tools/x64'), '/FI' + str(ROOT / 'tools/x64/fnv_x64.h'),
                            str(cpp), '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=tmp, env=env, check=True)
            try:
                subprocess.run([image], cwd=tmp, env=env, check=True, timeout=20)
            finally:
                release_image(image, timeout=240)
            print(f'Win32 /{opt}: TES tags, texture names, shader entries, dictionary words, fixed string copy, borrow, self-assignment and purge passed')


if __name__ == '__main__':
    run()
