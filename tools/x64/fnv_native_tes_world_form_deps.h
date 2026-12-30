#pragma once

#include <array>
#include <vector>

class BGSImpactData;
class TESFile;
class TESForm;
class TESTexture;

void LoadWorldTextureChunk(TESTexture*, TESFile*);
void SwapWorldRecordWords(void*, unsigned count);
void SwapWorldMapRecord(void*);

// Native counterpart of the WRLD impact-swap storage. The two record
// formats never contain native pointers.
class NativeWorldImpactSwap
{
public:
    bool Load(TESFile&);
    void Resolve(TESForm&);
    void Save();
    bool Differs(const NativeWorldImpactSwap&) const;

#ifdef _M_IX86
    const char* GetAltFootstepMaterialName(int material) const
    {
        const auto* name = footstepNames.data() + 30 * material;
        return *name ? name : nullptr;
    }

    BGSImpactData* GetSwappedImpactData(int material, BGSImpactData* original) const
    {
        // 0058F210 builds the resolved map only for pairs with at
        // least one resolved endpoint. A miss in that map is null.
        bool allocated = false;
        const Entry* match = nullptr;
        for (const auto& entry : entries[material])
        {
            if (!entry.source && !entry.replacement)
                continue;
            allocated = true;
            // Different form IDs can resolve to one pointer. The last
            // write wins in ascending bucket order, newest ID first
            // within a chain (37 buckets, head insertion).
            if (entry.source == original &&
                (!match || entry.sourceId % 37 > match->sourceId % 37))
                match = &entry;
        }
        if (match)
            return match->replacement;
        return allocated ? nullptr : original;
    }
#endif

private:
    struct Entry
    {
        unsigned sourceId;
        unsigned replacementId;
        BGSImpactData* source = nullptr;
        BGSImpactData* replacement = nullptr;
    };
    std::array<std::vector<Entry>, 12> entries;
    std::array<char, 300> footstepNames{};
};
