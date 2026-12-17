#ifndef CAMERA_RACE_LAZYCHASEALGO_H
#define CAMERA_RACE_LAZYCHASEALGO_H

#include "common.h"

#include "camera/cameraalgorithms.h"

// PSP name. Only the methods used by decompiled code are declared.
class cLazyChaseAlgorithm : public cLookAtChaseAlgorithm {
public:
    cLazyChaseAlgorithm();
    virtual void snap(int subjectID);
    virtual void update();
    virtual void getRaceCamFinalPhaseData(cRaceCamFinalPhaseData* data_outArg);
    virtual ~cLazyChaseAlgorithm();
    virtual float getRestDrop();
};

#endif /* CAMERA_RACE_LAZYCHASEALGO_H */
