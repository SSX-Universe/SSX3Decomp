#ifndef CAMERA_TRIGGER_CAMERATRIGGERMAN_H
#define CAMERA_TRIGGER_CAMERATRIGGERMAN_H

#include "common.h"
#include "wscript/wscriptman.h"
#include "camera/trigger/cameratriggerlist.h"

// The camera trigger manager. Only the members used by decompiled code are declared.
// The camera triggers a rider is inside, newest on top. Only the members used by decompiled code are declared.
class cCameraTriggerStack {
public:
    void init();

    /* 0x0 */ unsigned int NumTriggers;
    /* 0x4 */ unsigned int LastEnterPlayed;
    /* 0x8 */ unsigned int TriggerIDStack[6];
};

// One entry of an active trigger list. Only what decompiled code uses is declared.
class cActiveTriggerNode {
public:
    cActiveTriggerNode* getNext() { return Next; }

    /* 0x0 */ char Unknown0[0x4];
    /* 0x4 */ cActiveTriggerNode* Next;
};

// The triggers a rider is currently inside. Only what decompiled code uses is declared.
class cActiveTriggerList {
public:
    void purge();

    /* 0x0 */ cActiveTriggerNode* Head;
};

class cCameraTriggerMan {
public:
    int loadTriggers(const char* fileName);
    void streamIn(char* fileBuffer);
    void setTriggers(int type);
    void setInGameTriggers();
    void setReplayTriggers();
    void resolve(tResourceID resourceId, char* fileBuffer);
    void initOnRestart();
    void purge();
    void cleanupOnExit();
    void init();

    /* 0x00 */ cCameraTriggerList TriggerList;
    /* 0x14 */ cActiveTriggerList ActiveTriggerList[2];
    /* 0x1C */ cCameraTriggerStack CameraTriggerStack[2];
};

// The camera trigger manager (D_004C5830).
extern cCameraTriggerMan gCamTriggerMan;

#endif /* CAMERA_TRIGGER_CAMERATRIGGERMAN_H */
