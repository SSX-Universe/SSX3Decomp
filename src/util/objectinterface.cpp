#include "common.h"
#include "visualfx/avalanche.h"
#include "util/objectinterface.h"
#include "be/be.h"
#include "be/beintnewrace.h"
#include "ai/being.h"
#include "ai/ai.h"
#include "main/game.h"
#include "main/occlude.h"
#include "main/ssxapp.h"
#include "camera/camera.h"
#include "wscript/wscriptman.h"
#include "world/world.h"

INCLUDE_ASM("util/objectinterface", runCollideScript__16cObjectInterfacePC12tCollideInfoPC14tIntersectInfoP6cBeing);
#ifdef SKIP_ASM
void cObjectInterface::runCollideScript(const tCollideInfo* collide, const tIntersectInfo* intersect,
    cBeing* being)
{
    cWScriptMan::TheWScriptMan->doOnCollideScript(collide, intersect, being);
}
#endif

INCLUDE_ASM("util/objectinterface", runExpireScript__16cObjectInterfaceP15tInstanceRecord);
#ifdef SKIP_ASM
// Runs the instance's on-expire script; returns false if it has none.
bool cObjectInterface::runExpireScript(tInstanceRecord* instance)
{
    if (cWScriptMan::TheWScriptMan->hasOnExpireScript(instance)) {
        cWScriptMan::TheWScriptMan->doOnExpireScript(instance);
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("util/objectinterface", runOnLoseFocusScript__16cObjectInterfaceP15tInstanceRecord);
#ifdef SKIP_ASM
// Runs the instance's on-lose-focus script; returns false if it has none.
bool cObjectInterface::runOnLoseFocusScript(tInstanceRecord* instance)
{
    if (cWScriptMan::TheWScriptMan->hasOnLoseFocusScript(instance)) {
        cWScriptMan::TheWScriptMan->doOnLoseFocusScript(instance);
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("util/objectinterface", runInitScript__16cObjectInterfaceP15tInstanceRecord);
#ifdef SKIP_ASM
void cObjectInterface::runInitScript(tInstanceRecord* instance)
{
    cWScriptMan::TheWScriptMan->func_0030A610(instance);
}
#endif

INCLUDE_ASM("util/objectinterface", runScript__16cObjectInterfaceRC11tResourceIDP15tInstanceRecord);
#ifdef SKIP_ASM
void cObjectInterface::runScript(const tResourceID& scriptId, tInstanceRecord* instance)
{
    cWScriptMan::TheWScriptMan->func_00309D20(scriptId, instance);
}
#endif

INCLUDE_ASM("util/objectinterface", runFrameUpdateScript__16cObjectInterfaceP15tInstanceRecord);
#ifdef SKIP_ASM
void cObjectInterface::runFrameUpdateScript(tInstanceRecord* instance)
{
    cWScriptMan::TheWScriptMan->doOnFrameUpdateScript(instance);
}
#endif

INCLUDE_ASM("util/objectinterface", getNumBeings__16cObjectInterface);
#ifdef SKIP_ASM
int cObjectInterface::getNumBeings()
{
    return SSXApp->getGame()->getAI()->NumberOfRidersAllocated;
}
#endif

INCLUDE_ASM("util/objectinterface", getBeing__16cObjectInterfacei);
#ifdef SKIP_ASM
cBeing* cObjectInterface::getBeing(int index)
{
    return SSXApp->getGame()->getAI()->getRider(index);
}
#endif

INCLUDE_ASM("util/objectinterface", getAIIndex__16cObjectInterfaceP6cBeing);
#ifdef SKIP_ASM
int cObjectInterface::getAIIndex(cBeing* being)
{
    return being->getAIIndex();
}
#endif

INCLUDE_ASM("util/objectinterface", getPosition__16cObjectInterfacei);
#ifdef SKIP_ASM
const t4Vector& cObjectInterface::getPosition(int index)
{
    return SSXApp->getGame()->getAI()->getRider(index)->getPosition();
}
#endif

INCLUDE_ASM("util/objectinterface", getPeakNumber__16cObjectInterface);
#ifdef SKIP_ASM
// The current peak, counted from 1.
int cObjectInterface::getPeakNumber()
{
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    return race->getLocationPeak() + 1;
}
#endif

INCLUDE_ASM("util/objectinterface", getWorld__16cObjectInterface);
#ifdef SKIP_ASM
cWorld* cObjectInterface::getWorld()
{
    return cWorld::getTheWorld();
}
#endif

INCLUDE_ASM("util/objectinterface", getNash__16cObjectInterface);
#ifdef SKIP_ASM
cBXNash* cObjectInterface::getNash()
{
    return SSXApp->getGame()->getNash();
}
#endif

INCLUDE_ASM("util/objectinterface", addToFocusBox__16cObjectInterfaceP15tInstanceRecord);
#ifdef SKIP_ASM
void cObjectInterface::addToFocusBox(tInstanceRecord* instance)
{
    SSXApp->getGame()->getAI()->getFocusMan()->addfocusinstance(instance);
}
#endif

INCLUDE_ASM("util/objectinterface", getCameraPosition__16cObjectInterfacei);
#ifdef SKIP_ASM
const t4Vector& cObjectInterface::getCameraPosition(int view)
{
    return SSXApp->getGame()->getGameView(view)->getPosition();
}
#endif

INCLUDE_ASM("util/objectinterface", getNumCameras__16cObjectInterface);
#ifdef SKIP_ASM
int cObjectInterface::getNumCameras()
{
    return SSXApp->getGame()->getNumGameView();
}
#endif

INCLUDE_ASM("util/objectinterface", getCurrentCameraNum__16cObjectInterface);
#ifdef SKIP_ASM
int cObjectInterface::getCurrentCameraNum()
{
    return SSXApp->getGame()->getCurrentRenderViewNum();
}
#endif

INCLUDE_ASM("util/objectinterface", getUpdateTime__16cObjectInterface);
#ifdef SKIP_ASM
float cObjectInterface::getUpdateTime()
{
    return SSXApp->TimerPeriod;
}
#endif

INCLUDE_ASM("util/objectinterface", getUpdateHz__16cObjectInterface);
#ifdef SKIP_ASM
float cObjectInterface::getUpdateHz()
{
    return SSXApp->getTimerHz();
}
#endif

INCLUDE_ASM("util/objectinterface", getAITick__16cObjectInterface);
#ifdef SKIP_ASM
int cObjectInterface::getAITick()
{
    return SSXApp->getGame()->getAI()->getAITick();
}
#endif

INCLUDE_ASM("util/objectinterface", getFlagManager__16cObjectInterface);
#ifdef SKIP_ASM
cFlagManager* cObjectInterface::getFlagManager()
{
    return SSXApp->getGame()->getFlagManager();
}
#endif

INCLUDE_ASM("util/objectinterface", makeDead__16cObjectInterfaceP15tInstanceRecordPC13tMakeDeadData);
#ifdef SKIP_ASM
void cObjectInterface::makeDead(tInstanceRecord* instance, const tMakeDeadData* data)
{
    ::makeDead(instance, data);
}
#endif

INCLUDE_ASM("util/objectinterface", getInstanceMan__16cObjectInterface);
#ifdef SKIP_ASM
cInstanceMan* cObjectInterface::getInstanceMan()
{
    return SSXApp->getGame()->getInstanceMan();
}
#endif

INCLUDE_ASM("util/objectinterface", getAvaSplineTransform__16cObjectInterfaceP15tInstanceRecordR8t4Matrix);
#ifdef SKIP_ASM
void cObjectInterface::getAvaSplineTransform(tInstanceRecord* instance, t4Matrix& matrix)
{
    cAvalanche::getTransform(instance, matrix);
}
#endif

INCLUDE_ASM("util/objectinterface", func_002D1D10);

INCLUDE_ASM("util/objectinterface", isSphereOccluded__16cObjectInterfaceRC8t4Vector);
#ifdef SKIP_ASM
// Whether a vis curtain in the occlusion manager's current mask hides the sphere.
bool cObjectInterface::isSphereOccluded(const t4Vector& sphere)
{
    cOcclusionMan* occlusion = SSXApp->getGame()->getOcclusionMan();
    return occlusion->isSphereOccluded(sphere, occlusion->getVisMask());
}
#endif

