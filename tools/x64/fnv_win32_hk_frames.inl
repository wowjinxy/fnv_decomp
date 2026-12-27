#include "fnv_win32_hk_stats.h"
#include "fnv_win32_hk_copy.h"
#include "hkBool.h"
#include <new>
#include <cstring>

namespace FnvHkStats {
struct FrameInfo {
    const char* heading;
    unsigned xIndex, yIndex, mode;
    float xScale, yScale;
    int thread, begin, end;
    FrameInfo();
};
using Frames = hkArrayBase<FrameInfo>;
struct Analyzer {
    hkArrayBase<Frames> threads;
    hkArrayBase<char> stream;
    int cpus, spus;
    const char* overview;
    Analyzer(int memorySize,int numThreads,int numSpus);
    void resetNumThreads(int numThreads,int numSpus);
    void reset();
    hkBool captureFrameDetails(const char* begin, const char* end, const FrameInfo& info);
    void writeStatistics(int out, int level);
    void drawThreadsToTga(void* input, int out);
};
static_assert(sizeof(FrameInfo)==36 && offsetof(FrameInfo,xIndex)==4 &&
              offsetof(FrameInfo,mode)==12 && offsetof(FrameInfo,xScale)==16 &&
              offsetof(FrameInfo,thread)==24 && offsetof(FrameInfo,begin)==28 &&
              offsetof(FrameInfo,end)==32);
static_assert(sizeof(Frames)==12 && offsetof(Analyzer,stream)==12 &&
              offsetof(Analyzer,cpus)==24 && offsetof(Analyzer,spus)==28 &&
              offsetof(Analyzer,overview)==32 && sizeof(hkBool)==1);

// PC 011BDD84 is also the running value used by getTimerLimits.
float monitorFrameTime=16666.6f;

// @fnv 0x00e0ccf0
void Analyzer::reset() {
    stream.m_iElementCount=0;
    for (int i=0;i<threads.getSize();++i)
        threads.m_data[i].m_iElementCount=0;
}

// @fnv 0x00e0f710
void Analyzer::resetNumThreads(int numThreads,int numSpus) {
    auto& heap=hkMemoryRouter::getInstance().heap();
    int count=numThreads+numSpus;
    if (threads.getCapacity()<count) {
        int doubled=threads.getCapacity()*2;
        hkArrayUtil::_reserve(heap,&threads,count<doubled?doubled:count,sizeof(Frames));
    }
    for (int i=count;i<threads.getSize();++i) {
        Frames& f=threads.m_data[i];
        auto& allocator=hkMemoryRouter::getInstance().heap();
        f.m_iElementCount=0;
        if (!(f.m_iCapacityState&0x80000000u))
            allocator.bufFree(f.m_data,f.getCapacity()*sizeof(FrameInfo));
        f.m_data=nullptr;
        f.m_iCapacityState=0x80000000u;
    }
    for (int i=threads.getSize();i<count;++i)
        ::new (threads.m_data+i) Frames;
    threads.m_iElementCount=count;
    cpus=numThreads;
    spus=numSpus;
    reset();
}

// @fnv 0x00e0f800
Analyzer::Analyzer(int memorySize,int numThreads,int numSpus) {
    monitorFrameTime=16666.6f;
    auto& debug=hkMemoryRouter::getInstance().debug();
    if (stream.getCapacity()<memorySize)
        hkArrayUtil::_reserve(debug,&stream,memorySize,1);
    overview="Physics";
    resetNumThreads(numThreads,numSpus);
}

// @fnv 0x00e0c320
FrameInfo::FrameInfo() : heading("Unknown Heading"), xIndex(0), yIndex(1), mode(0),
    xScale(1), yScale(1), thread(0), begin(0), end(0) {}

// @fnv 0x00e0ce00
hkBool Analyzer::captureFrameDetails(const char* begin, const char* end, const FrameInfo& info) {
    int length=end-begin;
    if (stream.getCapacity()-stream.getSize()<length)
        return false;
    auto& heap=hkMemoryRouter::getInstance().heap();
    Frames& frames=threads.m_data[info.thread];
    if (frames.getSize()==frames.getCapacity())
        hkArrayUtil::_reserveMore(heap,&frames,sizeof(FrameInfo));
    FrameInfo* frame=::new (frames.m_data+frames.m_iElementCount++) FrameInfo;
    *frame=info;
    int offset=stream.getSize();
    frame->begin=offset;
    frame->end=offset+length;
    stream.m_iElementCount+=length;
    hkString_memCpy(stream.m_data+offset,begin,static_cast<unsigned>(length));
    return true;
}

namespace Monitor {
struct Record {
    const char* name;
    unsigned x,y;
};
static_assert(sizeof(Record)==12);
struct Stack {
    Record local[16];
    hkArrayBase<Record> data;
    Stack() {
        data.m_data=local;
        data.m_iCapacityState=0x80000010u;
    }
    ~Stack() {
        auto& heap=hkMemoryRouter::getInstance().heap();
        if (!(data.m_iCapacityState&0x80000000u))
            heap.bufFree(data.m_data,data.getCapacity()*sizeof(Record));
    }
    void push(const Record& item) {
        auto& heap=hkMemoryRouter::getInstance().heap();
        if (data.getSize()==data.getCapacity())
            hkArrayUtil::_reserveMore(heap,&data,sizeof(Record));
        ::new (data.m_data+data.m_iElementCount++) Record(item);
    }
    Record& top() { return data.m_data[data.getSize()-1]; }
};

// @fnv 0x00e0c5e0
static void accumulate(Node* node,const FrameInfo& frame,const Record& start,const Record& end) {
    auto add=[&](unsigned index,unsigned ticks,float scale) {
        if (index<=7) {
            node->values[index]=float(node->values[index]+double(ticks)*scale);
            ++node->counts[index];
        }
    };
    add(frame.xIndex,end.x-start.x,frame.xScale);
    add(frame.yIndex,end.y-start.y,frame.yScale);
    if (frame.mode==0)
        node->time=double(start.x)*frame.xScale;
    else if (frame.mode==1)
        node->time=double(start.y)*frame.yScale;
}

static Node* allocateNode(Node* parent,const char* name,int type) {
    void* storage=hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(Node));
    return storage ? ::new (storage) Node(parent,name,type) : nullptr;
}

// @fnv 0x00e0d100
static Node* createNewNode(Node* parent,const char* name,int type,bool reuse) {
    if (reuse && parent && name) {
        for (int i=0;i<parent->children.getSize();++i) {
            Node* child=parent->children.m_data[i];
            if (child->name && !hkString_strCmp(child->name,name))
                return child;
        }
    }
    return allocateNode(parent,name,type);
}

// Commands occupy 4, 8, 12 or 16 bytes. The embedded names are borrowed.
template<class T> static T read(const char* cursor) {
    T value;
    std::memcpy(&value,cursor,sizeof(value));
    return value;
}

// @fnv 0x00e0e630
static Node* __cdecl makeStatisticsTreeForSingleFrame(const char* cursor,const char* end,
        const FrameInfo* frame,const char* heading,hkBool reuse) {
    Node* root=allocateNode(nullptr,heading,1);
    Node* node=root;
    Stack frames,open;
    auto finish=[&](const Record& stop) {
        accumulate(node,*frame,frames.top(),stop);
        node=node->parent;
        --frames.data.m_iElementCount;
        --open.data.m_iElementCount;
    };
    while (cursor<end) {
        const char* tag=read<const char*>(cursor);
        if (reinterpret_cast<unsigned>(tag)<10) {
            cursor+=4;
            continue;
        }
        switch (*tag) {
        case 'T':
        case 'O': {
            Record item=read<Record>(cursor);
            if (*tag=='T') {
                node=createNewNode(node,tag+2,0,reuse);
                frames.push(item);
                cursor+=12;
            } else {
                frames.push(item);
                node=createNewNode(node,read<const char*>(cursor+12),0,reuse);
                cursor+=16;
            }
            open.push(item);
            break;
        }
        case 'E':
            if (!frames.data.getSize() || (tag[2] && hkString_strCmp(frames.top().name+2,tag+2)))
                return root;
            finish(read<Record>(cursor));
            cursor+=12;
            break;
        case 'L': {
            Record item=read<Record>(cursor);
            frames.push(item);
            open.push(item);
            node=createNewNode(node,tag+2,0,reuse);
            item.name=read<const char*>(cursor+12);
            frames.push(item);
            open.push(item);
            node=createNewNode(node,item.name+2,0,reuse);
            cursor+=16;
            break;
        }
        case 'S': {
            if (!frames.data.getSize())
                return root;
            Record stop=read<Record>(cursor);
            accumulate(node,*frame,frames.top(),stop);
            node=createNewNode(node->parent,tag+2,0,reuse);
            frames.top()=stop;
            cursor+=12;
            break;
        }
        case 'l':
            if (frames.data.getSize()<=1 || frames.top().name[0]!='S')
                return root;
            finish(read<Record>(cursor));
            finish(read<Record>(cursor));
            cursor+=12;
            break;
        case 'M': {
            Node* metric=createNewNode(node,tag+2,2,reuse);
            metric->values[0]+=read<float>(cursor+4);
            ++metric->counts[0];
            cursor+=8;
            break;
        }
        case 'P':
            node=createNewNode(node,tag+2,1,reuse);
            cursor+=4;
            break;
        case 'p':
            node=node->parent;
            if (!node)
                return root;
            cursor+=4;
            break;
        case 'N': cursor+=4; break;
        case 'm': cursor+=12; break;
        case 'F': break; // PC jumps directly to E0E846 without advancing.
        default: return root;
        }
    }
    return root;
}
} // namespace Monitor

// @fnv 0x00e0ee00
static Node* __cdecl makeStatisticsTreeForMultipleFrames(const Analyzer* analyzer,int thread,hkBool reuse) {
    Node* root=Monitor::allocateNode(nullptr,"/",1);
    const Frames& frames=analyzer->threads.m_data[thread];
    auto& heap=hkMemoryRouter::getInstance().heap();
    Nodes& children=root->children;
    if (children.getCapacity()<frames.getSize()) {
        int doubled=2*children.getCapacity();
        hkArrayUtil::_reserve(heap,&children,doubled>frames.getSize()?doubled:frames.getSize(),sizeof(Node*));
    }
    children.m_iElementCount=frames.getSize();
    for (int i=0;i<frames.getSize();++i) {
        const FrameInfo& f=frames.m_data[i];
        const char* stream=analyzer->stream.m_data;
        // Independent roots: storing the pointer does not re-parent the frame.
        children.m_data[i]=Monitor::makeStatisticsTreeForSingleFrame(stream+f.begin,stream+f.end,&f,f.heading,reuse);
    }
    return root;
}
} // namespace FnvHkStats
