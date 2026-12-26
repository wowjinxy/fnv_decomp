#pragma once

#include "hkpShapeContainer.h"

// pdb: class hkpSingleShapeContainer, size 0x8, bases: hkpShapeContainer, 1 members
class hkpSingleShapeContainer : public hkpShapeContainer
{
public:
    static const ClassMemberDescriptor Members[];

    hkpSingleShapeContainer(hkpShape* child, int ref);

    virtual ~hkpSingleShapeContainer();
    // PC table 0x010C6FD0: the container always has one key, even when
    // the stored child is null. The lookup borrows it without using scratch.
    virtual int GetNumChildShapes() const { return 1; }
    virtual hkpShapeKey GetFirstKey() const { return 0; }
    virtual hkpShapeKey GetNextShapeKey(hkpShapeKey) const { return ~hkpShapeKey(0); }
    virtual const hkpShape* GetShapeForKey(hkpShapeKey, hkpShapeBuffer&) const { return m_childShape; }

    inline const hkpShape* getChild() const
    {
        return m_childShape;
    }

    const hkpShape* m_childShape; // src: XBOX_RETAIL_PDB +0x4 (old: m_pContainedShape)
};
