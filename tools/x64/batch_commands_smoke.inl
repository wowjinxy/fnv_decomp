// Boundary fixtures for the production 00B64020 registration callback.
bool __cdecl ProcessCommands(void*, void*, void*, void*, void*);
static void CheckList(const BSBatchRenderer__PassList&, std::initializer_list<Pass*>);

namespace CommandTest {
static RSSettings settings;
static RSCommandList regular, extra;
static RSCommand* prepass;
static RSNode pixel, vertex;
static RSEffect effect;
static bool changeMode;
static unsigned draws, step;
}
RSCommandList* RSPacket::GetCommands(void*, unsigned mask, unsigned* count, int mode, void* receiver, int flag)
{
    assert(mask == DAT_011f91d8 && !*count && mode == 19 && receiver == &CommandTest::settings && flag == 1);
    return &CommandTest::regular;
}
RSCommandList* RSPacket::GetExtraCommands()
{
    if (CommandTest::changeMode)
        CommandTest::settings.m_bAlt = false;
    return &CommandTest::extra;
}
RSCommand* RSPacket::GetCommand(void*) { return CommandTest::prepass; }

struct BSShaderManager {
    static RSEffect* GetShader(unsigned id) {
        assert(id == 1 && !CommandTest::step++);
        return &CommandTest::effect;
    }
};
void ShadowLightShader_EnableConstantsForPass(unsigned id, unsigned reserved)
{
    assert(id == 91 && !reserved && CommandTest::step++ == 1);
}
void RSNode::Update()
{
    using namespace CommandTest;
    assert(step == 2 ? this == &pixel : step == 3 && this == &vertex);
    ++step;
}
void BSShaderAccumulator_RenderPassImmediately(Pass* pass, unsigned id)
{
    assert(pass == CommandTest::extra.m_ppItems[0] && id == 91 && CommandTest::step++ == 4);
}
struct Recorder : BSBatchRenderer {
    unsigned last = 0;
    void AddPassToGroup(Pass* pass, unsigned id) override {
        assert(pass && (!id || id == pass->m_usShaderPassType));
        last = id;
        ++CommandTest::draws;
    }
};

static void CheckCommands()
{
    using namespace CommandTest;
    RSResponse response{};
    RSPacket packet{};
    RSDirty dirty{};
    packet.m_pDirty = &dirty;
    auto submit = [&] { assert(ProcessCommands(&settings, nullptr, nullptr, &packet, &response)); };
    settings.mode = 19;
    settings.m_bSkipShadow = true;
    response.m_iType = 13;
    submit(); // No access to groups or property when the shader is skipped.
    response.m_iType = 1;

    Recorder batch;
    settings.m_apGroups[1] = &batch;
    settings.m_uiGroupCount = 2;
    BSBatchRendererIndex = 1;
    BSBatchRenderer__GeometryGroup groups[17]{};
    for (auto& g : groups)
        g.m_ucEntryType = 1;
    for (unsigned i = 0; i != 13; ++i)
        batch.pGeometryGroupsA[i] = &groups[i];
    for (unsigned i = 0; i != 2; ++i)
    {
        batch.pAlphaGroupA[i] = &groups[13+i];
        batch.pCurrentAlphaGroup[i] = &groups[15+i];
    }

    NiGeometry geo{};
    Pass a{&geo, 66, false, 0, nullptr}, b{&geo, 67, false, 0, nullptr}, c{&geo, 91, false, 0, nullptr};
    Pass* items[] = {&a, &b, &c};
    regular = {nullptr, items, 0, 0, 1};
    extra = {nullptr, items+2, 0, 0, 1};
    auto list = [&](unsigned i) -> BSBatchRenderer__PassList& { return groups[i].PassTextureSlotCollection; };
    a.m_ucLightIndex = 1;
    settings.m_bLodTest = true;
    settings.m_iLodLevel = 10;
    submit();
    CheckList(list(14), {&a}); // fallback bound z=0
    Bound bound{{10}};
    geo.bound = &bound;
    submit();
    CheckList(list(13), {&a}); // equality is not below
    dirty.m_uiCurrentValue = packet.m_uiStamp = 42;
    batch.iGroupingAlphas = 1;
    batch.bAlphaGroupZPrePass = true;
    submit();
    assert((packet.m_uiValue1 & 0x200) && !dirty.m_uiCurrentValue && !packet.m_uiStamp);
    CheckList(list(15), {&a});
    dirty.m_uiCurrentValue = packet.m_uiStamp = 42;
    bound.m_kCenter.z = 9;
    submit();
    assert(dirty.m_uiCurrentValue == 42 && packet.m_uiStamp == 42);
    CheckList(list(16), {&a});

    a.m_ucLightIndex = b.m_ucLightIndex = 4;
    regular.m_uiCount = 2;
    submit();
    CheckList(list(2), {});
    settings.m_bDecals = true;
    submit();
    CheckList(list(2), {&b, &a});
    auto* saved = list(2).pHead;
    list(2).Reset();
    batch.DispatchToSlot(&a, 2, false);
    batch.DispatchToSlot(&b, 2, false);
    CheckList(list(2), {&a, &b});
    assert(list(2).pHead == saved && groups[2].m_usPassCountLocal == 4);
    regular.m_uiCount = 1;
    for (unsigned i : {2u, 3u, 5u, 6u, 7u, 8u, 9u, 10u, 11u, 12u, 13u, 14u})
    {
        a.m_ucLightIndex = static_cast<unsigned char>(i);
        submit();
    }
    for (unsigned i : {0u, 1u, 3u, 6u, 8u, 9u, 10u})
        CheckList(list(i), {&a});
    assert(!CommandTest::draws);
    a.m_ucLightIndex = 15;
    a.m_usShaderPassType = 0;
    submit();
    assert(!CommandTest::draws);
    a.m_usShaderPassType = 66;
    submit();
    assert(CommandTest::draws == 1 && batch.last == 66);

    settings.m_bSubmitExtra = true;
    prepass = &b;
    a.m_ucLightIndex = 8;
    submit();
    CheckList(list(11), {&b});
    settings.m_bExtra = settings.m_bAlt = true;
    submit();
    assert((packet.m_uiFlags2 & 0x40) && CommandTest::draws == 2 && batch.last == 0);
    CheckList(list(12), {&b});
    changeMode = true;
    effect.m_pNode34 = &pixel;
    effect.m_pNode30 = &vertex;
    submit();
    assert(step == 5 && CommandTest::draws == 2);
    BSBatchRenderer__GeometryGroup child{};
    child.m_pGroupRenderer = &batch;
    child.DispatchPass(&a, false);
    assert(batch.last == 66 && CommandTest::draws == 3 && child.m_usPassCountLocal == 1);
    BSBatchRendererIndex = 0;
}
