"""PC grid attachment, collision placement and rigid body color records."""
from x86_doors import block, edit


def cell_placement(s, path):
    if path == 'include/TESObjectLAND.h':
        return edit(s, '    void Attach3D();', '    friend class GridCellArray;\n    void Attach3D();')
    if path == 'include/CellMopp.h':
        return edit(s, '''\
    bool PlaceGridObjects(bhkWorld* p1, const NiPoint3* pPos, int p3);
    void PlaceGridObjects(bhkWorld*, const Local::NiPoint3&, const NiQuaternion&);''',
                    '    bool PlaceGridObjects(bhkWorld*, const NiPoint3&, const NiQuaternion&);')
    if path == 'include/bhkWorld.h':
        s = edit(s, 'class hkpEntity;', 'class bhkWorldObject;\nclass hkpEntity;')
        return edit(s, '    hkArray<unsigned> DebugColorA;', '''\
    struct DebugColor { void* collidable; unsigned color; };
    hkArray<DebugColor> DebugColorA;
    void SetDebugObjectColor(bhkWorldObject*, unsigned);''')
    if path in ('src/fallout/ai/playercharacter.cpp', 'src/fallout/ai/playercharacter_gf_variant.cpp',
                'src/staging/blk_00940000_od.cpp'):
        # 95EE4C, 94A327 and 94C38C all call 621370, including removal.
        s = '#include "fnv_win32_camera_caster.h"\n' + s
        if path.endswith('/playercharacter.cpp'):
            s = block(s, 'struct C68E30Owner;\n', 'struct FUN_0078d900\n', '')
            s = edit(s, '    void CameraCaster_Add(int apWorld);\n', '')
            return edit(s, 'm_pHolder21c->CameraCaster_Add(FUN_008d6f30()->TESObjectCELL_GetbhkWorld());',
                        '''reinterpret_cast<FnvCellPhysics::CameraCaster*>(m_pHolder21c)->Add(
                reinterpret_cast<bhkWorld*>(FUN_008d6f30()->TESObjectCELL_GetbhkWorld()));''')
        if path.endswith('_gf_variant.cpp'):
            s = edit(s, '    void __thiscall CameraCaster_Add(int apWorld);\n', '')
            return edit(s, 'field21c->CameraCaster_Add(handle);',
                        'reinterpret_cast<FnvCellPhysics::CameraCaster*>(field21c)->Add(reinterpret_cast<bhkWorld*>(handle));')
        s = edit(s, '    void __thiscall CameraCaster_Add(int);\n', '')
        return edit(s, '    CameraCaster_Add(0);', '    reinterpret_cast<FnvCellPhysics::CameraCaster*>(this)->Add(nullptr);')
    if path == 'src/havok/unplaced/cellmopp.cpp':
        return s[:s.index('struct B006815c0\n')] + '#include "fnv_win32_cell_placement.inl"\n'
    if path == 'src/havok/common/visualize/serialize/hkobjectserialize.cpp':
        s = edit(s, 'void __cdecl ResizeAudioStream(void* mem, void* array, int sizeElem);\n', '')
        return block(s, 'struct C68E30PrimaryBase\n', 'namespace fnvc_adapt {',
                     '#include "fnv_win32_cell_colors.inl"\n\n')
    if path == 'src/staging/blk_00620000_od.cpp':
        s = block(s, 'struct FUN_00622730_S\n', '// @fnv 0x00622730', '#include "NiQuaternion.h"\n')
        return block(s, 'void __thiscall FUN_00622730_S::NiQuaternion_FromAngleAxisX(',
                     'struct FUN_00622870_Holder\n', '''\
void __thiscall NiQuaternion::FromAngleAxisX(float fAngle)
{
    NiSinCos_004169a0(static_cast<float>(fAngle * 0.5), m_fX, m_fW);
    m_fZ = 0.0f;
    m_fY = 0.0f;
}

''')
    if path == 'src/fallout_shared/gridcell.cpp':
        s = block(s, 'struct FUN_005535f0_shell\n', '// @fnv 0x004ba7d0', r'''static constexpr char str_010206c0[] = R"(D:\_Fallout3\Platforms\Common\Code\Fallout Shared\GridCell.cpp)";

''')
        s = edit(s, 'TESObjectLAND_Attach3D(pgc->pCell->GetLandscape());',
                 'pgc->pCell->GetLandscape()->Attach3D();')
        return edit(s, 'reinterpret_cast<FUN_005535f0_shell*>(pgc->pCell)->SetupMopp();',
                    'pgc->pCell->SetupMopp();')
    if path == 'src/fallout_shared/tesobjectcell.cpp':
        i = s.index('        NiTransform org;', s.index('void TESObjectCELL::SetupMopp()'))
        end = s.index('\n    }\n}', i)
        s = s[:i] + '''\
        NiPoint3 center;
        center.x = static_cast<float>(ix * 4096.0 + 2048.0);
        center.y = static_cast<float>(iy * 4096.0 + 2048.0);
        center.z = 0.f;
        pcm->PlaceGridObjects(pw, center, NiQuaternion(1.f, 0.f, 0.f, 0.f));''' + s[end:]
        s = edit(s, 'void __fastcall ResetCellMopp(CellMopp* mopp);\n', '', 2)
        s = edit(s, '            ResetCellMopp(pMopp);', '            pMopp->Kill();')
    elif path == 'src/fallout_shared/tesobjectcell_rtti2_variant.cpp':
        s = '#include "TESObjectCELL.h"\n' + s
    else:
        return s
    s = edit(s, '    void SetupMopp();\n', '')
    return edit(s, '    SetupMopp();', '    reinterpret_cast<::TESObjectCELL*>(this)->SetupMopp();')
