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
    void recordEnter(unsigned int id);
    // Takes out a trigger the rider left. With triggers left, *haveNext says whether the new top differs from the
    // last one entered and *next is that top; returns true when the stack is now empty (PSP name).
    bool recordExitGetNext(unsigned int id, bool* haveNext, unsigned int* next);

    /* 0x0 */ unsigned int NumTriggers;
    /* 0x4 */ unsigned int LastEnterPlayed;
    /* 0x8 */ unsigned int TriggerIDStack[6];
};

struct tCameraTrigger;

// One entry of an active trigger list. Only what decompiled code uses is declared.
// Size 0x10.
class cActiveTriggerNode {
public:
    void setTrigger(tCameraTrigger* trigger) { Trigger = trigger; }
    tCameraTrigger* getTrigger() { return Trigger; }
    cActiveTriggerNode* getNext() { return Next; }
    void setNext(cActiveTriggerNode* next) { Next = next; }
    void flagActive(bool active) { IsActiveFlag = active; }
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
    void add(tCameraTrigger* trigger);
    cActiveTriggerNode* find(tCameraTrigger* trigger);
    tCameraTrigger* find(unsigned int triggerID);

    /* 0x0 */ cActiveTriggerNode* Head;
};

// The nash query callback of cCameraTriggerMan::checkCollisions: marks the triggers the rider is inside as active
// in the list, adding the ones it has just entered (the name is retail's; the members are its stack layout).
struct CameraCollisionCallback {
    // PSP CameraCollisionCallback::CameraCollisionCallback(cActiveTriggerList &, cRider &).
    CameraCollisionCallback(cActiveTriggerList& activeList, cRider& owner)
    {
        list = &activeList;
        rider = &owner;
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
    void loadTriggersIfNotStreaming(const char* name); // PSP name
    static void mergeCamFiles(); // PSP name; empty
    void checkCollisions(cRider& rider); // PSP name
    static void doTriggerAction(cCTAction* action, cRider& rider); // PSP name
    cCameraTriggerMan(); // PSP name
    ~cCameraTriggerMan();
    void unresolve(tResourceID resourceId); // PSP name
    // Takes the triggers out of the spatial tree and empties the list (unnamed; see docs/unnamed_symbols.md).
    void reset();
    void streamOut(); // calls reset
    int loadTriggers(const char* fileName);
    void streamIn(char* fileBuffer);
    void setTriggers(int type);
    void setInGameTriggers();
    void setReplayTriggers();
    cCameraTriggerList& getTriggerList();
    void resolve(tResourceID resourceId, char* fileBuffer);
    void initOnRestart();
    void purge();
    void cleanupOnExit();
    void init();

    /* 0x00 */ cCameraTriggerList TriggerList;
    /* 0x14 */ cActiveTriggerList ActiveTriggerList[2];
    /* 0x1C */ cCameraTriggerStack CameraTriggerStack[2];
};

// Resolve callback for camera trigger chunks.
void gCamTriggerMan_resolve(tResourceID resourceId, char* fileBuffer);
// Unresolve callback for camera trigger chunks (PSP name).
void gCamTriggerMan_unresolve(tResourceID resourceId);

// The camera trigger manager (gCamTriggerMan).
extern cCameraTriggerMan gCamTriggerMan;

#endif /* CAMERA_TRIGGER_CAMERATRIGGERMAN_H */
