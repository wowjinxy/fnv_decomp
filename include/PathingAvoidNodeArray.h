#pragma once

#include "BSSimpleArrayRefCounted.h"

class PathingAvoidNode;

// 006E39D0 clears the buffer before destroying the secondary NiRefObject.
template <>
class BSSimpleArrayRefCounted<PathingAvoidNode, 1024>
    : public BSSimpleArray<PathingAvoidNode, 1024>, public NiRefObject
{
public:
    BSSimpleArrayRefCounted();
    ~BSSimpleArrayRefCounted() override;
};

class AvoidanceEntry;
class AvoidanceVectorData;
class TopicInfoRecord;
class NiPoint3;

// pdb: class PathingAvoidNodeArray, size 0x18, bases: BSSimpleArrayRefCounted<PathingAvoidNode, 0 members
class PathingAvoidNodeArray : public BSSimpleArrayRefCounted<PathingAvoidNode,1024>
{
public:
    PathingAvoidNodeArray();
    ~PathingAvoidNodeArray();

    // The four primary virtual slots are inherited from BSSimpleArray.
    PathingAvoidNode* BSSimpleArray_PathingAvoidNode_1024_GetAt(unsigned int);
    void BSSimpleArray_PathingAvoidNode_1024_SetSize(unsigned int, bool);
    unsigned int AppendNode(const AvoidanceEntry&);
    void AppendNode(const AvoidanceVectorData&, float, float);
    void AppendNode(TopicInfoRecord*);
    float GetAvoidCost(const NiPoint3&, const NiPoint3&);
    float GetAvoidanceAtPoint(NiPoint3&);
};
