#ifndef OBJECT_ROLLERMODIFIER_H
#define OBJECT_ROLLERMODIFIER_H

#include "common.h"

class cRollerModifier {
public:
    void updateRootTransform();
    bool shouldRebound();
};

#endif /* OBJECT_ROLLERMODIFIER_H */
