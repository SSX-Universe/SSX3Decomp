#ifndef OBJECT_TRANSFORMMODIFIER_H
#define OBJECT_TRANSFORMMODIFIER_H

#include "common.h"

class tCollideInfo;
class tIntersectInfo;

class cTransformModifier {
public:
    void clearComplete();
    void collide(const tCollideInfo *, const tIntersectInfo *);
    void postUpdate();
    void render();
    void signal(int, float);
    void updateIntersectInfo(tIntersectInfo &);
    void updateOverlapSystem();
};

#endif /* OBJECT_TRANSFORMMODIFIER_H */
