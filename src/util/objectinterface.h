#ifndef UTIL_OBJECTINTERFACE_H
#define UTIL_OBJECTINTERFACE_H

#include "common.h"

class cBXNash;
class cInstanceMan;
class cFlagManager;
struct t4Vector;

// Static accessors that game objects use to reach the game's managers.
class cObjectInterface {
public:
    static cBXNash* getNash();
    static int getAITick();
    static float getUpdateTime();
    static cInstanceMan* getInstanceMan();
    static cFlagManager* getFlagManager();
    static int getCurrentCameraNum();
    static const t4Vector& getCameraPosition(int view);
};

#endif /* UTIL_OBJECTINTERFACE_H */
