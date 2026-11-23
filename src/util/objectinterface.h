#ifndef UTIL_OBJECTINTERFACE_H
#define UTIL_OBJECTINTERFACE_H

#include "common.h"

class cBXNash;

// Static accessors that game objects use to reach the game's managers.
class cObjectInterface {
public:
    static cBXNash* getNash();
    static int getAITick();
};

#endif /* UTIL_OBJECTINTERFACE_H */
