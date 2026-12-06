#ifndef OBJECT_TRANSFORMMODIFIER_H
#define OBJECT_TRANSFORMMODIFIER_H
#pragma interface

#include "common.h"
#include "vector.h"

class tCollideInfo;
class tIntersectInfo;
class cWorldIntersectType;
struct tInstanceRecord;
class cMoveNode;
class cBxReplayFrame;

// The abstract base of every root-transform modifier a cMoveNode owns. Size 0x4 (vptr only). Virtual order
// from the retail vtable (27 slots, the same order as the PSP build).
class cTransformModifier {
public:
    virtual ~cTransformModifier() {}
    virtual void update();
    virtual void updateRootTransform();
    virtual void postUpdate();
    virtual void signal(int, float);
    virtual bool isComplete();
    virtual void clearComplete();
    virtual bool shouldRebound();
    virtual bool runCollide(int);
    virtual void collide(const tCollideInfo *, const tIntersectInfo *);
    virtual void render();
    virtual const tBoundBox* getBoundBox() const;
    virtual void setBoundBox(const tBoundBox& box);
    virtual float getRadius() const;
    virtual void setRadius(float radius);
    virtual int getMesh() const;
    virtual bool isRootTransformDirty() const;
    virtual const t4Matrix* getRootTransform();
    virtual const t4Matrix* getRootTransform(tInstanceRecord* instance);
    virtual bool hasIntersect() const;
    virtual int intersect(cWorldIntersectType& type, tIntersectInfo* info, int mesh, int flags);
    virtual void updateIntersectInfo(tIntersectInfo &);
    virtual const t4Matrix* getAnimMats(tInstanceRecord* instance);
    virtual void updateOverlapSystem();
    virtual cMoveNode* getParent() const;
    virtual int getTransformType() const;
    virtual void writeToReplayFrame(cBxReplayFrame* frame); // slot 27
};

#endif /* OBJECT_TRANSFORMMODIFIER_H */
