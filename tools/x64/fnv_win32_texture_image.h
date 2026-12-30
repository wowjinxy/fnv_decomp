#pragma once

class NiTexture;
class BSFileEntry;

// A61B90 releases a previous value and returns a retained texture on a hit.
bool __cdecl FindTextureByPath(const char*, NiTexture**);

class TextureFileEntrySetter
{
  public:
    static BSFileEntry* __cdecl FindEntryForTexture(const NiTexture*);
    static void __cdecl SetTexture(NiTexture*, const BSFileEntry*);
};
