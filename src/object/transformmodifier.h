#ifndef OBJECT_TRANSFORMMODIFIER_H
#define OBJECT_TRANSFORMMODIFIER_H

#include "common.h"

class tCollideInfo;
class tIntersectInfo;

// The abstract base of every root-transform modifier a cMoveNode owns. Size 0x4 (vptr only).
class cTransformModifier {
public:
    virtual ~cTransformModifier() {}
    void clearComplete();
    void collide(const tCollideInfo *, const tIntersectInfo *);
    void postUpdate();
    void render();
    void signal(int, float);
    void updateIntersectInfo(tIntersectInfo &);
    void updateOverlapSystem();
};

#endif /* OBJECT_TRANSFORMMODIFIER_H */
