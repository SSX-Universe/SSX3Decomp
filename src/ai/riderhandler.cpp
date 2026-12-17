#include "common.h"
#include "ai/riderhandler.h"
#include "replay/frameptr.h"
#include "intersect/worldinttypes.h"
#include "world/worldcache.h"
#include "ai/airpredictor.h"
#include "ai/ridermetrix.h"
#include "ai/focusbox.h"
#include "world/world.h"
#include "replay/replaycache.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "render/rendertoggles.h"
#include "visualfx/splashfx.h"
#include "worldpainter/worldpainterman.h"

INCLUDE_ASM("ai/riderhandler", __13cRiderHandleri);
#ifdef SKIP_ASM
cRiderHandler::cRiderHandler()
{
    RiderHandler = this;
    MotionState = MS_Num;
    ControlState = CS_Num;
}
#endif

INCLUDE_ASM("ai/riderhandler", _setMotionState__13cRiderHandler12eMotionState);
#ifdef SKIP_ASM
// Leaving the old state is told the new one, entering the new state is told the old one.
void cRiderHandler::_setMotionState(eMotionState mstate)
{
    loseMotionState(mstate);
    eMotionState previous = MotionState;
    MotionState = mstate;
    gainMotionState(previous);
}
#endif

INCLUDE_ASM("ai/riderhandler", loseMotionState__13cRiderHandler12eMotionState);
#ifdef SKIP_ASM
void cRiderHandler::loseMotionState(eMotionState next)
{
    switch (MotionState) {
    case MS_Ground:
        cGroundMotion::loseFocus(next);
        break;
    case MS_Air:
        cAirMotion::loseFocus(next);
        break;
    case MS_Wipeout:
        cWipeoutMotion::loseFocus(next);
        break;
    case MS_Static:
        cStaticMotion::loseFocus(next);
        break;
    case MS_Railslide:
        cRailslideMotion::loseFocus(next);
        break;
    case MS_Handplant:
        cHandplantMotion::loseFocus(next);
        break;
    }
}
#endif

INCLUDE_ASM("ai/riderhandler", gainMotionState__13cRiderHandler12eMotionState);
#ifdef SKIP_ASM
void cRiderHandler::gainMotionState(eMotionState prev)
{
    switch (MotionState) {
    case MS_Ground:
        cGroundMotion::gainFocus(prev);
        break;
    case MS_Air:
        cAirMotion::gainFocus(prev);
        break;
    case MS_Wipeout:
        cWipeoutMotion::gainFocus(prev);
        break;
    case MS_Static:
        cStaticMotion::gainFocus(prev);
        break;
    case MS_Railslide:
        cRailslideMotion::gainFocus(prev);
        break;
    case MS_Handplant:
        cHandplantMotion::gainFocus(prev);
        break;
    }
}
#endif

INCLUDE_ASM("ai/riderhandler", stepMotion__13cRiderHandler);
#ifdef SKIP_ASM
void cRiderHandler::stepMotion()
{
    switch (MotionState) {
    case MS_Ground:
        cGroundMotion::step();
        break;
    case MS_Air:
        cAirMotion::step();
        break;
    case MS_Wipeout:
        cWipeoutMotion::step();
        break;
    case MS_Static:
        cStaticMotion::step();
        break;
    case MS_Railslide:
        cRailslideMotion::step();
        break;
    case MS_Handplant:
        cHandplantMotion::step();
        break;
    }
}
#endif

INCLUDE_ASM("ai/riderhandler", resolveMotion__13cRiderHandler);
#ifdef SKIP_ASM
void cRiderHandler::resolveMotion()
{
    switch (MotionState) {
    case MS_Ground:
        cGroundMotion::resolve();
        break;
    case MS_Air:
        cAirMotion::resolve();
        break;
    case MS_Wipeout:
        cWipeoutMotion::resolve();
        break;
    case MS_Static:
        cStaticMotion::resolve();
        break;
    case MS_Railslide:
        cRailslideMotion::resolve();
        break;
    case MS_Handplant:
        cHandplantMotion::resolve();
        break;
    }
}
#endif

INCLUDE_ASM("ai/riderhandler", _setControlState__13cRiderHandler13eControlState);
#ifdef SKIP_ASM
void cRiderHandler::_setControlState(eControlState cstate)
{
    loseControlState(cstate);
    eControlState previous = ControlState;
    ControlState = cstate;
    gainControlState(previous);
}
#endif

INCLUDE_ASM("ai/riderhandler", loseControlState__13cRiderHandler13eControlState);
#ifdef SKIP_ASM
void cRiderHandler::loseControlState(eControlState next)
{
    switch (ControlState) {
    case CS_Cruise:
        cCruiseControl::loseFocus(next);
        break;
    case CS_BoardPress:
        cBoardPressControl::loseFocus(next);
        break;
    case CS_Prewind:
        cPrewindControl::loseFocus(next);
        break;
    case CS_Bump:
        cBumpControl::loseFocus(next);
        break;
    case CS_NaturalAir:
        cNaturalAirControl::loseFocus(next);
        break;
    case CS_Spin:
        cSpinControl::loseFocus(next);
        break;
    case CS_Gate:
        cGateControl::loseFocus(next);
        break;
    case CS_Railslide:
        cRailslideControl::loseFocus(next);
        break;
    case CS_Wipeout:
        cWipeoutControl::loseFocus(next);
        break;
    case CS_Reset:
        cResetControl::loseFocus(next);
        break;
    case CS_FinishLine:
        cFinishLineControl::loseFocus(next);
        break;
    case CS_Handplant:
        cHandplantControl::loseFocus(next);
        break;
    case CS_UberGrind:
        cUberGrindControl::loseFocus(next);
        break;
    case CS_Void:
        cVoidControl::loseFocus(next);
        break;
    }
}
#endif

INCLUDE_ASM("ai/riderhandler", gainControlState__13cRiderHandler13eControlState);
#ifdef SKIP_ASM
void cRiderHandler::gainControlState(eControlState prev)
{
    switch (ControlState) {
    case CS_Cruise:
        cCruiseControl::gainFocus(prev);
        break;
    case CS_BoardPress:
        cBoardPressControl::gainFocus(prev);
        break;
    case CS_Prewind:
        cPrewindControl::gainFocus(prev);
        break;
    case CS_Bump:
        cBumpControl::gainFocus(prev);
        break;
    case CS_NaturalAir:
        cNaturalAirControl::gainFocus(prev);
        break;
    case CS_Spin:
        cSpinControl::gainFocus(prev);
        break;
    case CS_Gate:
        cGateControl::gainFocus(prev);
        break;
    case CS_Railslide:
        cRailslideControl::gainFocus(prev);
        break;
    case CS_Wipeout:
        cWipeoutControl::gainFocus(prev);
        break;
    case CS_Reset:
        cResetControl::gainFocus(prev);
        break;
    case CS_FinishLine:
        cFinishLineControl::gainFocus(prev);
        break;
    case CS_Handplant:
        cHandplantControl::gainFocus(prev);
        break;
    case CS_UberGrind:
        cUberGrindControl::gainFocus(prev);
        break;
    case CS_Void:
        cVoidControl::gainFocus(prev);
        break;
    }
}
#endif

INCLUDE_ASM("ai/riderhandler", updateControl__13cRiderHandlerRC11tControlCmd);
#ifdef SKIP_ASM
// tControlCmd only declares the cruise and void variants so far; the others are viewed through casts.
void cRiderHandler::updateControl(const tControlCmd& cmd)
{
    switch (ControlState) {
    case CS_Cruise:
        cCruiseControl::update(cmd.CruiseCmd);
        break;
    case CS_BoardPress:
        cBoardPressControl::update(reinterpret_cast<const tBoardPressCmd&>(cmd));
        break;
    case CS_Prewind:
        cPrewindControl::update(reinterpret_cast<const tPrewindCmd&>(cmd));
        break;
    case CS_Bump:
        cBumpControl::update(reinterpret_cast<const tBumpCmd&>(cmd));
        break;
    case CS_NaturalAir:
        cNaturalAirControl::update(reinterpret_cast<const tNaturalAirCmd&>(cmd));
        break;
    case CS_Spin:
        cSpinControl::update(reinterpret_cast<const tSpinCmd&>(cmd));
        break;
    case CS_Gate:
        cGateControl::update(reinterpret_cast<const tGateCmd&>(cmd));
        break;
    case CS_Railslide:
        cRailslideControl::update(reinterpret_cast<const tRailslideCmd&>(cmd));
        break;
    case CS_Wipeout:
        cWipeoutControl::update(reinterpret_cast<const tWipeoutCmd&>(cmd));
        break;
    case CS_Reset:
        cResetControl::update(reinterpret_cast<const tResetCmd&>(cmd));
        break;
    case CS_FinishLine:
        cFinishLineControl::update(reinterpret_cast<const tFinishLineCmd&>(cmd));
        break;
    case CS_Handplant:
        cHandplantControl::update(reinterpret_cast<const tHandplantCmd&>(cmd));
        break;
    case CS_UberGrind:
        cUberGrindControl::update(reinterpret_cast<const tUberGrindCmd&>(cmd));
        break;
    case CS_Void:
        cVoidControl::update(cmd.VoidCmd);
        break;
    }
}
#endif

INCLUDE_ASM("ai/riderhandler", _getMotionStateName__C13cRiderHandler);
#ifdef SKIP_ASM
// The bound lets MS_Num through, one past the end of the table, as _getControlStateName does.
const char* cRiderHandler::_getMotionStateName() const
{
    return MotionState >= MS_Ground && MotionState <= MS_Num ? MotionStateNames[MotionState] : " -- Invalid -- ";
}
#endif

INCLUDE_ASM("ai/riderhandler", _getControlStateName__C13cRiderHandler);
#ifdef SKIP_ASM
// The bound lets CS_Num through, one past the end of the table, as retail does.
const char* cRiderHandler::_getControlStateName() const
{
    return ControlState >= CS_Cruise && ControlState <= CS_Num ? ControlStateNames[ControlState] : " -- Invalid -- ";
}
#endif

INCLUDE_ASM("ai/riderhandler", resetRiderFX__13cRiderHandler);
#ifdef SKIP_ASM
void cRiderHandler::resetRiderFX()
{
    cBoardWakeFX::reset();
    cBoardSparkFX::reset();
    cBoardTrailFX::reset();
    cSpeedBoostFX::reset();
    cTrickBoostFX::reset();
    cAirStreamerFX::reset();
    cAngerFX::reset();
    cPlayerIndicatorFX::reset();
    cDynamicSprayFX::reset();
    cPunchFX::reset();
    cCheatFX::reset();
    cWorldPainterMan::reset();
    int viewIndex = getViewIndex();
    if (viewIndex >= 0) {
        cSplashManager* splashes = SSXApp->getGame()->getSplashManager(viewIndex);
        if (splashes) {
            splashes->reset();
        }
    }
}
#endif

INCLUDE_ASM("ai/riderhandler", updateRiderFX__13cRiderHandlerb);
#ifdef SKIP_ASM
void cRiderHandler::updateRiderFX(bool a_bIsLocalHuman)
{
    if (cRenderToggles::m_DisableAIVisualFX && isComputer()) {
        return;
    }
    cPlayerLights::Clear();
    cBoardWakeFX::update();
    cBoardSparkFX::update();
    cBoardTrailFX::update();
    cSpeedBoostFX::update();
    cTrickBoostFX::update();
    cAirStreamerFX::update();
    cAngerFX::update();
    cPlayerIndicatorFX::update();
    cDynamicSprayFX::update();
    cPunchFX::update();
    cCheatFX::update();
}
#endif

INCLUDE_ASM("ai/riderhandler", renderRiderFX__13cRiderHandler);
#ifdef SKIP_ASM
void cRiderHandler::renderRiderFX()
{
    if (cRenderToggles::m_DisableAIVisualFX && isComputer()) {
        return;
    }
    cBoardWakeFX::render();
    cBoardSparkFX::render();
    cBoardTrailFX::render();
    cSpeedBoostFX::render();
    cTrickBoostFX::render();
    cAirStreamerFX::render();
    cAngerFX::render();
    cPlayerIndicatorFX::render();
    cDynamicSprayFX::render();
    cPunchFX::render();
    cCheatFX::render();
}
#endif

INCLUDE_ASM("ai/riderhandler", addLandingSpray__13cRiderHandlerRC8t4VectorT1if);
#ifdef SKIP_ASM
void cRiderHandler::addLandingSpray(const t4Vector& pos, const t4Vector& normal, int surface, float speed)
{
    cDynamicSprayFX::addLanding(pos, normal, surface, speed, 0);
}
#endif

INCLUDE_ASM("ai/riderhandler", writeToReplayFrame__13cRiderHandlerP15cReplayFramePtr);
#ifdef SKIP_ASM
void cRiderHandler::writeToReplayFrame(cReplayFramePtr* data)
{
    data->write(reinterpret_cast<const char*>(static_cast<cRiderState*>(this)), sizeof(cRiderState));
    RiderAnim->writeToReplayFrame(data);
    AnimModel->writeToReplayFrame(data);
    AirPredictor->writeToReplayFrame(data);
    RiderMetrix->writeToReplayFrame(data);
    tResourceID lineRID = tResourceID::Invalid();
    if (LineHint->mPatch) {
        lineRID = LineHint->mPatch->m_RID;
    }
    data->write(reinterpret_cast<const char*>(&lineRID), sizeof(lineRID));
    data->write(reinterpret_cast<const char*>(LineHint), sizeof(tIntHint));
    tResourceID wallRID = tResourceID::Invalid();
    if (WallHint->mPatch) {
        wallRID = WallHint->mPatch->m_RID;
    }
    data->write(reinterpret_cast<const char*>(&wallRID), sizeof(wallRID));
    data->write(reinterpret_cast<const char*>(WallHint), sizeof(tIntHint));
    data->write(reinterpret_cast<const char*>(&MotionState), sizeof(MotionState));
    data->write(reinterpret_cast<const char*>(&ControlState), sizeof(ControlState));
    cGroundMotion::writeToReplayFrame(data);
    cAirMotion::writeToReplayFrame(data);
    cWipeoutMotion::writeToReplayFrame(data);
    cRailslideMotion::writeToReplayFrame(data);
    cHandplantMotion::writeToReplayFrame(data);
    cBoardPressControl::writeToReplayFrame(data);
    cNaturalAirControl::writeToReplayFrame(data);
    cSpinControl::writeToReplayFrame(data);
    cGateControl::writeToReplayFrame(data);
    cRailslideControl::writeToReplayFrame(data);
    cWipeoutControl::writeToReplayFrame(data);
    cResetControl::writeToReplayFrame(data);
    cFinishLineControl::writeToReplayFrame(data);
    cHandplantControl::writeToReplayFrame(data);
    cUberGrindControl::writeToReplayFrame(data);
    cCheatFX::writeToReplayFrame(data);
    data->write(reinterpret_cast<const char*>(AIPathIntersect), 0x20);
    data->write(reinterpret_cast<const char*>(TrackPathIntersect), 0x20);
    int paths[2];
    paths[0] = gPaths.getTrackPathIndex(TrackPath);
    paths[1] = gPaths.getAIPathIndex(AIPath);
    data->write(reinterpret_cast<const char*>(paths), sizeof(paths));
}
#endif

INCLUDE_ASM("ai/riderhandler", readFromReplayFrame__13cRiderHandlerP15cReplayFramePtr);
#ifdef SKIP_ASM
void cRiderHandler::readFromReplayFrame(cReplayFramePtr* data)
{
    data->read(reinterpret_cast<char*>(static_cast<cRiderState*>(this)), sizeof(cRiderState));
    RiderAnim->readFromReplayFrame(data);
    AnimModel->readFromReplayFrame(data);
    AirPredictor->readFromReplayFrame(data);
    RiderMetrix->readFromReplayFrame(data);
    tResourceID lineRID = tResourceID::Invalid();
    data->read(reinterpret_cast<char*>(&lineRID), sizeof(lineRID));
    data->read(reinterpret_cast<char*>(LineHint), sizeof(tIntHint));
    if (lineRID != tResourceID::Invalid()) {
        LineHint->mPatch = cWorld::getTheWorld()->getPatchResource(lineRID);
    }
    tResourceID wallRID = tResourceID::Invalid();
    data->read(reinterpret_cast<char*>(&wallRID), sizeof(wallRID));
    data->read(reinterpret_cast<char*>(WallHint), sizeof(tIntHint));
    if (wallRID != tResourceID::Invalid()) {
        WallHint->mPatch = cWorld::getTheWorld()->getPatchResource(wallRID);
    }
    data->read(reinterpret_cast<char*>(&MotionState), sizeof(MotionState));
    data->read(reinterpret_cast<char*>(&ControlState), sizeof(ControlState));
    cGroundMotion::readFromReplayFrame(data);
    cAirMotion::readFromReplayFrame(data);
    cWipeoutMotion::readFromReplayFrame(data);
    cRailslideMotion::readFromReplayFrame(data);
    cHandplantMotion::readFromReplayFrame(data);
    cBoardPressControl::readFromReplayFrame(data);
    cNaturalAirControl::readFromReplayFrame(data);
    cSpinControl::readFromReplayFrame(data);
    cGateControl::readFromReplayFrame(data);
    cRailslideControl::readFromReplayFrame(data);
    cWipeoutControl::readFromReplayFrame(data);
    cResetControl::readFromReplayFrame(data);
    cFinishLineControl::readFromReplayFrame(data);
    cHandplantControl::readFromReplayFrame(data);
    cUberGrindControl::readFromReplayFrame(data);
    cBoardWakeFX::reset();
    cBoardSparkFX::reset();
    cBoardTrailFX::reset();
    cSpeedBoostFX::reset();
    cTrickBoostFX::reset();
    cAirStreamerFX::reset();
    cAngerFX::reset();
    cPlayerIndicatorFX::reset();
    cPunchFX::reset();
    cCheatFX::readFromReplayFrame(data);
    data->read(reinterpret_cast<char*>(AIPathIntersect), 0x20);
    data->read(reinterpret_cast<char*>(TrackPathIntersect), 0x20);
    int paths[2];
    data->read(reinterpret_cast<char*>(paths), sizeof(paths));
    TrackPath = gPaths.getTrackPath(paths[0]);
    AIPath = gPaths.getAIPath(paths[1]);
    if (FocusBox) {
        FocusBox->Position = Orientation.P;
    }
    RiderAnim->setupAnimation(false);
    AnimModel->buildSkelMatrices();
    updateCollideInfo();
}
#endif

INCLUDE_RODATA("ai/riderhandler", InvalidStateName);
#ifdef SKIP_ASM
// What _getControlStateName and _getMotionStateName return for a state with no name.
extern const char InvalidStateName[] = " -- Invalid -- ";
#endif

