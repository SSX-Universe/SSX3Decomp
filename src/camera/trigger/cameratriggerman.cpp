#include "common.h"
#include "bx/memman.h"
#include "camera/camera.h"
#include "camera/trigger/cameratriggerman.h"
#include "camera/trigger/cameratriggervolumes.h"
#include "intersect/bxnash.h"
#include "main/game.h"
#include "main/ssxapp.h"

INCLUDE_ASM("camera/trigger/cameratriggerman", __18cActiveTriggerList);
#ifdef SKIP_ASM
cActiveTriggerList::cActiveTriggerList()
{
    Head = 0;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerman", _$_18cActiveTriggerList);
#ifdef SKIP_ASM
cActiveTriggerList::~cActiveTriggerList()
{
    purge();
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerman", purge__18cActiveTriggerList);
#ifdef SKIP_ASM
void cActiveTriggerList::purge()
{
    cActiveTriggerNode* node = Head;
    while (node != 0) {
        cActiveTriggerNode* next = node->getNext();
        delete node;
        node = next;
    }
    Head = 0;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerman", clearFlags__18cActiveTriggerList);
#ifdef SKIP_ASM
void cActiveTriggerList::clearFlags()
{
    for (cActiveTriggerNode* node = begin(); node != 0; node = node->getNext()) {
        node->flagActive(false);
        node->flagNew(false);
    }
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerman", find__18cActiveTriggerListP14tCameraTrigger);
#ifdef SKIP_ASM
cActiveTriggerNode* cActiveTriggerList::find(tCameraTrigger* trigger)
{
    for (cActiveTriggerNode* node = Head; node != 0; node = node->getNext()) {
        if (node->getTrigger() == trigger) {
            return node;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerman", find__18cActiveTriggerListUi);
#ifdef SKIP_ASM
tCameraTrigger* cActiveTriggerList::find(unsigned int triggerID)
{
    for (cActiveTriggerNode* node = Head; node; node = node->getNext()) {
        tCameraTrigger* trigger = node->getTrigger();
        if (trigger->TriggerID == triggerID) {
            return trigger;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerman", add__18cActiveTriggerListP14tCameraTrigger);
#ifdef SKIP_ASM
// Pushes a node for the trigger, flagged as new and active, onto the front of the list.
void cActiveTriggerList::add(tCameraTrigger* trigger)
{
    cActiveTriggerNode* node = new ("Active Camera Trigger", 0x20000000, 0) cActiveTriggerNode;
    node->setTrigger(trigger);
    node->flagActive(true);
    node->flagNew(true);
    node->setNext(Head);
    Head = node;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerman", remove__18cActiveTriggerListP18cActiveTriggerNode);
#ifdef SKIP_ASM
// Unlinks and deletes the node; returns the node that took its place in the walk, or 0 if it isn't listed.
cActiveTriggerNode* cActiveTriggerList::remove(cActiveTriggerNode* node)
{
    if (node == Head) {
        cActiveTriggerNode* next = node->getNext();
        delete node;
        Head = next;
        return next;
    }
    cActiveTriggerNode* prev = Head;
    for (cActiveTriggerNode* cur = prev->getNext(); cur; cur = cur->getNext()) {
        if (cur == node) {
            prev->setNext(cur->getNext());
            delete cur;
            return prev->getNext();
        }
        prev = cur;
    }
    return 0;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerman", __17cCameraTriggerMan);
#ifdef SKIP_ASM
cCameraTriggerMan::cCameraTriggerMan()
{
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerman", _$_17cCameraTriggerMan);
#ifdef SKIP_ASM
cCameraTriggerMan::~cCameraTriggerMan()
{
    purge();
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerman", init__17cCameraTriggerMan);
#ifdef SKIP_ASM
void cCameraTriggerMan::init()
{
    TriggerList.init();
    ActiveTriggerList[0].purge();
    ActiveTriggerList[1].purge();
    CameraTriggerStack[0].init();
    CameraTriggerStack[1].init();
    cCamera::resetChaseControllerSwitches();
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerman", initOnRestart__17cCameraTriggerMan);
#ifdef SKIP_ASM
void cCameraTriggerMan::initOnRestart()
{
    ActiveTriggerList[0].purge();
    ActiveTriggerList[1].purge();
    CameraTriggerStack[0].init();
    CameraTriggerStack[1].init();
    cCamera::resetChaseControllerSwitches();
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerman", cleanupOnExit__17cCameraTriggerMan);
#ifdef SKIP_ASM
void cCameraTriggerMan::cleanupOnExit()
{
    ActiveTriggerList[0].purge();
    ActiveTriggerList[1].purge();
    CameraTriggerStack[0].init();
    CameraTriggerStack[1].init();
    purge();
    TriggerList.init();
    cCamera::resetChaseControllerSwitches();
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerman", func_0016CA08__Fv);
#ifdef SKIP_ASM
void func_0016CA08() {}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerman", loadTriggersIfNotStreaming__17cCameraTriggerManPCc);
#ifdef SKIP_ASM
void func_0016CA10() {}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerman", func_0016CA18__17cCameraTriggerMan);
#ifdef SKIP_ASM
// Takes every trigger out of the spatial tree, then resets the trigger list and the stacks.
void cCameraTriggerMan::func_0016CA18()
{
    for (int i = 0; i < TriggerList.NumTriggers; i++) {
        tCameraTrigger* trigger = TriggerList.Triggers[i];
        SSXApp->getGame()->getNash()->remnode(nash::kNodeType2,
            reinterpret_cast<nash::Node*>(&trigger->SpaceNode), trigger->Volume->boundBox());
    }
    CameraTriggerStack[0].init();
    CameraTriggerStack[1].init();
    TriggerList.reset();
    cCamera::resetChaseControllerSwitches();
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerman", purge__17cCameraTriggerMan);
#ifdef SKIP_ASM
// Takes the triggers that are in the spatial tree out of it, then empties the lists and stacks.
void cCameraTriggerMan::purge()
{
    for (int i = 0; i < TriggerList.NumTriggers; i++) {
        tCameraTrigger* trigger = TriggerList.Triggers[i];
        if (trigger->SpaceNode.Trigger) {
            SSXApp->getGame()->getNash()->remnode(nash::kNodeType2,
                reinterpret_cast<nash::Node*>(&trigger->SpaceNode), trigger->Volume->boundBox());
        }
    }
    CameraTriggerStack[0].init();
    CameraTriggerStack[1].init();
    TriggerList.purge();
    ActiveTriggerList[0].purge();
    ActiveTriggerList[1].purge();
    cCamera::resetChaseControllerSwitches();
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerman", loadTriggers__17cCameraTriggerManPCc);
#ifdef SKIP_ASM
// Loads a trigger file; the new triggers aren't in the spatial tree yet.
int cCameraTriggerMan::loadTriggers(const char* fileName)
{
    int result = TriggerList.loadFromFile(fileName);
    if (result != 0) {
        return result;
    }
    for (int i = 0; i < TriggerList.NumTriggers; i++) {
        TriggerList.Triggers[i]->SpaceNode.Trigger = 0;
    }
    return 0;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerman", streamIn__17cCameraTriggerManPc);
#ifdef SKIP_ASM
// Replaces the triggers with a streamed-in file's; the new ones aren't in the spatial tree yet.
void cCameraTriggerMan::streamIn(char* fileBuffer)
{
    cleanupOnExit();
    TriggerList.loadFromBuffer(fileBuffer);
    for (int i = 0; i < TriggerList.NumTriggers; i++) {
        TriggerList.Triggers[i]->SpaceNode.Trigger = 0;
    }
    setInGameTriggers();
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerman", func_0016CEA8__17cCameraTriggerMan);
#ifdef SKIP_ASM
void cCameraTriggerMan::func_0016CEA8()
{
    func_0016CA18();
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerman", gCamTriggerMan_resolve__FG11tResourceIDPc);
#ifdef SKIP_ASM
// Resolve callback for camera trigger chunks: hands the loaded chunk to the global manager.
void gCamTriggerMan_resolve(tResourceID resourceId, char* fileBuffer)
{
    gCamTriggerMan.resolve(resourceId, fileBuffer);
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerman", resolve__17cCameraTriggerManG11tResourceIDPc);
#ifdef SKIP_ASM
void cCameraTriggerMan::resolve(tResourceID resourceId, char* fileBuffer)
{
    if (fileBuffer)
    {
        streamIn(fileBuffer);
    }
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerman", gCamTriggerMan_unresolve__FG11tResourceID);
#ifdef SKIP_ASM
// Unresolve callback for camera trigger chunks.
void gCamTriggerMan_unresolve(tResourceID resourceId)
{
    gCamTriggerMan.unresolve(resourceId);
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerman", unresolve__17cCameraTriggerManG11tResourceID);
#ifdef SKIP_ASM
void cCameraTriggerMan::unresolve(tResourceID resourceId) {}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerman", setTriggers__17cCameraTriggerMani);
#ifdef SKIP_ASM
// Puts the triggers for this game mode into the spatial tree and takes the others out.
void cCameraTriggerMan::setTriggers(int type)
{
    for (int i = 0; i < TriggerList.NumTriggers; i++) {
        tCameraTrigger* trigger = TriggerList.Triggers[i];
        if (trigger->GameMode & type) {
            if (trigger->SpaceNode.Trigger == 0) {
                trigger->SpaceNode.Trigger = trigger;
                SSXApp->getGame()->getNash()->addnode(nash::kNodeType2,
                    reinterpret_cast<nash::Node*>(&trigger->SpaceNode), trigger->Volume->boundBox());
            }
        } else if (trigger->SpaceNode.Trigger) {
            SSXApp->getGame()->getNash()->remnode(nash::kNodeType2,
                reinterpret_cast<nash::Node*>(&trigger->SpaceNode), trigger->Volume->boundBox());
            trigger->SpaceNode.Trigger = 0;
        }
    }
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerman", setInGameTriggers__17cCameraTriggerMan);
#ifdef SKIP_ASM
void cCameraTriggerMan::setInGameTriggers()
{
    setTriggers(2);
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerman", setReplayTriggers__17cCameraTriggerMan);
#ifdef SKIP_ASM
void cCameraTriggerMan::setReplayTriggers()
{
    setTriggers(1);
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerman", func_0016D1F8);

INCLUDE_ASM("camera/trigger/cameratriggerman", init__19cCameraTriggerStack);
#ifdef SKIP_ASM
void cCameraTriggerStack::init()
{
    NumTriggers = 0;
    LastEnterPlayed = 0;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerman", __19cCameraTriggerStack);
#ifdef SKIP_ASM
cCameraTriggerStack::cCameraTriggerStack()
{
    init();
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerman", func_0016D238);

INCLUDE_ASM("camera/trigger/cameratriggerman", func_0016D260);

INCLUDE_ASM("camera/trigger/cameratriggerman", checkCollisions__17cCameraTriggerManR6cRider);

INCLUDE_ASM("camera/trigger/cameratriggerman", doTriggerAction__17cCameraTriggerManP8cCTActionR6cRider);

