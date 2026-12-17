#ifndef CAMERA_RACE_DIRECTIONCHASEALGO_H
#define CAMERA_RACE_DIRECTIONCHASEALGO_H

#include "common.h"

#include "camera/cameraalgorithms.h"

// The camera's facing in a direction chase (PSP enum; its values are not known yet).
class cDirectionChaseAlgorithm : public cLookAtChaseAlgorithm {
public:
    // PSP names: the direction the camera looks from, 45 degrees apart (the constructor adds it to
    // CAMERA_ALGORITHM_CHASE_DIRECTION_N and multiplies it by pi/4).
    enum eCamDirection {
        DIR_N = 0,
        DIR_NW = 1,
        DIR_W = 2,
        DIR_SW = 3,
        DIR_S = 4,
        DIR_SE = 5,
        DIR_E = 6,
        DIR_NE = 7,
        DIR_NUM = 8,
    };
    cDirectionChaseAlgorithm(eCamDirection dir);
    virtual void snap(int subjectID);
    virtual void update();
    virtual void getRaceCamFinalPhaseData(cRaceCamFinalPhaseData* data_outArg);
    virtual ~cDirectionChaseAlgorithm();
    virtual float getRestDrop();

    /* 0x390 */ float Angle; // PSP name
};

#endif /* CAMERA_RACE_DIRECTIONCHASEALGO_H */
