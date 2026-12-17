#ifndef OBJECT_PARENTMODIFIER_H
#define OBJECT_PARENTMODIFIER_H

// The two destructors are inline; their out-of-line copies are in src/inline units (#pragma implementation).
// The July 17 build has them as linkonce sections.
#pragma interface

#include "common.h"
#include "object/transformmodifier.h"

class cBxReplayFrame;

// Names, bases and layout from the PSP build. Size 0x40.
class cPositionModifierState {
public:
    /* 0x00 */ tBoundBox BoundBox;
    /* 0x20 */ t4Vector Offset;
    /* 0x30 */ float Radius;
    /* 0x34 */ bool RootTransformDirty;
};

// A modifier that places its object at a position. Only what decompiled code uses is declared. Size 0x90.
class cPositionModifier : public cTransformModifier, public cPositionModifierState {
public:
    cPositionModifier(const t4Vector& offset);
    cPositionModifier(const t4Matrix& mat);
    cPositionModifier(cBxReplayFrame* data);
    virtual ~cPositionModifier() {}
    virtual void update();
    virtual void updateRootTransform();
    virtual const t4Matrix* getRootTransform();
    virtual int getTransformType() const;
    virtual void setBoundBox(const tBoundBox& boundbox);
    virtual const tBoundBox* getBoundBox() const;
    virtual float getRadius() const;
    virtual void setRadius(float radius);
    virtual bool isRootTransformDirty() const;
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    /* 0x50 */ t4Matrix Transform;
};

class cParentModifierState {
public:
    /* 0x0 */ int Mesh;
};

// Keeps an object attached to a mesh of a parent instance. Size 0xB0.
class cParentModifier : public cPositionModifier, public cParentModifierState {
public:
    cParentModifier(tInstanceRecord* parentinst, int mesh, const t4Vector& offset);
    cParentModifier(cBxReplayFrame* data);
    virtual ~cParentModifier() {}
    virtual void update();
    virtual int getMesh() const;
    virtual int getTransformType() const;
    void updateRootTransform();
    virtual void updateIntersectInfo(tIntersectInfo& intInfo);
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    void setParent(tInstanceRecord* parent) { ParentInst = parent; } // July 17 .gnu.linkonce.t name

    /* 0xA0 */ tInstanceRecord* ParentInst; // PSP 0x94
    /* 0xA4 */ char UnknownA4[0xC];
};

// Inline bodies (their out-of-line copies are in inline/parentmodifier_3618C8).
inline void cPositionModifier::update()
{
}

inline bool cPositionModifier::isRootTransformDirty() const
{
    return RootTransformDirty;
}

inline int cPositionModifier::getTransformType() const
{
    return 3;
}

inline const tBoundBox* cPositionModifier::getBoundBox() const
{
    return &BoundBox;
}

inline void cPositionModifier::setBoundBox(const tBoundBox& boundbox)
{
    BoundBox = boundbox;
}

inline float cPositionModifier::getRadius() const
{
    return Radius;
}

inline void cPositionModifier::setRadius(float radius)
{
    Radius = radius;
}

inline const t4Matrix* cPositionModifier::getRootTransform()
{
    if (RootTransformDirty) {
        updateRootTransform();
    }
    return &Transform;
}

inline void cParentModifier::update()
{
    RootTransformDirty = true;
}

inline int cParentModifier::getMesh() const
{
    return Mesh;
}

inline int cParentModifier::getTransformType() const
{
    return 4;
}

#endif /* OBJECT_PARENTMODIFIER_H */
