// 45A370 and 45A520 use the same ordered list of settings. Do not
// normalize or deduplicate them: each nonempty path owns one manual hold.
static_assert(offsetof(TES, BloodDecalPreload1) == 0xa8);
int __cdecl BSsprintf(char*, int, const char*, ...);

namespace {
void DefaultModelFiles(bool load)
{
    auto visit = [load](auto& setting) {
        if (!*setting.String())
            return;
        if (load)
            g_modelLoader->QueueModel(setting.String(), 5, nullptr, 0, true, true, false);
        else
            g_modelLoader->ReleaseFile(setting.String());
    };
    visit(FnvGame::Value_011d14c4);
    visit(FnvGame::Value_011cebb0);
    visit(FnvGame::Value_011d12c0);
    visit(FnvGame::Value_011d0ce4);
}

void ReleaseDefaultDecal(NiSourceTexture*& decal)
{
    if (decal) {
        decal->DecRefCount();
        decal = nullptr;
    }
}
}

// @fnv 0x0045a370
void TES::PreloadDefaultModels()
{
    AutoMemContext context(7, true, "D:\\_Fallout3\\Platforms\\Common\\Code\\Fallout Shared\\TES.cpp", 0x1bf0);
    DefaultModelFiles(true);
    if (*FnvGame::Value_011cfd40.String()) {
        char path[260];
        BSsprintf(path, 260, "%s\\%s\\%s", "Data", "Textures", FnvGame::Value_011cfd40.String());
        // 4568C0 clears the old slot before lookup. Move the new hold
        // into TES's raw field without a second retain.
        ReleaseDefaultDecal(BloodDecalPreload1);
        NiPointer<NiSourceTexture> decal(nullptr);
        CreateTextureImage<NiPointer<NiSourceTexture>>(path, decal, false, false);
        BloodDecalPreload1 = decal.m_pObject;
        decal.m_pObject = nullptr;
    }
}

// @fnv 0x0045a520
void TES::UnloadDefaultModels()
{
    DefaultModelFiles(false);
    ReleaseDefaultDecal(BloodDecalPreload1);
}
