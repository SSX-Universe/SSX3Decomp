#include "common.h"
#include "bx/memman.h"
#include "camera/camera.h"
#include "camera/trigger/cameratriggerman.h"
#include "camera/trigger/cameratriggervolumes.h"
#include "intersect/bxnash.h"
#include "main/game.h"
#include "main/ssxapp.h"

INCLUDE_ASM("camera/trigger/cameratriggerman", func_0016C5D0);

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

INCLUDE_ASM("camera/trigger/cameratriggerman", func_0016C778);

INCLUDE_ASM("camera/trigger/cameratriggerman", func_0016C800);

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

INCLUDE_ASM("camera/trigger/cameratriggerman", func_0016CA18);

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

INCLUDE_ASM("camera/trigger/cameratriggerman", func_0016CEA8);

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

INCLUDE_ASM("camera/trigger/cameratriggerman", func_0016CF18);

INCLUDE_ASM("camera/trigger/cameratriggerman", func_0016CF40__Fv);
#ifdef SKIP_ASM
void func_0016CF40() {}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerman", setTriggers__17cCameraTriggerMani);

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

INCLUDE_ASM("camera/trigger/cameratriggerman", func_0016D210);

