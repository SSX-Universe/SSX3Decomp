#include "common.h"
#include "bx/memman.h"
#include "camera/camera.h"
#include "camera/trigger/cameratriggerman.h"
#include "camera/trigger/cameratriggervolumes.h"
#include "intersect/bxnash.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "ai/rider.h"
#include "camera/trigger/cameratriggerlist.h"
#include "camera/cameraalgorithms.h"
#include "camera/cameracontroller.h"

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
// Empty in this build.
void cCameraTriggerMan::loadTriggersIfNotStreaming(const char* name)
{
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerman", reset__17cCameraTriggerMan);
#ifdef SKIP_ASM
// Takes every trigger out of the spatial tree, then resets the trigger list and the stacks.
void cCameraTriggerMan::reset()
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

INCLUDE_ASM("camera/trigger/cameratriggerman", streamOut__17cCameraTriggerMan);
#ifdef SKIP_ASM
void cCameraTriggerMan::streamOut()
{
    reset();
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

INCLUDE_ASM("camera/trigger/cameratriggerman", getTriggerList__17cCameraTriggerMan);
#ifdef SKIP_ASM
cCameraTriggerList& cCameraTriggerMan::getTriggerList()
{
    return TriggerList;
}
#endif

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

INCLUDE_ASM("camera/trigger/cameratriggerman", recordEnter__19cCameraTriggerStackUi);
#ifdef SKIP_ASM
void cCameraTriggerStack::recordEnter(unsigned int id)
{
    TriggerIDStack[NumTriggers] = id;
    LastEnterPlayed = id;
    NumTriggers++;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerman", recordExitGetNext__19cCameraTriggerStackUiPbPUi);
#ifdef SKIP_ASM
bool cCameraTriggerStack::recordExitGetNext(unsigned int id, bool* haveNext, unsigned int* next)
{
    for (unsigned int i = 0; i < NumTriggers; i++) {
        if (TriggerIDStack[i] == id) {
            for (unsigned int j = i + 1; j < NumTriggers; j++) {
                TriggerIDStack[j - 1] = TriggerIDStack[j];
            }
            NumTriggers--;
            break;
        }
    }
    if (NumTriggers != 0) {
        unsigned int top = TriggerIDStack[NumTriggers - 1];
        if (top == LastEnterPlayed) {
            *haveNext = false;
        } else {
            *haveNext = true;
            *next = top;
        }
        return false;
    }
    *haveNext = false;
    return true;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerman", checkCollisions__17cCameraTriggerManR6cRider);
#ifdef SKIP_ASM
// 99.49%: we reload the view index. Retail rebuilds &ActiveTriggerList[view] after the clearFlags call from the view*4 it kept
// in s0 (see docs/problematic_functions.md).
// Finds the triggers a local human rider is inside. Each one it has left plays its exit action, or, while
// triggers are still around it, the entry action of the one now on top; each new one plays its entry action.
void cCameraTriggerMan::checkCollisions(cRider& rider)
{
    bool localHuman = rider.Human && rider.Local;
    if (!localHuman) {
        return;
    }
    int view = rider.ViewIndex;
    ActiveTriggerList[view].clearFlags();
    cBXNash* nash = SSXApp->Game->getNash();
    CameraCollisionCallback callback;
    callback.list = &ActiveTriggerList[rider.ViewIndex];
    callback.rider = &rider;
    nash->intersect(callback, tBoundBox(rider.getPosition(), rider.getPosition()));

    cActiveTriggerNode* node = ActiveTriggerList[view].begin();
    while (node) {
        if (!node->IsActiveFlag) {
            tCameraTrigger* trigger = node->getTrigger();
            bool haveNext;
            unsigned int next;
            if (CameraTriggerStack[view].recordExitGetNext(trigger->TriggerID, &haveNext, &next)) {
                doTriggerAction(trigger->ExitAction, rider);
            } else if (haveNext) {
                tCameraTrigger* top = ActiveTriggerList[view].find(next);
                if (top) {
                    doTriggerAction(top->EnterAction, rider);
                }
            }
            node = ActiveTriggerList[view].remove(node);
        } else {
            node = node->getNext();
        }
    }
    for (node = ActiveTriggerList[view].begin(); node; node = node->getNext()) {
        if (node->IsNewFlag) {
            CameraTriggerStack[view].recordEnter(node->getTrigger()->TriggerID);
            doTriggerAction(node->getTrigger()->EnterAction, rider);
        }
    }
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerman", doTriggerAction__17cCameraTriggerManP9cCTActionR6cRider);
#ifdef SKIP_ASM
// Switches the rider's view to the camera the action asks for. A blend time of 0 cuts at once; otherwise the
// blend runs at 1/time per second (per frame at 60 frames per second).
void cCameraTriggerMan::doTriggerAction(cCTAction* action, cRider& rider)
{
    cChaseCameraController* controller = SSXApp->Game->ViewMan->getView(rider.ViewIndex)->ChaseController;
    switch (action->Type) {
    case eCTActionSpline: {
        cCTActionSpline* spline = static_cast<cCTActionSpline*>(action);
        float blend = spline->BlendTime == 0.0f ? 1.0f : 1.0f / spline->BlendTime * (1.0f / 60.0f);
        controller->switchCamera_Volume(CAMERA_ALGORITHM_TRIGGER_SPLINE, action, blend);
        break;
    }
    case eCTActionBoundedCam: {
        cCTActionBoundedCam* bounded = static_cast<cCTActionBoundedCam*>(action);
        float blend = bounded->BlendTime == 0.0f ? 1.0f : 1.0f / bounded->BlendTime * (1.0f / 60.0f);
        controller->switchCamera_Volume(CAMERA_ALGORITHM_TRIGGER_BOUNDED, action, blend);
        break;
    }
    case eCTActionSwitchCam: {
        cCTActionSwitchCam* switchCam = static_cast<cCTActionSwitchCam*>(action);
        float blend = 0.0f; // compared with directly: retail tests BlendTime against blend's register
        if (switchCam->BlendTime == blend) {
            blend = 1.0f;
        } else {
            blend = 1.0f / switchCam->BlendTime * (1.0f / 60.0f);
        }
        eCamAlgoType type;
        switch (switchCam->SwitchType) {
        case eCTSwitchHalfPipe:
            type = CAMERA_ALGORITHM_CHASE_HALFPIPE;
            break;
        case eCTSwitchFirstPerson:
            type = CAMERA_ALGORITHM_CHASE_FIRST_PERSON;
            break;
        case eCTSwitchNear:
            type = CAMERA_ALGORITHM_CHASE_NEAR;
            break;
        case eCTSwitchFar:
            type = CAMERA_ALGORITHM_CHASE_FAR;
            break;
        case eCTSwitchIdle:
            type = CAMERA_ALGORITHM_CHASE_IDLE;
            break;
        case eCTSwitchTight:
            type = CAMERA_ALGORITHM_CHASE_TIGHT;
            break;
        case eCTSwitchSlopeStyle:
            type = CAMERA_ALGORITHM_CHASE_SLOPE_STYLE;
            break;
        case eCTSwitchTricky:
            type = CAMERA_ALGORITHM_CHASE_TRICKY;
            break;
        case eCTSwitchMidRight:
            type = CAMERA_ALGORITHM_CHASE_MID_RIGHT;
            break;
        case eCTSwitchMidLeft:
            type = CAMERA_ALGORITHM_CHASE_MID_LEFT;
            break;
        case eCTSwitchManual:
            type = CAMERA_ALGORITHM_CHASE_MANUAL;
            break;
        case eCTSwitchMidFOV:
            type = CAMERA_ALGORITHM_CHASE_MID_FOV;
            break;
        case eCTSwitchLazy:
            type = CAMERA_ALGORITHM_CHASE_LAZY;
            break;
        case eCTSwitchStubborn:
            type = CAMERA_ALGORITHM_CHASE_STUBBORN;
            break;
        case eCTSwitchVeryFar:
            type = CAMERA_ALGORITHM_CHASE_VERY_FAR;
            break;
        case eCTSwitchBootLeft:
            type = CAMERA_ALGORITHM_CHASE_BOOT_LEFT;
            break;
        case eCTSwitchBootRight:
            type = CAMERA_ALGORITHM_CHASE_BOOT_RIGHT;
            break;
        case eCTSwitchDirection_N:
            type = CAMERA_ALGORITHM_CHASE_DIRECTION_N;
            break;
        case eCTSwitchDirection_NW:
            type = CAMERA_ALGORITHM_CHASE_DIRECTION_NW;
            break;
        case eCTSwitchDirection_W:
            type = CAMERA_ALGORITHM_CHASE_DIRECTION_W;
            break;
        case eCTSwitchDirection_SW:
            type = CAMERA_ALGORITHM_CHASE_DIRECTION_SW;
            break;
        case eCTSwitchDirection_S:
            type = CAMERA_ALGORITHM_CHASE_DIRECTION_S;
            break;
        case eCTSwitchDirection_SE:
            type = CAMERA_ALGORITHM_CHASE_DIRECTION_SE;
            break;
        case eCTSwitchDirection_E:
            type = CAMERA_ALGORITHM_CHASE_DIRECTION_E;
            break;
        case eCTSwitchDirection_NE:
            type = CAMERA_ALGORITHM_CHASE_DIRECTION_NE;
            break;
        case eCTSwitchPaulStubborn:
            type = CAMERA_ALGORITHM_CHASE_PAUL_STUBBORN;
            break;
        case eCTSwitchLarryStubborn:
            type = CAMERA_ALGORITHM_CHASE_LARRY_STUBBORN;
            break;
        case eCTSwitchDynamicLarryStubborn:
            type = CAMERA_ALGORITHM_CHASE_DYNAMIC_LARRY_STUBBORN;
            break;
        case eCTSwitchDynamicPaulStubborn:
            type = CAMERA_ALGORITHM_CHASE_DYNAMIC_PAUL_STUBBORN;
            break;
        case eCTSwitchDynamicStubborn:
            type = CAMERA_ALGORITHM_CHASE_DYNAMIC_STUBBORN;
            break;
        case eCTSwitchHighStubborn:
            type = CAMERA_ALGORITHM_CHASE_HIGH_STUBBORN;
            break;
        case eCTSwitchLookBack:
            type = CAMERA_ALGORITHM_CHASE_LOOKBACK;
            break;
        case eCTSwitchMatrix:
            type = CAMERA_ALGORITHM_CHASE_MATRIX;
            break;
        case eCTSwitchRelativeFront:
        case eCTSwitchRelativeFrontLeft:
        case eCTSwitchRelativeLeft:
        case eCTSwitchRelativeRearLeft:
        case eCTSwitchRelativeRear:
        case eCTSwitchRelativeRearRight:
        case eCTSwitchRelativeRight:
        case eCTSwitchRelativeFrontRight:
            // the relative cameras are in the same order in both enums
            type = static_cast<eCamAlgoType>(switchCam->SwitchType - eCTSwitchRelativeFront + CAMERA_ALGORITHM_CHASE_RELATIVE_FRONT);
            break;
        case eCTSwitchARA1:
            type = CAMERA_ALGORITHM_CHASE_ARA1;
            break;
        case eCTSwitchASS1:
            type = CAMERA_ALGORITHM_CHASE_ASS1;
            break;
        case eCTSwitchABA1:
            type = CAMERA_ALGORITHM_CHASE_ABA1;
            break;
        case eCTSwitchABC1:
            type = CAMERA_ALGORITHM_CHASE_ABC1;
            break;
        case eCTSwitchBRA2:
            type = CAMERA_ALGORITHM_CHASE_BRA2;
            break;
        case eCTSwitchBHP1:
            type = CAMERA_ALGORITHM_CHASE_BHP1;
            break;
        case eCTSwitchCRA3:
            type = CAMERA_ALGORITHM_CHASE_CRA3;
            break;
        case eCTSwitchCHP2:
            type = CAMERA_ALGORITHM_CHASE_CHP2;
            break;
        case eCTSwitchCBA2:
            type = CAMERA_ALGORITHM_CHASE_CBA2;
            break;
        case eCTSwitchDRA4:
            type = CAMERA_ALGORITHM_CHASE_DRA4;
            break;
        case eCTSwitchDBC2:
            type = CAMERA_ALGORITHM_CHASE_DBC2;
            break;
        case eCTSwitchDSS2:
            type = CAMERA_ALGORITHM_CHASE_DSS2;
            break;
        case eCTSwitchERA5:
            type = CAMERA_ALGORITHM_CHASE_ERA5;
            break;
        case eCTSwitchESS3:
            type = CAMERA_ALGORITHM_CHASE_ESS3;
            break;
        case eCTSwitchEBA3:
            type = CAMERA_ALGORITHM_CHASE_EBA3;
            break;
        case eCTSwitchEHP3:
            type = CAMERA_ALGORITHM_CHASE_EHP3;
            break;
        case eCTSwitchEBC3:
            type = CAMERA_ALGORITHM_CHASE_EBC3;
            break;
        case eCTSwitchDEFAULT_1:
            type = CAMERA_ALGORITHM_CHASE_DEFAULT_1;
            break;
        case eCTSwitchDEFAULT_2:
            type = CAMERA_ALGORITHM_CHASE_DEFAULT_2;
            break;
        case eCTSwitchDEFAULT_3:
            type = CAMERA_ALGORITHM_CHASE_DEFAULT_3;
            break;
        case eCTSwitchDEFAULT_4:
            type = CAMERA_ALGORITHM_CHASE_DEFAULT_4;
            break;
        case eCTSwitchDEFAULT_5:
            type = CAMERA_ALGORITHM_CHASE_DEFAULT_5;
            break;
        case eCTSwitchSAFE_LOW:
            type = CAMERA_ALGORITHM_CHASE_SAFE_LOW;
            break;
        case eCTSwitchSAFE_HIGH:
            type = CAMERA_ALGORITHM_CHASE_SAFE_HIGH;
            break;
        case eCTSwitchSPOKE:
            type = CAMERA_ALGORITHM_CHASE_SPOKE;
            break;
        case eCTSwitchSUPERPIPE:
            type = CAMERA_ALGORITHM_CHASE_SUPERPIPE;
            break;
        case eCTSwitchPOST_RACE_1:
            type = CAMERA_ALGORITHM_CHASE_POST_RACE_1;
            break;
        case eCTSwitchPOST_RACE_2:
            type = CAMERA_ALGORITHM_CHASE_POST_RACE_2;
            break;
        case eCTSwitchPOST_RACE_3:
            type = CAMERA_ALGORITHM_CHASE_POST_RACE_3;
            break;
        case eCTSwitchPOST_RACE_4:
            type = CAMERA_ALGORITHM_CHASE_POST_RACE_4;
            break;
        case eCTSwitchPOST_RACE_5:
            type = CAMERA_ALGORITHM_CHASE_POST_RACE_5;
            break;
        case eCTSwitchPOST_RACE_6:
            type = CAMERA_ALGORITHM_CHASE_POST_RACE_6;
            break;
        case eCTSwitchPreferred:
            type = CAMERA_ALGORITHM_CHASE_PREFERRED;
            break;
        case eCTSwitchMid:
        case eCTSwitchCustom:
        default:
            type = CAMERA_ALGORITHM_CHASE_MID;
            break;
        }
        controller->switchCamera_Volume(type, 0, blend);
        break;
    }
    }
}
#endif

