#include "../../../../../../include/hkArrayBase.h"
#include "../../../../../../include/hkArray.h"

// src/havok/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.cpp - unit created 2026-10-16 from the whole-binary attribution (360 source path: d:/projects/fallout/code/havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.cpp).
// Functions are listed by their @fnv annotations; compile flags inferred from the PC code.

#include "../../../../../../include/hkMemoryRouter.h"
#include "../../../../../../include/hkMonitorStreamAnalyzer.h"
#include "../../../../../../include/hkMemoryRouter.h"
#include "../../../../../../include/hkMonitorStream.h"
#include "../../../../../../include/NiPoint3.h"
// In-class bodies of the former Point stand-in.
__forceinline NiPoint3::NiPoint3(float px, float py, float pz) : x(px), y(py), z(pz)
{}
inline NiPoint3 NiPoint3::operator-() const
{
    return NiPoint3(-x, -y, -z);
}
__forceinline NiPoint3 NiPoint3::operator*(float scalar) const
{
    return NiPoint3(scalar * x, scalar * y, scalar * z);
}
__forceinline NiPoint3 NiPoint3::operator/(float scalar) const
{
    float inverse = 1.0f / scalar;
    return NiPoint3(x * inverse, y * inverse, z * inverse);
}
inline bool NiPoint3::operator==(const NiPoint3& other) const
{
    return other.x == x && other.y == y && other.z == z;
}
#include "../../../../../../include/hkBool.h"
#include "../../../../../../include/hkMemoryAllocator.h"


// This unit also uses the debug allocator following hkMemoryRouter's normal heap.
__forceinline hkMemoryAllocator& debugHeap(hkMemoryRouter* router)
{
    return **reinterpret_cast<hkMemoryAllocator**>(reinterpret_cast<char*>(router) + 0x14);
}

// Returns the smaller of the two float arguments.
// @fnv 0x00e0c260
// src: GAMEBRYO_LIB 0x00e0c260
float __cdecl NiMin_00e0c260(float a, float b)
{
    return (a < b) ? a : b;
}

// Returns the larger of the two float arguments.
// @fnv 0x00e0c290
float MaxFloat(float a, float b)
{
    return a > b ? a : b;
}

// @fnv 0x00e0c2c0
// src: HAVOK_LIB 0x00e0c2c0
int hkMonitorStreamAnalyzer_ThreadDrawInput_computePerThreadHeightToFit(int aiDividend, int aiDivisor, int c, int aiSubtrahend, int aiOffset, int aiUnused)
{
    return (aiDividend / aiDivisor - aiSubtrahend) / c - aiOffset;
}

// @fnv 0x00e0c2e0
unsigned int __fastcall RoundUpToNextPowerOfTwo(unsigned int uiValue)
{
    uiValue--;
    uiValue |= uiValue >> 1;
    uiValue |= uiValue >> 2;
    uiValue |= uiValue >> 4;
    uiValue |= uiValue >> 8;
    uiValue |= uiValue >> 16;
    return ++uiValue;
}

struct FUN_00e0f6e0
{
    int a;
    int b;
    int c;
    FUN_00e0f6e0();
};

// @fnv 0x00e0f6e0
FUN_00e0f6e0::FUN_00e0f6e0()
{
    a = 0;
    b = 0;
    c = 0x80000000;
}

struct FUN_00e0c310_s
{
    int hkMonitorStreamAnalyzer_getStreamBegin();
};

// @fnv 0x00e0c310
// src: HAVOK_LIB 0x00e0c310
// pdb: hkMonitorStreamAnalyzer::getStreamBegin | hkMonitorStreamAnalyzer.obj | debug, upstream name already matches, high
int FUN_00e0c310_s::hkMonitorStreamAnalyzer_getStreamBegin()
{
    if (*(int*)((char*)this + 0x10) == 0)
        return 0;
    return *(int*)((char*)this + 0xc);
}

struct SubObject
{
    virtual void* unk00();
    virtual void* unk04();
    virtual void* unk08();
    virtual void* unk0c();
    virtual void __thiscall invoke(int* value, int mode);
};
struct FUN_00cc01a0_class
{
    int unk00;
    int unk04;
    SubObject* unk08;
    FUN_00cc01a0_class* __thiscall InvokeSubObject(int value);
};
// @fnv 0x00cc01a0
// pdb: hkOstream::operator<< | hkOStream.obj | retail, call graph, medium
// pdb params: p
// pdb locals: buf
FUN_00cc01a0_class* __thiscall FUN_00cc01a0_class::InvokeSubObject(int value)
{
    unk08->invoke(&value, 1);
    return this;
}

struct Bins
{
    float weights[8];
    unsigned short counts[8];
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    double value;
    void Accumulate(struct AxisData* data, hkMonitorStream::TimerCommand* start, hkMonitorStream::TimerCommand* end);
};
struct AxisData
{
    int unk00;
    unsigned int xIndex;
    unsigned int yIndex;
    unsigned int mode;
    float xScale;
    float yScale;
};
// Adds scaled start-to-end deltas into the weight/count bins at data's x and y indices, and sets value from start based on mode.
// @fnv 0x00e0c5e0
void Bins::Accumulate(AxisData* pAxisData, hkMonitorStream::TimerCommand* start, hkMonitorStream::TimerCommand* end)
{
    unsigned int x = pAxisData->xIndex;
    if (x <= 7)
    {
        weights[x] += (float)(end->m_time0 - start->m_time0) * pAxisData->xScale;
        ++counts[x];
    }
    unsigned int y = pAxisData->yIndex;
    if (y <= 7)
    {
        weights[y] += (float)(end->m_time1 - start->m_time1) * pAxisData->yScale;
        ++counts[y];
    }
    unsigned int mode = pAxisData->mode;
    if (mode == 0)
        value = (double)start->m_time0 * pAxisData->xScale;
    else if (mode == 1)
        value = (double)start->m_time1 * pAxisData->yScale;
}

struct Node
{
    float value0;
    float value1;
    float value2;
    float value3;
    float value4;
    float value5;
    float value6;
    float value7;
    unsigned short flag0;
    unsigned short flag1;
    unsigned short flag2;
    unsigned short flag3;
    unsigned short flag4;
    unsigned short flag5;
    unsigned short flag6;
    unsigned short flag7;
    Node** children;
    int childCount;
};
// Multiplies the value at index by factor, clears the matching flag, and recurses into all children.
// @fnv 0x00e0c700
// src: HAVOK_LIB 0x00e0c700
// pdb: reduceMainTree | hkMonitorStreamAnalyzer.obj | retail, upstream name already matches, high
// pdb params: node, destTimerId, smoothingFactor
void __cdecl reduceMainTree(Node* node, int destTimerId, float smoothingFactor)
{
    (&node->value0)[destTimerId] *= smoothingFactor;
    (&node->flag0)[destTimerId] = 0;
    for (int i = 0; i < node->childCount; ++i)
        reduceMainTree(node->children[i], destTimerId, smoothingFactor);
}

extern "C" int __cdecl hkString_strLen(const char* str);

struct E0C860Node;

struct E0C860NodeArray
{
    E0C860Node** m_data;
    int m_iElementCount;

    E0C860Node*& operator[](int i)
    {
        return m_data[i];
    }
    int GetLogicalSize() const
    {
        return m_iElementCount;
    }
};

struct E0C860Node
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    E0C860NodeArray m_children;
    int unk38;
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
    const char* m_name;
    int m_flags;
};

// @fnv 0x00e0c860
// src: XBOX_RETAIL_PDB 0x00e0c860
// pdb: hkMonitorStreamAnalyzer::findMaxTimerNameIndent | hkMonitorStreamAnalyzer.obj | retail, call graph, high
// pdb params: node, recursionDepth, spacing, displayPartialTree
int __cdecl hkMonitorStreamAnalyzer_findMaxTimerNameIndent(E0C860Node* node, int recursionDepth, int spacing, bool displayPartialTree)
{
    int width = hkString_strLen(node->m_name) + recursionDepth * spacing + 8;
    if (!displayPartialTree || (node->m_flags & 1))
    {
        for (int i = 0; i < node->m_children.GetLogicalSize(); i++)
        {
            int childWidth = hkMonitorStreamAnalyzer_findMaxTimerNameIndent(node->m_children[i], recursionDepth + 1, spacing, displayPartialTree);
            if (childWidth > width)
                width = childWidth;
        }
    }
    return width;
}

inline void* operator new(size_t, void* p)
{
    return p;
}

hkMemoryRouter* __cdecl hkMemoryRouter_getInstance();
void __cdecl ResizeAudioStream(hkMemoryAllocator* mem, void* array, int sizeElem);
void __cdecl hkString_memCpy(void* dst, const void* src, int n);

struct S_e0ce00_Block
{
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    S_e0ce00_Block();
};

struct S_e0ce00_Array
{
    S_e0ce00_Block* m_data;
    int m_iElementCount;
    int m_iCapacityState;
    __forceinline S_e0ce00_Block& AllocatePair(hkMemoryAllocator& alloc)
    {
        if (m_iElementCount == (m_iCapacityState & 0x3fffffff))
            ResizeAudioStream(&alloc, this, sizeof(S_e0ce00_Block));
        new (m_data + m_iElementCount) S_e0ce00_Block;
        return m_data[m_iElementCount++];
    }
};


struct S_e0ce00
{
    S_e0ce00_Array* m_arrays;
    int unk4;
    int unk8;
    char* m_buf;
    int m_iElementCount;
    int m_iCapacityState;
    hkBool AppendBlock(const char* begin, const char* end, const S_e0ce00_Block& b);
};

// Appends a copy of the bytes from begin to end into m_buf at the current offset and records a block in m_arrays[b.unk18] with that offset and length.
// @fnv 0x00e0ce00
hkBool S_e0ce00::AppendBlock(const char* begin, const char* end, const S_e0ce00_Block& aBlock)
{
    int n = end - begin;
    if ((m_iCapacityState & 0x3fffffff) - m_iElementCount < n)
        return false;
    hkMemoryAllocator& alloc = hkMemoryRouter_getInstance()->heap();
    S_e0ce00_Array& arr = m_arrays[aBlock.unk18];
    S_e0ce00_Block& nb = arr.AllocatePair(alloc);
    nb = aBlock;
    nb.unk1C = m_iElementCount;
    nb.unk20 = nb.unk1C + n;
    int off = m_iElementCount;
    m_iElementCount = off + n;
    hkString_memCpy(m_buf + off, begin, n);
    return true;
}

namespace fnv_00e0d0a0 {
struct Entry
{
    void __thiscall FUN_00ddeff0(unsigned int flags);
};
struct Device
{
    virtual void A();
    virtual void B();
    virtual void C();
    virtual void D();
    virtual void ReleaseBuffer(void* p, unsigned int bytes);
};
void* __cdecl hkMemoryRouter_getInstance();
struct Owner
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    Entry** items;
    int count;
    unsigned int flags;
    void hkMonitorStreamAnalyzer_Node_dtor();
};
// Calls FUN_00ddeff0(1) on each non-null item, resets count, and releases the items buffer via the device unless the high flag bit is set.
// @fnv 0x00e0d0a0
// src: XBOX_RETAIL_PDB 0x00e0d0a0
// pdb: hkMonitorStreamAnalyzer::Node::~Node | hkMonitorStreamAnalyzer.obj | retail, call graph, high
void Owner::hkMonitorStreamAnalyzer_Node_dtor()
{
    int index = 0;
    int zero = 0;
    if (count > 0)
    {
        do
        {
            Entry* entry = items[index];
            if (entry != 0)
                entry->FUN_00ddeff0(1);
            ++index;
        } while (index < count);
    }
    count = zero;
    void* holder = hkMemoryRouter_getInstance();
    Device* device = *(Device**)((char*)holder + 0x10);
    unsigned int mask = 0x80000000;
    unsigned int value = flags;
    count = zero;
    if ((mask & value) == 0)
    {
        unsigned int bytes = (value & 0x3fffffff) * 4;
        device->ReleaseBuffer(items, bytes);
    }
    flags = mask;
    items = 0;
}
}  // namespace fnv_00e0d0a0

extern "C" void __cdecl reduceMainTree(void* object, int destTimerId, float smoothingFactor);
extern "C" void __cdecl mergeSubTree(void* mainTree, void* subTree, int destTimerId, int sourceTimerId, float smoothingFactor);
// Calls FUN_00e0c700 on first, then FUN_00e0d180 on first and second with index, limit and amount.
// @fnv 0x00e0d280
// src: HAVOK_LIB 0x00e0d280
// pdb: hkMonitorStreamAnalyzer::mergeTreesForCombinedThreadSummary | hkMonitorStreamAnalyzer.obj | retail, upstream name already matches, high
// pdb params: mainTree, subTree, destTimerId, sourceTimerId, smoothingFactor
void __cdecl hkMonitorStreamAnalyzer_mergeTreesForCombinedThreadSummary(void* mainTree, void* subTree, int destTimerId, int sourceTimerId, float smoothingFactor)
{
    reduceMainTree(mainTree, destTimerId, smoothingFactor);
    mergeSubTree(mainTree, subTree, destTimerId, sourceTimerId, smoothingFactor);
}

class BSAudio;
namespace fnv_00e0f800 {


BSAudio* __cdecl hkMemoryRouter_getInstance();
inline hkMemoryRouter* audio()
{
    return (hkMemoryRouter*)hkMemoryRouter_getInstance();
}

extern "C" void __cdecl hkArrayUtil__reserve(hkMemoryAllocator* mem, void* array, int numElem, int sizeElem);

extern float DAT_010eaa58;
extern float DAT_011bdd84;
extern char DAT_010cb2c0[];

struct hkArrayCharLocalForm
{ // local form of hkArray: 0x00e0f800 needs the original inline/out-of-line helper split; shared replacement changes bytes.
    char* m_data;
    int m_iElementCount;
    int m_iCapacityState;

    hkArrayCharLocalForm()
    {
        m_data = 0;
        m_iElementCount = 0;
        m_iCapacityState = 0x80000000;
    }
    int getCapacity() const
    {
        return m_iCapacityState & 0x3fffffff;
    }
    void reserve(int n)
    {
        hkMemoryAllocator& alloc = debugHeap(audio());
        if (getCapacity() < n)
        {
            int cap = 2 * getCapacity();
            hkArrayUtil__reserve(&alloc, this, n < cap ? cap : n, 1);
        }
    }
};

struct FUN_00e0f800
{
    hkArrayCharLocalForm m00;
    hkArrayCharLocalForm m0c;
    int m18;
    int m1c;
    void* m20;
    FUN_00e0f800(int memorySize, int numThreads, int numSpus);
    void hkMonitorStreamAnalyzer_resetNumThreads(int numThreads, int numSpus);
};

// Sets DAT_011bdd84 to 16666.6f, reserves n elements in m0c, points m20 at DAT_010cb2c0, then calls FUN_00e0f710(a, b).
// @fnv 0x00e0f800
// pdb: hkMonitorStreamAnalyzer::hkMonitorStreamAnalyzer | hkMonitorStreamAnalyzer.obj | retail, object-file gap fill, high
// pdb params: memorySize, numThreads, numSpus
FUN_00e0f800::FUN_00e0f800(int memorySize, int numThreads, int numSpus)
{
    DAT_011bdd84 = 16666.6f;
    m0c.reserve(memorySize);
    m20 = DAT_010cb2c0;
    hkMonitorStreamAnalyzer_resetNumThreads(numThreads, numSpus);
}
}  // namespace fnv_00e0f800

int __cdecl hkString_snprintf(char* buffer, unsigned int size, const char* format, ...);
void __cdecl hkOstream_printf(void* stream, const char* format, ...);

struct S_00e0bfe0_Item
{
    float values[8];
    unsigned short counts[8];
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
    const char* name;
};

// Formats the item's name, max count and percentage into a buffer, then writes the values with nonzero counts to the stream.
// @fnv 0x00e0bfe0
// src: XBOX_RETAIL_PDB 0x00e0bfe0
// pdb: printSingleNodeValues | hkMonitorStreamAnalyzer.obj | retail, unique string literal, high
// pdb params: outstream, maxMem, node
// pdb locals: buffer
void __cdecl printSingleNodeValues(void* outstream, float maxMem, const S_00e0bfe0_Item* node)
{
    int maxCount = 0;
    for (int i = 0; i < 8; ++i)
    {
        if (node->counts[i] && node->counts[i] > maxCount)
        {
            maxCount = node->counts[i];
        }
    }

    __declspec(align(64)) unsigned int buf[50];

    if (maxMem > 0.0f)
    {
        hkString_snprintf((char*)buf, 200, "%s (%i) %4.1f%%", node->name, maxCount, (node->values[1] * 100.0) / maxMem);
    }
    else
    {
        hkString_snprintf((char*)buf, 200, "%s (%i)", node->name, maxCount);
    }

    hkOstream_printf(outstream, "%-34s%s", (char*)buf, "\t\t\t");

    for (int i = 0; i < 8; ++i)
    {
        if (node->counts[i] != 0)
        {
            hkOstream_printf(outstream, "% 12.3f: ", node->values[i]);
        }
    }

    hkOstream_printf(outstream, "\n");
}

extern "C" void __cdecl hkString_memSet(void* dst, int c, int n);

struct E0C150TgaHeader
{
    unsigned char m_idLength;
    unsigned char m_colorMapType;
    unsigned char m_imageType;
    unsigned char m_colorMapStartLo;
    unsigned char m_colorMapStartHi;
    unsigned char m_colorMapLengthLo;
    unsigned char m_colorMapLengthHi;
    unsigned char m_colorMapDepth;
    unsigned char m_xOriginLo;
    unsigned char m_xOriginHi;
    unsigned char m_yOriginLo;
    unsigned char m_yOriginHi;
    unsigned short m_fMaxFriction;
    unsigned short m_height;
    unsigned char m_bitsPerPixel;
    unsigned char m_descriptor;
};

struct E0C150Stream
{
    int write(const void* buf, int nbytes);
};

// Builds a 32-bit uncompressed TGA header from width and height, writes the header and pixel data to the stream, and returns true.
// @fnv 0x00e0c150
bool __cdecl WriteTgaImage(const void* pixels, E0C150Stream* stream, int width, int height)
{
    E0C150TgaHeader header;
    hkString_memSet(&header, 0, sizeof(header));
    header.m_imageType = 2;
    header.m_height = (unsigned short)height;
    header.m_fMaxFriction = (unsigned short)width;
    header.m_bitsPerPixel = 32;
    stream->write(&header, sizeof(header));
    stream->write(pixels, width * height * 4);
    return true;
}

class FUN_00e0c320_cls
{
  public:
    const char* m_pName;
    int m_i04;
    int m_i08;
    int m_i0c;
    float m_f10;
    float m_f14;
    int m_i18;
    int m_i1c;
    int m_i20;
    FUN_00e0c320_cls* hkMonitorStreamAnalyzer_captureFrameDetails();
};

// @fnv 0x00e0c320
// src: XBOX_RETAIL_PDB 0x00e0c320
// pdb: hkMonitorStreamAnalyzer::captureFrameDetails | hkMonitorStreamAnalyzer.obj | retail, string-set bridge, high
// pdb params: monitorStreamBegin, monitorStreamEnd, info
// pdb locals: assertBuf, ostr
FUN_00e0c320_cls* FUN_00e0c320_cls::hkMonitorStreamAnalyzer_captureFrameDetails()
{
    float one = 1.0f;
    float* pf10 = (float*)((char*)this + 0x10);
    float* pf14 = (float*)((char*)this + 0x14);
    m_pName = "Unknown Heading";
    m_i04 = 0;
    m_i08 = 1;
    m_i0c = 0;
    *pf10 = one;
    *pf14 = one;
    m_i18 = 0;
    m_i1c = 0;
    m_i20 = 0;
    return this;
}

struct S_00e0c750_Keys
{
    bool m_vStart;
    bool m_down;
    bool m_fMinimumU;
    bool m_fMaximumU;
};

struct S_00e0c750_Node
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    S_00e0c750_Node** m_children;
    int m_numChildren;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    S_00e0c750_Node* m_parent;
    const char* m_name;
    unsigned int m_expanded : 1;
};

// Moves from node p through the tree according to the keys flags (up, down, collapse, expand) and returns the resulting node.
// @fnv 0x00e0c750
// src: XBOX_RETAIL_PDB 0x00e0c750
// pdb: hkMonitorStreamAnalyzer::navigateMonitors | hkMonitorStreamAnalyzer.obj | retail, object-file gap fill, high
// pdb params: keys, activeNodeIn
S_00e0c750_Node* __cdecl hkMonitorStreamAnalyzer_navigateMonitors(const S_00e0c750_Keys* keys, S_00e0c750_Node* activeNodeIn)
{
    S_00e0c750_Node* parent;
    parent = activeNodeIn;
    if (activeNodeIn == 0)
    {
        return 0;
    }
    if (keys->m_vStart)
    {
        S_00e0c750_Node* pParent;
        pParent = activeNodeIn->m_parent;
        S_00e0c750_Node* prev = pParent->m_children[0];
        if (prev != activeNodeIn)
        {
            for (int i = 0; i < pParent->m_numChildren; ++i)
            {
                if (pParent->m_children[i] == activeNodeIn)
                {
                    prev = pParent->m_children[i - 1];
                    break;
                }
            }
            while (prev->m_numChildren > 0 && prev->m_expanded)
            {
                prev = prev->m_children[prev->m_numChildren - 1];
            }
            parent = prev;
        }
        else if (pParent->m_parent)
        {
            parent = pParent;
        }
    }
    if (keys->m_down)
    {
        S_00e0c750_Node* c;
        c = parent;
        if (parent->m_numChildren > 0 && parent->m_expanded)
        {
            parent = parent->m_children[0];
        }
        else
        {
            for (;;)
            {
                for (int i = 0; i < c->m_parent->m_numChildren; ++i)
                {
                    if (c->m_parent->m_children[i] == c)
                    {
                        if (i < c->m_parent->m_numChildren - 1)
                        {
                            parent = c->m_parent->m_children[i + 1];
                            goto done_down;
                        }
                    }
                }
                if (!c->m_parent->m_parent)
                {
                    break;
                }
                c = c->m_parent;
            }
        done_down:;
        }
    }
    if (keys->m_fMinimumU)
    {
        if (parent->m_expanded)
        {
            parent->m_expanded = 0;
        }
        else if (parent->m_parent->m_parent)
        {
            parent = parent->m_parent;
            parent->m_expanded = 0;
        }
    }
    if (keys->m_fMaximumU)
    {
        if (0 == parent->m_expanded)
        {
            parent->m_expanded = 1;
        }
        parent->m_expanded = 1;
    }
    return parent;
}

struct E0CC40Node
{
    float m_iSlotIds[16];
    double m_base;
};

E0CC40Node* __cdecl findChildNode(E0CC40Node* currentNode, double sampleTime, int absoluteTimeIndex);

// Walks down from hint (or root if hint is null or its axis value plus base is below time) via FUN_00e10820 until no child is returned, then returns the node.
// @fnv 0x00e0cc40
// src: XBOX_RETAIL_PDB 0x00e0cc40
// pdb: getNodeAtSample | hkMonitorStreamAnalyzer.obj | retail, object-file gap fill, high
// pdb params: currentNode, lastHit, sampleTime, absoluteTimeIndex
E0CC40Node* __cdecl getNodeAtSample(E0CC40Node* currentNode, E0CC40Node* lastHit, double sampleTime, int absoluteTimeIndex)
{
    E0CC40Node* node = lastHit;
    if (!node || !(node->m_iSlotIds[absoluteTimeIndex] + node->m_base >= sampleTime))
        node = currentNode;
    while (node)
    {
        E0CC40Node* child = findChildNode(node, sampleTime, absoluteTimeIndex);
        if (!child)
            break;
        node = child;
    }
    return node;
}

// FUN_00e0ccf0 - a member function of the class that owns the spawned-entry array.
// The class layout is reconstructed from the code: +0x00 m_entries (SpawnedEntry*),
struct SpawnedEntry
{
    int unk00;
    int unk04;
    int unk08;
};

struct FUN_00e0ccf0_cls
{
    SpawnedEntry* m_entries;
    int m_uiItemCount;
    int unk08;
    int unk0C;
    int m_unk10;
    void hkMonitorStreamAnalyzer_reset();
};

// Proxy used to force MSVC 2008 to materialise the element address in a register
// (base + byte offset) instead of folding it into the store's addressing mode.
struct EntryRef
{
    SpawnedEntry* p;
    void operator=(int value)
    {
        p->unk04 = value;
    }
};

static __forceinline EntryRef MakeRef(SpawnedEntry* e)
{
    EntryRef r;
    r.p = e;
    return r;
}

// @fnv 0x00e0ccf0
// src: HAVOK_LIB 0x00e0ccf0
// pdb: hkMonitorStreamAnalyzer::reset | hkMonitorStreamAnalyzer.obj | debug, upstream name already matches, high
void FUN_00e0ccf0_cls::hkMonitorStreamAnalyzer_reset()
{
    m_unk10 = 0;
    int i = 0;
    if (m_uiItemCount > i)
    {
        unsigned int off = 0;
        do
        {
            SpawnedEntry* e = (SpawnedEntry*)((char*)m_entries + off);
            ++i;
            MakeRef(e) = 0;
            off += 12;
        } while (i < m_uiItemCount);
    }
}

struct Singleton
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    void* unk10;
};

struct Sink
{
    void hkMapBase_unsigned_long_unsigned_long_hkMapOperations_unsigned_long_insert(void* a, int b, int c);
};

// @fnv 0x00e0cd20
// pdb: hkMonitorStreamAnalyzer::extractStringMap | hkMonitorStreamAnalyzer.obj | debug, object-file run extension, low
// pdb params: frameStart, frameEnd, map
// pdb locals: assertBuf, ostr
void __cdecl ProcessRecords(unsigned char* pRecords, unsigned char* end, Sink* sink)
{
    while (pRecords < end)
    {
        unsigned int v = *(unsigned int*)pRecords;
        if (v < 10)
        {
            pRecords += 4;
            continue;
        }
        Singleton* pSingleton = (Singleton*)hkMemoryRouter_getInstance();
        sink->hkMapBase_unsigned_long_unsigned_long_hkMapOperations_unsigned_long_insert(pSingleton->unk10, (int)v, (int)v);
        char* s = *(char**)pRecords;
        switch (*s)
        {
        case 0x45:
        case 0x53:
        case 0x54:
        case 0x6c: {
            pRecords += 0xc;
            break;
        }
        case 0x4f: {
            int w = *(int*)(pRecords + 0xc);
            Singleton* g = (Singleton*)hkMemoryRouter_getInstance();
            sink->hkMapBase_unsigned_long_unsigned_long_hkMapOperations_unsigned_long_insert(g->unk10, w, w);
            pRecords += 0x10;
            break;
        }
        case 0x4c: {
            int w = *(int*)(pRecords + 0xc);
            Singleton* g = (Singleton*)hkMemoryRouter_getInstance();
            sink->hkMapBase_unsigned_long_unsigned_long_hkMapOperations_unsigned_long_insert(g->unk10, w, w);
            pRecords += 0x10;
            break;
        }
        case 0x4d: {
            pRecords += 8;
            break;
        }
        case 0x4e:
        case 0x50: {
            pRecords += 4;
            break;
        }
        case 0x70: {
            pRecords += 4;
            break;
        }
        default:
            return;
        }
    }
}



struct S_Flag
{
    char b;
    __forceinline S_Flag()
    {
        b = 0;
    }
    __forceinline S_Flag(const S_Flag& o)
    {
        b = o.b;
    }
};

void* __cdecl hkMonitorStreamAnalyzer_makeStatisticsTreeForMultipleFrames(void* threadId, int reuseNodesIfPossible, S_Flag aFlag);
void __cdecl hkMonitorStreamAnalyzer_writeStatisticsDetails(int outstream, void* nodes, int numThreads, int numSpus, int reportLevel, int nodeIdForFrameOverview, int showMultithreadedSummary);

struct FUN_00e0d0a0_s
{
    void hkMonitorStreamAnalyzer_Node_dtor();
};

struct Array_e10630
{
    void** m_data;
    int m_iElementCount;
    unsigned int m_iCapacityState;
};

struct FUN_00e10630_cls
{
    int unk00;
    int m_count04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int m_18;
    int m_1c;
    int m_20;
    void ProcessItems(int a1, int a2);
};

// Collects m_count04 items via FUN_00e0ee00 into a temporary array, passes it to FUN_00e0fec0, then calls ClearItems and frees each item through the allocator.
// @fnv 0x00e10630
// pdb: hkMonitorStreamAnalyzer::writeStatistics | hkMonitorStreamAnalyzer.obj | retail, object-file run extension, low
// pdb params: outStream, reportLevel
// pdb locals: nodes, node
void FUN_00e10630_cls::ProcessItems(int a1, int a2)
{
    Array_e10630 arr;
    arr.m_data = 0;
    arr.m_iElementCount = 0;
    arr.m_iCapacityState = 0x80000000u;

    for (int i = 0; i < this->m_count04; ++i)
    {
        void* item = hkMonitorStreamAnalyzer_makeStatisticsTreeForMultipleFrames(this, i, S_Flag());
        hkMemoryRouter* holder = hkMemoryRouter_getInstance();
        if (arr.m_iElementCount == (int)(arr.m_iCapacityState & 0x3fffffffu))
        {
            ResizeAudioStream(holder->m_heap, &arr, 4);
        }
        arr.m_data[arr.m_iElementCount++] = item;
    }

    hkMonitorStreamAnalyzer_writeStatisticsDetails(a1, &arr, this->m_18, this->m_1c, a2, this->m_20, 1);

    for (int j = 0; j < arr.m_iElementCount; ++j)
    {
        void* item = arr.m_data[j];
        if (item)
        {
            ((FUN_00e0d0a0_s*)item)->hkMonitorStreamAnalyzer_Node_dtor();
            hkMemoryRouter* holder = hkMemoryRouter_getInstance();
            holder->m_heap->blockFree(item, 0x58);
        }
    }

    hkMemoryRouter* holder = hkMemoryRouter_getInstance();
    hkMemoryAllocator* alloc = holder->m_heap;
    arr.m_iElementCount = 0;
    if ((arr.m_iCapacityState & 0x80000000u) == 0)
    {
        alloc->bufFree(arr.m_data, (arr.m_iCapacityState & 0x3fffffffu) * 4);
    }
}

struct FUN_00e0f700_s
{
    void* GetSelf_00e0f700(int dummy);
};

// @fnv 0x00e0f700
// src: GUESS 0x00e0f700 (confidence: high)
void* FUN_00e0f700_s::GetSelf_00e0f700(int dummy)
{
    return this;
}

struct S00e0c690_entry
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int m_4c;
};

struct FUN_00e0c690_owner
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    S00e0c690_entry** m_30;
    int m_34;
};

extern FUN_00e0c690_owner* g_00e0c690_owner;

extern "C" int __cdecl hkString_strCmp(int a, unsigned int b);

// Checks the cached index, then scans entries for a matching m_4c; stores the scanned index on a match.
// @fnv 0x00e0c690
// src: HAVOK_LIB 0x00e0c690
// pdb: findChildWithHint | hkMonitorStreamAnalyzer.obj | retail, upstream name already matches, high
// pdb params: mainNode, childName, childId
static __declspec(noinline) unsigned char findChildWithHint(unsigned int mainNode, int* childName, FUN_00e0c690_owner* childId)
{
    unsigned int* pa = &mainNode;
    int idx = *childName;
    if (childId->m_34 > idx)
    {
        S00e0c690_entry*& e = childId->m_30[idx];
        if (hkString_strCmp(e->m_4c, *pa) == 0)
        {
            return 1;
        }
    }
    for (int i = 0; i < childId->m_34; ++i)
    {
        S00e0c690_entry*& e = childId->m_30[i];
        if (hkString_strCmp(e->m_4c, *pa) == 0)
        {
            *childName = i;
            return 1;
        }
    }
    return 0;
}

unsigned char __cdecl S00e0c690_Wrap(unsigned int a1, int* a2)
{
    return findChildWithHint(a1, a2, g_00e0c690_owner);
}

struct Node_e0c8e0
{
    float values[8];
    unsigned short counts[8];
    Node_e0c8e0** children;
    int childCount;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    const char* name;
};

struct __declspec(align(64)) LineBuf_e0c8e0
{
    int c00;
    int c01;
    int c02;
    int c03;
    int c04;
    int c05;
    int c06;
    int c07;
    int c08;
    int c09;
    int d00;
    int d01;
    int d02;
    int d03;
    int d04;
    int d05;
    int d06;
    int d07;
    int d08;
    int d09;
    int e00;
    int e01;
    int e02;
    int e03;
    int e04;
    int e05;
    int e06;
    int e07;
    int e08;
    int e09;
    int f00;
    int f01;
    int f02;
    int f03;
    int f04;
    int f05;
    int f06;
    int f07;
    int f08;
    int f09;
    int g00;
    int g01;
    int g02;
    int g03;
    int g04;
    int g05;
    int g06;
    int g07;
    int g08;
    int g09;
};

// Writes the node name, maximum nonzero count, and scaled values to stream, then processes each child at depth + 1.
// @fnv 0x00e0c8e0
// src: HAVOK_LIB 0x00e0c8e0
// pdb: hkWriteRec | hkMonitorStreamAnalyzer.obj | retail, upstream name already matches, high
// pdb params: outstream, node, RecDepth, factor
// pdb locals: buffer
void __cdecl hkWriteRec(void* outstream, Node_e0c8e0* node, int RecDepth, float factor)
{
    if (RecDepth != 0)
    {
        if (RecDepth > 1)
        {
            int n = RecDepth - 1;
            do
            {
                hkOstream_printf(outstream, "\t");
                --n;
            } while (n != 0);
        }

        unsigned short* pCounts = node->counts;
        int maxv = 0;
        int iNonZero = 0;
        if (node->counts[0] != 0)
        {
            ++iNonZero;
            if ((int)node->counts[0] > maxv)
                maxv = (int)node->counts[0];
        }
        if (node->counts[1] != 0)
        {
            ++iNonZero;
            if ((int)node->counts[1] > maxv)
                maxv = (int)node->counts[1];
        }
        if (node->counts[2] != 0)
        {
            ++iNonZero;
            if ((int)node->counts[2] > maxv)
                maxv = (int)node->counts[2];
        }
        if (node->counts[3] != 0)
        {
            ++iNonZero;
            if ((int)node->counts[3] > maxv)
                maxv = (int)node->counts[3];
        }
        if (node->counts[4] != 0)
        {
            ++iNonZero;
            if ((int)node->counts[4] > maxv)
                maxv = (int)node->counts[4];
        }
        if (node->counts[5] != 0)
        {
            ++iNonZero;
            if ((int)node->counts[5] > maxv)
                maxv = (int)node->counts[5];
        }
        if (node->counts[6] != 0)
        {
            ++iNonZero;
            if ((int)node->counts[6] > maxv)
                maxv = (int)node->counts[6];
        }
        if (node->counts[7] != 0)
        {
            ++iNonZero;
            if ((int)node->counts[7] > maxv)
                maxv = (int)node->counts[7];
        }

        LineBuf_e0c8e0 buf;
        hkString_snprintf((char*)&buf, 200, "%s(%i)", node->name, maxv);
        if (maxv <= 1)
            hkString_snprintf((char*)&buf, 200, "%s", node->name);
        else if (factor == 1.0f)
            hkString_snprintf((char*)&buf, 200, "%s (%i)", node->name, maxv);
        else
            hkString_snprintf((char*)&buf, 200, "%s (%4.1f)", node->name, factor * maxv);

        hkOstream_printf(outstream, "%-32s", &buf);

        int tabs = 3;
        do
        {
            hkOstream_printf(outstream, "\t");
            --tabs;
        } while (tabs != 0);

        if (iNonZero > 0)
        {
            int iRemaining = iNonZero;
            unsigned short* p = pCounts;
            for (int i = 0; i < 8; ++i, ++p)
            {
                int c = *p;
                if (c != 0)
                {
                    float v = node->values[i] * factor;
                    if (c < maxv)
                        v *= (float)maxv / (float)c;
                    --iRemaining;
                    if (iRemaining != 0)
                        hkOstream_printf(outstream, "% 12.3f: ", v);
                    else
                        hkOstream_printf(outstream, "% 12.3f\n", v);
                }
            }
        }
        else
        {
            hkOstream_printf(outstream, "% 12.3f\n", 0.0);
        }
    }

    for (int i = 0; i < node->childCount; ++i)
        hkWriteRec(outstream, node->children[i], RecDepth + 1, factor);
}

struct S_00e0cbe0_Entry
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
};

struct S_00e0cbe0_Owner
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    S_00e0cbe0_Entry** unk30;
    int unk34;
};

int __cdecl hkString_strCmp(int a, int b);

// Searches owner->unk30 for an entry matching key, then returns the first subsequent entry whose unk4c fails FUN_00cb0fa0 against value.
// @fnv 0x00e0cbe0
// src: HAVOK_LIB 0x00e0cbe0
// pdb: hkFindNextChildByName | hkMonitorStreamAnalyzer.obj | retail, upstream name already matches, high
// pdb params: node, childName, oldChild
static __declspec(noinline) int __cdecl hkFindNextChildByName(S_00e0cbe0_Owner* node, S_00e0cbe0_Entry* childName, int oldChild)
{
    int index;
    int* piValue = &oldChild;

    index = 0;
    while (index < node->unk34)
    {
        if (node->unk30[index] == childName)
            break;
        ++index;
    }

    ++index;
    if (index >= node->unk34)
        return 0;

    do
    {
        S_00e0cbe0_Entry** slot = &node->unk30[index];
        if (!hkString_strCmp(*piValue, (*slot)->unk4c))
            return reinterpret_cast<int>(node->unk30[index]);
        ++index;
    } while (index < node->unk34);

    return 0;
}

int __cdecl S00e0cbe0_Call(S_00e0cbe0_Owner* owner, S_00e0cbe0_Entry* key, int value)
{
    return hkFindNextChildByName(owner, key, value);
}

void __cdecl hkMonitorStreamAnalyzer_writeStatisticsDetailsToTga(void* nodeList, void* input, void* frameInfos, int outStream, int sampleInfo);
void __cdecl hkArrayUtil__reserve(hkMemoryAllocator* mem, void* array, int numElem, int sizeElem);
struct TempArray830
{
    void** data;
    int size;
    int capacity;
    void* local[6];
    TempArray830() : data(local), size(0), capacity(0x80000006)
    {}
    void reserve(int count)
    {
        hkMemoryAllocator& heap = hkMemoryRouter_getInstance()->heap();
        int cap = capacity & 0x3fffffff;
        if (cap < count)
        {
            int newCap = cap * 2;
            if (count >= newCap)
                newCap = count;
            hkArrayUtil__reserve(&heap, this, newCap, 4);
        }
    }
    void release()
    {
        hkMemoryAllocator& heap = hkMemoryRouter_getInstance()->heap();
        size = 0;
        if ((capacity & 0x80000000u) == 0)
            heap.bufFree(data, (capacity & 0x3fffffff) * 4);
    }
};
void __cdecl hkArrayUtil__reserve(hkMemoryAllocator* mem, void* array, int numElem, int sizeElem);
struct Owner830
{
    void* data;
    int count;
    void hkMonitorStreamAnalyzer_drawThreadsToTga(void* input, int outStream);
};
// Builds a TempArray830 of item pointers from count, calls FUN_00e0e470, then clears and frees each item and releases the array.
// @fnv 0x00e0f5e0
// src: HAVOK_LIB 0x00e0f5e0
// pdb: hkMonitorStreamAnalyzer::drawThreadsToTga | hkMonitorStreamAnalyzer.obj | retail, upstream name already matches, high
// pdb params: input, outStream
// pdb locals: nodeList
void Owner830::hkMonitorStreamAnalyzer_drawThreadsToTga(void* input, int outStream)
{
    TempArray830 temp;
    int iCount = count;
    temp.reserve(iCount);
    temp.size = iCount;
    for (int i = 0; i < iCount; i++)
        temp.data[i] = hkMonitorStreamAnalyzer_makeStatisticsTreeForMultipleFrames(this, i, S_Flag());
    hkMonitorStreamAnalyzer_writeStatisticsDetailsToTga(&temp, input, this, outStream, 0);
    for (int j = 0; j < iCount; j++)
    {
        FUN_00e0d0a0_s* p = (FUN_00e0d0a0_s*)temp.data[j];
        if (p)
        {
            p->hkMonitorStreamAnalyzer_Node_dtor();
            hkMemoryAllocator& heap = hkMemoryRouter_getInstance()->heap();
            heap.blockFree(p, 0x58);
        }
    }
    temp.release();
}

struct FUN_00e0d000;
struct FUN_00e0d000Array
{
    FUN_00e0d000* data;
    int size;
    int capacity;
    FUN_00e0d000Array() : data(0), size(0), capacity(0x80000000)
    {}
    FUN_00e0d000& AllocatePair();
};
struct FUN_00e0d000
{
    float values[8];
    unsigned short counts[8];
    FUN_00e0d000** children;
    int childCount;
    int childCapacity;
    int unk3c;
    int unk40;
    int unk44;
    FUN_00e0d000* linked;
    const char* name;
    int flags;
    int unk54;
    FUN_00e0d000() : children(0), childCount(0), childCapacity(0x80000000)
    {}
    FUN_00e0d000(int, const char*, int);
    __forceinline void accumulate(const FUN_00e0d000& src)
    {
        for (int i = 0; i < 8; ++i)
        {
            values[i] += src.values[i];
            counts[i] += src.counts[i];
        }
    }
};
struct FUN_00e0d000Total : FUN_00e0d000
{
    FUN_00e0d000Array linkedFUN_00e0d000;
    FUN_00e0d000Array childFUN_00e0d000;
    FUN_00e0d000Total() : FUN_00e0d000(0, 0, 0)
    {}
};
struct FUN_00e0d000Map
{
    FUN_00e0d000Total* GetValue(const char*, int);
    void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(const char*, FUN_00e0d000Total*);
};
int __cdecl hkString_strCmp(const char*, const char*);
void __cdecl hkArrayUtil__reserve(hkMemoryAllocator*, FUN_00e0d000Array*, int, int);
__forceinline FUN_00e0d000& FUN_00e0d000Array::AllocatePair()
{
    hkMemoryAllocator& heap = debugHeap(hkMemoryRouter_getInstance());
    int oldSize = size;
    int count = oldSize + 1;
    int cap = capacity & 0x3fffffff;
    if (cap < count)
    {
        int newCap = cap * 2;
        if (count < newCap)
            count = newCap;
        hkArrayUtil__reserve(&heap, this, count, sizeof(FUN_00e0d000));
    }
    new (data + size) FUN_00e0d000;
    ++size;
    return data[oldSize];
}
__forceinline FUN_00e0d000* findOrAdd(FUN_00e0d000Array& array, const char* name)
{
    int i;
    FUN_00e0d000* found;
    for (i = array.size - 1; i >= 0; --i)
    {
        found = &array.data[i];
        if (hkString_strCmp(name, found->name) == 0)
            break;
    }
    if (i < 0)
    {
        found = new (&array.AllocatePair()) FUN_00e0d000(0, name, 0);
    }
    return found;
}
// Recursively accumulates node stats into a total entry in the map, including its children and linked node.
// @fnv 0x00e0f880
// src: HAVOK_LIB 0x00e0f880
// pdb: hkBuildSizePerName | hkMonitorStreamAnalyzer.obj | retail, upstream name already matches, high
// pdb params: node, mapOut
void __cdecl hkBuildSizePerName(FUN_00e0d000* node, FUN_00e0d000Map* mapOut)
{
    const char* name = node->name;
    FUN_00e0d000Total* total = mapOut->GetValue(name, 0);
    if (!total)
    {
        total =
            new (debugHeap(hkMemoryRouter_getInstance()).blockAlloc(sizeof(FUN_00e0d000Total)))
                FUN_00e0d000Total;
        total->name = name;
        mapOut->hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(name, total);
    }
    total->accumulate(*node);
    for (int i = 0; i < node->childCount; ++i)
    {
        FUN_00e0d000* child = node->children[i];
        hkBuildSizePerName(child, mapOut);
        FUN_00e0d000* childTotal = findOrAdd(total->childFUN_00e0d000, child->name);
        childTotal->accumulate(*child);
    }
    if (node->linked)
    {
        int index;
        FUN_00e0d000* linkedTotal;
        const char* linkedName = node->linked->name;
        for (index = total->linkedFUN_00e0d000.size - 1; index >= 0; --index)
        {
            linkedTotal = &total->linkedFUN_00e0d000.data[index];
            if (hkString_strCmp(linkedName, linkedTotal->name) == 0)
                break;
        }
        if (index < 0)
            linkedTotal = new (&total->linkedFUN_00e0d000.AllocatePair()) FUN_00e0d000(0, linkedName, 0);
        linkedTotal->accumulate(*node->linked);
    }
}

extern unsigned int DAT_011bdea0[];

extern "C" unsigned int e0c1c0_tblidx(void);
extern volatile int g_e0c1c0_stride;
extern unsigned int* volatile g_e0c1c0_out;

// @fnv 0x00e0c1c0
// src: HAVOK_LIB 0x00e0c1c0
static __declspec(noinline) void drawDigit(unsigned int aiIndex, int stride, unsigned int* out)
{
    unsigned int* entry = (unsigned int*)((unsigned int* volatile*)DAT_011bdea0)[aiIndex];
    int stride4 = stride * 4;
    unsigned int* src = entry + 6;
    int shift = 0;

    do
    {
        unsigned int* dst = (unsigned int*)((unsigned char*)out + shift);
        unsigned int* p = src;
        int j = 7;

        do
        {
            unsigned int v = *p << shift;
            if (v & 0xf0000000u)
            {
                *dst = 0xff000000u;
            }
            p -= 1;
            dst = (unsigned int*)((char*)dst + stride4);
            --j;
        } while (j);

        shift += 4;
    } while (shift < 0x20);
}

void e0c1c0_caller(void)
{
    drawDigit(e0c1c0_tblidx(), g_e0c1c0_stride, g_e0c1c0_out);
}

struct S00e0c210_Obj
{
    int unk00;
};

// src: HAVOK_LIB 0x00e0c1c0
static __declspec(noinline) void drawDigit(S00e0c210_Obj* self, int digit, int* out)
{
    int** pout = &out;
    self->unk00 = digit;
    self = (S00e0c210_Obj*)((int)self + digit);
    (*pout)[0] = self->unk00;
}

// Computes four decimal digits from thousands through ones, passing each to FUN_00e0c1c0 and advancing out by seven integers.
// @fnv 0x00e0c210
// src: HAVOK_LIB 0x00e0c210
// pdb: drawNumber | hkMonitorStreamAnalyzer.obj | retail, upstream name already matches, high
// pdb params: nr, currentY, outputPixelWidth, texture
static __declspec(noinline) void __cdecl drawNumber(int value, S00e0c210_Obj* self, int* out)
{
    int place = 1000;
    int* cur = out;
    S00e0c210_Obj** ppSelf = &self;
    int ten = 10;
    do
    {
        int quotient = value / place;
        int digit = quotient % ten;
        drawDigit(*ppSelf, digit, cur);
        place /= 10;
        cur += 7;
    } while (place >= 1);
}

void __cdecl S00e0c210_Entry(int value, S00e0c210_Obj* self)
{
    drawNumber(value, self, 0);
}

union CommandWord
{
    unsigned int tag;
    const char* name;
};
struct NamedCommand
{
    CommandWord command;
    unsigned int time0;
    unsigned int time1;
    CommandWord object;
};
struct ValueCommand
{
    CommandWord command;
    float value;
};
struct SomeMap
{
    int __thiscall LookupBucketValue(unsigned int key, const char** out);
};


template <typename T> __forceinline T doSwap(T val)
{
    union
    {
        T val;
        unsigned int u;
        unsigned char b[4];
    } in, out;
    in.val = val;
    out.b[0] = (unsigned char)(in.u >> 24);
    out.b[1] = (unsigned char)(in.u >> 16);
    out.b[2] = (unsigned char)(in.u >> 8);
    out.b[3] = (unsigned char)(in.u);
    return out.val;
}

template <class T> __forceinline void swapInPlace(T& val)
{
    union
    {
        T val;
        unsigned int u;
    } in;
    union
    {
        T val;
        unsigned char b[4];
    } out;
    in.val = val;
    out.b[0] = (unsigned char)(in.u >> 24);
    out.b[1] = (unsigned char)(in.u >> 16);
    out.b[2] = (unsigned char)(in.u >> 8);
    out.b[3] = (unsigned char)in.u;
    val = out.val;
}
__forceinline bool isSmallTag(CommandWord* c, unsigned int tag, hkBool swap)
{
    if (!swap)
    {
        if (tag >= 10)
            return false;
        return true;
    }
    unsigned int s = doSwap(tag);
    if (s < 10)
    {
        c->tag = s;
        return true;
    }
    return false;
}
// Walks a command buffer, resolves command and object tags to names via map, and byte-swaps timing and value fields when needed.
// @fnv 0x00e0c350
// src: HAVOK_LIB 0x00e0c350
// pdb: hkMonitorStreamAnalyzer::applyStringMap | hkMonitorStreamAnalyzer.obj | retail, upstream name already matches, high
// pdb params: frameStart, frameEnd, map, endianSwap
// pdb locals: assertBuf, ostr
void __cdecl hkMonitorStreamAnalyzer_applyStringMap(char* frameStart, const char* frameEnd, SomeMap* map, hkBool endianSwap)
{
    if (frameStart >= frameEnd)
        return;
loop:
    unsigned int tag = ((CommandWord*)frameStart)->tag;
    if (!isSmallTag((CommandWord*)frameStart, tag, endianSwap))
        goto do_command;
advance:
    frameStart += 4;
next:
    if (frameStart < frameEnd)
        goto loop;
    return;
do_command:
    const char* str;
    if (map->LookupBucketValue(tag, &str) != 0)
    {
        return;
    }
    ((CommandWord*)frameStart)->name = str;

    switch (str[0])
    {
    case 'E':
    case 'S':
    case 'T':
    case 'l': {
        char* cur = frameStart;
        frameStart += 12;
        if (endianSwap)
        {
            swapInPlace(((hkMonitorStream::TimerCommand*)cur)->m_time0);
            swapInPlace(((hkMonitorStream::TimerCommand*)cur)->m_time1);
        }
        goto next;
    }
    case 'F':
    case 'N':
    case 'P':
    case 'p':
        goto advance;

    case 'O': {
        char* cur = frameStart;
        frameStart += 16;
        unsigned int key = ((NamedCommand*)cur)->object.tag;
        const char* pObjectName;
        if (map->LookupBucketValue(key, &pObjectName) == 0)
        {
            ((NamedCommand*)cur)->object.name = pObjectName;
        }
        if (endianSwap)
        {
            swapInPlace(((hkMonitorStream::TimerCommand*)cur)->m_time0);
            swapInPlace(((hkMonitorStream::TimerCommand*)cur)->m_time1);
        }
        goto next;
    }
    case 'L': {
        char* cur = frameStart;
        frameStart += 16;
        unsigned int key = ((NamedCommand*)cur)->object.tag;
        const char* pObjectName;
        if (map->LookupBucketValue(key, &pObjectName) == 0)
        {
            ((NamedCommand*)cur)->object.name = pObjectName;
        }
        if (endianSwap)
        {
            swapInPlace(((hkMonitorStream::TimerCommand*)cur)->m_time0);
            swapInPlace(((hkMonitorStream::TimerCommand*)cur)->m_time1);
        }
        goto next;
    }
    case 'M': {
        char* cur = frameStart;
        frameStart += 8;
        if (endianSwap)
        {
            swapInPlace(((ValueCommand*)cur)->value);
        }
        goto next;
    }
    default:
        return;
    }
}

extern int __cdecl hkString_strCmp(const char* a, const char* b);
struct RecEntry
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    const char* unk4c;
};
struct RecBox
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    RecEntry** unk30;
    int unk34;
};
struct NameArg
{
    const char* unk00;
};
// Searches box->unk30 for a RecEntry whose unk4c matches name.unk00, returning the first match or the first entry when flag is set and no match is found.
// @fnv 0x00e0cb80
// src: HAVOK_LIB 0x00e0cb80
// pdb: hkFindChildByName | hkMonitorStreamAnalyzer.obj | retail, upstream name already matches, high
// pdb params: node, childName, searchAnyChild
static __declspec(noinline) RecEntry* hkFindChildByName(RecBox* node, NameArg childName, bool searchAnyChild)
{
    const char* n = childName.unk00;
    for (int i = 0; i < node->unk34; ++i)
    {
        RecEntry*& e = node->unk30[i];
        if (hkString_strCmp(n, e->unk4c) == 0)
            return node->unk30[i];
    }
    if (searchAnyChild && node->unk34 > 0)
        return node->unk30[0];
    return 0;
}
volatile int g_in_name;
RecBox* volatile g_in_box;
void* volatile g_out;
void* volatile g_out2;
void CallTarget_e0cb80()
{
    RecBox* box = g_in_box;
    NameArg a;
    a.unk00 = (const char*)g_in_name;
    g_out = hkFindChildByName(box, a, true);
    a.unk00 = (const char*)g_in_name;
    g_out2 = hkFindChildByName(box, a, false);
}

namespace fnv_00e0d100 {
struct NameArg
{
    const char* value;
};
struct IntArg
{
    int value;
};
struct BoolArg
{
    bool value;
};
__forceinline FUN_00e0d000*& childAt(FUN_00e0d000* parent, int i)
{
    return parent->children[i];
}
// Searches the parent's children by name when findExisting is true, then allocates and constructs a child if no match is returned.
// @fnv 0x00e0d100
// src: HAVOK_LIB 0x00e0d100
// pdb: createNewNode | hkMonitorStreamAnalyzer.obj | retail, upstream name already matches, high
// pdb params: parent, name, type, wantNodeReuse
static __declspec(noinline) FUN_00e0d000* createNewNode(FUN_00e0d000* parent, NameArg name, IntArg type,
                                                       BoolArg wantNodeReuse)
{
    const char* key = name.value;
    if (wantNodeReuse.value)
    {
        int i = 0;
        {
            while (parent && key && i < parent->childCount)
            {
                if (childAt(parent, i)->name && hkString_strCmp(childAt(parent, i)->name, key) == 0)
                    return childAt(parent, i);
                ++i;
            }
        }
    }
    void* storage = ((hkMemoryRouter*)hkMemoryRouter_getInstance())->heap().blockAlloc(0x58);
    if (storage)
        return new (storage) FUN_00e0d000((int)parent, key, type.value);
    return 0;
}
FUN_00e0d000* CallCreate(FUN_00e0d000* parent, NameArg name, IntArg extra, BoolArg findExisting)
{
    return createNewNode(parent, name, extra, findExisting);
}
}  // namespace fnv_00e0d100

void __cdecl hkArrayUtil__reserve(hkMemoryAllocator*, void*, int, int);
void __cdecl hkOstream_printf(void*, const char*, ...);
struct FUN_00e108b0
{
    char* data;
    int size;
    int capacity;
    FUN_00e108b0();
    void reserve(hkMemoryAllocator& a, int n)
    {
        if ((capacity & 0x3fffffff) < n)
        {
            int c = (capacity & 0x3fffffff) * 2;
            if (c <= n)
                c = n;
            hkArrayUtil__reserve(&a, this, c, 1);
        }
    }
    void reserve(int n)
    {
        reserve(debugHeap(hkMemoryRouter_getInstance()), n);
        size = n;
    }
    void append(char c)
    {
        hkMemoryRouter* r = (hkMemoryRouter*)hkMemoryRouter_getInstance();
        if (size == (capacity & 0x3fffffff))
            ResizeAudioStream(&debugHeap(r), this, 1);
        data[size++] = c;
    }
    void clearAndFree(hkMemoryAllocator& a)
    {
        if ((capacity & 0x80000000u) == 0)
            a.bufFree(data, capacity & 0x3fffffff);
    }
    void clearAndFree()
    {
        hkMemoryAllocator& a = debugHeap(hkMemoryRouter_getInstance());
        size = 0;
        clearAndFree(a);
    }
};
struct DumpFrame
{
    const char* heading;
    int a, b;
    int time;
    int d, e;
    int thread;
    int begin, end;
};
struct DumpFrames
{
    DumpFrame* data;
    int size, capacity;
};
struct DumpCommand
{
    const char* name;
    union
    {
        unsigned int timer;
        float value;
        void* pointer;
    } first;
    unsigned int second;
    const char* split;
};
struct DumpState
{
    DumpFrames* frames;
    int count, capacity;
    char* commands;
    int size, cap;
    int threads, spus;
    void hkMonitorStreamAnalyzer_writeRawStatistics(void* os);
};
// Writes statistics dump info, frame headers, and indented timer/value/alloc commands to a stream, freeing the indent buffer on exit.
// @fnv 0x00e0eef0
// src: HAVOK_LIB 0x00e0eef0
// pdb: hkMonitorStreamAnalyzer::writeRawStatistics | hkMonitorStreamAnalyzer.obj | retail, string-set bridge, high
// pdb params: os
// pdb locals: indenter, threadIndex, assertBuf, ostr
void DumpState::hkMonitorStreamAnalyzer_writeRawStatistics(void* os)
{
    hkMemoryAllocator* cleanupAllocator;
    FUN_00e108b0 indent;
    hkOstream_printf(os, "StatisticsDumpInfo(num_threads=%i, num_spus=%i, num_frames=%i)\n", threads, spus,
                 frames->size);
    for (int i = 0; i < count; i++)
    {
        DumpFrames& f = frames[i];
        for (int j = 0; j < f.size; j++)
        {
            DumpFrame& frame = f.data[j];
            hkOstream_printf(os, "FrameInfo(heading='%s', frame=%i, thread_id=%i, time_counter=%i)\n", frame.heading, j,
                         frame.thread, frame.time);
            DumpCommand* p = (DumpCommand*)(commands + frame.begin);
            DumpCommand* end = (DumpCommand*)(commands + frame.end);
            indent.reserve(1);
            indent.data[0] = 0;
            while (p < end)
            {
                switch (*p->name)
                {
                case 'T':
                    hkOstream_printf(os, "%sTimerBegin('%s',%u,%u)\n", indent.data, p->name + 2, p->first.timer,
                                 p->second);
                    indent.data[indent.size - 1] = ' ';
                    indent.append(' ');
                    indent.append(0);
                    p = (DumpCommand*)((char*)p + 12);
                    break;
                case 'E':
                    indent.size -= 2;
                    indent.data[indent.size - 1] = 0;
                    hkOstream_printf(os, "%sTimerEnd('%s',%u,%u)\n", indent.data, p->name + 2, p->first.timer,
                                 p->second);
                    p = (DumpCommand*)((char*)p + 12);
                    break;
                case 'L':
                    hkOstream_printf(os, "%sTimerBegin('%s', %u, %u)\n", indent.data, p->name + 2, p->first.timer,
                                 p->second);
                    hkOstream_printf(os, "%sTimerSplit('%s', %u, %u)\n", indent.data, p->split + 2, p->first.timer,
                                 p->second);
                    indent.data[indent.size - 1] = ' ';
                    indent.append(' ');
                    indent.append(0);
                    p = (DumpCommand*)((char*)p + 16);
                    break;
                case 'S':
                    indent.size -= 2;
                    indent.data[indent.size - 1] = 0;
                    hkOstream_printf(os, "%sTimerSplit('%s', %u, %u)\n", indent.data, p->name + 2, p->first.timer,
                                 p->second);
                    indent.data[indent.size - 1] = ' ';
                    indent.append(' ');
                    indent.append(0);
                    p = (DumpCommand*)((char*)p + 12);
                    break;
                case 'l':
                    indent.size -= 2;
                    indent.data[indent.size - 1] = 0;
                    hkOstream_printf(os, "%sTimerEnd('%s', %u, %u)\n", indent.data, p->name + 2, p->first.timer,
                                 p->second);
                    p = (DumpCommand*)((char*)p + 12);
                    break;
                case 'M':
                    hkOstream_printf(os, "%sAddValue(%s,%f)\n", indent.data, p->name + 1, p->first.value);
                    p = (DumpCommand*)((char*)p + 8);
                    break;
                case 'N':
                    p = (DumpCommand*)((char*)p + 4);
                    break;
                case 'm': {
                    int bytes = p->second & 0x7fffffff;
                    const char* operation = (p->second & 0x80000000u) ? "Free" : "Alloc";
                    hkOstream_printf(os, "%s%s%s(ptr=0x%p, nbytes=%i)\n", indent.data, operation, p->name + 1,
                                 p->first.pointer, bytes);
                    p = (DumpCommand*)((char*)p + 12);
                    break;
                }
                case 'F':
                case 'O':
                case 'P':
                case 'p':
                    break;
                default:
                    cleanupAllocator = &debugHeap(hkMemoryRouter_getInstance());
                    indent.size = 0;
                    goto cleanup;
                }
            }
        }
    }
    cleanupAllocator = &debugHeap(hkMemoryRouter_getInstance());
    indent.size = 0;
cleanup:
    if ((indent.capacity & 0x80000000u) == 0)
        cleanupAllocator->bufFree(indent.data, indent.capacity & 0x3fffffff);
}

namespace fnv_00e0fec0 {
struct TimerObj;
struct TimerArray
{
    TimerObj** m_data;
    int m_iElementCount;
};
struct TimerObj
{
    float m_uiFilterValue;
    float value04;
    float value08;
    float value0c;
    float value10;
    float value14;
    float value18;
    float value1c;
    unsigned short counts[8];
    TimerArray m_children;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    const char* m_name;
};
typedef TimerObj ThreadObj;
struct ArrayArg
{
    ThreadObj** m_data;
    int m_iElementCount;
};
struct AggObj
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    AggObj* hkMonitorStreamAnalyzer_Node_ctor(int parent, const char* name, int type);
    void hkMonitorStreamAnalyzer_Node_dtor();
};
void __cdecl ext_free(int);
int __cdecl ext_init(int, const char*, int);
// src: XBOX_RETAIL_PDB 0x00e0d000
__declspec(noinline) AggObj* AggObj::hkMonitorStreamAnalyzer_Node_ctor(int parent, const char* name, int type)
{
    unk00 = ext_init(parent, name, type);
    return this;
}
// src: XBOX_RETAIL_PDB 0x00e0d0a0
__declspec(noinline) void AggObj::hkMonitorStreamAnalyzer_Node_dtor()
{
    ext_free(unk00);
}
struct AggArray
{
    AggObj** m_data;
    int m_iElementCount;
    int m_iCapacityState;
    AggObj** m_originalData;
};
struct CfgObj
{
    int unk00;
    int f04;
    int f08;
    int f0c;
    char b10;
    char unk11;
    char unk12;
    char unk13;
    char unk14;
    char unk15;
    char unk16;
    char unk17;
    char unk18;
    char unk19;
    char b1a;
    char unk1b;
};
void __cdecl ext_merge(int, int);
// src: HAVOK_LIB 0x00e0d880
__declspec(noinline) void __cdecl hkMakeSumRecursive(AggObj* sum, TimerObj* tree)
{
    ext_merge(sum->unk04, (int)tree->m_name);
    sum->unk08 = 1;
}
struct SearchKey
{
    int value;
};
int __cdecl hkString_strCmp(const char*, const char*);
// src: HAVOK_LIB 0x00e0cb80
static __declspec(noinline) TimerObj* hkFindChildByName(TimerObj* node, SearchKey childName, S_Flag searchAnyChild)
{
    for (int i = 0; i < node->m_children.m_iElementCount; ++i)
    {
        if (!hkString_strCmp((const char*)childName.value, node->m_children.m_data[i]->m_name))
            return node->m_children.m_data[i];
    }
    if (searchAnyChild.b && node->m_children.m_iElementCount > 0)
        return node->m_children.m_data[0];
    return 0;
}

// src: HAVOK_LIB 0x00e0cbe0
static __declspec(noinline) TimerObj* hkFindNextChildByName(TimerObj* node, TimerObj* childName, SearchKey oldChild)
{
    int i = 0;
    while (i < node->m_children.m_iElementCount && node->m_children.m_data[i] != childName)
        ++i;
    for (++i; i < node->m_children.m_iElementCount; ++i)
    {
        if (!hkString_strCmp((const char*)oldChild.value, node->m_children.m_data[i]->m_name))
            return node->m_children.m_data[i];
    }
    return 0;
}
void __cdecl ext_show(void*, int, int, float);
// src: HAVOK_LIB 0x00e0c8e0
__declspec(noinline) void __cdecl hkWriteRec(void* outstream, void* node, int RecDepth, float factor)
{
    ext_show(outstream, ((AggObj*)node)->unk08, RecDepth, factor);
}
void __cdecl hkMonitorStreamAnalyzer_mergeTreesForCombinedThreadSummary(void* mainTree, void* subTree, int destTimerId, int sourceTimerId, float smoothingFactor);
void __cdecl hkMonitorStreamAnalyzer_showCombinedThreadSummaryForSingleFrame(void* node, int numThreads, int numSpus, void* os, CfgObj* options);

void __cdecl hkArrayUtil__reserve(hkMemoryAllocator* mem, void* array, int numElem, int sizeElem);
extern "C" void __cdecl hkString_memSet(void* dst, int c, int n);
void* __cdecl fnv_zlib_memset(void* dst, int c, int n);

struct RootArg
{
    void* node;
};
struct TypeMap
{
    int unk00;
    int m_iElementCount;
    int unk08;
    void FUN_00d87790(S_Flag flag);
    int hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getIterator();
    void SetBoolFromThreshold(char* valid, int iterator);
    void* hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getValue(int iterator);
    int FindNextUsedSlot(int iterator);
    void FreeBuffer();
};
struct TypeItem
{
    float values[8];
    unsigned short counts[8];
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    const char* name;
    int unk50;
    int unk54;
    AggObj* entries;
    int size;
    int capacity;
    AggObj* other;
    int otherSize;
    int otherCapacity;
    void ProcessEntries_00e10930();
};
struct TypeArray
{
    TypeItem** data;
    int size;
    int capacity;
};
void __cdecl hkBuildSizePerName(void* node, TypeMap* map);
int __cdecl hkCompareInfosBySize(const TypeItem*, const TypeItem*);
void __cdecl hkAlgorithm_quickSortRecursive_hkMonitorStreamAnalyzerPrintByTypeInfo_bool_cdecl_hkMonitorStreamAnalyzerPrintByTypeInfo_const_hkMonitorStreamAnalyzerPrintByTypeInfo_const(TypeItem** data, int lo, int hi, int(__cdecl* compare)(const TypeItem*, const TypeItem*));
// src: HAVOK_LIB 0x00e0fc50
static __declspec(noinline) void printStatisticsByType(void* outstream, void* rootNode, float maxImportance)
{
    TypeMap map;
    S_Flag flag;
    map.FUN_00d87790(flag);
    TypeArray arr;
    arr.data = 0;
    arr.size = 0;
    arr.capacity = (int)0x80000000;
    hkBuildSizePerName(rootNode, &map);
    int count = map.m_iElementCount;
    hkMemoryAllocator* heap = ((hkMemoryRouter*)hkMemoryRouter_getInstance())->m_temp;
    if ((arr.capacity & 0x3fffffff) < count)
    {
        int cap = (arr.capacity & 0x3fffffff) * 2;
        if (cap <= count)
            cap = count;
        fnv_00e0fec0::hkArrayUtil__reserve(heap, &arr, cap, 4);
    }
    int iterator = map.hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getIterator();
    char valid;
    map.SetBoolFromThreshold(&valid, iterator);
    while (valid)
    {
        arr.data[arr.size++] = (TypeItem*)map.hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getValue(iterator);
        iterator = map.FindNextUsedSlot(iterator);
        map.SetBoolFromThreshold(&valid, iterator);
    }
    if (arr.size > 1)
        hkAlgorithm_quickSortRecursive_hkMonitorStreamAnalyzerPrintByTypeInfo_bool_cdecl_hkMonitorStreamAnalyzerPrintByTypeInfo_const_hkMonitorStreamAnalyzerPrintByTypeInfo_const(arr.data, 0, arr.size - 1, hkCompareInfosBySize);
    map.FreeBuffer();
    float maxTime = arr.data[arr.size - 1]->values[1];
    hkOstream_printf(outstream, "\n\n");
    hkOstream_printf(outstream, "************************************\n");
    hkOstream_printf(outstream, "********** Per Type Times    *******\n");
    hkOstream_printf(outstream, "************************************\n");
    for (int i = arr.size - 1; i >= 0; --i)
    {
        TypeItem* item = arr.data[i];
        if (item->values[1] > maxTime * maxImportance)
        {
            hkOstream_printf(outstream, "\n");
            hkOstream_printf(outstream, "************************************\n\n");
            for (int j = 0; j < item->size; ++j)
            {
                hkOstream_printf(outstream, "\t\t");
                printSingleNodeValues(outstream, 0.0f, (S_00e0bfe0_Item*)&item->entries[j]);
            }
            printSingleNodeValues(outstream, maxTime, (S_00e0bfe0_Item*)item);
            for (int k = 0; k < item->otherSize; ++k)
            {
                hkOstream_printf(outstream, "\t\t");
                printSingleNodeValues(outstream, 0.0f, (S_00e0bfe0_Item*)&item->other[k]);
            }
        }
        item->ProcessEntries_00e10930();
        (&debugHeap(hkMemoryRouter_getInstance()))->blockFree(item, 0x70);
    }
    hkMemoryAllocator* temp = ((hkMemoryRouter*)hkMemoryRouter_getInstance())->m_temp;
    arr.size = 0;
    if (arr.capacity >= 0)
        temp->bufFree(arr.data, (arr.capacity & 0x3fffffff) * 4);
}

struct WorkSlot
{
    AggObj agg;
};
struct ReportMetrics
{
    float total;
    int row;
    union
    {
        float pct;
        int flag8;
    };
    TimerArray* first;
    const char* name;
};

// Writes a Havok timer report to a stream, printing total times, per-frame ASCII bars, and optional per-frame or per-thread detail sections based on flags.
// @fnv 0x00e0fec0
// src: HAVOK_LIB 0x00e0fec0
// pdb: hkMonitorStreamAnalyzer::writeStatisticsDetails | hkMonitorStreamAnalyzer.obj | retail, upstream name already matches, high
// pdb params: outstream, nodes, numThreads, numSpus, reportLevel, nodeIdForFrameOverview, showMultithreadedSummary
// pdb locals: sum, buffer, singleFrameNodes, options
void __cdecl hkMonitorStreamAnalyzer_writeStatisticsDetails(int outstream, void* nodes, int numThreads, int numSpus, int reportLevel, int nodeIdForFrameOverview, int showMultithreadedSummary)
{
    void* stream = (void*)outstream;
    ArrayArg* pArray = (ArrayArg*)nodes;
    hkOstream_printf(stream, "Havok version: %s\n", "Havok-7.1.0-r1");
    ReportMetrics metrics;
    metrics.total = 0.0f;
    float time;

    metrics.first = &pArray->m_data[0]->m_children;
    SearchKey key = {nodeIdForFrameOverview};
    int flags = reportLevel;
    {

        AggObj sum;
        sum.hkMonitorStreamAnalyzer_Node_ctor(0, "Sum", 1);
        metrics.row = metrics.first->m_iElementCount;
        time = 1.0f / (float)metrics.row;
        int i = 0;
        if (metrics.row > 0)
        {
            do
            {
                hkMakeSumRecursive(&sum, metrics.first->m_data[i]);
                i++;
            } while (i < metrics.first->m_iElementCount);
        }
        S_Flag flag;
        flag.b = 1;
        TimerObj* node = hkFindChildByName((TimerObj*)&sum, key, flag);
        if (node)
        {
            do
            {
                metrics.total += node->m_uiFilterValue * time;
                node = hkFindNextChildByName((TimerObj*)&sum, node, key);
            } while (node);
        }
        if (metrics.total <= 0.0f)
            metrics.total = 1000.0f;
        if (flags & 1)
        {
            hkOstream_printf(stream, "\n\n");
            hkOstream_printf(stream, "*********************************\n");
            hkOstream_printf(stream, "********** Total Times    *******\n");
            hkOstream_printf(stream, "*********************************\n");
            hkOstream_printf(stream, "Timers are added together\n");
            hkWriteRec(stream, &sum, 0, time);
        }
        sum.hkMonitorStreamAnalyzer_Node_dtor();
    }
    if (flags & 2)
    {
        hkOstream_printf(stream, "\n\n");
        hkOstream_printf(stream, "*********************************\n");
        hkOstream_printf(stream, "********** Per Frame Time *******\n");
        hkOstream_printf(stream, "*********************************\n");
        hkOstream_printf(stream, "Ascii Art all frames overview\n");
        unsigned int barw[12];
        char* bar = (char*)barw;
        S_Flag flag;
        flag.b = 1;
        hkString_memSet(bar, 0x20, 0x28);
        bar[40] = 0;
        metrics.row = 0;
        for (; metrics.row < metrics.first->m_iElementCount; metrics.row++)
        {
            ThreadObj* pThread = metrics.first->m_data[metrics.row];
            if (pThread->m_children.m_iElementCount == 0)
                continue;
            time = 0.0f;
            metrics.name = "Unknown";
            TimerObj* t = hkFindChildByName(pThread, key, flag);
            if (t)
            {
                do
                {
                    time += t->m_uiFilterValue;
                    metrics.name = t->m_name;
                    t = hkFindNextChildByName(pThread, t, key);
                } while (t);
            }
            metrics.pct = time * 20.0 / metrics.total;
            int bars = (int)metrics.pct;
            if (bars < 0)
                bars = 0;
            if (bars >= 0x28)
                bars = 0x27;
            char* p = bar;
            int iCount = 0;
            if (bars > 4)
            {
                int c = 4;
                do
                {
                    *p = 9;
                    c += 4;
                    p++;
                    iCount += 4;
                } while (c < bars);
            }
            int pos = iCount;
            if (iCount < bars)
            {
                int n = bars - iCount;
                fnv_zlib_memset(p, 0x20, n);
                p += n;
                pos = n + iCount;
            }
            *p = 0x23;
            pos++;
            iCount += 4;
            p++;
            if (pos < iCount)
            {
                int n2 = iCount - pos;
                fnv_zlib_memset(p, 0x20, n2);
                p += n2;
            }
            if (iCount < 0x28)
            {
                int n3 = (int)(((unsigned int)(0x27 - iCount)) >> 2) + 1;
                fnv_zlib_memset(p, 9, n3);
                p += n3;
            }
            *p = 0;
            hkOstream_printf(stream, bar);
            hkOstream_printf(stream, "%i %-12s %f\n", metrics.row, metrics.name, (double)time);
        }
    }
    if (flags & 4)
    {
        ArrayArg* pa = pArray;
        if (pa->m_iElementCount != 1 && (char)showMultithreadedSummary != 0)
        {
            ThreadObj* pThread0 = pa->m_data[0];
            int iFrame = 0;
            if (pThread0->m_children.m_iElementCount > 0)
            {
                metrics.flag8 = flags & 8;
                do
                {
                    hkOstream_printf(stream, "\n");
                    hkOstream_printf(stream, "****************************************\n");
                    hkOstream_printf(stream, "****** Summary Frame:%i ******\n", iFrame);
                    hkOstream_printf(stream, "****************************************\n");
                    AggArray arr;
                    arr.m_data = 0;
                    arr.m_iElementCount = 0;
                    arr.m_iCapacityState = (int)0x80000000;
                    int iCount = pa->m_iElementCount;
                    hkMemoryRouter* router = (hkMemoryRouter*)hkMemoryRouter_getInstance();
                    int top = (int)(router->m_stack.m_next.m_storage);
                    router->m_stack.m_next.m_storage = (void*)(top + ((iCount * 4 + 0x7f) & ~0x7f));
                    arr.m_iCapacityState = iCount | (int)0x80000000;
                    arr.m_data = (AggObj**)top;
                    arr.m_originalData = arr.m_data;
                    iCount = pa->m_iElementCount;
                    hkMemoryRouter* router2 = (hkMemoryRouter*)hkMemoryRouter_getInstance();
                    hkMemoryAllocator* heap = router2->m_heap;
                    if ((arr.m_iCapacityState & 0x3fffffff) < iCount)
                    {
                        int cap2 = (arr.m_iCapacityState & 0x3fffffff) * 2;
                        if (iCount >= cap2)
                            cap2 = iCount;
                        fnv_00e0fec0::hkArrayUtil__reserve((hkMemoryAllocator*)heap, &arr, cap2, 4);
                    }
                    arr.m_iElementCount = iCount;
                    for (int k = 0; k < pa->m_iElementCount; k++)
                    {
                        hkMemoryRouter* pRouter3 = (hkMemoryRouter*)hkMemoryRouter_getInstance();
                        hkMemoryAllocator* pHeap3 = pRouter3->m_heap;
                        AggObj* obj = (AggObj*)pHeap3->blockAlloc(0x58);
                        if (obj)
                            obj = obj->hkMonitorStreamAnalyzer_Node_ctor(0, "", 1);
                        else
                            obj = 0;
                        arr.m_data[k] = obj;
                        ThreadObj* pThread = pa->m_data[k];
                        if (pThread->m_children.m_iElementCount > iFrame)
                            hkMakeSumRecursive(arr.m_data[k], pThread->m_children.m_data[iFrame]);
                    }
                    int m = 1;
                    CfgObj cfg;
                    CfgObj* pCfg = &cfg;
                    pCfg->f08 = 4;
                    pCfg->f0c = 2;
                    pCfg->f04 = 0x10;
                    pCfg->b10 = 0;
                    pCfg->b1a = 0;
                    for (; m < arr.m_iElementCount; m++)
                        hkMonitorStreamAnalyzer_mergeTreesForCombinedThreadSummary(arr.m_data[0], arr.m_data[m], m, 0, 0.0f);
                    hkMonitorStreamAnalyzer_showCombinedThreadSummaryForSingleFrame(arr.m_data[0], numThreads, numSpus, stream, pCfg);
                    if (metrics.flag8)
                    {
                        printStatisticsByType(stream, arr.m_data[0], 0.01f);
                    }
                    for (int k = 0; k < pa->m_iElementCount; k++)
                    {
                        AggObj* obj = arr.m_data[k];
                        if (obj)
                        {
                            obj->hkMonitorStreamAnalyzer_Node_dtor();
                            hkMemoryRouter* pRouter4 = (hkMemoryRouter*)hkMemoryRouter_getInstance();
                            pRouter4->m_heap->blockFree(obj, 0x58);
                        }
                    }
                    AggObj** originalData = arr.m_originalData;
                    if (originalData == arr.m_data)
                    {
                        arr.m_iElementCount = 0;
                    }
                    hkMemoryRouter* pRouter5 = (hkMemoryRouter*)hkMemoryRouter_getInstance();
                    pRouter5->m_stack.m_next.m_storage = (void*)((int)originalData);
                    hkMemoryRouter* pRouter6 = (hkMemoryRouter*)hkMemoryRouter_getInstance();
                    hkMemoryAllocator* pHeap6 = pRouter6->m_heap;
                    int iCapacityState = arr.m_iCapacityState;
                    arr.m_iElementCount = 0;
                    if ((iCapacityState & (int)0x80000000) == 0)
                        pHeap6->bufFree(arr.m_data, (iCapacityState & 0x3fffffff) * 4);
                    arr.m_data = 0;
                    arr.m_iCapacityState = (int)0x80000000;
                    iFrame++;
                } while (iFrame < pa->m_data[0]->m_children.m_iElementCount);
            }
        }
        else
        {
            ThreadObj* pThread0 = pa->m_data[0];
            int ebp = 0;
            if (pThread0->m_children.m_iElementCount > 0)
            {
                do
                {
                    int ebx = 0;
                    if (pa->m_iElementCount > 0)
                    {
                        do
                        {
                            ThreadObj* pThread = pa->m_data[ebx];
                            if (ebp < pThread->m_children.m_iElementCount)
                            {

                                AggObj sum2;
                                sum2.hkMonitorStreamAnalyzer_Node_ctor(0, "Sum", 1);
                                hkMakeSumRecursive(&sum2, pThread->m_children.m_data[ebp]);
                                hkOstream_printf(stream, "\n");
                                hkOstream_printf(stream, "****************************************\n");
                                hkOstream_printf(stream, "****** Summary Frame:%i Thread:%i ******\n", ebp, ebx);
                                hkOstream_printf(stream, "****************************************\n");
                                TimerObj* pTimer = pThread->m_children.m_data[ebp];
                                hkOstream_printf(stream, "%s\n", pTimer->m_name);
                                float one = 1.0f;
                                hkWriteRec(stream, &sum2, 0, one);
                                if (flags & 8)
                                {
                                    printStatisticsByType(stream, &sum2, 0.01f);
                                }
                                sum2.hkMonitorStreamAnalyzer_Node_dtor();
                            }
                            ebx++;
                        } while (ebx < pa->m_iElementCount);
                    }
                    ebp++;
                } while (ebp < pa->m_data[0]->m_children.m_iElementCount);
            }
        }
    }
    if (flags & 0x10)
    {
        ThreadObj* pThread0 = pArray->m_data[0];
        int edi = 0;
        if (pThread0->m_children.m_iElementCount > 0)
        {
            do
            {
                int ebx = 0;
                if (pArray->m_iElementCount > 0)
                {
                    do
                    {
                        ThreadObj* pThread = pArray->m_data[ebx];
                        if (edi < pThread->m_children.m_iElementCount)
                        {
                            hkOstream_printf(stream, "\n\n");
                            hkOstream_printf(stream, "***************************************\n");
                            if (ebx < numThreads)
                                hkOstream_printf(stream, "***** Details Frame-%i Thread:%i ******\n", edi, ebx);
                            else
                                hkOstream_printf(stream, "***** Details Frame-%i Spu:%i ******\n", edi,
                                             ebx - numThreads);
                            hkOstream_printf(stream, "***************************************\n");
                            hkOstream_printf(stream, "%s\n", pThread->m_children.m_data[edi]->m_name);
                            float one = 1.0f;
                            hkWriteRec(stream, pThread->m_children.m_data[edi], 0, one);
                        }
                        ebx++;
                    } while (ebx < pArray->m_iElementCount);
                }
                edi++;
            } while (edi < pArray->m_data[0]->m_children.m_iElementCount);
        }
    }
}
}  // namespace fnv_00e0fec0

// FUN_00e0cc90 - __thiscall member of a lookup table object.
//
// The object layout is taken from the original's disassembly:
//   +0x00  int      unk00
//   +0x04  int      unk04
//   +0x08  Entry*   m_pEntries   (8-byte entries: {unsigned key; int value;})
//   +0x10  int      unk10
//   +0x14  int      m_iFallback  (returned when no entry matches)
//
// The function walks the entries, asks CompareStringsCaseInsensitive(key & ~1, arg) about each
// key, and returns the value of the first entry the helper rejects; if the
// helper accepts every entry, the fallback at +0x14 is returned.
int __cdecl CompareStringsCaseInsensitive(unsigned int key, int arg);

struct FUN_00e0cc90_cls
{
    int unk00;
    int unk04;
    struct Entry
    {
        unsigned int key;
        int value;
    };
    Entry* m_pEntries;  // +0x08
    int m_iArrayLength;       // +0x0c
    int unk10;
    int m_iFallback;  // +0x14
    int hkMonitorStreamColorTable_findColor(int color);
};

// Searches m_pEntries for a case-insensitive key match and returns its value, or m_iFallback if not found.
// @fnv 0x00e0cc90
// src: HAVOK_LIB 0x00e0cc90
// pdb: hkMonitorStreamColorTable::findColor | hkMonitorStreamAnalyzer.obj | retail, upstream name already matches, high
// pdb params: color
int FUN_00e0cc90_cls::hkMonitorStreamColorTable_findColor(int color)
{
    for (int i = 0; i < m_iArrayLength; ++i)
    {
        unsigned int key = m_pEntries[i].key & 0xfffffffe;
        if (CompareStringsCaseInsensitive(key, color) != 0)
        {
        }
        else
        {
            return m_pEntries[i].value;
        }
    }
    return m_iFallback;
}

struct S00e0d180_Node;

typedef hkArrayBase<S00e0d180_Node*> S00e0d180_Array;

struct S00e0d180_Node
{

    float values[8];

    unsigned short counts[8];

    S00e0d180_Array children;

    double accumulatedValue;

    S00e0d180_Node* linked;

    const char* name;

    int flags;

    int unk54;

    void* operator new(size_t size)
    {

        return reinterpret_cast<hkMemoryAllocator&>(hkMemoryRouter_getInstance()->heap()).blockAlloc(size);
    }

    S00e0d180_Node(S00e0d180_Node* parent, const char* name, int type);
};

// Recursively updates destination values from source values and copies source counts at each visited level.
// @fnv 0x00e0d180
// src: HAVOK_LIB 0x00e0d180
// pdb: mergeSubTree | hkMonitorStreamAnalyzer.obj | retail, upstream name already matches, high
// pdb params: mainTree, subTree, destTimerId, sourceTimerId, smoothingFactor
// pdb locals: childId, assertBuf, ostr
extern "C" void __cdecl mergeSubTree(void* mainTree, void* subTree, int destTimerId, int sourceTimerId, float smoothingFactor)

{

    int lvl = destTimerId;

    if (lvl > 6)
    {

        lvl = 6;
    }

    destTimerId = 0;

    int i = 0;

    if (((S00e0d180_Node*)subTree)->children.m_iElementCount > 0)
    {

        double d = 1.0 - smoothingFactor;

        int n = 0;

        do
        {

            S00e0d180_Node* src = ((S00e0d180_Node*)subTree)->children[i];

            S00e0d180_Node* dst;

            if (!findChildWithHint((unsigned int)((S00e0d180_Node*)subTree)->children[i]->name, &destTimerId,
                              (FUN_00e0c690_owner*)mainTree))
            {

                void* slot = S00e0d180_Node::operator new(sizeof(S00e0d180_Node));
                if (slot)
                {
                    int f = src->unk54;
                    dst = ::new (slot) S00e0d180_Node((S00e0d180_Node*)mainTree, src->name, f);
                }
                else
                    dst = 0;
            }
            else
            {

                dst = ((S00e0d180_Node*)mainTree)->children[destTimerId];
            }

            dst->values[lvl] = (float)((double)src->values[sourceTimerId] * d + (double)dst->values[lvl]);

            dst->counts[lvl] = src->counts[sourceTimerId];

            mergeSubTree(dst, src, lvl, sourceTimerId, smoothingFactor);

            n = ((S00e0d180_Node*)subTree)->children.m_iElementCount;

            if (destTimerId < n - 1)
            {

                ++destTimerId;
            }

            ++i;

        } while (i < n);
    }
}

struct PrintArray
{
    char* data;
    int size;
    int m_iCapacity;
};

struct PrintStream
{
    int unk00;
    short unk04;
    short unk06;
    int unk08;
    void __thiscall FUN_00cc0630(PrintArray* buf);
    void __thiscall InvokeSubObject(char a1);
    void __thiscall ProcessAndReturnValue_00cc01c0(const char* a1);
    void __thiscall FUN_00cc00e0();
};

struct PrintNode
{
    float values[8];
    unsigned short counts[8];
    PrintNode** children;
    int childCount;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    const char* name;
    unsigned int flags;
};

struct PrintConfig
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    bool unk10;
    PrintNode* unk14;
    char unk18;
    char unk19;
    bool unk1a;
};

// Recursively prints a PrintNode and its children to a PrintStream, formatting values, counts, and averages with configurable spacing.
// @fnv 0x00e0d2c0
// src: HAVOK_LIB 0x00e0d2c0
// pdb: hkMonitorStreamAnalyzer::showCombinedThreadSummaryRec | hkMonitorStreamAnalyzer.obj | retail, string-set bridge, high
// pdb params: os, node, recursionDepth, numThreads, numSpus, options
// pdb locals: textLine, lineOs
void __cdecl hkMonitorStreamAnalyzer_showCombinedThreadSummaryRec(PrintStream* os, PrintNode* node, int recursionDepth, const int numThreads, const int numSpus,
                          PrintConfig* options)
{
    PrintArray pad;
    PrintStream line;
    pad.data = 0;
    pad.size = 0;
    pad.m_iCapacity = 0x80000000;
    line.FUN_00cc0630(&pad);
    int numFields = numThreads + numSpus;
    if (0 != recursionDepth)
    {
        if (options->unk10)
        {
            line.InvokeSubObject(options->unk14 == node ? options->unk18 : ' ');
        }
        int spacing = options->unk08 * (recursionDepth - 1);
        for (int k = 0; k < spacing; ++k)
            line.InvokeSubObject(' ');
        if (options->unk10)
        {
            if (0 < node->childCount)
            {
                line.InvokeSubObject((node->flags & 1) ? options->unk19 : options->unk18);
            }
            else
            {
                line.InvokeSubObject(32);
            }
        }
        int sumThreads = 0;
        for (int i = 0; i < numFields; ++i)
            sumThreads += (*(node->counts + i));
        hkOstream_printf(&line, "%s (%i) ", node->name, sumThreads);

        float total = 0.0f;
        float idx = 0.0f;
        int j = 0;
        int countSpus = 0;
        for (int i = 0; i < numFields; ++i)
        {
            if (options->unk1a)
            {
                line.InvokeSubObject('\t');
            }
            else
            {
                int kIter = (recursionDepth - 1) * options->unk0c + options->unk04 * i - pad.size + options->unk00;
                for (int k = 0; kIter > k; ++k)
                    line.InvokeSubObject(' ');
            }
            hkOstream_printf(&line, "%-6.3f (%i)", (double)node->values[i], (*(i + node->counts)));
            if (i < numThreads)
            {
                total += node->values[i];
                j += (*(node->counts + i));
            }
            else
            {
                idx += node->values[i];
                countSpus += node->counts[i];
            }
        }
        unsigned int col = numFields;
        if (numThreads > 1)
        {
            if (options->unk1a)
            {
                line.InvokeSubObject('\t');
            }
            else
            {
                int kIter = options->unk0c * (recursionDepth - 1) + options->unk04 * col - pad.size + options->unk00;
                for (int k = 0; k < kIter; ++k)
                    line.InvokeSubObject(' ');
            }
            col += 1;
            hkOstream_printf(&line, "%-6.3f (%i)", (double)(total / numThreads), j);
        }
        if (numSpus > 1)
        {
            if (options->unk1a)
            {
                line.InvokeSubObject('\t');
            }
            else
            {
                int kIter = options->unk0c * (recursionDepth - 1) + options->unk04 * col - pad.size + options->unk00;
                for (int k = 0; k < kIter; ++k)
                    line.InvokeSubObject(' ');
            }
            hkOstream_printf(&line, "%-6.3f (%i)", (double)(idx / numSpus), countSpus);
        }
        os->ProcessAndReturnValue_00cc01c0(pad.data);
        os->InvokeSubObject('\n');
    }
    if (!options->unk10 || (node->flags & 1))
    {
        for (int i = 0; i < node->childCount; ++i)
            hkMonitorStreamAnalyzer_showCombinedThreadSummaryRec(os, ((*(i + (node->children)))), recursionDepth + 1, numThreads, numSpus, options);
    }
    line.FUN_00cc00e0();
    hkMemoryAllocator& heap = hkMemoryRouter_getInstance()->heap();
    pad.size = 0;
    if ((pad.m_iCapacity & 0x80000000u) == 0)
        heap.bufFree(pad.data, pad.m_iCapacity & 0x3fffffff);
}

struct MonNode;

struct MonNode
{
    float m_uiFilterValue[8];
    unsigned short m_uiItemCount[8];
    hkArrayBase<MonNode*> m_children;
    int unk3c;
    double m_dValue;
};
struct MonNodeList
{
    MonNode** m_data;
    int m_iElementCount;
    MonNode*& operator[](int i) const
    {
        return m_data[i];
    }
    int GetLogicalSize() const
    {
        return m_iElementCount;
    }
};
struct AnimationTimingInfo
{
    int m_iValueAt00;
    int m_iFrameCount;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    float m_fValueAt18;
    float m_startTimeOffset;
    float getOffset() const
    {
        return m_startTimeOffset;
    }
};
// pdb: structure FrameInfo, size 0xc (here 0x24), 3 members
struct FrameInfo
{
    const char* m_pHeading;
    int m_iColor;
    int m_iTimer0;
    int m_uiTimer1;
    float m_fStartTime;
    float m_fEndTime;
    int m_uiThreadId;
    int m_iTimer0Index;
    int m_iTimer1Index;
};
struct FrameInfoArray
{
    FrameInfo* m_data;
    int m_iElementCount;
    int m_iCapacityState;
    const FrameInfo& operator[](int i) const
    {
        return m_data[i];
    }
};
struct FrameInfoArrays
{
    FrameInfoArray* m_data;
    int m_iElementCount;
    const FrameInfoArray& operator[](int i) const
    {
        return m_data[i];
    }
};
struct FloatArrayLocalForm
{ // local form of hkArray: 0x00e0dd30 needs the original inline/out-of-line helper split; shared replacement changes bytes.
    float* m_data;
    int m_iElementCount;
    int m_iCapacityState;
    float& operator[](int i)
    {
        float* p = m_data;
        return p[i];
    }
};

extern double DAT_0103c7c8;
extern float DAT_011bdd84;
extern double DAT_010ea718;
extern float DAT_010ea710;
static __forceinline float hkMin2(float a, float b)
{
    return a < b ? a : b;
}
static __forceinline float hkMax2(float a, float b)
{
    return a > b ? a : b;
}
static __forceinline float clampFrameTime(float t)
{
    return (t < DAT_010ea718) ? DAT_010ea710 : t;
}

static __forceinline float addOffset(float a, float b)
{
    return a + b;
}
static __forceinline float getOffset(const AnimationTimingInfo& i)
{
    return i.m_startTimeOffset;
}
// Fills startTimes with per-frame minimum node values, computes maxFrameTime, applies a start offset, and adjusts maxFrameTime for single-frame cases.
// @fnv 0x00e0dd30
// src: HAVOK_LIB 0x00e0dd30
// pdb: hkMonitorStreamAnalyzer::getTimerLimits | hkMonitorStreamAnalyzer.obj | retail, upstream name already matches, high
// pdb params: nodeList, input, frameInfos, maxFrameTime, startTimes
// pdb locals: numFrames, frameEnd
void __cdecl hkMonitorStreamAnalyzer_getTimerLimits(const MonNodeList& nodeList, const AnimationTimingInfo& input,
                          const FrameInfoArrays& frameInfos, float& maxFrameTime, FloatArrayLocalForm& startTimes)
{
    int numThreads = nodeList.GetLogicalSize();
    int frameEnd = input.m_iValueAt00 + input.m_iFrameCount;
    int numFrames = nodeList[0]->m_children.GetLogicalSize();
    int numFramesToDraw = input.m_iFrameCount;
    if (frameEnd > numFrames)
    {
        numFramesToDraw = numFrames - input.m_iValueAt00;
        frameEnd = numFrames;
    }
    if (numFramesToDraw <= 0)
        return;

    int n = input.m_iFrameCount;
    {
        hkMemoryRouter* router = hkMemoryRouter_getInstance();
        hkMemoryAllocator* heap = router->m_heap;
        int cap = startTimes.m_iCapacityState & 0x3fffffff;
        if (cap < n)
        {
            int cap2 = cap * 2;
            if (n >= cap2)
                cap2 = n;
            hkArrayUtil__reserve(heap, &startTimes, cap2, 4);
        }
        int numToFill = n - startTimes.m_iElementCount;
        float* p = startTimes.m_data + startTimes.m_iElementCount;
        for (int i = 0; i < numToFill; ++i)
            p[i] = 0.0f;
        startTimes.m_iElementCount = n;
    }

    maxFrameTime = 0.0f;
    for (int f = input.m_iValueAt00; f < frameEnd; ++f)
    {
        int idx = f - input.m_iValueAt00;
        const FrameInfo& info = frameInfos[0][f];
        int timer = info.m_uiTimer1 == 0 ? info.m_iColor : info.m_iTimer0;
        startTimes[idx] = 1e30f;
        for (int t = 0; t < numThreads; ++t)
        {
            hkArrayBase<MonNode*>& children = nodeList[t]->m_children[f]->m_children;
            if (children.GetLogicalSize() <= 0)
                continue;
            for (int c = 0; c < children.GetLogicalSize(); ++c)
            {
                MonNode* node = children[c];
                startTimes[idx] = hkMin2((float)node->m_dValue, startTimes[idx]);
            }
            for (int c = 0; c < children.GetLogicalSize(); ++c)
            {
                MonNode* node = children[c];
                float frameTime = (float)(node->m_uiFilterValue[timer] + node->m_dValue - startTimes[idx]);
                maxFrameTime = hkMax2(frameTime, maxFrameTime);
            }
        }
    }
    if (input.m_startTimeOffset > 0.0f)
    {
        int f = input.m_iValueAt00;
        if (frameEnd - f >= 4)
        {
            int end4 = frameEnd - 3;
            do
            {
                startTimes[f - input.m_iValueAt00] =
                    addOffset(startTimes[f - input.m_iValueAt00], input.m_startTimeOffset);
                {
                    float offset1 = input.m_startTimeOffset;
                    startTimes[(f + 1) - input.m_iValueAt00] += offset1;
                }
                startTimes[(f + 2) - input.m_iValueAt00] = input.getOffset() + startTimes[(f + 2) - input.m_iValueAt00];
                {
                    float value3 = startTimes[(f + 3) - input.m_iValueAt00];
                    startTimes[(f + 3) - input.m_iValueAt00] = input.m_startTimeOffset + value3;
                }
                f += 4;
            } while (f < end4);
        }
        if (f < frameEnd)
            do
            {
                {
                    int iIndex = f - input.m_iValueAt00;
                    startTimes[iIndex] += input.m_startTimeOffset;
                }
                ++f;
            } while (f < frameEnd);
    }
    if (input.m_fValueAt18 > 0.0f)
    {
        maxFrameTime = input.m_fValueAt18;
        return;
    }
    if (numFramesToDraw == 1)
    {
        __declspec(align(8)) unsigned int ms = (unsigned int)(maxFrameTime / 1000.0);
        ms |= ms >> 1;
        ms |= ms >> 2;
        ms |= ms >> 4;
        ms |= ms >> 8;
        ms |= ms >> 16;
        ++ms;
        float upper = (float)(0.25 * DAT_011bdd84);
        float rounded = (float)((float)ms * 1000.0);
        float target = hkMin2(upper, rounded - DAT_011bdd84);
        maxFrameTime = (float)(target * DAT_0103c7c8 + DAT_011bdd84);
        float m = maxFrameTime;
        float r = (m < DAT_010ea718) ? DAT_010ea710 : m;
        maxFrameTime = r;
        DAT_011bdd84 = r;
    }
}

struct PixelSource
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int m_10;
    int m_14;
};
int __cdecl hkMonitorStreamAnalyzer_writeStatisticsDetailsToTexture(int nodeList, PixelSource* a2, int a3, void** out1, int* out2, int a6);
void __cdecl hkMemoryRouter_easyFree(hkMemoryAllocator* alloc, void* p);
// Calls FUN_00e0e0c0, passes its output buffer and q to WriteTgaImage, then calls FUN_00c856c0 with the allocator and buffer.
// @fnv 0x00e0e470
// src: HAVOK_LIB 0x00e0e470
// pdb: hkMonitorStreamAnalyzer::writeStatisticsDetailsToTga | hkMonitorStreamAnalyzer.obj | retail, upstream name already matches, high
// pdb params: nodeList, input, frameInfos, outStream, sampleInfo
// pdb locals: height, texture
void __cdecl hkMonitorStreamAnalyzer_writeStatisticsDetailsToTga(int nodeList, PixelSource* input, int frameInfos, E0C150Stream* outStream, int sampleInfo)
{
    void* out1 = 0;
    int q = 0;
    hkMonitorStreamAnalyzer_writeStatisticsDetailsToTexture(nodeList, input, frameInfos, &out1, &q, sampleInfo);
    void* p = *(void* volatile*)&out1;
    if (p != 0)
    {
        WriteTgaImage(p, outStream, input->m_14, q);
        hkMemoryRouter* h = hkMemoryRouter_getInstance();
        hkMemoryRouter_easyFree(h->m_heap, (void*)p);
    }
}

struct ReportFlag
{
    char b;
    ReportFlag() : b(0)
    {}
};
struct ReportResult
{
    char b;
};
struct ReportNode : FUN_00e0d000Total
{
    void ProcessEntries_00e10930();
};
struct ReportMap
{
    void* data;
    int size;
    int mask;
    int flags;
    void FUN_00d87790(ReportFlag);
    int hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getIterator();
    ReportNode* hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getValue(int);
    int FindNextUsedSlot(int);
    void SetBoolFromThreshold(ReportResult*, int);
    bool valid(int i)
    {
        ReportResult b;
        SetBoolFromThreshold(&b, i);
        return b.b != 0;
    }
    void FreeBuffer();
};
void __cdecl hkArrayUtil__reserve(hkMemoryAllocator*, void*, int, int);
struct ReportArray
{
    ReportNode** data;
    int size;
    int capacity;
    ReportArray() : data(0), size(0), capacity(0x80000000)
    {}
    void reserve(int n)
    {
        hkMemoryAllocator& heap = reinterpret_cast<hkMemoryRouter*>(hkMemoryRouter_getInstance())->temp();
        int cap = capacity & 0x3fffffff;
        if (cap < n)
        {
            int next = cap * 2;
            if (n >= next)
                next = n;
            hkArrayUtil__reserve(&heap, this, next, 4);
        }
    }
    void release()
    {
        hkMemoryAllocator& heap = reinterpret_cast<hkMemoryRouter*>(hkMemoryRouter_getInstance())->temp();
        size = 0;
        if ((capacity & 0x80000000u) == 0)
            heap.bufFree(data, (capacity & 0x3fffffff) * 4);
    }
};
bool __cdecl hkCompareInfosBySize(ReportNode*, ReportNode*);
void __cdecl hkAlgorithm_quickSortRecursive_hkMonitorStreamAnalyzerPrintByTypeInfo_bool_cdecl_hkMonitorStreamAnalyzerPrintByTypeInfo_const_hkMonitorStreamAnalyzerPrintByTypeInfo_const(ReportNode**, int, int, bool(__cdecl*)(ReportNode*, ReportNode*));
void __cdecl hkBuildSizePerName(FUN_00e0d000*, ReportMap*);
// Collects and sorts report nodes, then writes per-type timing stats for nodes exceeding the threshold-scaled last node value.
// @fnv 0x00e0fc50
// src: HAVOK_LIB 0x00e0fc50
// pdb: printStatisticsByType | hkMonitorStreamAnalyzer.obj | retail, upstream name already matches, high
// pdb params: outstream, rootNode, maxImportance
// pdb locals: stats, map
static __declspec(noinline) void printStatisticsByType(FUN_00e0d000* outstream, float threshold, void* maxImportance)
{
    ReportArray nodes;
    {
        ReportMap map;
        map.FUN_00d87790(ReportFlag());
        hkBuildSizePerName(outstream, &map);
        nodes.reserve(map.size);
        int it = map.hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getIterator();
        while (map.valid(it))
        {
            ReportNode* item = map.hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getValue(it);
            int count = *(volatile int*)&nodes.size;
            ReportNode** data = *(ReportNode * * volatile*)&nodes.data;
            data[count] = item;
            ++nodes.size;
            it = map.FindNextUsedSlot(it);
        }
        if (nodes.size > 1)
            hkAlgorithm_quickSortRecursive_hkMonitorStreamAnalyzerPrintByTypeInfo_bool_cdecl_hkMonitorStreamAnalyzerPrintByTypeInfo_const_hkMonitorStreamAnalyzerPrintByTypeInfo_const(nodes.data, 0, nodes.size - 1, hkCompareInfosBySize);
        map.FreeBuffer();
    }
    float totalTime = nodes.data[nodes.size - 1]->values[1];
    hkOstream_printf(maxImportance, "\n\n");
    hkOstream_printf(maxImportance, "************************************\n");
    hkOstream_printf(maxImportance, "********** Per Type Times    *******\n");
    hkOstream_printf(maxImportance, "************************************\n");
    for (int i = nodes.size - 1; i >= 0; --i)
    {
        ReportNode* node = nodes.data[i];
        if (node->values[1] > totalTime * threshold)
        {
            hkOstream_printf(maxImportance, "\n");
            hkOstream_printf(maxImportance, "************************************\n\n");
            for (int j = 0; j < node->linkedFUN_00e0d000.size; ++j)
            {
                hkOstream_printf(maxImportance, "\t\t");
                printSingleNodeValues(maxImportance, 0.0f, reinterpret_cast<S_00e0bfe0_Item*>(&node->linkedFUN_00e0d000.data[j]));
            }
            printSingleNodeValues(maxImportance, totalTime, reinterpret_cast<S_00e0bfe0_Item*>(node));
            for (int j = 0; j < node->childFUN_00e0d000.size; ++j)
            {
                hkOstream_printf(maxImportance, "\t\t");
                printSingleNodeValues(maxImportance, 0.0f, reinterpret_cast<S_00e0bfe0_Item*>(&node->childFUN_00e0d000.data[j]));
            }
        }
        node->ProcessEntries_00e10930();
        debugHeap(hkMemoryRouter_getInstance()).blockFree(node, 0x70);
    }
    nodes.release();
}
volatile FUN_00e0d000* reportRoot;
void* volatile reportStream;
volatile float reportThreshold;
void reportCaller()
{
    printStatisticsByType((FUN_00e0d000*)reportRoot, reportThreshold, reportStream);
}

namespace fnv_00e0d000 {


extern "C" void _ReadWriteBarrier(void);
hkMemoryRouter* __cdecl hkMemoryRouter_getInstance() throw();
void __cdecl ResizeAudioStream(int mem, void* array, int sizeElem);

struct FUN_00e0d000_cls;

struct SubList
{
    void** m_ppItems;
    int m_iArrayLength;
    unsigned int m_uCapFlags;
};

struct OwnerNode
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    SubList m_kNode;
};

struct FUN_00e0d000_cls
{
    float m_af00[8];
    unsigned short m_au20[8];
    int m_i30;
    int m_i34;
    unsigned int m_u38;
    int unk3c;
    double m_d40;
    OwnerNode* m_pSharedOwner;
    int m_i4c;
    int m_i50;
    int m_i54;

    FUN_00e0d000_cls* hkMonitorStreamAnalyzer_Node_ctor(OwnerNode* parent, int aiA, int type);
};

// Initializes fields, registers this in apOwner's SubList if needed, and zeroes the m_af00/m_au20 arrays and m_d40.
// @fnv 0x00e0d000
// src: XBOX_RETAIL_PDB 0x00e0d000
// pdb: hkMonitorStreamAnalyzer::Node::Node | hkMonitorStreamAnalyzer.obj | retail, object-file gap fill, high
// pdb params: parent, name, type
FUN_00e0d000_cls* FUN_00e0d000_cls::hkMonitorStreamAnalyzer_Node_ctor(OwnerNode* parent, int aiA, int type)
{
    m_i30 = 0;
    m_i34 = 0;
    m_u38 = 0x80000000u;
    m_pSharedOwner = parent;
    m_i4c = aiA;
    m_i50 = 0;
    m_i54 = type;
    if (parent != 0)
    {
        SubList* list = &parent->m_kNode;
        hkMemoryRouter* holder = hkMemoryRouter_getInstance();
        if (list->m_iArrayLength == (int)(list->m_uCapFlags & 0x3fffffffu))
        {
            ResizeAudioStream((int)holder->m_heap, list, 4);
        }
        void** slot = list->m_ppItems + list->m_iArrayLength;
        _ReadWriteBarrier();
        *slot = this;
        list->m_iArrayLength++;
    }
    for (int i = 0; i < 8; i++)
    {
        m_af00[i] = 0.0f;
        m_au20[i] = 0;
    }
    m_d40 = 0.0;
    return this;
}
}  // namespace fnv_00e0d000

namespace fnv_00e0d640 {
struct FUN_00e0d640_buf
{
    int unk00;
    int unk04;
    int unk08;
    char* m_pData;
    int m_iLen;
    int m_uiObjectFlags;
    void Destroy();
    void Init(char** buf);
    void PutChar(int c);
    void Assign(char* p);
};
struct FUN_00e0d640_cfg
{
    int m_iBase;
    int m_iStep;
    int m_iVal;
    int unk0C;
    unsigned char m_bFlag;
    char unk11[9];
    char m_bTab;
};
int hkMonitorStreamAnalyzer_findMaxTimerNameIndent(int a, int recursionDepth, int spacing, int displayPartialTree);
void hkOstream_printf(FUN_00e0d640_buf* b, const char* fmt, ...);
hkMemoryRouter* hkMemoryRouter_getInstance();
void hkMonitorStreamAnalyzer_showCombinedThreadSummaryRec(FUN_00e0d640_buf* os, int b, int recursionDepth, int numThreads, int numSpus, FUN_00e0d640_cfg* options);

// Formats a CPU timing header with thread and spu labels into a4, then appends the timing data via FUN_00e0d2c0.
// @fnv 0x00e0d640
// src: HAVOK_LIB 0x00e0d640
// pdb: hkMonitorStreamAnalyzer::showCombinedThreadSummaryForSingleFrame | hkMonitorStreamAnalyzer.obj | retail, string-set bridge, high
// pdb params: node, numThreads, numSpus, os, options
// pdb locals: textLine, lineOs
void __cdecl hkMonitorStreamAnalyzer_showCombinedThreadSummaryForSingleFrame(int node, int numThreads, int numSpus, FUN_00e0d640_buf* os,
                          FUN_00e0d640_cfg* options)
{
    int i = 0;
    options->m_iBase = hkMonitorStreamAnalyzer_findMaxTimerNameIndent(node, i, options->m_iVal, options->m_bFlag);
    FUN_00e0d640_buf buf;
    buf.m_pData = (char*)i;
    buf.m_iLen = i;
    buf.m_uiObjectFlags = (int)0x80000000;
    buf.Init(&buf.m_pData);
    hkOstream_printf(&buf, "Timer Name");
    if (numThreads > 1 || numSpus > 0)
    {
        for (i = 0; i < numThreads; i++)
        {
            if (options->m_bTab)
                buf.PutChar(9);
            else
            {
                int n = options->m_iStep * i - buf.m_iLen + options->m_iBase;
                if (n > 0)
                {
                    int c = n;
                    do
                    {
                        buf.PutChar(0x20);
                        c--;
                    } while (c != 0);
                }
            }
            hkOstream_printf(&buf, "Thread %d", i);
        }
        for (i = 0; i < numSpus; i++)
        {
            if (options->m_bTab)
                buf.PutChar(9);
            else
            {
                int n = (i + numThreads) * options->m_iStep - buf.m_iLen + options->m_iBase;
                if (n > 0)
                {
                    int c = n;
                    do
                    {
                        buf.PutChar(0x20);
                        c--;
                    } while (c != 0);
                }
            }
            hkOstream_printf(&buf, "Spu %d", i);
        }
        int k = numThreads + numSpus;
        if (numThreads > 1)
        {
            if (options->m_bTab)
                buf.PutChar(9);
            else
            {
                int n = options->m_iStep * k - buf.m_iLen + options->m_iBase;
                if (n > 0)
                {
                    int c = n;
                    do
                    {
                        buf.PutChar(0x20);
                        c--;
                    } while (c != 0);
                }
            }
            k++;
            hkOstream_printf(&buf, "Average Cpu");
        }
        if (numSpus > 1)
        {
            if (options->m_bTab)
                buf.PutChar(9);
            else
            {
                int n = options->m_iStep * k - buf.m_iLen + options->m_iBase;
                if (n > 0)
                {
                    int c = n;
                    do
                    {
                        buf.PutChar(0x20);
                        c--;
                    } while (c != 0);
                }
            }
            hkOstream_printf(&buf, "Average Spu");
        }
    }
    os->Assign(buf.m_pData);
    hkOstream_printf(os, "\n\n");
    hkMonitorStreamAnalyzer_showCombinedThreadSummaryRec(os, node, 0, numThreads, numSpus, options);
    buf.Destroy();
    hkMemoryRouter* h = hkMemoryRouter_getInstance();
    hkMemoryAllocator* pAllocator = h->m_heap;
    buf.m_iLen = 0;
    if ((buf.m_uiObjectFlags & 0x80000000) == 0)
        pAllocator->bufFree(buf.m_pData, buf.m_uiObjectFlags & 0x3fffffff);
}
}  // namespace fnv_00e0d640

__forceinline const char* loadKey(const char* const volatile& s)
{
    return s;
}

struct StatsValue
{
    int value;
    StatsValue(int v) : value(v)
    {}
};


struct NodeInitializer
{
    FUN_00e0d000* hkMonitorStreamAnalyzer_Node_ctor(int parent, const char* name, StatsValue type);
};

// src: HAVOK_LIB 0x00e0cb80
static __declspec(noinline) FUN_00e0d000* hkFindChildByName(FUN_00e0d000* node, const char* childName, S_Flag searchAnyChild)
{
    for (int n = 0; n < node->childCount; ++n)
    {
        if (hkString_strCmp(loadKey(childName), node->children[n]->name) == 0)
            return node->children[n];
    }
    if (searchAnyChild.b && node->childCount > 0)
        return node->children[0];
    return 0;
}


__forceinline int asLocal(const volatile int& v)
{
    return v;
}

// Recursively copies each child node from source into parentArg, creating missing nodes via the stats allocator before accumulating values.
// @fnv 0x00e0d880
// src: HAVOK_LIB 0x00e0d880
// pdb: hkMakeSumRecursive | hkMonitorStreamAnalyzer.obj | retail, upstream name already matches, high
// pdb params: sum, tree
void __cdecl hkMakeSumRecursive(int sum, FUN_00e0d000* tree)
{
    for (int i = 0; i < tree->childCount; ++i)
    {
        FUN_00e0d000* item = tree->children[i];
        FUN_00e0d000* dst = hkFindChildByName((FUN_00e0d000*)sum, item->name, S_Flag());

        if (!dst)
        {
            int parent = sum;
            hkMemoryRouter* holder = hkMemoryRouter_getInstance();
            void* mem = ((hkMemoryAllocator*)holder->m_heap)->blockAlloc(sizeof(FUN_00e0d000));

            if (mem)
            {
                dst = ((NodeInitializer*)mem)->hkMonitorStreamAnalyzer_Node_ctor(parent, item->name, StatsValue(item->unk54));
            }
            else
            {
                dst = 0;
            }
        }

        dst->accumulate(*item);
        hkMakeSumRecursive((int)dst, item);
    }
}

namespace fnv_00e0d980 {
#ifndef __clang__   // clang: operator new/delete cannot be declared inside a namespace
inline void* __cdecl operator new(size_t, void* where) throw()
{
    return where;
}
#endif
hkMemoryRouter* hkMemoryRouter_getInstance() throw();
void ResizeAudioStream(hkMemoryAllocator& mem, void* array, int sizeElem) throw();

struct S_e0d980_Str
{
    int unk0;
    S_e0d980_Str(int string) throw();
    S_e0d980_Str(const S_e0d980_Str& strRef) throw();
    ~S_e0d980_Str() throw();
};
struct S_e0d980_Item
{
    S_e0d980_Str name;
    int value;
    S_e0d980_Item(int a) throw() : name(a)
    {}
    S_e0d980_Item(const S_e0d980_Item& o) throw() : name(o.name)
    {
        value = o.value;
    }
};
struct S_e0d980_Arr
{
    S_e0d980_Item* data;
    int size;
    unsigned int cap;
    void push(const S_e0d980_Item& it)
    {
        hkMemoryRouter* r = hkMemoryRouter_getInstance();
        if (size == (int)(cap & 0x3fffffff))
            ResizeAudioStream(r->heap(), this, 8);
        S_e0d980_Item* p = data + size;
        if (p)
            new (p) S_e0d980_Item(it);
        size++;
    }
};
struct S_e0d980_Obj
{
    int unk0;
    int unk4;
    S_e0d980_Arr arr;
    void hkMonitorStreamColorTable_addColor(int name, int color) throw();
};
// Creates an S_e0d980_Item from a and b, then pushes it onto arr.
// @fnv 0x00e0d980
// src: HAVOK_LIB 0x00e0d980
// pdb: hkMonitorStreamColorTable::addColor | hkMonitorStreamAnalyzer.obj | retail, upstream name already matches, high
// pdb params: name, color
void S_e0d980_Obj::hkMonitorStreamColorTable_addColor(int name, int color) throw()
{
    S_e0d980_Item t(name);
    t.value = color;
    arr.push(t);
}
}  // namespace fnv_00e0d980

extern float DAT_01012054;

typedef hkArrayBase<float> S00e0e4e0_FArr;
struct S00e0e4e0_PArrLocalForm
{ // local form of hkArray: 0x00e0e4e0 needs the original inline/out-of-line helper split; shared replacement changes bytes.
    void** m_data;
    int m_iElementCount;
    int m_iCapacityState;
};
struct S00e0e4e0_Info
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
};
struct S00e0e4e0_Entry
{
    S00e0e4e0_Info* m_info;
    int unk04;
    int unk08;
};
struct S00e0e4e0_EntryList
{
    S00e0e4e0_Entry* m_data;
};
struct S00e0e4e0_Node;
struct S00e0e4e0_NodeArr
{
    S00e0e4e0_Node** m_data;
    int m_iElementCount;
    int m_iCapacityState;
    S00e0e4e0_Node*& operator[](int i)
    {
        return m_data[i];
    }
    S00e0e4e0_Node* const& operator[](int i) const
    {
        return m_data[i];
    }
    int GetLogicalSize() const
    {
        return m_iElementCount;
    }
};
struct S00e0e4e0_Node
{
    float m_iSlotIds[8];
    unsigned short m_counts[8];
    S00e0e4e0_NodeArr m_children;
};
struct S00e0e4e0_Layout
{
    int unk00;
    int m_numPages;
    int m_width0;
    int m_width1;
    int m_extra;
    int m_height;
};

void __cdecl hkMonitorStreamAnalyzer_getTimerLimits(S00e0e4e0_NodeArr& nodeList, S00e0e4e0_Layout* lay, S00e0e4e0_EntryList* list, float* f,
                          S00e0e4e0_FArr* out);
void __cdecl hkArrayUtil__reserve(hkMemoryAllocator* mem, void* array, int numElem, int sizeElem);
static __forceinline void S00e0e4e0_push(S00e0e4e0_PArrLocalForm* out, void* v)
{
    hkMemoryAllocator& a = hkMemoryRouter_getInstance()->heap();
    if (out->m_iElementCount == (out->m_iCapacityState & 0x3fffffff))
        ResizeAudioStream(&a, out, 4);
    out->m_data[out->m_iElementCount] = v;
    out->m_iElementCount++;
}

static void outputStatsForFrame(float root, float startTime, int timeInc, S00e0e4e0_Node* maxFrames, int timerNodesAtTicks, S00e0e4e0_PArrLocalForm* absoluteTimeIndex);

// src: HAVOK_LIB 0x00e0da00
static __declspec(noinline) int getNodeSampledAtTick(int row, int frameIndex, const S00e0e4e0_NodeArr& tick, int height, float maxX,
                                             float frameTime, S00e0e4e0_Info* absoluteFrameStartTimes)
{
    float step = maxX / height;
    S00e0e4e0_PArrLocalForm arr;
    arr.m_data = 0;
    arr.m_iElementCount = 0;
    arr.m_iCapacityState = 0x80000000;
    hkMemoryAllocator& a = hkMemoryRouter_getInstance()->heap();
    if ((arr.m_iCapacityState & 0x3fffffff) < height)
        hkArrayUtil__reserve(&a, &arr, height, 4);
    int res = 0;
    if (tick[row]->m_children.GetLogicalSize() > 0)
    {
        arr.m_iElementCount = 0;
        outputStatsForFrame(frameTime, step, absoluteFrameStartTimes->unk0c == 0 ? absoluteFrameStartTimes->unk04 : absoluteFrameStartTimes->unk08, tick[row], height, &arr);
        if (frameIndex < arr.m_iElementCount)
            res = (int)arr.m_data[frameIndex];
    }
    hkMemoryAllocator& a2 = hkMemoryRouter_getInstance()->heap();
    arr.m_iElementCount = 0;
    if ((arr.m_iCapacityState & 0x80000000) == 0)
        a2.bufFree(arr.m_data, (arr.m_iCapacityState & 0x3fffffff) * sizeof(void*));
    return res;
}

// Resolves a slot id at pixel coordinates by mapping to a level and row, then querying the node tree via FUN_00e0da00.
// @fnv 0x00e0e4e0
// src: HAVOK_LIB 0x00e0e4e0
// pdb: hkMonitorStreamAnalyzer::reverseLookupNodeAtTgaSample | hkMonitorStreamAnalyzer.obj | retail, upstream name already matches, high
// pdb params: x, y, nodeList, input, frameInfos
// pdb locals: maxFrameTime, startTimes
int __cdecl hkMonitorStreamAnalyzer_reverseLookupNodeAtTgaSample(int x, int y, S00e0e4e0_NodeArr& nodeList, S00e0e4e0_Layout* input, S00e0e4e0_EntryList* frameInfos)
{
    int numLevels = nodeList.GetLogicalSize();
    int numPages = input->m_numPages;
    if (numLevels < 1)
        return 0;
    int border = (numPages > 1) ? 0x20 : 0;
    if (x < border || x >= input->m_height)
        return 0;
    int w = input->m_width1 + input->m_width0;
    int h = input->m_height - border;
    int stride = w * numLevels + input->m_extra;
    int total = stride * numPages;
    if (y < 0 || y >= total)
        return 0;
    int idx = total - y - 1;
    int row = idx / stride;
    int lvl = idx % stride / w;
    float range = DAT_01012054;
    S00e0e4e0_FArr arr;
    arr.m_data = 0;
    arr.m_iElementCount = 0;
    arr.m_iCapacityState = 0x80000000;
    hkMonitorStreamAnalyzer_getTimerLimits(nodeList, input, frameInfos, &range, &arr);
    S00e0e4e0_Node** slot = &nodeList.m_data[lvl];
    S00e0e4e0_Info* info = frameInfos->m_data[lvl].m_info;
    int res = getNodeSampledAtTick(row, x - border, (*slot)->m_children, h, range, arr.m_data[row], info);
    hkMemoryAllocator& a = hkMemoryRouter_getInstance()->heap();
    arr.m_iElementCount = 0;
    if ((arr.m_iCapacityState & 0x80000000) == 0)
        a.bufFree(arr.m_data, (arr.m_iCapacityState & 0x3fffffff) * sizeof(float));
    return res;
}

__declspec(nothrow) hkMemoryRouter* __cdecl hkMemoryRouter_getInstance();
__declspec(nothrow) void __cdecl ResizeAudioStream(hkMemoryAllocator*, void*, int);
__declspec(nothrow) void __cdecl hkArrayUtil__reserve(hkMemoryAllocator*, void*, int, int);
__declspec(nothrow) int __cdecl hkString_strCmp(const char*, const char*);
struct AccumNode
{
    __declspec(nothrow) void Accumulate(AxisData*, hkMonitorStream::TimerCommand*, hkMonitorStream::TimerCommand*);
};
__forceinline hkMemoryAllocator& statsHeap()
{
    return *reinterpret_cast<hkMemoryRouter*>(hkMemoryRouter_getInstance())->m_heap;
}
namespace StatHeap {
hkMemoryRouter* hkMemoryRouter_getInstance();
}
struct BoolArg
{
    char b;
    __forceinline BoolArg(bool v)
    {
        b = v;
    }
};
// src: HAVOK_LIB 0x00e0d100
static __declspec(noinline) __declspec(nothrow) FUN_00e0d000* createNewNode(FUN_00e0d000* parent, const char* name,
                                                                           hkMonitorStreamAnalyzer::Node::NodeType type, BoolArg wantNodeReuse)
{
    const char* const* pn = &name;
    const char* text = *pn;
    if (wantNodeReuse.b)
    {
        for (int i = 0; parent && text && i < parent->childCount; ++i)
        {
            if (parent->children[i]->name && hkString_strCmp(parent->children[i]->name, text) == 0)
                return parent->children[i];
        }
    }
    void* mem = StatHeap::hkMemoryRouter_getInstance()->heap().blockAlloc(sizeof(FUN_00e0d000));
    return mem ? new (mem) FUN_00e0d000((int)parent, text, type) : 0;
}
struct Record
{
    const char* name;
    unsigned int x;
    unsigned int y;
};
struct ExtendedRecord
{
    Record timer;
    const char* extraName;
};
struct MetricRecord
{
    const char* name;
    float value;
};
struct RecordArray
{
    Record* data;
    int size;
    int capacity;
    Record local[16];
    __forceinline __declspec(nothrow) RecordArray() : data(local), size(0), capacity(0x80000010)
    {}
    __forceinline __declspec(nothrow) ~RecordArray()
    {
        release();
    }
    __forceinline void push(const Record& r)
    {
        hkMemoryAllocator& heap = hkMemoryRouter_getInstance()->heap();
        if (size == (capacity & 0x3fffffff))
            ResizeAudioStream(&heap, this, 12);
        new (data + size) Record(r);
        ++size;
    }
    __forceinline void resize(int count)
    {
        hkMemoryAllocator& heap = hkMemoryRouter_getInstance()->heap();
        int cap = capacity & 0x3fffffff;
        if (cap < count)
        {
            int newCap = cap * 2;
            if (count >= newCap)
                newCap = count;
            hkArrayUtil__reserve(&heap, this, newCap, 12);
        }
        size = count;
    }
    __forceinline __declspec(nothrow) void release()
    {
        hkMemoryAllocator& heap = hkMemoryRouter_getInstance()->heap();
        size = 0;
        if ((capacity & 0x80000000u) == 0)
            heap.bufFree(data, (capacity & 0x3fffffff) * 12);
        data = 0;
        capacity = 0x80000000;
    }
};
// Processes tagged records between begin and end, creating or reusing FUN_00e0d000 nodes and passing record pairs to AccumNode::FUN_00e0c5e0.
// @fnv 0x00e0e630
// src: HAVOK_LIB 0x00e0e630
// pdb: hkMonitorStreamAnalyzer::makeStatisticsTreeForSingleFrame | hkMonitorStreamAnalyzer.obj | retail, upstream name already matches, high
// pdb params: frameStart, frameEnd, frameInfo, rootNodeName, reuseNodesIfPossible
// pdb locals: rootNode, timerStack, debugMismatchCheckerTimerStack, assertBuf, ostr, com2
FUN_00e0d000* __cdecl hkMonitorStreamAnalyzer_makeStatisticsTreeForSingleFrame(const char* frameStart, const char* frameEnd, AxisData* frameInfo, const char* rootNodeName, S_Flag reuseNodesIfPossible)
{
    const char* cursor = frameStart;
    const char* tag;
    void* mem = StatHeap::hkMemoryRouter_getInstance()->heap().blockAlloc(sizeof(FUN_00e0d000));
    FUN_00e0d000* node = mem ? new (mem) FUN_00e0d000(0, rootNodeName, 1) : 0;
    FUN_00e0d000* root = node;
    RecordArray frames;
    RecordArray openFrames;
    while (cursor < frameEnd)
    {
        const Record* r = (const Record*)cursor;
        tag = r->name;
        if ((unsigned int)tag < 10)
        {
            cursor += 4;
            continue;
        }
        switch (*tag)
        {
        case 'T': {
            BoolArg bReuse(reuseNodesIfPossible.b != 0);
            node = createNewNode(node, tag += 2, hkMonitorStreamAnalyzer::Node::NODE_TYPE_TIMER, bReuse);
            frames.push(*r);
            openFrames.push(*r);
            cursor += 12;
            break;
        }
        case 'E': {
            if (!frames.size)
                return root;
            const Record* start = &frames.data[frames.size - 1];
            if (tag[2] && hkString_strCmp(start->name + 2, tag + 2))
            {
                return root;
            }
            ((AccumNode*)node)->Accumulate(frameInfo, (hkMonitorStream::TimerCommand*)start, (hkMonitorStream::TimerCommand*)r);
            node = node->linked;
            --frames.size;
            openFrames.resize(openFrames.size - 1);
            cursor += 12;
            break;
        }
        case 'O':
            frames.push(*r);
            node = createNewNode(node, ((const ExtendedRecord*)r)->extraName, hkMonitorStreamAnalyzer::Node::NODE_TYPE_TIMER, BoolArg(reuseNodesIfPossible.b != 0));
            openFrames.push(*r);
            cursor += 16;
            break;
        case 'L': {
            frames.push(*r);
            openFrames.push(*r);
            BoolArg bReuse(reuseNodesIfPossible.b != 0);
            node = createNewNode(node, tag += 2, hkMonitorStreamAnalyzer::Node::NODE_TYPE_TIMER, bReuse);
            Record section = *r;
            section.name = ((const ExtendedRecord*)r)->extraName;
            frames.push(section);
            openFrames.push(section);
            BoolArg bReuse2(reuseNodesIfPossible.b != 0);
            node = createNewNode(node, section.name += 2, hkMonitorStreamAnalyzer::Node::NODE_TYPE_TIMER, bReuse2);
            cursor += 16;
            break;
        }
        case 'S': {
            if (!frames.size)
                return root;
            Record* start = &frames.data[frames.size - 1];
            ((AccumNode*)node)->Accumulate(*(AxisData* volatile*)&frameInfo, (hkMonitorStream::TimerCommand*)start, (hkMonitorStream::TimerCommand*)r);
            node = node->linked;
            BoolArg bReuse(reuseNodesIfPossible.b != 0);
            node = createNewNode(node, tag += 2, hkMonitorStreamAnalyzer::Node::NODE_TYPE_TIMER, bReuse);
            *start = *r;
            cursor += 12;
            break;
        }
        case 'l':
            if (frames.size <= 1 || frames.data[frames.size - 1].name[0] != 'S')
                return root;
            ((AccumNode*)node)->Accumulate(frameInfo, (hkMonitorStream::TimerCommand*)&frames.data[frames.size - 1], (hkMonitorStream::TimerCommand*)r);
            node = node->linked;
            --frames.size;
            openFrames.resize(openFrames.size - 1);
            ((AccumNode*)node)->Accumulate(frameInfo, (hkMonitorStream::TimerCommand*)&frames.data[frames.size - 1], (hkMonitorStream::TimerCommand*)r);
            node = node->linked;
            --frames.size;
            openFrames.resize(openFrames.size - 1);
            cursor += 12;
            break;
        case 'M': {
            BoolArg bReuse(reuseNodesIfPossible.b != 0);
            FUN_00e0d000* metric = createNewNode(node, tag += 2, hkMonitorStreamAnalyzer::Node::NODE_TYPE_SINGLE, bReuse);
            metric->values[0] += ((const MetricRecord*)r)->value;
            ++metric->counts[0];
            cursor += 8;
            break;
        }
        case 'P': {
            BoolArg bReuse(reuseNodesIfPossible.b != 0);
            node = createNewNode(node, tag += 2, hkMonitorStreamAnalyzer::Node::NODE_TYPE_DIRECTORY, bReuse);
            cursor += 4;
            break;
        }
        case 'p':
            node = node->linked;
            if (!node)
                return root;
            cursor += 4;
            break;
        case 'N':
            cursor += 4;
            break;
        case 'F':
            break;
        case 'm':
            cursor += 12;
            break;
        default:
            return root;
        }
    }
    return root;
}

struct S00e0ee00_ChildrenLocalForm
{ // local form of hkArray: 0x00e0ee00 needs the original inline/out-of-line helper split; shared replacement changes bytes.
    E0C860Node** m_data;
    int m_iElementCount;
    int m_iCapacityState;
    E0C860Node*& operator[](int i)
    {
        return m_data[i];
    }
    __forceinline void SetSize(int n)
    {
        hkMemoryAllocator& alloc = hkMemoryRouter_getInstance()->heap();
        int capacity = m_iCapacityState & 0x3fffffff;
        if (capacity < n)
        {
            int grown = capacity * 2;
            if (n >= grown)
                grown = n;
            hkArrayUtil__reserve(&alloc, this, grown, 4);
        }
        m_iElementCount = n;
    }
};
struct S00e0ee00_Root
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    S00e0ee00_ChildrenLocalForm m_children;
    S00e0ee00_Root(int parent, const char* name, int type);
};
extern const char DAT_01063cbc[];
E0C860Node* __cdecl hkMonitorStreamAnalyzer_makeStatisticsTreeForSingleFrame(char* frameStart, char* frameEnd, S_e0ce00_Block* frameInfo, int rootNodeName, hkBool reuseNodesIfPossible);

struct S00e0ee00_Analyzer : public S_e0ce00
{
    S00e0ee00_Root* __cdecl hkMonitorStreamAnalyzer_makeStatisticsTreeForMultipleFrames(int threadId, hkBool reuseNodesIfPossible);
};
// Allocates a root, sizes its children array to the selected array's size, and fills each slot with FUN_00e0e630's result.
// @fnv 0x00e0ee00
// src: HAVOK_LIB 0x00e0ee00
// pdb: hkMonitorStreamAnalyzer::makeStatisticsTreeForMultipleFrames | hkMonitorStreamAnalyzer.obj | retail, upstream name already matches, high
// pdb params: threadId, reuseNodesIfPossible
S00e0ee00_Root* __cdecl S00e0ee00_Analyzer::hkMonitorStreamAnalyzer_makeStatisticsTreeForMultipleFrames(int threadId, hkBool reuseNodesIfPossible)
{
    S00e0ee00_Root* root = new (((hkMemoryAllocator&)hkMemoryRouter_getInstance()->heap()).blockAlloc(0x58)) S00e0ee00_Root(0, DAT_01063cbc, 1);
    root->m_children.SetSize(m_arrays[threadId].m_iElementCount);
    for (int i = 0; i < m_arrays[threadId].m_iElementCount; i++)
    {
        S_e0ce00_Block& b = m_arrays[threadId].m_data[i];
        char* begin = m_buf + b.unk1C;
        char* end = m_buf + b.unk20;
        E0C860Node*& slot = root->m_children[i];
        // Preserve the full stack word when forwarding the one-byte flag.
        typedef E0C860Node* (__cdecl *ParseCommand)(char*, char*, S_e0ce00_Block*, int, int);
        slot = reinterpret_cast<ParseCommand>(static_cast<E0C860Node* (__cdecl *)(char*, char*, S_e0ce00_Block*, int, hkBool)>(hkMonitorStreamAnalyzer_makeStatisticsTreeForSingleFrame))(begin, end, &b, b.unk0, reinterpret_cast<const int&>(reuseNodesIfPossible));
    }
    return root;
}

namespace fnv_00e0f710 {
#ifndef __clang__   // clang: operator new/delete cannot be declared inside a namespace
inline void* __cdecl operator new(size_t, void* w) throw()
{
    return w;
}
#endif


hkMemoryRouter* __cdecl hkMemoryRouter_getInstance() throw();
int __cdecl hkArrayUtil__reserve(hkMemoryAllocator& mem, void* array, int numElem, int sizeElem);

struct S_00e0f710_Elem
{
    void* m_data;
    int m_iElementCount;
    unsigned int m_cap;
    S_00e0f710_Elem() : m_data(0), m_iElementCount(0), m_cap(0x80000000)
    {}
    __forceinline void ClearAndRelease()
    {
        hkMemoryAllocator& h2 = hkMemoryRouter_getInstance()->heap();
        unsigned int c = m_cap;
        m_iElementCount = 0;
        if ((c & 0x80000000) == 0)
        {
            h2.bufFree(m_data, (c & 0x3fffffff) * 36);
        }
        m_data = 0;
        m_cap = 0x80000000;
    }
};

struct S_00e0f710_Cls
{
    S_00e0f710_Elem* m_data;
    int m_iElementCount;
    unsigned int m_cap;
    int unk0c;
    int unk10;
    int unk14;
    int m_kPointA;
    int m_kPointB;

    void hkMonitorStreamAnalyzer_reset();
    void hkMonitorStreamAnalyzer_resetNumThreads(int numThreads, int numSpus);
};

// Sets the element count to a + b, releasing elements beyond that count and default-constructing elements when it grows.
// @fnv 0x00e0f710
// src: HAVOK_LIB 0x00e0f710
// pdb: hkMonitorStreamAnalyzer::resetNumThreads | hkMonitorStreamAnalyzer.obj | retail, upstream name already matches, high
// pdb params: numThreads, numSpus
// pdb locals: assertBuf, ostr
void S_00e0f710_Cls::hkMonitorStreamAnalyzer_resetNumThreads(int numThreads, int numSpus)
{
    hkMemoryAllocator& h = hkMemoryRouter_getInstance()->heap();
    int n = numThreads + numSpus;
    int cap = m_cap & 0x3fffffff;
    if (cap < n)
    {
        int iDoubledCap = cap * 2;
        hkArrayUtil__reserve(h, this, (n < iDoubledCap) ? iDoubledCap : n, 12);
    }
    int diff = m_iElementCount - n;
    S_00e0f710_Elem* p = m_data + n;
    if (diff > 0)
    {
        for (int i = 0; i < diff; ++i)
        {
            p[i].ClearAndRelease();
        }
    }
    int iOldSize = m_iElementCount;
    S_00e0f710_Elem* base = m_data;
    int fill = n - iOldSize;
    S_00e0f710_Elem* q = base + iOldSize;
    for (int i = 0; i < fill; ++i)
    {
        new (q) S_00e0f710_Elem();
        ++q;
    }
    m_iElementCount = n;
    m_kPointB = numSpus;
    m_kPointA = numThreads;
    hkMonitorStreamAnalyzer_reset();
}
}  // namespace fnv_00e0f710

namespace fnv_00e10930 {
struct S_00e0d0a0
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;

    void hkMonitorStreamAnalyzer_Node_dtor();
};



hkMemoryRouter* hkMemoryRouter_getInstance();

struct S_00e10930_Foo : S_00e0d0a0
{
    S_00e0d0a0* unk58;
    int unk5c;
    int unk60;
    S_00e0d0a0* unk64;
    int unk68;
    int unk6c;

    void ProcessEntries_00e10930();
};

// Destroys elements in two arrays, calls FUN_00e0c85750_4 for owned buffers, clears array fields, then calls FUN_00e0d0a0.
// @fnv 0x00e10930
// src: GUESS 0x00e10930 (confidence: low)
void S_00e10930_Foo::ProcessEntries_00e10930()
{
    hkMemoryAllocator* ebp = (&debugHeap(hkMemoryRouter_getInstance()));

    S_00e0d0a0* edi = unk64;
    int eax = unk68;
    if (eax > 0)
    {
        int ebx = eax;
        do
        {
            edi->hkMonitorStreamAnalyzer_Node_dtor();
            edi++;
            ebx--;
        } while (ebx != 0);
    }

    eax = unk6c;
    unk68 = 0;
    if ((eax & 0x80000000) == 0)
    {
        ebp->bufFree(unk64, (eax & 0x3fffffff) * 0x58);
    }

    unk64 = 0;
    unk6c = 0x80000000;

    ebp = (&debugHeap(hkMemoryRouter_getInstance()));

    edi = unk58;
    eax = unk5c;
    if (eax > 0)
    {
        int ebx = eax;
        do
        {
            edi->hkMonitorStreamAnalyzer_Node_dtor();
            edi++;
            ebx--;
        } while (ebx != 0);
    }

    eax = unk60;
    unk5c = 0;
    if ((eax & 0x80000000) == 0)
    {
        ebp->bufFree(unk58, (eax & 0x3fffffff) * 0x58);
    }

    unk58 = 0;
    unk60 = 0x80000000;

    hkMonitorStreamAnalyzer_Node_dtor();
}
}  // namespace fnv_00e10930

__declspec(noinline) E0CC40Node* __cdecl getNodeAtSample(E0CC40Node*, E0CC40Node*, double, int);

template <class T> __forceinline void copyFrameTicks(T* dst, int count, const T& value)
{
    for (int i = 0; i < count; ++i)
        dst[i] = value;
}

template <class T> struct FrameTickArrayBase
{ // local form of hkArrayBase: 0x00e0cec0 needs append(allocator, value) with ResizeAudioStream/copyFrameTicks, absent from the shared base.
    T* m_data;
    int m_iElementCount;
    int m_iCapacityState;
    __forceinline T& operator[](int i)
    {
        return m_data[i];
    }
    __forceinline T& back()
    {
        return m_data[m_iElementCount - 1];
    }
    __forceinline int GetLogicalSize() const
    {
        return m_iElementCount;
    }
    __forceinline int capacity() const
    {
        return m_iCapacityState & 0x3fffffff;
    }
    __forceinline void append(hkMemoryAllocator& allocator, const T& value)
    {
        if (m_iElementCount == capacity())
            ResizeAudioStream(&allocator, this, sizeof(T));
        copyFrameTicks(m_data + m_iElementCount, 1, value);
        ++m_iElementCount;
    }
};

struct FrameTickAllocator
{
    __forceinline hkMemoryAllocator& get(const void*)
    {
        return hkMemoryRouter_getInstance()->heap();
    }
};

template <class T> struct FrameTickArray : FrameTickArrayBase<T>
{
    __forceinline void AddBack(const T& value)
    {
        FrameTickArrayBase<T>::append(FrameTickAllocator().get(this), value);
    }
};

// Appends nulls while the first node time is ahead, then appends lookup results at successive steps before the computed end bound.
// @fnv 0x00e0cec0
// src: HAVOK_LIB 0x00e0cec0
// pdb: outputStatsForFrame | hkMonitorStreamAnalyzer.obj | retail, upstream name already matches, high
// pdb params: root, startTime, timeInc, maxFrames, timerNodesAtTicks, absoluteTimeIndex
// pdb locals: node
static __declspec(noinline) void outputStatsForFrame(float root, float startTime, int timeInc, S00e0e4e0_Node* maxFrames, int timerNodesAtTicks,
                                              S00e0e4e0_PArrLocalForm* absoluteTimeIndex)

{

    MonNode* node = reinterpret_cast<MonNode*>(maxFrames);

    FrameTickArray<MonNode*>& out = *reinterpret_cast<FrameTickArray<MonNode*>*>(absoluteTimeIndex);
    MonNode* first = ((FrameTickArray<MonNode*>&)node->m_children)[0];
    MonNode* last = ((FrameTickArray<MonNode*>&)node->m_children).back();
    double leading = first->m_dValue - root;
    double t = 0.0;
    int n = timerNodesAtTicks;
    while (n != 0 && leading > t)
    {
        t += startTime;
        out.AddBack(0);
        --n;
    }
    double end = last->m_uiFilterValue[timeInc] + last->m_dValue - root;
    node->m_dValue = first->m_dValue;
    node->m_uiFilterValue[timeInc] = (float)(root + end - node->m_dValue + 1.0);
    MonNode* hint = 0;
    while (n != 0 && t < end)
    {
        hint = (MonNode*)::getNodeAtSample((E0CC40Node*)node, (E0CC40Node*)hint, t + root, timeInc);
        if (hint)
            out.AddBack(hint);
        t += startTime;
        --n;
    }
}
