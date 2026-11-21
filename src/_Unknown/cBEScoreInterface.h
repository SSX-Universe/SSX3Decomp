#ifndef CBESCOREINTERFACE_H
#define CBESCOREINTERFACE_H

#include "common.h"

class cReplayFramePtr;

class cBEScoreInterface {
public:
    void readFromReplayFrame(cReplayFramePtr *);
    void writeToReplayFrame(cReplayFramePtr *);
};

#endif /* CBESCOREINTERFACE_H */
