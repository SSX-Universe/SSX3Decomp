#ifndef CAMERA_TRIGGER_CAMERATRIGGERLIST_H
#define CAMERA_TRIGGER_CAMERATRIGGERLIST_H

#include "common.h"
#include "util/comm/commendian.h" // get_uint, get_float

class cCTVolume;
class cCTBoundObj;
class cCTSpline;

// Names from the PSP build.
enum eCTActionType {
    eCTActionSwitchCam = 0,
    eCTActionBoundedCam = 1,
    eCTActionSpline = 2,
    eCTActionNone = 3,
    eCTActionNum = 4,
};

// What a camera trigger does. Size 0x8.
class cCTAction {
public:
    /* 0x0 */ eCTActionType Type;
    /* 0x4 */ // vtable pointer
    virtual void purge(); // slot 1, by the PSP call in cCameraTriggerList::reset
};

class cCTActionNone : public cCTAction {
};

// A trigger action that switches the camera. PSP names; size 0x10.
class cCTActionSwitchCam : public cCTAction {
public:
    /* 0x8 */ int SwitchType; // the PSP's eCTSwitchType
    /* 0xC */ float BlendTime;
};

// Only the members used by decompiled code are declared.
class cCTActionBoundedCam : public cCTAction {
public:
    virtual void purge();
    /* 0x8 */ cCTBoundObj* BoundObj;
};

class cCTActionSpline : public cCTAction {
public:
    virtual void purge();

    /* 0x8 */ cCTSpline* Spline;
};

struct tCameraTrigger;

// Each reads one object from a buffer and advances it; the read functions return 0 on success.
int get_cCTActionNone(char** buffer, cCTActionNone& action);
int get_cCTActionSwitchCam(char** buffer, cCTActionSwitchCam& action);
int readTrigger(char** buffer, tCameraTrigger*& trigger, int version);
int readVolume(char** buffer, cCTVolume*& volume, int version);
bool get_camaction(char** buffer, cCTAction*& action);
void get_camspline(char** buffer, cCTSpline*& spline);
int readBoundObj(char** buffer, cCTBoundObj*& boundObj, int version);
int get_camboundobj(char** buffer, cCTBoundObj*& boundObj); // still in an asm segment (0x171690)
int readAction(char** buffer, cCTAction*& action, int version);

// A trigger's node in the spatial tree (a cTypedSpaceNode in the PSP build). Size 0x10.
class cCTNode {
public:
    cCTNode() { Unknown8 = 4; }

    /* 0x0 */ char Unknown0[0x8];
    /* 0x8 */ int Unknown8; // set to 4 by the constructor
    /* 0xC */ tCameraTrigger* Trigger;
};

// A camera trigger: a volume that switches camera actions when a rider enters or leaves it. Only the members
// used by decompiled code are declared.
struct tCameraTrigger {
    tCameraTrigger()
    {
        Volume = 0;
        EnterAction = 0;
        ExitAction = 0;
        TriggerID = 0;
        GameMode = 3;
    }
    ~tCameraTrigger();

    /* 0x00 */ unsigned int TriggerID;
    /* 0x04 */ unsigned int GameMode;
    /* 0x08 */ cCTVolume* Volume;
    /* 0x0C */ cCTAction* EnterAction;
    /* 0x10 */ cCTAction* ExitAction;
    /* 0x14 */ cCTNode SpaceNode;
};

// The camera triggers of a level, loaded from a file. Size 0x14.
class cCameraTriggerList {
public:
    ~cCameraTriggerList();
    void init();
    void reset();
    void purge();
    int loadFromFile(const char* fileName);
    int loadFromBuffer(char* buffer);
    bool insert(tCameraTrigger* trigger, int index);
    void readCookie(char** buffer);
    int readHeader(char** buffer, int version);
    void initHeader();

    /* 0x00 */ tCameraTrigger** Triggers;
    /* 0x04 */ int NumTriggers;
    /* 0x08 */ unsigned int NextID;
    /* 0x0C */ int Cookie;
    /* 0x10 */ int Time;
};

#endif /* CAMERA_TRIGGER_CAMERATRIGGERLIST_H */
