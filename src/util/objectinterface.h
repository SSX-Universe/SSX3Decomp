#ifndef UTIL_OBJECTINTERFACE_H
#define UTIL_OBJECTINTERFACE_H

#include "common.h"

class cBXNash;
class cWorld;
class cInstanceMan;
class cFlagManager;
class cBeing;
struct tResourceID;
class tCollideInfo;
class tIntersectInfo;
struct tInstanceRecord;
struct t4Vector;
struct tInstanceRecord;
struct tMakeDeadData;

// Kills an instance (not decompiled yet).
void makeDead(tInstanceRecord* instance, const tMakeDeadData* data);

// Static accessors that game objects use to reach the game's managers.
class cObjectInterface {
public:
    static cBXNash* getNash();
    static cWorld* getWorld();
    static void makeDead(tInstanceRecord* instance, const tMakeDeadData* data);
    static int getAITick();
    static int getPeakNumber();
    static int getAIIndex(cBeing* being);
    static int getNumBeings();
    static cBeing* getBeing(int index);
    static const t4Vector& getPosition(int index);
    static void runInitScript(tInstanceRecord* instance);
    static void runScript(const tResourceID& scriptId, tInstanceRecord* instance);
    static void runFrameUpdateScript(tInstanceRecord* instance);
    static void addToFocusBox(tInstanceRecord* instance);
    static float getUpdateTime();
    static float getUpdateHz();
    static cInstanceMan* getInstanceMan();
    static cFlagManager* getFlagManager();
    static int getNumCameras();
    static int getCurrentCameraNum();
    static bool runExpireScript(tInstanceRecord* instance);
    static bool runOnLoseFocusScript(tInstanceRecord* instance);
    static void runCollideScript(const tCollideInfo* collide, const tIntersectInfo* intersect, cBeing* being);
    static const t4Vector& getCameraPosition(int view);
};

#endif /* UTIL_OBJECTINTERFACE_H */
