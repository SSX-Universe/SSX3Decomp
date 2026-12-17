#ifndef CAMERA_TRIGGER_CAMERATRIGGERMAN_H
#define CAMERA_TRIGGER_CAMERATRIGGERMAN_H

#include "common.h"
#include "wscript/wscriptman.h"
#include "camera/trigger/cameratriggerlist.h"
#include "camera/trigger/cameratriggervolumes.h"
#include "intersect/nash.h"
#include "ai/rider.h"

class cCTAction;

// The camera trigger manager. Only the members used by decompiled code are declared.
// The camera triggers a rider is inside, newest on top. Only the members used by decompiled code are declared.
class cCameraTriggerStack {
public:
    cCameraTriggerStack(); // PSP name
    void init();
    // Pushes a trigger the rider entered (PSP name).
    void recordEnter(unsigned int triggerID);
    // Takes out a trigger the rider left. With triggers left, *haveNext says whether the new top differs from the
    // last one entered and *next is that top; returns true when the stack is now empty (PSP name).
    bool recordExitGetNext(unsigned int triggerID, bool* playEnter_outArg, unsigned int* enterToPlay_outArg);

    /* 0x0 */ unsigned int NumTriggers;
    /* 0x4 */ unsigned int LastEnterPlayed;
    /* 0x8 */ unsigned int TriggerIDStack[6];
};

struct tCameraTrigger;

// One entry of an active trigger list. Only what decompiled code uses is declared.
// Size 0x10.
class cActiveTriggerNode {
public:
    void setTrigger(tCameraTrigger* trig) { Trigger = trig; }
    tCameraTrigger* getTrigger() { return Trigger; }
    cActiveTriggerNode* getNext() { return Next; }
    void setNext(cActiveTriggerNode* next) { Next = next; }
    void flagActive(bool isActive) { IsActiveFlag = isActive; }
    void flagNew(bool isNew) { IsNewFlag = isNew; }

    /* 0x0 */ tCameraTrigger* Trigger;
    /* 0x4 */ cActiveTriggerNode* Next;
    /* 0x8 */ bool IsNewFlag;
    /* 0xC */ bool IsActiveFlag;
};

// The triggers a rider is currently inside. Only what decompiled code uses is declared.
class cActiveTriggerList {
public:
    cActiveTriggerList(); // PSP name
    ~cActiveTriggerList();
    cActiveTriggerNode* remove(cActiveTriggerNode* node); // PSP name
    void purge();
    void clearFlags();
    cActiveTriggerNode* begin() { return Head; }
    void add(tCameraTrigger* trig);
    cActiveTriggerNode* find(tCameraTrigger* trig);
    tCameraTrigger* find(unsigned int triggerID);

    /* 0x0 */ cActiveTriggerNode* Head;
};

// The nash query callback of cCameraTriggerMan::checkCollisions: marks the triggers the rider is inside as active
// in the list, adding the ones it has just entered (the name is retail's; the members are its stack layout).
struct CameraCollisionCallback {
    // PSP CameraCollisionCallback::CameraCollisionCallback(cActiveTriggerList &, cRider &).
    CameraCollisionCallback(cActiveTriggerList& atl, cRider& r)
    {
        list = &atl;
        rider = &r;
    }
    void operator()(const nash::Cell& cell) const
    {
        for (nash::Node* node = cell.nodesinside[2].head; node; node = node->next) { // 2: typed space nodes
            if (static_cast<cTypedSpaceNode*>(node)->type == kSNT_CameraTrigger) {
                tCameraTrigger* trigger = static_cast<cCTNode*>(node)->Trigger;
                if (trigger->Volume->containsPoint(rider->getPosition())) {
                    cActiveTriggerNode* active = list->find(trigger);
                    if (active) {
                        active->flagActive(true);
                    } else {
                        list->add(trigger);
                    }
                }
            }
        }
    }

    /* 0x0 */ cActiveTriggerList* list;
    /* 0x4 */ cRider* rider;
};

class cCameraTriggerMan {
public:
    void loadTriggersIfNotStreaming(const char* path); // PSP name
    static void mergeCamFiles(); // PSP name; empty
    void checkCollisions(cRider& rider); // PSP name
    static void doTriggerAction(cCTAction* action, cRider& rider); // PSP name
    cCameraTriggerMan(); // PSP name
    ~cCameraTriggerMan();
    void unresolve(tResourceID rid); // PSP name
    // Takes the triggers out of the spatial tree and empties the list (unnamed; see docs/unnamed_symbols.md).
    void reset();
    void streamOut(); // calls reset
    int loadTriggers(const char* fileName);
    void streamIn(char* fileBuffer);
    void setTriggers(int gameMode);
    void setInGameTriggers();
    void setReplayTriggers();
    cCameraTriggerList& getTriggerList();
    void resolve(tResourceID rid, char* pFileBuffer);
    void initOnRestart();
    void purge();
    void cleanupOnExit();
    void init();

    /* 0x00 */ cCameraTriggerList TriggerList;
    /* 0x14 */ cActiveTriggerList ActiveTriggerList[2];
    /* 0x1C */ cCameraTriggerStack CameraTriggerStack[2];
};

// Resolve callback for camera trigger chunks.
void gCamTriggerMan_resolve(tResourceID rid, char* pFileBuffer);
// Unresolve callback for camera trigger chunks (PSP name).
void gCamTriggerMan_unresolve(tResourceID rid);

// The camera trigger manager (gCamTriggerMan).
extern cCameraTriggerMan gCamTriggerMan;

#endif /* CAMERA_TRIGGER_CAMERATRIGGERMAN_H */
