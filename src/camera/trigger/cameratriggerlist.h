#ifndef CAMERA_TRIGGER_CAMERATRIGGERLIST_H
#define CAMERA_TRIGGER_CAMERATRIGGERLIST_H

#include "common.h"

class cCTVolume;
class cCTAction;

// Reads an unsigned int from a buffer and advances it.
void get_uint(char** buffer, unsigned int& value);

struct tCameraTrigger;

// A trigger's node in the spatial tree (a cTypedSpaceNode in the PSP build). Size 0x10.
class cCTNode {
public:
    /* 0x0 */ char Unknown0[0xC];
    /* 0xC */ tCameraTrigger* Trigger;
};

// A camera trigger: a volume that switches camera actions when a rider enters or leaves it. Only the members
// used by decompiled code are declared.
struct tCameraTrigger {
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
