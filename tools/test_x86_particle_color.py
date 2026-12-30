"""Check the Win32 color factory and modifier against an isolated stream."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check


def run():
    header = source('include/BSPSysSimpleColorModifier.h')
    staged = source('src/staging/blk_00c60000_od.cpp')
    read = source('src/gamebryo2.2/corelibs/nimain/niquaternion.cpp')
    write = source('src/gamebryo2.2/corelibs/nimain/nicolor.cpp')
    check('particle_color', '\n'.join([r'''
#include <cassert>
#include <cstring>
#include <new>
#include "NiRTTI.h"
#include "NiColorA.h"
#include "NiBinaryStream.h"
#include "NiViewerStrings.h"
template<class T> class NiTPrimitiveArray {};
struct NiStream {
    char prefix[0x24c];
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
};
class CloningProcess {};
class Point3ParameterData;
class NiPSysData {
public:
    char pad[0x28];
    NiColorA* m_pkColor;
    char pad2[0x24];
    unsigned short m_usActive;
    char pad3[0x1e];
    Point3ParameterData* m_pkParticleInfo;
};
NiRTTI::NiRTTI(const char* name,const NiRTTI* parent) : m_pcName(name), m_pkBaseRTTI(parent) {}
alignas(4) static unsigned char storage[3][0x60];
static unsigned allocations, clones, loads, saves, viewers;
struct NiMemObject {
    static void* operator new(size_t bytes) noexcept {
        assert(bytes==0x60);
        return allocations<3 ? storage[allocations++] : nullptr;
    }
};
struct NiObject : NiMemObject {
    virtual ~NiObject() {}
    static void operator delete(void*) { assert(false); }
};
struct NiPSysModifier : NiObject {
    char pad[20];
    static const NiRTTI ms_RTTI;
    virtual const NiRTTI* GetRTTI() const { return &ms_RTTI; }
    virtual NiObject* MakeClone(CloningProcess&)=0;
    void CopyMembers(NiPSysModifier* dst,CloningProcess&) { ++clones; assert(dst!=this); }
    virtual void LoadBinary(NiStream&) { ++loads; }
    virtual void SaveBinary(NiStream&) { ++saves; }
    virtual void GetViewerStrings(NiViewerStringsArray*) { ++viewers; }
    virtual void Update(float, NiPSysData*)=0;
    virtual bool IsEqual(NiObject* other) const { return other!=nullptr; }
};
const NiRTTI NiPSysModifier::ms_RTTI("NiPSysModifier",nullptr);
''',
        header[header.index('class BSPSysSimpleColorModifier :'):],
        method(source('src/bsshader/imagespaceeffectparam.h'), 'NiColorA::NiColorA('),
        method(source('src/fallout_shared/bgsprimitive.cpp'), 'bool NiColorA::operator==('),
        method(read, 'void NiColorA::LoadBinary('),
        write[write.index('struct FUN_00a698a0_stream;'):write.index('void NiColorA::SaveBinary(')],
        method(write, 'void NiColorA::SaveBinary('),
        '#include "fnv_win32_particle_color.inl"',
        method(staged, 'struct Point3ParameterData\n') + ';',
        method(staged, 'void BSPSysSimpleColorModifier::Update('),
        r'''
static float values[18] = {.25f,.75f,.125f,.375f,.625f,.875f, 1,0,0,0, 0,1,0,1, 0,0,1,0};
static float output[18];
static unsigned rcount, wcount;
static unsigned read(NiBinaryStream* src,void* dest,unsigned n,unsigned* size,unsigned items) {
    assert(loads && items==1 && n==4 && *size==4 && rcount<18 && src->m_uiAbsoluteCurrentPos==4*rcount);
    memcpy(dest,values+rcount++,4);
    return 4;
}
static int write(FUN_00a698a0_stream* dst,const void* data,int n,int* size,int items) {
    assert(saves && items==1 && n==4 && *size==4 && wcount<18 && dst->bytesWritten==4*wcount);
    memcpy(output+wcount++,data,4);
    return 4;
}
static const char* lines[10];
static unsigned nlines;
void AppendViewerString(NiViewerStringsArray&,const char* line) { assert(nlines<10); lines[nlines++]=line; }
char* NiViewerStrings_NiGetViewerString_Title(const char* title) { return const_cast<char*>(title); }
char* NiColorA::GetViewerString(const char* name) const { return const_cast<char*>(name); }
char* NiGetViewerString_00a7d550(const char* name,float v) {
    assert(nlines>=1 && nlines<=6 && v==values[(nlines+1)%6]*100);
    return const_cast<char*>(name);
}
int main() {
    using Color = BSPSysSimpleColorModifier;
    memset(storage,0xCE,sizeof(storage));
    auto* m=static_cast<Color*>(BSPSysSimpleColorModifier_CreateObject());
    assert(m && m->GetRTTI()->m_pkBaseRTTI==&NiPSysModifier::ms_RTTI);
    for(int i=0x18;i<0x60;++i) assert(storage[0][i]==(i<0x48?0:0xCE));
    NiStream stream{};
    struct Input { int pad; unsigned pos; decltype(&read) fn; int reserved; } input{0,0,read};
    FUN_00a698a0_stream dest{0,0,0,write};
    stream.m_pkIstr=reinterpret_cast<NiBinaryStream*>(&input);
    stream.m_pkOstr=reinterpret_cast<NiBinaryStream*>(&dest);
    m->LoadBinary(stream);
    assert(loads==1 && input.pos==72 && rcount==18 && m->fFadeOutPct==.75f && m->kColor3.b==1);
    m->SaveBinary(stream);
    assert(saves==1 && dest.bytesWritten==72 && wcount==18 && !memcmp(output,values,sizeof(values)));
    CloningProcess process;
    auto* clone=static_cast<Color*>(m->MakeClone(process));
    assert(clone!=m && clones==1 && m->IsEqual(clone));
    clone->kColor3.a=1;
    assert(!m->IsEqual(clone) && !m->IsEqual(nullptr));
    NiViewerStringsArray names;
    m->GetViewerStrings(&names);
    assert(viewers==1 && nlines==10 && !strcmp(lines[0],"BSPSysSimpleColorModifier"));
    assert(!strcmp(lines[1],"Color 1 End Pct") && !strcmp(lines[6],"Fade Out Pct") && !strcmp(lines[9],"Color 3"));
    NiPSysData data{};
    data.m_usActive=5;
    m->Update(0,&data); // no colors and no particle array
    Point3ParameterData info[5]{};
    NiColorA colors[6];
    data.m_pkColor=colors; data.m_pkParticleInfo=info;
    for (int i=0;i<5;++i) { info[i].m_fXValue=float(i); info[i].m_fYValue=4; }
    m->Update(100,&data);
    assert(colors[0]==m->kColor1 && colors[4]==m->kColor3);
    assert(colors[1]==NiColorA(.5f,.5f,0,1) && colors[2]==m->kColor2);
    assert(colors[3]==NiColorA(0,.5f,.5f,1) && colors[5]==NiColorA());
    auto* last=static_cast<Color*>(BSPSysSimpleColorModifier_CreateObject());
    assert(last && !BSPSysSimpleColorModifier_CreateObject());
    last->~Color();
    clone->~Color();
    m->~Color();
}
''']), headers=['include/NiColorA.h', 'include/NiViewerStrings.h',
                'include/NiBinaryStream.h', 'include/NiRTTI.h'])


if __name__ == '__main__':
    run()
