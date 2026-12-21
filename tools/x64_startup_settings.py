"""Migrate the startup settings from address-based wrappers to real objects."""

import re
from pathlib import Path


CATALOG_NAMES = '|'.join(re.findall(r'(?m)^FNV_SETTING\(([0-9a-f]{8}),',
                                  Path(__file__).with_name('x64').joinpath('fnv_settings_catalog.inl')
                                  .read_text(encoding='ascii')))


def port_main_settings(prefix, body):
    prefix = re.sub(r'(?m)^extern Setting86 [^;]+;\n', '', prefix)
    prefix = re.sub(r'\bstruct Setting86\n\{[^{}]+?\};\n', '', prefix)
    prefix = prefix.replace('extern GlobalObject2_0040c150 g_011c3ea4;', '')
    prefix = prefix.replace('extern GlobalObject_0045cfe0 g_011c3ea4;', '')
    prefix = re.sub(r'(?m)^Receiver86\* __cdecl (?:SettingT_RegSettingCollection_QCollection|'
                    r'SettingT_RendererSettingCollection_GetCollection|FUN_004de490)\(\.\.\.\);\n', '', prefix)
    body = body.replace('SettingT_RegSettingCollection_QCollection()->j_ReadSettingsFromFile_SettingCollection_VSetting_QEAA_NPEBD_Z',
                        'FnvStartup::ReadRegistrySettings')
    body = body.replace('SettingT_RendererSettingCollection_GetCollection()->j_ReadSettingsFromFile_SettingCollection_VSetting_QEAA_NPEBD_Z',
                        'FnvStartup::RendererSettings().j_ReadSettingsFromFile_SettingCollection_VSetting_QEAA_NPEBD_Z')
    body = body.replace('FUN_004de490()->SettingCollection_Setting_WriteSettingsToFile(FUN_004de490()->FUN_00717e50());',
                        'FnvStartup::WritePreferences();')
    return prefix, body


def port_settings(source, path):
    if path == 'include/Setting.h':
        return source.replace('    Setting(const char* key, char* value);',
                              '    Setting(const char* key, char* value);\n    Setting(const char* key, const char* value);')
    if path == 'include/SettingCollectionList.h':
        return source.replace('    BSSimpleList<T*>* Next(BSSimpleList<T*>* position);',
                              '''    BSSimpleList<T*>* Next(BSSimpleList<T*>* position);
    SettingCollectionList(const SettingCollectionList&) = delete;
    SettingCollectionList& operator=(const SettingCollectionList&) = delete;

protected:
    BSSimpleList<T*>* m_settings;
''')
    if path == 'include/INISettingCollection.h':
        return source.replace('    unsigned char unk04[272];\n\n'
                              '    void j_ReadSettingsFromFile_SettingCollection_VSetting_QEAA_NPEBD_Z(const char*);',
                              '''    void j_ReadSettingsFromFile_SettingCollection_VSetting_QEAA_NPEBD_Z(const char*);
    bool WriteSettingsToFile(const char*);
    const char* FilePath() const noexcept { return m_path; }

private:
    char m_path[260]{};
    bool m_open = false;
    bool m_writable = false;
    bool SetFilePath(const char*);

public:''')
    if path == 'src/bsmain/setting_h_unit.cpp':
        # Keep the original manifest's settings unit as the owner.
        return '#include "fnv_settings.cpp"\n'
    if path == 'src/generated/setting_eh_initializers.cpp':
        # Only replace migrated Audio and Menu entries. Adjacent, unported options
        # and other modules' registration paths stay untouched.
        return re.sub(r'(?m)^Setting_\w+ g_(?=011f(?:6[de]|3[34]))(?:' + CATALOG_NAMES + r')\([^;\n]*;\n', '', source)
    if path == 'src/staging/blk_00620000_od.cpp':
        return source.replace('INIPrefSettingCollection::INIPrefSettingCollection()\n{}', '')
    if path == 'src/generated/global_object_initializers_o2_od_variant.cpp':
        return re.sub(r'(?m)^template <>\nSettingT<INIPrefSettingCollection>::~SettingT\(\)\n\{[^{}]*\}', '', source)
    if path == 'src/staging/blk_00c20000_od_ob1_variant.cpp':
        return re.sub(r'(?m)^inline unsigned\* Setting::GetPtr\(\)\n\{[^{}]*\}\n'
                      r'inline unsigned Setting::GetUInt\(\)\n\{[^{}]*\}\n', '', source)
    if path == 'src/bsmenu/tileimage.cpp':
        return re.sub(r'(?m)^inline const char\* Setting::GetString\(\)\n\{[^{}]*\}\n', '', source)
    if path == 'src/fallout/ai/processlists.cpp':
        return re.sub(r'(?m)^bool\* Setting::Bool\(\)\n\{[^{}]*\}\n', '', source)
    if path.startswith('src/generated/global_object_initializers') and path.endswith('.cpp'):
        # These rows were originally synthetic 4-byte C++ stand-ins.
        return re.sub(r'(?m)^GlobalObject\w+ g_(?:' + CATALOG_NAMES +
                      r')\([^;\n]+;\n', '', source)
    if path == 'src/bscore/bsrandom.cpp':
        source = source.replace('extern ProcessLists g_011c77b4;', 'extern Setting g_011c77b4;')
        return '#include "Setting.h"\n' + source.replace('return *g_011c77b4.GetLifeStateControlFlag();',
                                                         'return g_011c77b4.GetBoolValue();')
    if path == 'src/fallout_shared/pathfinding/pathfind.cpp':
        # PC 0x006d0870 reads these three initialized INI settings,
        # rounds each degree conversion to float, then calls NiCos.
        start = source.index('extern SettingT_GameSettingCollection_ g_011f2af8, g_011f2b04, g_011f2ba8;')
        end = source.index('float __cdecl NiCos(float);', start)
        source = source[:start] + '''// Shared with the detailed actor avoidance code.
float DAT_011a5cf4, DAT_011a5cf8, DAT_011a5cfc;
namespace {
constexpr double kAvoidanceDegreesToRadians = 0.01745329238474369; // PC 0x01023128
}
''' + source[end:]
        source = re.sub(r'(g_011f2(?:ba8|af8|b04))\.Float\(\)->f \* DAT_01023128',
                        r'static_cast<float>(*::\1.Float() * kAvoidanceDegreesToRadians)', source)
        return '#include "fnv_setting_globals.h"\n' + source
    if path == 'src/fallout/ai/movement/detailedactorpathhandler.cpp':
        # This reconstructed function declares the same globals inside its
        # own namespace. Read the globals written by Pathing_Init.
        for name in ('DAT_011a5cf4', 'DAT_011a5cfc'):
            source = source.replace(f'extern float {name};\n', '')
            source = source.replace(f'fCosThreshold = {name};', f'fCosThreshold = ::{name};')
        return 'extern float DAT_011a5cf4, DAT_011a5cfc;\n' + source
    if path == 'src/fallout/misc/main.cpp':
        # Main::InitTES must read the same settings the INI loader updates.
        start = source.index('struct InitSetting\n')
        end = source.index('struct FileInit\n', start)
        source = source[:start] + source[end:]
        source = source.replace('InitSetting* plugins3[10]', 'Setting* plugins3[10]')
        source = source.replace('g_011dee60.Value()', '*g_011dee60.Int()')
        # All WinMain/frame/shutdown checks must observe the same setting object.
        source = re.sub(r'(?m)^extern (?:GlobalObject2_0040c150|GlobalObject_0045cfe0) g_011c3ea4;\n', '', source)
        source = source.replace('extern Service DAT_011c3ea4;', '')
        source = source.replace('extern ViewNode DAT_011c3ea4;', '')
        source = source.replace('extern Options86 DAT_011deecc, DAT_011dee00, DAT_011c3ea4;',
                                'extern Options86 DAT_011deecc, DAT_011dee00;')
        source = source.replace('DAT_011c3ea4.Setting_Int()', '::g_011c3ea4.Int()')
        return '#include "fnv_startup_settings.h"\n#include "fnv_setting_globals.h"\n' + source
    if path == 'src/staging/blk_00860000_od.cpp':
        source = source.replace('extern Setting DAT_011c3ea4;', '')
        source = source.replace('DAT_011c3ea4.Setting_Int()', '::g_011c3ea4.Int()')
        return '#include "fnv_setting_globals.h"\n' + source
    if path == 'src/fallout_shared/renderer.cpp':
        # Promote only call sites whose generated initializer/key was verified.
        names = CATALOG_NAMES
        source = re.sub(r'(?m)^extern (?:Setting\w*|RendererSetting) (?:DAT|g)_(?:' + names + r');\n', '', source)
        source = re.sub(r'(?<![:\w])(?:DAT|g)_(' + names + r')\b', r'::g_\1', source)
        source = re.sub(r'(::g_\w+)\.Setting_SetValueB\(0\)', r'*(\1.Bool()) = false', source)
        source = re.sub(r'\*(::g_\w+)\.Bool\(\)', r'*\1.Bool()', source)
        # One owner for the native string allocator and lifetime.
        a = source.index('Setting& Setting::SetStringAndPromoteKeyOwnership')
        # Keep the shared renderer declarations following the obsolete method.
        b = source.index('\n}\n', a) + 3
        source = source[:a] + source[b:]
        return '#include "fnv_setting_globals.h"\n' + source
    return source
