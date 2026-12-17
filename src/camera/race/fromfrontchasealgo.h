#ifndef CAMERA_RACE_FROMFRONTCHASEALGO_H
#define CAMERA_RACE_FROMFRONTCHASEALGO_H

#include "common.h"

#include "camera/cameraalgorithms.h"

class cDEFAULT_2ChaseAlgorithm : public cLookAtChaseAlgorithm {
public:
    cDEFAULT_2ChaseAlgorithm();
    virtual void snap(int subjectID);
    virtual void update();
    virtual void getRaceCamFinalPhaseData(cRaceCamFinalPhaseData* data_outArg);
    virtual ~cDEFAULT_2ChaseAlgorithm();
    virtual float getRestDrop();
};

// The default chase camera number 3 (from the front).
class cDEFAULT_3ChaseAlgorithm : public cLookAtChaseAlgorithm {
public:
    cDEFAULT_3ChaseAlgorithm();
    virtual ~cDEFAULT_3ChaseAlgorithm();
    virtual void snap(int subjectID);
    virtual void update();
    virtual float getRestDrop();
    virtual void getRaceCamFinalPhaseData(cRaceCamFinalPhaseData* data_outArg);
};

class cDEFAULT_4ChaseAlgorithm : public cLookAtChaseAlgorithm {
public:
    cDEFAULT_4ChaseAlgorithm();
    virtual void snap(int subjectID); // 0x1772E0: only this class's vtable points at it
    virtual void update();
    virtual void getRaceCamFinalPhaseData(cRaceCamFinalPhaseData* data_outArg);
    virtual ~cDEFAULT_4ChaseAlgorithm();
    virtual float getRestDrop();
};

#endif /* CAMERA_RACE_FROMFRONTCHASEALGO_H */
