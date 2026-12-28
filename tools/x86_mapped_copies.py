"""Win32 variant definitions with identical bodies, code and relocations."""
from hashlib import sha256

from x86_curve_owners import definition
from x86_doors import edit


# Pin the variant body so an independently changed implementation must
# be reviewed. Each corresponding mapped owner stays in the native build.
COPIES = {
    # 0x00c7d480 owned by actor_o2_variant.cpp
    'src/fallout/ai/actor_o2_variant_gs_nogs_variant.cpp': (
        'void FUN_00c7d480_cls::UpdateFields_00c7d480(',
        '6b3f085525b663f1ab6845c11563755a3984f6cc3f1ab023a322b8725f9b0eff'),
    # 0x00c7d480 owned by actor_o2_variant.cpp
    'src/fallout/ai/actor_o2_variant_od_oy_noo2_variant.cpp': (
        'void FUN_00c7d480_cls::UpdateFields_00c7d480(',
        '6b3f085525b663f1ab6845c11563755a3984f6cc3f1ab023a322b8725f9b0eff'),
    # 0x00593030 owned by bgstextureset.cpp
    'src/fallout_shared/bgstextureset_iso_variant.cpp': (
        'void Owner::BGSTextureSet_SetTexturePath(',
        '64d35ef24a33de945a092f914bf9e19bafe4f1129657a1c7bc29b35bfe34e64c'),
    # 0x0064a290 owned by nikeybasedinterpolator.cpp
    'src/gamebryo2.2/corelibs/nianimation/nikeybasedinterpolator_o2_variant.cpp': (
        'bool NiQuaternion::operator!=(',
        'b34ef0c9c50df1e859767692dfebdf6549124570bc9836f9d286bbcfcdf4d6fb'),
    # 0x00dbc640 owned by hkdataobjectnative.cpp
    'src/havok/common/serialize/data/native/hkdataobjectnative_gs_ehsc_nogs_noehsc_variant.cpp': (
        'FUN_00dbc640_class* FUN_00dbc640_class::FUN_00dbc640(',
        'd8b9777aae2feca39b37ec9b902ebadbb16f1027e650957981dc58c324c12879'),
    # 0x00e49290 owned by hkpconvexpiecemeshshape.cpp
    'src/havok/physics/collide/shape/deprecated/convexpiecemesh/hkpconvexpiecemeshshape_gs_ehsc_nogs_noehsc_variant.cpp': (
        'int FUN_00e49290_Class::hkpConvexPieceMeshShape_getCollisionFilterInfo(',
        '9389c98d229ea793557725e8724d884c6e2f79b5cfd65a72aa5184d7cb6f9458'),
    # 0x00e07040 owned by hkpmoppdefaultassembler.cpp
    'src/havok/physics/internal/collide/mopp/builder/assembler/hkpmoppdefaultassembler_gs_ehsc_nogs_noehsc_variant.cpp': (
        'int __stdcall hkpMoppDefaultAssembler_calcRescaleBits(S_00e07040_A*',
        '590e14d7579deb54f74407bbe0a1ce8093defcd11542f312ac17967623574122'),
    # 0x00e07040 owned by hkpmoppdefaultassembler.cpp
    'src/havok/physics/internal/collide/mopp/builder/assembler/hkpmoppdefaultassembler_rtm_variant.cpp': (
        'int __stdcall hkpMoppDefaultAssembler_calcRescaleBits(S_00e07040_A*',
        '590e14d7579deb54f74407bbe0a1ce8093defcd11542f312ac17967623574122'),
    # 0x0046ffd0 owned by blk_00460000_od.cpp
    'src/staging/blk_00460000_od_rtti_variant.cpp': (
        'void __thiscall FUN_0045d930_class::SetVtableAndProcessState_0046ffd0(',
        '9c33526ab3157f1d67a205987fd74a831c49d117edde821593fbf3ed6db386dd'),
    # 0x00d6ae50 owned by blk_00d60000_od_o2_nood_variant.cpp
    'src/staging/blk_00d60000_od_o2_nood_variant_rtm_variant.cpp': (
        'const char* getVtablehkpConstraintInstance(',
        '0a4e93f7acf1a78dab14f6fdbcd5969aea7547acf216eb7c6e345290dc152a3f'),
}


# Compiler-equivalent local helpers (including base ctors/dtors). The
# emitted vtable references and their targets agree with the owner.
HELPERS = (
    # Owner: niquattransform_h_unit.cpp
    ('src/gamebryo2.2/corelibs/nianimation/nilookatinterpolator.cpp',
     'inline bool NiQuatTransform::IsInvalid()',
     '7322f8c89fe9bc76d285babecbd30d71a61cf1d12e9b1c9dc1eb046796a87bc2'),
    # Owner: bgsprimitive.cpp
    ('src/gamebryo2.2/corelibs/nimain/nigeometrydata.cpp',
     '__declspec(noinline) inline bool NiColorA::operator!=(',
     'e10967c790f9a54fb5f8834bd5022f9e262b38359e375aa2786e16d0c589b4af'),
    # Owner: bsstrippsysdata.cpp
    ('src/gamebryo2.2/corelibs/niparticle/nipsysdata_o2_variant.cpp',
     'NiPSysData::NiPSysData() throw()',
     '73c41c43e310d47251df592d4cc3fcc262bdeb964a12e933c6ce48244618bac5'),
    # Owner: niskinpartition_decl_variant.cpp
    ('src/gamebryo2.2/corelibs/nimain/niskinpartition_noehsc_variant.cpp',
     'S_00a82050_Base::~S_00a82050_Base()',
     '889829ee2e9aa29ae325b7c800236b8b57e5f4569fc01c60b71ef4ac71e050d7'),
    # Owner: blk_00420000_od.cpp
    ('src/staging/blk_00420000_od_rtti_variant.cpp',
     'NavMeshArr::~NavMeshArr()',
     '5b93debc0995503298ffdf68faacca29c2ab3efaab451adfcb19feb08ef2c924'),
    # Owner: blk_00420000_od.cpp
    ('src/staging/blk_00420000_od_rtti_variant.cpp',
     'NiSpawnBase::NiSpawnBase()',
     'b6e02e1250b13c5d98950e684f8bf919937ef117c924f6a2dfefd4ae9e150c05'),
    # Owner: blk_006e0000_od.cpp
    ('src/staging/blk_006e0000_od_iso_variant.cpp',
     'FUN_006f4640::~FUN_006f4640()',
     '9efd0c774a2a20cce7768f67daefcb0b9bb713622c31d99f434b405e379cc03d'),
)


def mapped_copies(text, path):
    if path == 'src/bsmenu/tiletext.cpp':
        text = edit(text, definition(text, 'inline Font* FontManager::GetFont('), '')
        return edit(text, 'data ? data->GetFont(entry) : 0', 'data ? data->pFont[entry] : 0')
    if path == 'src/bsmenu/tileimage.cpp':
        text = edit(text, definition(text, 'inline NiPoint2::NiPoint2('), '')
        for i in range(4):
            dest = f'extraBuffer_tjnslw[{i}]'
            u, v = i // 2, i % 2
            text = edit(text, f'{dest} = NiPoint2({u}.0f, {v}.0f);',
                        f'{dest}.x = {u}.0f; {dest}.y = {v}.0f;')
        return text
    if path in ('src/fallout_shared/bgsprimitive_ob1_variant.cpp',
                'src/gamebryo2.2/corelibs/nianimation/nitexturetransformcontroller.cpp'):
        # These callers can use 452DC0 directly, unlike standalone BSMenu.
        return edit(text, definition(text, 'inline NiPoint2::NiPoint2('), '')
    if path == 'src/bsmenu/font.cpp':
        # A19D4B / A19D7C index the eight fonts without a call to 5BD5C0.
        text = edit(text, 'inline Font* FontManager::GetFont(int index) { return pFont[index]; }',
                    'static_assert(offsetof(FontManager, pFont) == 0 && sizeof(FontManager::pFont) == 32);')
        text = edit(text, 'FontMgrInstance()->GetFont(pItem->m_iType)',
                    'FontMgrInstance()->pFont[pItem->m_iType]', 2)
        # A142D0, A14650 and A1A800 store consecutive pairs. Evaluate
        # both coordinates before writing, including scaled UVs.
        text = edit(text, 'inline NiPoint2::NiPoint2(float fX, float fY) { x = fX; y = fY; }',
                    '''static_assert(sizeof(NiPoint2) == 8 && offsetof(NiPoint2, y) == 4);
static void SetFontUV(NiPoint2& point, float u, float v)
{
    point.x = u;
    point.y = v;
}''')
        for array, copies in (('pUVsA', 1), ('texCoords2', 1), ('pkUVs5', 2)):
            for i in range(4):
                dest = f'{array}[{i}]'
                text = edit(text, dest + ' = NiPoint2(', 'SetFontUV(' + dest + ', ', copies)
        return text
    if path == 'src/bsmenu/tile_ob1_variant.cpp':
        # A0B110 copies the three fields of the AD7550 result into a
        # throwaway local for Play(false). AD8830 never keeps its address.
        # The mapped ctor and assignment stay in ExtraDataList and ListBox.
        text = edit(text, definition(text, 'inline BSSoundHandle::BSSoundHandle()'),
                    '''static_assert(sizeof(BSSoundHandle) == 12);
static_assert(offsetof(BSSoundHandle, iSoundID) == 0);
static_assert(offsetof(BSSoundHandle, bAssumeSuccess) == 4);
static_assert(offsetof(BSSoundHandle, eState) == 8);''')
        text = edit(text, definition(text, 'inline BSSoundHandle& BSSoundHandle::operator=('), '')
        text = edit(text, '    BSSoundHandle soundHand;\n', '')
        return edit(text, '''soundHand = static_cast<TileAudio*>(GetAudio())->GetSoundHandleByEditorID(strSoundName, 0x121);
        soundHand.Play(false);''',
                    'static_cast<TileAudio*>(GetAudio())->GetSoundHandleByEditorID(strSoundName, 0x121).Play(false);')
    if path == 'src/bsmenu/debugtext_ob1_variant.cpp':
        # Keep the local component comparison without exporting a second
        # 4A4CC0 or making the menu library depend on BGSPrimitive.
        text = edit(text, '''inline bool NiColorA::operator==(const NiColorA& rhs) const {
    return r == rhs.r && g == rhs.g && b == rhs.b && a == rhs.a;
}''', '''static bool SamePrintColor(const NiColorA& lhs, const NiColorA& rhs) {
    return lhs.r == rhs.r && lhs.g == rhs.g && lhs.b == rhs.b && lhs.a == rhs.a;
}''')
        return edit(text, 'slots[slotX].color==pending[i]->source->color',
                    'SamePrintColor(slots[slotX].color, pending[i]->source->color)')
    if path == 'src/gamebryo2.2/corelibs/nimain/niscreentexture.cpp':
        # A95660 calls 4A4C90, which negates 4A4CC0.
        return edit(text, '''__declspec(noinline) bool NiColorA::operator!=(const NiColorA& other) const
{
    return !(r == other.r && g == other.g && b == other.b && a == other.a);
}''', '')
    if path == 'src/staging/blk_00c60000_od_ob1_variant.cpp':
        # All three calls in C60B20 actually target A69720.
        text = edit(text, 'extern const char str_0109c360[];', '')
        return edit(text, definition(text, 'inline char* NiColorA::GetViewerString('), '')
    if path == 'src/gamebryo2.2/corelibs/nimain/nicolor.cpp':
        # A696C0 and A69720 allocate prefix length + 34 / 36 via AA1070.
        return edit(text, '_NiMalloc(', '_NiMalloc_00aa1070(', 4)
    for variant, signature, digest in HELPERS:
        if variant == path:
            body = definition(text, signature)
            if sha256(body.encode()).hexdigest() != digest:
                raise ValueError(f'Changed local helper: {path}: {signature}')
            text = edit(text, body, '')
    if path in COPIES:
        signature, digest = COPIES[path]
        body = definition(text, signature)
        if sha256(body.encode()).hexdigest() != digest:
            raise ValueError(f'Changed variant definition: {path}: {signature}')
        return edit(text, body, '')
    return text
