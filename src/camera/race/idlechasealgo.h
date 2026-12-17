#ifndef CAMERA_RACE_IDLECHASEALGO_H
#define CAMERA_RACE_IDLECHASEALGO_H

#include "common.h"

#include "camera/cameraalgorithms.h"

class cIdleChaseAlgorithm : public cLookAtChaseAlgorithm {
public:
    cIdleChaseAlgorithm();
    virtual void snap(int subjectID);
    virtual void update();
    virtual void getRaceCamFinalPhaseData(cRaceCamFinalPhaseData* data_outArg);
    virtual ~cIdleChaseAlgorithm();
    virtual float getRestDrop();
};

#endif /* CAMERA_RACE_IDLECHASEALGO_H */
