#ifndef AI_PLAYER_H
#define AI_PLAYER_H

#include "common.h"
#include "ai/riderhandler.h"

// A human-controlled rider. Only what decompiled code uses is declared.
class cPlayer : public cRiderHandler {
public:
    virtual void getControlCmd(tControlCmd& cmd);
};

#endif /* AI_PLAYER_H */
