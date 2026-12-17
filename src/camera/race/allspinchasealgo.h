#ifndef CAMERA_RACE_ALLSPINCHASEALGO_H
#define CAMERA_RACE_ALLSPINCHASEALGO_H

#include "common.h"

#include "camera/cameraalgorithms.h"

// PSP name and methods (virtuals in the PSP order). Only the members used by decompiled code are declared.
class cSPOKEChaseAlgorithm : public cLookAtChaseAlgorithm {
public:
    cSPOKEChaseAlgorithm();
    virtual ~cSPOKEChaseAlgorithm();
    virtual void snap(int subjectID);
    virtual void update();
    virtual float getRestDrop();
    virtual void getRaceCamFinalPhaseData(cRaceCamFinalPhaseData* data_outArg);
    t4Vector getDesiredPosition(const t4Vector& vel);
    t4Vector getRiderPosition();

    /* 0x390 */ t4Vector LastLookDir; // PSP name (0x380 in the PSP build)
};

class cSUPERPIPEChaseAlgorithm : public cLookAtChaseAlgorithm {
public:
    cSUPERPIPEChaseAlgorithm(const t4Vector& point1, const t4Vector& point2);
    virtual void snap(int subjectID);
    virtual void update();
    virtual void getRaceCamFinalPhaseData(cRaceCamFinalPhaseData* data_outArg);
    virtual ~cSUPERPIPEChaseAlgorithm();
    virtual float getRestDrop();
    t4Vector getIdealPosition(); // PSP names
    t4Vector getIdealTargetPos();

    /* 0x390 */ t4Vector Point1; // PSP names; the pipe's axis runs from Point2 to Point1
    /* 0x3A0 */ t4Vector Point2;
};

class cPOST_RACE_1ChaseAlgorithm : public cLookAtChaseAlgorithm {
public:
    cPOST_RACE_1ChaseAlgorithm(cRiderCameraTarget* target);
    virtual void snap(int subjectID);
    virtual void update();
    virtual void getRaceCamFinalPhaseData(cRaceCamFinalPhaseData* data_outArg);
    virtual ~cPOST_RACE_1ChaseAlgorithm();
    virtual float getRestDrop();

    /* 0x390 */ t4Vector StartDir; // PSP names
    /* 0x3A0 */ int AgeInFrames;
};

#endif /* CAMERA_RACE_ALLSPINCHASEALGO_H */
