#ifndef CAMERA_RACE_FROMFRONTCHASEALGO_H
#define CAMERA_RACE_FROMFRONTCHASEALGO_H

#include "common.h"

#include "camera/cameraalgorithms.h"

// The default chase camera number 3 (from the front).
class cDEFAULT_3ChaseAlgorithm : public cLookAtChaseAlgorithm {
public:
    cDEFAULT_3ChaseAlgorithm();
    virtual ~cDEFAULT_3ChaseAlgorithm();
    virtual float getRestDrop();
};

#endif /* CAMERA_RACE_FROMFRONTCHASEALGO_H */
