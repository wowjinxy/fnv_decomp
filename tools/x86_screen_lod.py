"""Restore the screen-space LOD stream type for Win32, distinct from range LOD."""
from x86_doors import block, edit
from x86_scene_defaults import SDM


def screen_lod(text, path):
    if path == 'src/fallout_shared/bgsdestructibleobjectform.cpp':
        # A95FB0 -> 4B4880 -> 4768C0 transposes the rotation. 476980
        # constructs that result from three columns via 4769C0.
        return block(text, 'struct FUN_00476980_S', 'void __fastcall _ref_006815c0(void*);', '''
#include "NiMatrix3.h"
// @fnv 0x00476980
NiMatrix3::NiMatrix3(const NiPoint3& col0, const NiPoint3& col1, const NiPoint3& col2)
{
    SetCol(0, col0.components);
    SetCol(1, col1.components);
    SetCol(2, col2.components);
}

''')
    if path == SDM:
        text = edit(text, 'void __cdecl AllocateAndConstruct();',
                    'NiObject* __cdecl NiScreenLODData_CreateObject();')
        return edit(text, 'FUN_00a64900("NiScreenLODData", AllocateAndConstruct);',
                    'NiStream::RegisterObjectLoader("NiScreenLODData", NiScreenLODData_CreateObject);')
    if path == 'include/NiScreenLODData.h':
        if 'ScreenData* m_kBound;' not in text or 'UpdateScreenBound(' in text:
            raise ValueError('Review screen LOD and NiSkinInstance layout')
        return text[:text.index('class ScreenData;')] + '''
class NiScreenLODData : public NiLODData
{
public:
    static const NiRTTI ms_RTTI;
    NiScreenLODData();
    ~NiScreenLODData() override;
    const NiRTTI* GetRTTI() const override;
    NiObject* MakeClone(CloningProcess&) override;
    void LoadBinary(NiStream&) override;
    void SaveBinary(NiStream&) override;
    bool IsEqual(NiObject*) const override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    int GetLODLevel(const NiCamera*, NiLODNode*) const override;
    void UpdateWorldData(NiLODNode*) override;
    NiLODData* Duplicate() override;
    int GetLODIndex(int) const override;
    void SetProportionCount(unsigned);

    NiBound m_kBound;
    NiBound m_kWorldBound;
    unsigned m_uiProportionCount;
    float* m_pfProportions;

private:
    NiScreenLODData* CopyLocalData() const;
};
'''
    if path == 'src/gamebryo2.2/corelibs/nimain/niscreenloddata.cpp':
        # The unrelated A86530 skin update has already moved to NiSkinInstance.
        if text.count('// @fnv 0x') != 16 or '00a86530' in text:
            raise ValueError('Review screen LOD entries')
        return '#include "fnv_win32_screen_lod.inl"\n'
    return text
