#pragma once

class NiObject;
NiObject* __cdecl NiPersistentSrcTextureRendererDataLoader();
void __cdecl RegisterNiStreamFactory();

namespace FnvTextures {
void RegisterDX9Loader();
void RestoreDefaultLoader();
}
