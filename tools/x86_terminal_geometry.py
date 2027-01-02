"""Win32 loaded-model map and the rendered terminal's static scene, not its button."""

from x86_doors import block, edit
from x86_media_access import GLOBALS, GLOBAL_HEADER

LOADER = 'src/fallout_shared/modelloader.cpp'
TERMINAL = 'src/fallout/interface/forenderedterminal.cpp'
MENU = 'src/fallout/interface/forenderedmenu.cpp'
RELEASE = 'src/staging/blk_007e0000_od.cpp'


LOAD = '''}  // namespace fnv_00447080

// @fnv 0x00447080
NiNode* ModelLoader::LoadFile(const char* path, int lod, bool prepare, bool suppressWarning,
                              bool faceGen, bool dontIncrement)
{
    using namespace fnv_00447080;
    {
        auto& table = Loaded::Get(*this);
        Loaded::Guard guard(table);
        if (auto* entry = table.Slot(path)) {
            Model* model = entry->model;
            if (!model->GetCombinedValue())
                Warning("MODELS: LoadFile retrieved model %s with a zero ref count", path);
            if (!dontIncrement) model->IncManualRefCount();
            return model->GetObject3D();
        }
    }

    // Do not hold a cache lock during synchronous IO or Finish (which
    // publishes back into this table). Keep the original queue call ABI.
    Model* model;
    {
        FUN_0043c6e0::FUN_0043c830 queued(const_cast<char*>(path), 0, lod, prepare, 0);
        SetFaceGenModel(&queued, faceGen);
        SetForceLoad(&queued, true);
        reinterpret_cast<FUN_0043ccf0_s*>(&queued)->QueuedModel_Run();
        reinterpret_cast<FUN_0043d180_s*>(&queued)->QueuedModel_Finish();
        model = queued.model;
    }
    if (!model) return nullptr;
    if (!dontIncrement) model->IncManualRefCount();
    return model->GetObject3D();
}

'''


def loader(text):
    text = block(text, '// Retained: include/Model.h', 'struct QueueKFListLocals',
                 '#include "fnv_win32_loaded_models.inl"\n\n')
    text = edit(text, '__declspec(dllimport) void __stdcall InitializeCriticalSection(void*);', '')
    text = edit(text, '    InitializeCriticalSection(apCriticalSection);',
                '    InitializeCriticalSection(static_cast<_RTL_CRITICAL_SECTION*>(apCriticalSection));')
    text = block(text, 'struct FUN_0043acb0_shell : public Model', 'namespace fnv_0043b1b0 {', '')
    text = block(text, 'struct FUN_00443190_shell : public Model', '// @fnv 0x004431b0', '')
    text = block(text, 'struct FUN_00445300_shell : public ModelLoader', 'void __cdecl MLSetFlag_16', '')
    text = block(text, 'void __cdecl MLSetFlag_16(unsigned char, void*);',
                 'struct FUN_004472a0_shell : public ModelLoader', '')
    text = block(text, 'void __cdecl SetFlag20(unsigned char, unsigned char*);', 'namespace fnv_00446a10 {', '')
    text = block(text, 'struct FUN_004472a0_shell : public ModelLoader', 'struct BGSAcousticSpace;', '')
    text = block(text, 'namespace fnv_00448920 {', 'struct FUN_00448a60_struct', '')
    text = block(text, 'struct FUN_0043b410_class\n', '// @fnv 0x0043c3b0', '')
    text = block(text, 'struct FUN_00447080_shell : public ModelLoader', 'namespace FUN_0043c6e0 {', '')
    text = edit(text, '    Flt model;\n    unsigned int pad2[5];',
                '    Model* model;\n    unsigned pad34[2];\n    unsigned char flags;\n    float distance;')
    text = block(text, 'struct FUN_00443ff0Class\n', 'struct FUN_0043ccf0_s\n', '''using PendingModel = FUN_0043c6e0::FUN_0043c830;
static_assert(sizeof(PendingModel) == 0x44);
static_assert(offsetof(PendingModel, model) == 0x30);
static_assert(offsetof(PendingModel, flags) == 0x3c);
static_assert(offsetof(PendingModel, distance) == 0x40);

// The four callers hold different partial views. Read/write just the
// byte at +3C; do not treat their vtables or ownership as interchangeable.
// @fnv 0x00443ff0 -> 44AFB0
static void SetFaceGenModel(void* task, unsigned char enabled)
{
    SetFlag20(enabled, static_cast<unsigned char*>(task) + offsetof(PendingModel, flags));
}

// @fnv 0x00447190 -> 44AF70
static void SetForceLoad(void* task, bool enabled)
{
    MLSetFlag_16(enabled, static_cast<unsigned char*>(task) + offsetof(PendingModel, flags));
}

''')
    text = block(text, 'struct FUN_00443190_s\n', 'namespace fnv_00447a40 {', LOAD)
    text = edit(text, '    void QueuedModel_SetFaceGenModel(bool abValue);\n', '')
    text = edit(text, '    void QueuedModel_SetFaceGenModel(unsigned char abValue);\n', '')
    text = edit(text, '    void SetFlag(bool);\n', '')
    text = edit(text, '((QPtr444*)&kNewTask)->Modelloader_GetReferencedThis()->QueuedModel_SetFaceGenModel(bFlagC);',
                'fnv_00447080::SetFaceGenModel(((QPtr444*)&kNewTask)->Modelloader_GetReferencedThis(), bFlagC);')
    text = edit(text, 'spNew->SetFlag(abFlag);', 'fnv_00447080::SetFaceGenModel(spNew.operator->(), abFlag);')
    text = edit(text, '((QNewFile*)sp)->QueuedModel_SetFaceGenModel(abFaceGenModel);',
                'fnv_00447080::SetFaceGenModel((QNewFile*)sp, abFaceGenModel);')

    # 0043D180 Finish: publish after fade setup. A lost insertion
    # replaces the queued reference with the already published model.
    text = block(text, 'struct Model43\n', '// Returns a NiPoint3 by value', '')
    text = block(text, 'struct Loader43\n', 'struct C43\n', '')
    text = edit(text, '    Ptr43 ptr;', '    NiPointer<Model> ptr;')
    text = edit(text, '    char pad1[20];\n    NiPointer<Model> ptr;',
                '    char pad1[12];\n    const char* path;\n    unsigned pad2;\n    NiPointer<Model> ptr;')
    text = edit(text, '    int FUN_0045cd60();', '')
    text = edit(text, '// Updates the fade node of the model',
                'static_assert(offsetof(C43, path) == 0x28 && offsetof(C43, ptr) == 0x30);\n'
                '// Updates the fade node of the model')
    text = block(text, '            if (!(*(Loader43**)&DAT_011c3b3c)->CallFoo(', '\n        }',
                 '''            if (!g_modelLoader->AddModel(path, ptr.m_pObject))
                g_modelLoader->FindModel(path, ptr);''')
    text = edit(text, 'ptr.Modelloader_GetReferencedThis()->NiObjectNET_GetControllers()',
                'reinterpret_cast<Obj43*>(ptr.m_pObject->GetObject3D())', 3)
    text = edit(text, 'ptr.Modelloader_GetReferencedThis()->Model_IncManualRefCount();',
                'ptr.m_pObject->IncManualRefCount();')
    text = edit(text, 'if (ptr.Modelloader_GetReferencedThis())', 'if (ptr.m_pObject)')
    text = edit(text, '    g_modelLoader->GetModel(acPath, spLoaded);',
                '    g_modelLoader->FindModel(acPath, spLoaded);')
    text = edit(text, 'g_pModelLoader->LoadModel(', 'g_modelLoader->FindModel(')
    text = block(text, 'struct RecursiveModelLoader\n', '// Recursively loads models', '')
    text = edit(text, 'void RecursiveModelLoader::LoadModelTree(', 'void ModelLoader::LoadModelTree(')
    text = block(text, '            Model* model = 0;\n            if (!models->Lookup(', '\n        }',
                 '''            auto& table = Loaded::Get(*this);
            bool cached;
            {
                Loaded::Guard guard(table);
                cached = table.Slot(form->model.GetPath()) != nullptr;
            }
            if (!cached && LoadFile(form->model.GetPath(), 0, true, false, false, false)) {
                Loaded::Guard guard(table);
                if (auto* found = table.Slot(form->model.GetPath()))
                    found->model->DecManualRefCount();
            }''')
    return text


def terminal_geometry(text, path):
    if path == LOADER:
        return loader(text)
    header = '#include "fnv_win32_terminal_geometry.h"\n'
    if path == GLOBAL_HEADER:
        return header + edit(text, 'extern GlobalObject_00633c90 g_011db63c;\n', '')
    if path == GLOBALS:
        return edit(text, 'GlobalObject_00633c90 g_011db63c(0);', 'NiPointer<NiNode> g_011db63c(0);')
    if path == RELEASE:
        text = block(text, '// pdb: class ModelLoader, size 0x30 (here 0x1)', '// @fnv 0x007ffe00',
                     header + '#include "fnv_model_loader.h"\n'
                     'const char FnvTerminal::Path[] = "Terminals\\\\TerminalInterface01.NIF";\n')
        return block(text, '    if ((unsigned int)g_011db63c)', '\n}', '''    if (FnvTerminal::Geometry())
        g_modelLoader->ReleaseModel(FnvTerminal::Path, true, 1);
    g_011db63c = nullptr;''')
    if path == MENU:
        text = block(text, 'extern Flt g_011db63c;', '// @fnv 0x00706060',
                     header + '#include "../../../include/BSFadeNode.h"\n'
                     'static_assert(offsetof(BSFadeNode, fLastFade) == 0xb4 && '
                     'offsetof(BSFadeNode, fCurrentFade) == 0xb8);\n')
        text = block(text, '    return (unsigned int)g_011db63c', '\n}',
                     '''    auto* node = static_cast<BSFadeNode*>(FnvTerminal::Geometry());
    return node ? node->fLastFade : 1.0f;''')
        text = block(text, 'struct FUN_007ff650_r\n', 'struct FUN_007ff650_cls', '')
        return block(text, '    if (DAT_011db63c.Modelloader_GetReferencedThis()', '\n}',
                     '''    if (auto* node = static_cast<BSFadeNode*>(FnvTerminal::Geometry())) {
        node->SetRange(100000.0f, 100000.0f);
        // 0054B800 clears both fields and the flag, then 007FF736
        // explicitly clears the same bit again.
        node->fCurrentFade = 0.0f;
        node->fLastFade = 0.0f;
        node->SetBit(false, 0x4000);
        node->SetBit(false, 0x4000);
    }''')
    if path == TERMINAL:
        text = block(text, 'struct Flt\n', 'void ForwardToGlobalObject(int param);',
                     header + '#include "fnv_model_loader.h"\n')
        text = edit(text, 'if ((unsigned int)g_011db63c)', 'if (FnvTerminal::Geometry())')
        text = edit(text, '((BSFadeNode*)(unsigned int)g_011db63c)->SetRange',
                    'static_cast<BSFadeNode*>(FnvTerminal::Geometry())->SetRange')
        text = block(text, 'struct AudioClock : public FUN_007ff8c0_shell', 'struct AudioFallback', '')
        text = edit(text, 'float __fastcall GetFieldB4Float(AudioClock* clock);', '')
        text = block(text, '        if (!g_011db63c ||', '\n        {', '''        auto* node = static_cast<BSFadeNode*>(FnvTerminal::Geometry());
        if (!node || !(node->m_uFlags & 0x4000) || *((float*)((char*)this + 0xe8)) == node->fLastFade)''')
        text = edit(text, 'GetFieldB4Float((AudioClock*)(unsigned int)g_011db63c)', 'node->fLastFade')
        text = edit(text, 'extern unsigned DAT_011a0bb0;', '')
        text = block(text, 'struct Manager\n', 'void __cdecl MarkLoaded(Resource*);', '')
        text = block(text, '    if (!(unsigned)g_011db63c)', '        MarkLoaded(rootP);',
                     '''    if (!FnvTerminal::Geometry())
    {
        auto* root = g_modelLoader->LoadFile(FnvTerminal::Path, 0, true, false, false, false);
        g_011db63c = root;
        rootP = reinterpret_cast<Resource*>(root);
''')
        text = edit(text, '(Resource*)(unsigned)g_011db63c', 'reinterpret_cast<Resource*>(FnvTerminal::Geometry())', 2)
    return text
