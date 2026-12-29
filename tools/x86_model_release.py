"""Win32 model holds. Use the loader at 011C3B3C, not private menu globals."""

import re

from x86_doors import block, edit

HEADER = '#include "fnv_model_loader.h"\n'
SHARED = 'src/fallout_shared/'
MENUS = 'src/fallout/interface/menus/'


def remove_view(text, name, signature):
    """Remove exactly the expected one-method view, not any other class with this name."""
    return edit(text, f'struct {name}\n{{\n    {signature};\n}};\n', '')


def load_as(text, call, node, count, prefix=''):
    # The menus still project different subsets of NiNode. Retain those
    # types at the point of use, without changing the loader's return type.
    pattern = re.escape(call) + r'\((' + re.escape(prefix) + r'[^;]+)\);'
    def cast(match):
        return f'reinterpret_cast<{node}*>(g_modelLoader->LoadFile({match[1]}));'
    result, hits = re.subn(pattern, cast, text)
    if hits != count:
        raise ValueError(f'Expected {count} {call} calls for {node}, got {hits}')
    return result


def tes(text):
    text = block(text, 'namespace fnv_0045a520 {', 'struct FUN_0045a520_shell',
                 'namespace fnv_0045a520 {\n')
    text = edit(text, 'g_modelLoader->ModelLoader_ReleaseFile(', 'g_modelLoader->ReleaseFile(', 4)
    text = block(text, 'struct ModelLoadData;\nstruct ModelLoader\n', 'void __cdecl CreateCSDFadeNode',
                 '''// @fnv 0x0045a5e0
void ModelLoader::ReleaseFile(const char* path)
{
    ReleaseModel(path, true, 1);
}

''')
    text = edit(text, 'extern FUN_0045a5e0_shell* DAT_011c3b3c;\n', '')
    text = edit(text, 'DAT_011c3b3c->ModelLoader_ReleaseFile((char*)',
                'g_modelLoader->ReleaseFile(', 8)
    return edit(text, 'g_modelLoader->QueueModelLoad((char*)addon->GetModelFilePath(), true, 1);',
                'g_modelLoader->ReleaseModel(addon->GetModelFilePath(), true, 1);')


def caravan(text):
    text = remove_view(text, 'Loader', 'SceneNode* LoadFile(const char*, int, bool, bool, bool, bool)')
    text = edit(text, 'extern Loader* caravanModelLoader;\n', '')
    text = load_as(text, 'caravanModelLoader->LoadFile', 'SceneNode', 1)
    text = remove_view(text, 'Loader', 'Node* ModelLoader_LoadFile(const char*, int, bool, int, int, int)')
    text = remove_view(text, 'Loader', 'ModelNode* ModelLoader_LoadFile(const char*, int, bool, bool, bool, bool)')
    text = edit(text, 'extern Loader* DAT_011c3b3c;\n', '', 2)
    text = remove_view(text, 'ModelLoader', 'void ModelLoader_ReleaseFile(const char* m26)')
    text = block(text, 'struct ModelLoader\n{\n    void ModelLoader_ReleaseFile(const char* path);',
                 'struct UiTile\n', '')
    text = edit(text, 'extern ModelLoader* DAT_011c3b3c;\n', '', 2)
    for scope, local in [('fnv_0073d020', 'Loader'), ('fnv_0073ea90', 'ModelLoader')]:
        for name in ('DAT_011c3b3c', local):
            text = edit(text, f'    using {scope}::{name};\n', '')
    text = edit(text, 'DAT_011c3b3c->ModelLoader_ReleaseFile(', 'g_modelLoader->ReleaseFile(', 23)
    for arg, node, n in [('DAT_01', 'Node', 2), ('path', 'ModelNode', 4), ('szModel', 'SceneNode', 8)]:
        text = load_as(text, 'DAT_011c3b3c->ModelLoader_LoadFile', node, n, arg)
    return text


def model_release(text, path):
    if path == SHARED + 'tes.cpp':
        return HEADER + tes(text)
    if path == MENUS + 'caravanmenu.cpp':
        return HEADER + caravan(text)
    if path == MENUS + 'lovetestermenu.cpp':
        text = remove_view(text, 'ResetResourceManager', 'void ModelLoader_ReleaseFile(const char*)')
        text = edit(text, 'extern ResetResourceManager* DAT_011c3b3c;\n', '')
        text = edit(text, 'DAT_011c3b3c->ModelLoader_ReleaseFile(', 'g_modelLoader->ReleaseFile(', 2)
        text = remove_view(text, 'Loader109', 'Scene109* ModelLoader_LoadFile(const char*, int, int, int, int, int)')
        text = edit(text, 'extern Loader109* DAT_011c3b3c;\n', '')
        return HEADER + load_as(text, 'fnv_007928e0::DAT_011c3b3c->ModelLoader_LoadFile', 'Scene109', 2)
    if path == MENUS + 'roulettemenu.cpp':
        text = remove_view(text, 'Cache', 'void ModelLoader_ReleaseFile(const char*)')
        text = edit(text, 'extern Cache* DAT_011c3b3c;\n', '')
        text = edit(text, 'DAT_011c3b3c->ModelLoader_ReleaseFile(', 'g_modelLoader->ReleaseFile(', 5)
        text = remove_view(text, 'ModelLoader', 'Scene* LoadFile(const char*, int, bool, bool, bool, bool)')
        return HEADER + load_as(text, 'g_modelLoader->LoadFile', 'Scene', 5)
    if path == MENUS + 'slotmachinemenu.cpp':
        text = remove_view(text, 'ModelLoader', 'void ModelLoader_ReleaseFile(const char* path)')
        text = remove_view(text, 'SlotModelLoader', 'void* ModelLoader_LoadFile(const char*, int, bool, bool, bool, bool)')
        text = edit(text, 'extern SlotModelLoader* DAT_011c3b3c;\n', '')
        text = edit(text, 'DAT_011c3b3c->ModelLoader_LoadFile(', 'g_modelLoader->LoadFile(', 4)
        return HEADER + edit(text, 'g_modelLoader->ModelLoader_ReleaseFile(', 'g_modelLoader->ReleaseFile(', 4)
    if path == MENUS + 'specialbookmenu.cpp':
        text = remove_view(text, 'ModelLoader', 'void ModelLoader_ReleaseFile(const char*)')
        text = remove_view(text, 'BkLoader', 'NiNode* ModelLoader_LoadFile(const char* path, int a, int b, int c, int d, int e)')
        text = edit(text, 'extern BkLoader* DAT_011c3b3c;\n', '')
        text = edit(text, 'DAT_011c3b3c->ModelLoader_LoadFile(', 'g_modelLoader->LoadFile(')
        return HEADER + edit(text, 'g_modelLoader->ModelLoader_ReleaseFile(', 'g_modelLoader->ReleaseFile(')
    if path == 'src/fallout/ai/combat/muzzleflash.cpp':
        text = remove_view(text, 'ModelLoader', 'void ModelLoader_ReleaseFile(const char*)')
        text = edit(text, 'struct Loader_S;\nextern Loader_S* g_modelLoader;\n', '')
        return HEADER + edit(text, '((ModelLoader*)g_modelLoader)->ModelLoader_ReleaseFile(', 'g_modelLoader->ReleaseFile(')
    if path == 'src/fallout/ai/playercharacter.cpp':
        text = block(text, 'struct ModelLoader\n{\n    PlayerList<const char*>* ModelLoader_BuildKFFileList',
                     'struct TIM_008b2010', '')
        # 0094EB40 uses a local declaration for the same owner as 0095F479.
        text = remove_view(text, 'ModelLoader', 'void ModelLoader_ReleaseFile(const char*)')
        text = edit(text, 'extern ModelLoader* g_modelLoader;\n', '')
        return HEADER + edit(text, 'g_modelLoader->ModelLoader_ReleaseFile(', '::g_modelLoader->ReleaseFile(')
    if path == SHARED + 'tempeffects/bstempeffectdebris.cpp':
        text = remove_view(text, 'ModelLoader', 'void QueueModelLoad(char* name, bool flag, unsigned int count)')
        return HEADER + edit(text, 'g_modelLoader->QueueModelLoad((char*)pFilename, false, 1);',
                             'g_modelLoader->ReleaseModel(pFilename, false, 1);')
    if path == SHARED + 'bgscamerashot.cpp':
        text = block(text, 'struct ModelLoader\n{\n    int ModelLoader_LoadFile(', 'extern ModelLoader* g_modelLoader;', '')
        text = edit(text, '(void*)g_modelLoader->ModelLoader_LoadFile(', 'g_modelLoader->LoadFile(')
        return HEADER + edit(text, 'g_modelLoader->ModelLoader_ReleaseFile(', 'g_modelLoader->ReleaseFile(')
    if path == SHARED + 'distant terrain system/bgsterrainchunk.cpp':
        # Preserve the original int parameter; the biped path uses an
        # IO_TASK_PRIORITY overload that has not been reconciled yet.
        priority = 'reinterpret_cast<IOTask*>(this)->IOTask_GetIOTaskPriority()'
        text = edit(text, priority + ',', 'static_cast<int>(' + priority + '),', 2)
        return HEADER + remove_view(text, 'ModelLoader', 'void QueueModelFilePath(const char*, int, QueuedFile*)')
    if path == SHARED + 'facegen/bsfacegenmanager.cpp':
        return HEADER + block(text, 'struct ModelLoader\n{\n    void QueueModelFilePath(', 'extern ModelLoader* g_modelLoader;', '')
    if path == SHARED + 'bipedanim_decls.h':
        return block(text, 'class ModelLoader\n{\n  public:', 'class INISettingCollection;', HEADER)
    if path == SHARED + 'bipedanim.cpp':
        return edit(text, 'g_modelLoader->ModelLoader_ReleaseFile(', 'g_modelLoader->ReleaseFile(', 2)
    if path == 'src/staging/blk_008c0000_od.cpp':
        text = block(text, 'struct ModelLoader\n{\n    void ModelLoader_ReleaseFile(', 'extern int DAT_011e00e0[12];', '')
        return HEADER + edit(text, 'g_modelLoader.m_p->ModelLoader_ReleaseFile(', 'g_modelLoader->ReleaseFile(')
    if path in ('src/fallout/interface/interface.cpp', 'src/staging/blk_00580000_od.cpp'):
        text = edit(text, 'class ModelLoader\n{\n  public:\n    void ModelLoader_ReleaseFile(const char*);\n};\n', '')
        if path.endswith('00580000_od.cpp'):
            text = edit(text, 'extern ModelLoader* DAT_011c3b3c;\n', '')
            return HEADER + edit(text, 'DAT_011c3b3c->ModelLoader_ReleaseFile(', 'g_modelLoader->ReleaseFile(')
        text = remove_view(text, 'Loader_S', 'NiNode* ModelLoader_LoadFile(const char*, int, bool, bool, bool, bool)')
        text = edit(text, '((Loader_S*)g_modelLoader)->ModelLoader_LoadFile(', 'g_modelLoader->LoadFile(')
        text = block(text, 'struct WobbleLoader : ModelLoader', 'struct FileFinder\n', '')
        text = load_as(text, 'static_cast<WobbleLoader*>(g_modelLoader)->LoadFile', 'WobbleNode', 1)
        return HEADER + edit(text, 'g_modelLoader->ModelLoader_ReleaseFile(', 'g_modelLoader->ReleaseFile(')
    return text
