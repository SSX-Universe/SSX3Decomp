#ifndef CAMERA_RACE_LOOKBACKCHASEALGO_H
#define CAMERA_RACE_LOOKBACKCHASEALGO_H

#include "common.h"

#include "camera/cameraalgorithms.h"

class cLookBackChaseAlgorithm : public cLookAtChaseAlgorithm {
public:
    cLookBackChaseAlgorithm();
    virtual void snap(int subjectID);
    virtual void update();
    virtual void getRaceCamFinalPhaseData(cRaceCamFinalPhaseData* data_outArg);
    virtual ~cLookBackChaseAlgorithm();
    virtual float getRestDrop();
};

#endif /* CAMERA_RACE_LOOKBACKCHASEALGO_H */
