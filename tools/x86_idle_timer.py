"""Connect the Win32 frame loop to the real game timer and physics clock."""
from x86_doors import block, edit


TIMER = '''// @fnv 0x0086f260
void MainLoop::TESMain_OnIdle_UpdateTimer()
{
    static_assert(offsetof(GameTimerRecord, bUseGlobalTimeMultiplierTarget) == 0x1c);
    static_assert(offsetof(GameTimerRecord, fDelta) == 0xc);
    ::g_timeGlobal.bUseGlobalTimeMultiplierTarget = *::g_011dedbc.Bool();
    if (!FnvFrame::MenuMode)
        GameTimerRecord::UpdateGlobalTimeMultiplier();
    ::g_timeGlobal.Update();
    ::DAT_011afe60 = *::FnvGame::Float807.Float();
    const bool vats = ::DAT_011f2250.eMode == 4;
    const bool quick = ::Main_GetSceneIsComplex() != 0;
    ::bhkWorld_SetDeltaTime(::g_timeGlobal.fDelta, quick, vats);
    ::BSShaderManager_UpdateTimers();
    // The PC reads menu mode and the timer again after the shader callbacks.
    if (FnvFrame::MenuMode)
        ::DAT_011dea30 = 0.0f;
    else
    {
        const double delta = ::g_timeGlobal.fDelta;
        ::DAT_011dea30 = static_cast<float>(delta * *::g_011c5724.Float());
    }
}

'''


def idle_timer(text, relative):
    if relative == 'src/generated/global_object_initializers.cpp':
        return edit(text, 'GlobalObject_0045cf30 g_011dedbc(g_011dedbc_arg0, 1);\n', '')
    if relative == 'src/staging/blk_00c60000_o2.cpp':
        return edit(text, 'extern bool DAT_01267b4c;', 'bool DAT_01267b4c = false;')
    if relative == 'src/fallout/interface/menus/hudmainmenu.cpp':
        text = block(text, 'struct FUN_00aa4ee0_shell : public GameTimerRecord\n',
                     '// @fnv 0x00aa4ee0',
                     'extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);\n'
                     'extern float DAT_011ac3a0;\n\n')
        text = edit(text, 'void FUN_00aa4ee0_t::BSTimer_Update(unsigned int aiTime)',
                    'void GameTimerRecord::Update(unsigned int aiTime)')
        return edit(text, 'if (fClamp != _gModifierZero)', 'if (fClamp != 0.0)')
    if relative == 'src/fallout/misc/main.cpp':
        text = block(text, 'namespace fnv_0086f260 {', 'float DAT_011f940c[4];',
                     'unsigned char __cdecl Main_GetSceneIsComplex();\n'
                     'void __cdecl bhkWorld_SetDeltaTime(float, bool, bool);\n\n')
        # 00525420 reads the byte updated by 005D4A30 and 0086F685.
        text = edit(text, 'extern unsigned char DAT_011dea2a;', 'unsigned char DAT_011dea2a = 0;')
        text = edit(text, 'bool __cdecl Main_GetSceneIsComplex();\n', '')
        text = edit(text, 'bool Main_GetSceneIsComplex();\n', '')
        return edit(text, '// @fnv 0x0086e650', TIMER + '// @fnv 0x0086e650')
    return text
