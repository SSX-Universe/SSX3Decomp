#include "common.h"
#include "visualfx/avalanche.h"
#include "util/objectinterface.h"
#include "argb.h"
#include "render/graphicsman.h"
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
    cWScriptMan::TheWScriptMan->doOnInitScript(instance);
}
#endif

INCLUDE_ASM("util/objectinterface", runScript__16cObjectInterfaceRC11tResourceIDP15tInstanceRecord);
#ifdef SKIP_ASM
void cObjectInterface::runScript(const tResourceID& scriptId, tInstanceRecord* instance)
{
    cWScriptMan::TheWScriptMan->runScriptAs(scriptId, instance);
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

INCLUDE_ASM("util/objectinterface", renderSimpleLightHalo__16cObjectInterfaceRC8t4VectorT1iff);
#ifdef SKIP_ASM
// A spinning halo of type 1 or 4 gets a second sprite turning the other way. The degrees-to-radians factor is
// one bit above 0.0174532925f in retail, so its exact value is spelled out.
void cObjectInterface::renderSimpleLightHalo(const t4Vector& position, const t4Vector& colour, int type, float size,
                                             float rotation)
{
    if (!cGraphicsMan::TheGraphicsMan->GetOutCode(position)) {
        tARGB argb(colour.Vector.W, colour.Vector.X, colour.Vector.Y, colour.Vector.Z);
        cGraphicsMan* graphics = GrMan;
        graphics->PushDrawState();
        graphics->SetDrawState(sDrawState::s_defaultDrawState);
        graphics->CurrentDrawState()->depthMaskMode(GM_ZMASK_ON);
        graphics->CurrentDrawState()->alphaSortMode(GM_SORT_OPAQUE);
        graphics->CurrentDrawState()->alphaSortRef(0);
        graphics->CurrentDrawState()->blendMode(GM_SRCxSRC_ALPHA__DSTxONE);
        graphics->CurrentDrawState()->setDrawLayer(8);
        graphics->CurrentDrawState()->depthTestMode(GM_DEPTH_GREATER_EQUAL);
        graphics->CurrentDrawState()->alphaTestMode(GM_ATEST_NONE);
        graphics->CurrentDrawState()->alphaTestRef(0x14);
        graphics->SetTexture(graphics->getEffectTexMap(type + 37), 0);
        if (rotation != 0.0f) {
            graphics->DrawRotatedSprite(position, t2Vector(size, size), t2Vector(0.0f, 0.0f), t2Vector(1.0f, 1.0f),
                                        argb, rotation * 0.0174532942f, 1);
            if (type == 1 || type == 4) {
                graphics->DrawRotatedSprite(position, t2Vector(size, size), t2Vector(0.0f, 0.0f),
                                            t2Vector(1.0f, 1.0f), argb, -rotation * 0.0174532942f, 1);
            }
        } else {
            graphics->DrawSprite(position, t2Vector(size, size), t2Vector(0.0f, 0.0f), t2Vector(1.0f, 1.0f), argb);
        }
        graphics->PopDrawState();
    }
}
#endif

INCLUDE_ASM("util/objectinterface", isSphereOccluded__16cObjectInterfaceRC8t4Vector);
#ifdef SKIP_ASM
// Whether a vis curtain in the occlusion manager's current mask hides the sphere.
bool cObjectInterface::isSphereOccluded(const t4Vector& sphere)
{
    cOcclusionMan* occlusion = SSXApp->getGame()->getOcclusionMan();
    return occlusion->isSphereOccluded(sphere, occlusion->getVisMask());
}
#endif

