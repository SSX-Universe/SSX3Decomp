#include "common.h"
#include "render/playerlights.h"
#include "ai/airpredictor.h"
#include "render/graphicsman.h"
#include "eamath.h"
#include "be/beintstat.h"
#include "be/beintplayer.h"
#include "be/be.h"
#include "be/berules.h"
#include "realmem.h"
#include "animation/animmodel.h"
#include "ai/rideranim.h"
#include "animation/animsequencer.h"
#include "bx/memman.h"
#include "ai/ridermetrix.h"
#include "visualfx/worldlightman.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "ai/rider.h"
#include "be/beintcharacter.h"
#include "scripter/ssxscriptengine.h"
#include "path/pathsys.h"
#include "replay/replaycache.h"
#include "replay/replay.h"
#include "replay/playbackman.h"
#include "intersect/bxnash.h"
#include "ai/ai.h"
#include "ai/dangerman.h"
#include "main/gamemodeman.h"
#include "ai/focusbox.h"
#include "ai/riderhandler.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"
#include "thread.h"
#include "visualfx/transitionman.h"
#include "visualfx/renderstateman.h"
#include "main/sectionman.h"
#include "visualfx/attachedemitterfx.h"
#include "network/gamecomm.h"
#include "camera/camera.h"
#include "camera/cameracontroller.h"

INCLUDE_ASM("ai/rider", evDangerLevelChange__12cRiderMetrixi);
#ifdef SKIP_ASM
// A danger level change is worth nothing (compare evAutoResetSurface).
float cRiderMetrix::evDangerLevelChange(int level)
{
    return 0.0f;
}
#endif

INCLUDE_ASM("ai/rider", func_0011A0D0__12cRiderMetrix);
#ifdef SKIP_ASM
// PS2 only: no PSP counterpart sits between evDangerLevelChange and evMissionStart. Worth nothing.
float cRiderMetrix::func_0011A0D0()
{
    return 0.0f;
}
#endif

INCLUDE_ASM("ai/rider", evMissionStart__12cRiderMetrix);
#ifdef SKIP_ASM
float cRiderMetrix::evMissionStart()
{
    addHUDfx(kHFX_MissionStart, 0, 1.0f, 0);
    return 0.0f;
}
#endif

INCLUDE_ASM("ai/rider", evMissionSuccess__12cRiderMetrixii);
#ifdef SKIP_ASM
float cRiderMetrix::evMissionSuccess(int points, int cash)
{
    addHUDfx(kHFX_MissionSuccess, points, 1.5f, 0);
    evAddCash(kCashSource_Mission, points);
    return 0.0f;
}
#endif

INCLUDE_ASM("ai/rider", earnName__12cRiderMetrixbT1ii);
#ifdef SKIP_ASM
// Names the trick so far; a monster trick also earns its points.
void cRiderMetrix::earnName(bool isFakie, bool isPipe, int railslideMode, int pressMode)
{
    tTrickNameDef trick;
    if (buildTrickName(trick, isFakie, isPipe, railslideMode, pressMode))
    {
        int points = checkForMonsterTrick(trick);
        if (points > 0)
        {
            CurTrickPower += points * (1.0f / 10000.0f);
            addHUDfx(kHFX_EarnMonsterTrick, points, 1.5f, 0);
            cAudioInterface::bxAudio()->func_0029B7E0(Rider);
        }
        addTrick(&trick, addToHistory(&trick) > 0);
    }
}
#endif

INCLUDE_ASM("ai/rider", earnNameAndPoints__12cRiderMetrixbT1iiT1);
#ifdef SKIP_ASM
// gRound180 in the PSP build; inlined on PS2. Rounds an angle in degrees to a half turn.
static inline int gRound180(int degrees)
{
    int rest = degrees % 180;
    if (rest < -90)
    {
        return degrees - rest - 180;
    }
    if (rest > 90)
    {
        return degrees - rest + 180;
    }
    return degrees - rest;
}

// Banks the trick in progress into the totals and shows its points; returns the boost it earns.
// Repeating a recent trick divides both.
float cRiderMetrix::earnNameAndPoints(bool isFakie, bool isPipe, int railslideMode, int pressMode, bool isTakeoff)
{
    removeHUDfx(kHFX_PotentialPoints);
    removeHUDfx(kHFX_PotentialBonusPoints);
    removeHUDfx(kHFX_TrickMultiplier);
    removeHUDfx(kHFX_EarnAirTimePoints);
    removeHUDfx(kHFX_EarnLongRailPoints);
    removeHUDfx(kHFX_EarnLongPressPoints);
    removeHUDfx(kHFX_EarnLongHandplantPoints);
    removeHUDfx(kHFX_EarnLongGrabPoints);
    if (SSXApp->getGame()->getAI()->isRaceFinished())
    {
        return 0.0f;
    }
    tTrickNameDef trick;
    bool named = buildTrickName(trick, isFakie, isPipe, railslideMode, pressMode);
    float boost = 0.0f;
    if (getCurTrickPoints() > 0)
    {
        int repeats = 0;
        if (named)
        {
            int monsterPoints = checkForMonsterTrick(trick);
            if (monsterPoints > 0)
            {
                CurTrickPower += monsterPoints * (1.0f / 10000.0f);
                addHUDfx(kHFX_EarnMonsterTrick, monsterPoints, 1.5f, 0);
                cAudioInterface::bxAudio()->func_0029B7E0(Rider);
            }
            repeats = addToHistory(&trick);
            addTrick(&trick, repeats > 0);
        }
        int divisor = repeats + 1;
        int trickPoints = getCurTrickPoints();
        int points = getCurTrickPointsWithMult();
        int level = calcTrickLevel(trickPoints);
        int stylePoints = getCurTrickStyleSubPoints();
        addToComboChain(trickPoints / divisor);
        boost = getCurTrickPower() / divisor;
        points /= divisor;
        points -= points % 10;
        Totals.TotalPoints += points + stylePoints;
        Totals.TotalStylePoints += stylePoints;
        Totals.NumTricksLanded++;
        Totals.TricksAtLevel[level]++;
        if (trickPoints > Totals.BestTrickPoints)
        {
            Totals.BestTrickPoints = trickPoints;
            Totals.BestTrick = trick;
        }
        int spin = gRound180(static_cast<int>(CurTrickSpinAng * (180.0f / EA::Math::kPi)));
        int flip = gRound180(static_cast<int>(CurTrickFlipAng * (180.0f / EA::Math::kPi)));
        Totals.SpinDegs += abs(spin);
        Totals.FlipDegs += abs(flip);
        Totals.GrabTime += CurTrickTotalGrabHoldSec;
        Totals.NumGrabs += CurTrickNumGrabs;
        Totals.NumHandplants += CurTrickNumHandplants;
        if (CurTrickNumUbers > 0)
        {
            cAudioInterface::bxAudio()->func_0029B430(Rider, CurTrickNumUbers, Totals.NumUberTricks);
        }
        Totals.NumUberTricks += CurTrickNumUbers;
        Totals.NumSuperUberTricks += CurTrickNumSuperUbers;
        Totals.NumUberGrindTricks += CurTrickNumUberGrinds;
        Totals.BiggestAirTime = CurTrickAirSec >? Totals.BiggestAirTime;
        Totals.BiggestGrabTime = CurTrickMaxGrabHoldSec >? Totals.BiggestGrabTime;
        Totals.BiggestRailDist = CurTrickRailslideDist >? Totals.BiggestRailDist;
        Totals.BiggestHandplantTime = CurTrickHandplantHoldSec >? Totals.BiggestHandplantTime;
        Totals.TotalPoints += CurTrickBonusPoints;
        int total = points + CurTrickBonusPoints + stylePoints;
        if (!gDoCashAward())
        {
            if (repeats > 0)
            {
                addHUDfx(kHFX_EarnRepeatPoints, total, 2.5f, level);
            }
            else
            {
                addHUDfx(kHFX_EarnPoints, total, 2.5f, level);
            }
            addHUDfx(kHFX_CashOrPointsAdded, total, 0.7f, 0);
        }
        else
        {
            evAddCash(kCashSource_TrickPoints, gPointsToCash(total));
        }
    }
    // A rail or press carries the combo on.
    if (!isTakeoff)
    {
        if (railslideMode || pressMode)
        {
            return boost;
        }
    }
    else if (CurTrickRailslideMode || CurTrickPressMode)
    {
        return boost;
    }
    if (CurTrickPower > 0.0f || ComboResetDelay < 0.0f)
    {
        delayComboChainReset(1.5f);
    }
    return boost;
}
#endif

INCLUDE_ASM("ai/rider", losePoints__12cRiderMetrix);
#ifdef SKIP_ASM
// Shows what a wipeout or reset throws away; returns the trick points lost.
int cRiderMetrix::losePoints()
{
    int points = getCurTrickPoints();
    if (points > 0)
    {
        removeHUDfx(kHFX_PotentialPoints);
        addHUDfx(kHFX_LosePoints, points, 1.5f, 0);
    }
    if (ComboPoints > 0)
    {
        removeHUDfx(kHFX_PotentialComboPoints);
        addHUDfx(kHFX_LoseComboBonusPoints, ComboPoints, 1.5f, 0);
    }
    int bonus = CurTrickBonusPoints + getCurTrickStyleSubPoints();
    if (bonus > 0)
    {
        removeHUDfx(kHFX_PotentialBonusPoints);
        removeHUDfx(kHFX_EarnLongRailPoints);
        removeHUDfx(kHFX_EarnAirTimePoints);
        removeHUDfx(kHFX_EarnLongPressPoints);
        removeHUDfx(kHFX_EarnLongHandplantPoints);
        removeHUDfx(kHFX_EarnLongGrabPoints);
        addHUDfx(kHFX_LoseBonusPoints, bonus, 1.5f, 0);
    }
    removeHUDfx(kHFX_TrickMultiplier);
    return points;
}
#endif

INCLUDE_ASM("ai/rider", buildTrickName__12cRiderMetrixR13tTrickNameDefbT2ii);
#ifdef SKIP_ASM
// The special-trick id for each spin and flip count, off a kicker or in a pipe.
extern unsigned char gKickerSpecial[29][11];
extern unsigned char gWallSpecial[29][11];

// Packs the trick in progress into trick; returns false if there is nothing to name.
bool cRiderMetrix::buildTrickName(tTrickNameDef& trick, bool isFakie, bool isPipe, int railslideMode, int pressMode)
{
    MEM_fill(&trick, 0, sizeof(trick));
    if (CurTrickUberGrind)
    {
        trick.rail = InitTrickRailslideMode;
        trick.uberGrind = CurTrickUberGrind;
        if (railslideMode)
        {
            trick.land = 3;
        }
        return true;
    }
    if (InitTrickIsFakie)
    {
        CurTrickSpinAng = -CurTrickSpinAng;
    }
    if (CurTrickRailslideMode == 4)
    {
        CurTrickFlipAng = -CurTrickFlipAng;
    }
    int spinDegrees = gRound180(static_cast<int>(CurTrickSpinAng * (180.0f / EA::Math::kPi)));
    int flipDegrees = gRound180(static_cast<int>(CurTrickFlipAng * (180.0f / EA::Math::kPi)));
    int flips = abs(flipDegrees / 360);
    int spins = abs(spinDegrees / 180);
    if (CurTrickPressMode)
    {
        if (spins >= 2)
        {
            int press;
            if (spins < 12)
            {
                press = 13;
                if (spins >= 6)
                {
                    press = 14;
                }
            }
            else
            {
                press = 15;
            }
            trick.press = press;
        }
        else if (spins == 1 && CurTrickPressSec >= 3.0f)
        {
            if (CurTrickPressMode == spins)
            {
                trick.press = CurTrickPressSec < 12.0f
                    ? (CurTrickPressSec < 9.0f ? (CurTrickPressSec >= 6.0f ? 7 : 5) : 9)
                    : 11;
            }
            else
            {
                trick.press = CurTrickPressSec < 12.0f
                    ? (CurTrickPressSec < 9.0f ? (CurTrickPressSec >= 6.0f ? 8 : 6) : 10)
                    : 12;
            }
        }
        else
        {
            if (CurTrickPressMode == 1)
            {
                trick.press = CurTrickRailslideMode ? 3 : 1;
            }
            else
            {
                trick.press = CurTrickRailslideMode == 0 ? 2 : 4;
            }
            trick.railSpin = spins < 11 ? spins : 10;
        }
        return true;
    }
    if (CurTrickRailslideMode)
    {
        if (CurTrickRailslideDist <= 50.0f)
        {
            trick.rail = 5;
        }
        else
        {
            trick.rail = CurTrickRailslideMode;
            trick.railSpin = spins < 11 ? spins : 10;
            if (Rider->IsGoofyStance)
            {
                if (CurTrickRailslideMode == 1)
                {
                    trick.rail = 2;
                }
                else if (CurTrickRailslideMode == 2)
                {
                    trick.rail = 1;
                }
            }
        }
        return true;
    }
    // Each corkscrew is a flip with three half turns of spin.
    int spinIndex = spins;
    int flipIndex = flips;
    int corks = 0;
    while (flips > 0 && spins >= 3)
    {
        flips--;
        spins -= 3;
        corks++;
    }
    flips = flipIndex;
    spins = spinIndex;
    if (spinDegrees > 0 || spins >= 15)
    {
        spinIndex = spins + 14;
    }
    if (flipDegrees < 0 || flips >= 6)
    {
        flipIndex = flips + 5;
    }
    int numGrabs;
    for (numGrabs = 0; numGrabs < 3 && CurTrickGrabList[numGrabs] != 0; numGrabs++)
    {
    }
    if (InitTrickPressMode == 1)
    {
        trick.takeoff = 5;
    }
    else if (InitTrickPressMode == 2)
    {
        trick.takeoff = 6;
    }
    else if (InitTrickRailslideMode)
    {
        if (InitTrickIsFakie)
        {
            trick.takeoff = 3;
        }
        else
        {
            trick.takeoff = 2;
        }
    }
    else if (InitTrickIsLateSpin)
    {
        trick.takeoff = 4;
    }
    else if (InitTrickIsFakie)
    {
        trick.takeoff = 1;
    }
    if (spinIndex < 29 && flipIndex < 11)
    {
        if (InitTrickIsPipe && isPipe)
        {
            trick.special = gWallSpecial[spinIndex][flipIndex];
        }
        else
        {
            trick.special = gKickerSpecial[spinIndex][flipIndex];
        }
    }
    else
    {
        MEM_fill(&trick, 0, sizeof(trick));
        trick.special = 1;
        return true;
    }
    if (!trick.special)
    {
        if (spins > 0)
        {
            if (spinDegrees > 0)
            {
                trick.orient = 2;
            }
            else
            {
                trick.orient = 1;
            }
        }
        if (!flips)
        {
            trick.spin = spins;
        }
        trick.reps = flips;
        if (flips > 0)
        {
            if (corks > 0 && corks == flips)
            {
                if (CurTrickFlipAng > 0.0f)
                {
                    trick.flip = 4;
                }
                else
                {
                    trick.flip = 3;
                }
            }
            else
            {
                if (CurTrickFlipAng > 0.0f)
                {
                    trick.flip = 1;
                }
                else
                {
                    trick.flip = 2;
                }
            }
        }
    }
    if (flips > 0 && spins != flips * 3 && spins < 15)
    {
        trick.postSpin = spins;
    }
    if (pressMode == 1)
    {
        trick.land = 4;
    }
    else if (pressMode == 2)
    {
        trick.land = 5;
    }
    else if (railslideMode)
    {
        trick.land = 3;
    }
    else if (!trick.special && (!corks || trick.postSpin))
    {
        if (isFakie && !InitTrickIsFakie)
        {
            trick.land = 2;
        }
        else if (!spins && !flips && numGrabs > 0)
        {
            trick.land = 1;
        }
    }
    if (numGrabs > 0)
    {
        trick.grab = CurTrickGrabList[0];
        if (numGrabs > 1)
        {
            trick.toLate = 1;
            if (numGrabs == 2)
            {
                trick.lateGrab = CurTrickGrabList[1];
            }
            else
            {
                trick.lateGrab = 1;
            }
        }
    }
    if (CurTrickHandplant)
    {
        trick.handplant = CurTrickHandplant;
    }
    return flips > 0 || spins > 0 || numGrabs > 0 || CurTrickHandplant;
}
#endif

INCLUDE_ASM("ai/rider", checkForMonsterTrick__12cRiderMetrixR13tTrickNameDef);
#ifdef SKIP_ASM
// A named "monster" trick: the parts a trick needs to count as it, and its points. Size 0x10.
struct tMonsterTrick {
    /* 0x0 */ int monster;
    /* 0x4 */ int points;
    /* 0x8 */ unsigned char orient;
    /* 0x9 */ unsigned char spin;
    /* 0xA */ unsigned char reps;
    /* 0xB */ unsigned char flip;
    /* 0xC */ unsigned char postSpin;
    /* 0xD */ unsigned char grab;
    /* 0xE */ unsigned char lateGrab;
};

extern tMonsterTrick D_0043D608[24]; // see docs/unnamed_symbols.md

// A trick that is a monster trick is renamed to it; returns its points, or 0.
int cRiderMetrix::checkForMonsterTrick(tTrickNameDef& trick)
{
    for (int i = 0; i < 24; i++)
    {
        if (trick.orient == D_0043D608[i].orient && trick.spin == D_0043D608[i].spin
            && trick.reps == D_0043D608[i].reps && trick.flip == D_0043D608[i].flip
            && trick.postSpin == D_0043D608[i].postSpin && trick.grab == D_0043D608[i].grab
            && trick.lateGrab == D_0043D608[i].lateGrab)
        {
            MEM_fill(&trick, 0, sizeof(trick));
            trick.monster = D_0043D608[i].monster;
            return D_0043D608[i].points;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("ai/rider", func_0011B2C0);

INCLUDE_ASM("ai/rider", updateTerminalVelocity__6cRider);

INCLUDE_ASM("ai/rider", func_0011B678__FPCcT0);
#ifdef SKIP_ASM
// Case-insensitive name compare used by the rider part loaders (func_0011BD60, func_0011BE88).
int func_0011B678(const char* a, const char* b)
{
    return strcasecmp(a, b);
}
#endif

INCLUDE_ASM("ai/rider", __6cRider);

INCLUDE_ASM("ai/rider", _$_6cRider);

INCLUDE_ASM("ai/rider", addFocusBox__6cRider);
#ifdef SKIP_ASM
void cRider::addFocusBox()
{
    FocusBox = new ("FocusBox", 0, 0) cFocusBox;
    SSXApp->getGame()->getAI()->FocusMan->addbox(FocusBox);
}
#endif

INCLUDE_ASM("ai/rider", addRiderMetrix__6cRider);
#ifdef SKIP_ASM
void cRider::addRiderMetrix()
{
    RiderMetrix = new ("RiderMetrix", 0, 0) cRiderMetrix;
    RiderMetrix->linkToRider(this);
}
#endif

INCLUDE_ASM("ai/rider", func_0011BBE8);

INCLUDE_ASM("ai/rider", func_0011BD60);

INCLUDE_ASM("ai/rider", func_0011BE88);

INCLUDE_ASM("ai/rider", isSafeToDelete__6cRider);
#ifdef SKIP_ASM
// True once the frames that may still draw the rider are over.
bool cRider::isSafeToDelete()
{
    if (SafeRenderTick != -1) {
        return SafeRenderTick < cGraphicsMan::TheGraphicsMan->getCurrentFrameCount();
    }
    return false;
}
#endif

INCLUDE_ASM("ai/rider", parsePartsFromBuf__6cRiderPv);

INCLUDE_ASM("ai/rider", initOnce__6cRiderb);
#ifdef SKIP_ASM
// Starts loading the rider; unless asynchronous, waits until the load is complete (LoadingState 7).
void cRider::initOnce(bool async)
{
    if (async) {
        loadRider();
    } else {
        while (LoadingState != 7) {
            loadRider();
            THREAD_yieldticks(1);
        }
    }
}
#endif

INCLUDE_ASM("ai/rider", loadRider__6cRider);

INCLUDE_ASM("ai/rider", initAlways__6cRider);

INCLUDE_ASM("ai/rider", isLoaded__6cRider);
#ifdef SKIP_ASM
bool cRider::isLoaded()
{
    // The PSP build tests the same state twice, so this is how the source read.
    if (LoadingState == 7) {
        return true;
    }
    return LoadingState == 7;
}
#endif

INCLUDE_ASM("ai/rider", putAt__6cRiderRC8t4VectorT1f9tAIAnimID);

INCLUDE_ASM("ai/rider", putAtDropOffBC__6cRider);
#ifdef SKIP_ASM
// Puts the rider at its session (drop-off) start point, moved out sideways by the start gate offset, already
// moving. The speed is about 108 km/h in cm/s; no natural expression gives retail's bits.
void cRider::putAtDropOffBC()
{
    tPathStartpoint* start = D_004D33A0.getStartpoint(kPATH_START_Session, AIIndex);
    t4Vector direction;
    direction.x = start->Dir.x;
    direction.y = start->Dir.y;
    direction.z = start->Dir.z;
    direction.w = 0.0f;
    t4Vector position;
    position.x = start->Pos.x;
    position.y = start->Pos.y;
    position.z = start->Pos.z;
    position.w = 1.0f;
    position += direction * getStartGateHorizOffset();
    putAt(position, direction, 2999.94263f, kAID_AirCycle);
}
#endif

INCLUDE_ASM("ai/rider", putAtStartpoint__6cRideri14tPathStartType);
#ifdef SKIP_ASM
// Puts the rider on a path start point, facing along it, and resets its state.
void cRider::putAtStartpoint(int index, tPathStartType type)
{
    tPathStartpoint* start = D_004D33A0.getStartpoint(type, index);
    t4Vector position(start->Pos.x, start->Pos.y, start->Pos.z, 1.0f);
    t4Vector direction(start->Dir.x, start->Dir.y, start->Dir.z, 1.0f);
    RiderMetrix->evReset(true);
    setControlState(CS_Cruise);
    setMotionState(MS_Ground);
    putAt(position, direction, 0.0f, kAID_CruiseFwd);
}
#endif

INCLUDE_ASM("ai/rider", cleanupAfterPutAt__6cRiderb);
#ifdef SKIP_ASM
// Starts the rider moving forward at 30 km/h after a putAt, and on a reset snaps the first view's camera and
// resets the world scripts.
// 98% (same behaviour): see docs/problematic_functions.md.
void cRider::cleanupAfterPutAt(bool reset)
{
    t4Vector front = Transform.getYAxis();
    RiderAnim->getCurrentAnimSequence(kSEQR_Body)->TimeScale = 0.0f;
    Velocity = front * (30.0f * (100.0f / 3.6f));
    Velocity.z = 0.0f;
    RiderHandler->resetRiderFX();
    if (reset) {
        SSXApp->Game->ViewMan->getView(0)->Controller->snap(getAIIndex());
        cWScriptMan::TheWScriptMan->eventReset();
    }
}
#endif

INCLUDE_ASM("ai/rider", rotateOrientation__6cRiderRC8t4Vectorf);
#ifdef SKIP_ASM
// 85.39%: same behaviour, stack slots and register choice differ (see docs/problematic_functions.md).
// Turns the rider angle radians about axis.
void cRider::rotateOrientation(const t4Vector& axis, float angle)
{
    float sine;
    float cosine;
    EA::Math::fSinCos(angle * 0.5f, sine, cosine);
    tquat rotation;
    rotation.x = sine * axis.x;
    rotation.y = sine * axis.y;
    rotation.z = sine * axis.z;
    rotation.w = cosine;
    Orientation.Q = rotation * Orientation.Q;
    updateOrientationImplicit();
}
#endif

INCLUDE_ASM("ai/rider", updateOrientationImplicit__6cRider);
#ifdef SKIP_ASM
// Renormalises the rotation and rebuilds the transform from the orientation.
void cRider::updateOrientationImplicit()
{
    reinterpret_cast<tquat&>(Orientation.Q).normalize();
    Orientation.matrix(Transform);
}
#endif

INCLUDE_ASM("ai/rider", updateBoundBox__6cRiderP8t4Vector);

INCLUDE_ASM("ai/rider", updateAnimation__6cRiderf);
#ifdef SKIP_ASM
void cRider::updateAnimation(float timeWarp)
{
    RiderAnim->updateAnimation(timeWarp, mUpdateMinAnimOnly);
    RiderAnim->expireAnimation();
}
#endif

INCLUDE_ASM("ai/rider", updateSkeleton__6cRider);

INCLUDE_ASM("ai/rider", doLegIK__6cRiderRQ26cRider8tLegInfoRC5tPosef);

INCLUDE_ASM("ai/rider", doLeanPoseAdjust__6cRiderR5tPose);

INCLUDE_ASM("ai/rider", setMotionState__6cRider12eMotionState);
#ifdef SKIP_ASM
void cRider::setMotionState(eMotionState state)
{
    RiderHandler->_setMotionState(state);
}
#endif

INCLUDE_ASM("ai/rider", getMotionState__C6cRider);
#ifdef SKIP_ASM
eMotionState cRider::getMotionState() const
{
    return RiderHandler->_getMotionState();
}
#endif

INCLUDE_ASM("ai/rider", getMotionStateName__C6cRider);
#ifdef SKIP_ASM
const char* cRider::getMotionStateName() const
{
    return RiderHandler->_getMotionStateName();
}
#endif

INCLUDE_ASM("ai/rider", setControlState__6cRider13eControlState);
#ifdef SKIP_ASM
void cRider::setControlState(eControlState state)
{
    RiderHandler->_setControlState(state);
}
#endif

INCLUDE_ASM("ai/rider", getControlState__C6cRider);
#ifdef SKIP_ASM
eControlState cRider::getControlState() const
{
    return RiderHandler->_getControlState();
}
#endif

INCLUDE_ASM("ai/rider", getControlStateName__C6cRider);
#ifdef SKIP_ASM
const char* cRider::getControlStateName() const
{
    return RiderHandler->_getControlStateName();
}
#endif

INCLUDE_ASM("ai/rider", getControlCmd__6cRiderR11tControlCmd);
#ifdef SKIP_ASM
void cRider::getControlCmd(tControlCmd& cmd)
{
    RiderHandler->getControlCmd(cmd);
}
#endif

INCLUDE_ASM("ai/rider", getHipPosition__C6cRider);
#ifdef SKIP_ASM
t4Vector cRider::getHipPosition() const
{
    return AnimModel->getSkelPose()[HipSkelIndex].P;
}
#endif

INCLUDE_ASM("ai/rider", getHeadPosition__C6cRider);
#ifdef SKIP_ASM
t4Vector cRider::getHeadPosition() const
{
    return AnimModel->getSkelPose()[HeadSkelIndex].P;
}
#endif

INCLUDE_ASM("ai/rider", getMass__C6cRider);
#ifdef SKIP_ASM
// The rider's weight, scaled up by its collision toughness and by the boost warp.
float cRider::getMass() const
{
    int weight = static_cast<cBECharacterInterface*>(cBE::getBE()->getInterface(kInt_Character))->getWeight(AIIndex);
    float collision = static_cast<cBEStatInterface*>(cBE::getBE()->getInterface(kInt_Stat))
                          ->getCollisionAttrib(AIIndex, mForcedAttribLevel);
    return weight * (collision * 1.5003352f + 1.0f) * (BoostWarp * 10.0f + 1.0f);
}
#endif

INCLUDE_ASM("ai/rider", getGrabAnimSpeedScale__C6cRider);
#ifdef SKIP_ASM
// The PSP build reads the scale from a tweak variable; here it is a constant.
float cRider::getGrabAnimSpeedScale() const
{
    cBEStatInterface* stat = static_cast<cBEStatInterface*>(cBE::getBE()->getInterface(kInt_Stat));
    return stat->getTrickAttrib(AIIndex, mForcedAttribLevel) * 0.29988325f + 1.0f;
}
#endif

INCLUDE_ASM("ai/rider", updateTimeWarp__6cRiderf);
#ifdef SKIP_ASM
// Moves TimeWarp toward the target by at most 1/1200 per call.
void cRider::updateTimeWarp(float target)
{
    const float step = 0.00083333341f;
    if (target + step < TimeWarp) {
        target = TimeWarp - step;
    } else if (TimeWarp < target - step) {
        target = TimeWarp + step;
    }
    TimeWarp = target;
}
#endif

INCLUDE_ASM("ai/rider", updateBoost__6cRider);

INCLUDE_ASM("ai/rider", func_00120378);

INCLUDE_ASM("ai/rider", initBoost__6cRider);
#ifdef SKIP_ASM
void cRider::initBoost()
{
    BoostPowerBar = mInitialBoostPower;
    if (mBoostMode == 3) { // kBOOST_Off
        BoostPowerBar = 0.0f;
    } else if (mBoostMode == 0) { // kBOOST_Unlimited
        BoostPowerBar = 1.0f;
    }
}
#endif

INCLUDE_ASM("ai/rider", updateLegIK__6cRider);
#ifdef SKIP_ASM
// Fades the leg IK out during uber tricks and board-less wipeouts and back in otherwise (3 per second).
void cRider::updateLegIK()
{
    tAIAnimCategoryID category = RiderAnim->getCurrentAnimCategory(kSEQR_Body);
    if (category == kANCAT_Uber || category == kANCAT_UberGrind || category == kANCAT_WHitNoBoard ||
        category == kANCAT_WHitLoseBoard || category == kANCAT_WTumbleNoBoard || category == kANCAT_WSlideNoBoard ||
        category == kANCAT_WStuckNoBoard) {
        LegIK = rateslide(LegIK, 0.0f, 3.0f * (1.0f / 60.0f));
    } else {
        LegIK = rateslide(LegIK, 1.0f, 3.0f * (1.0f / 60.0f));
    }
}
#endif

INCLUDE_ASM("ai/rider", updateFocus__6cRider);
#ifdef SKIP_ASM
void cRider::updateFocus()
{
    if (FocusBox != 0) {
        FocusBox->setPosition(Orientation.P);
    }
}
#endif

INCLUDE_ASM("ai/rider", updateOverlapList__6cRider);
#ifdef SKIP_ASM
void cRider::updateOverlapList()
{
    OverlapList->geteverything(BoundBox);
    updateActiveLights();
}
#endif

INCLUDE_ASM("ai/rider", updateSplitMiscFX__6cRider);
#ifdef SKIP_ASM
// PS2 only: empty in the PSP build.
void cRider::updateSplitMiscFX()
{
    func_002F1A08(Unknown88C);
    func_002ECF78(Unknown890);
}
#endif

INCLUDE_ASM("ai/rider", func_00120EB8__6cRiderb);
#ifdef SKIP_ASM
// PS2 only: forwards to cRiderHandler::updateRiderFX (no PSP counterpart).
void cRider::func_00120EB8(bool unknown)
{
    RiderHandler->updateRiderFX(unknown);
}
#endif

INCLUDE_ASM("ai/rider", updateSplitPaused__6cRider);
#ifdef SKIP_ASM
void cRider::updateSplitPaused()
{
    updateOrientationImplicit();
    if (!mPlayingNIS) {
        updateAnimation(1.0f);
        updateSkeleton();
    }
}
#endif

INCLUDE_ASM("ai/rider", updateSplit1__6cRider);
#ifdef SKIP_ASM
// The first update step: refreshes the overlap list every third tick (or when the world's nodes changed, or
// while a playback runs), the NIS ground vectors, clears the collision state, then updates the terminal velocity
// and the time since finishing.
void cRider::updateSplit1()
{
    InTunnel = false;
    UnknownAA4 = 0;
    if (AITick() % 3 == AIIndex % 3 ||
        OverlapList->getdeletecount() != SSXApp->getGame()->getNash()->getdeletecount() ||
        SSXApp->getGame()->getPlaybackMan()->isActive()) {
        OverlapList->geteverything(BoundBox);
        updateActiveLights();
    }
    if (mPlayingNIS) {
        t4Vector* ground = &Orientation.P;
        if (mNISShowBoardVisualFX) {
            ground = &AnimModel->getSkelPose()[BoardRootSkelIndex].P;
        }
        SetNISGroundVectors(ground);
    }
    ResolveOffset = t4Vector::Zero;
    CollideIntersectInfo.Inst = 0;
    IntersectRIDList[0].m_ID = 0xFFFFFFFF;
    updateTerminalVelocity();
    if (PostFinishSec >= 0.0f) {
        PostFinishSec += 1.0f / 60.0f;
    }
}
#endif

INCLUDE_ASM("ai/rider", updateSplit2__6cRider);
#ifdef SKIP_ASM
void cRider::updateSplit2()
{
    tControlCmd cmd;
    RiderHandler->getControlCmd(cmd);
    RiderHandler->updateControl(cmd);
}
#endif

INCLUDE_ASM("ai/rider", updateSplit3__6cRider);
#ifdef SKIP_ASM
// Decays the impact and bounce trackers, resets a rider who is stuck (diverging ground normals, a long airborne
// fall or too much bouncing), then updates the boost and the leg IK. The PSP build scales the decay rates by its
// tick time; the PS2 folds them with a 60 Hz tick.
void cRider::updateSplit3()
{
    const float kDivergenceDecay = 2.64f;
    const float kMaxDivergence = 4.5f;
    const float kMaxBouncey = 5.0f;
    const float kBounceyDecay = 1.3f;
    LastImpactNormal *= 1.0f - (1.0f / 60.0f) * 1.2f;
    NormalDivergence *= 1.0f - kDivergenceDecay * (1.0f / 60.0f);
    AirBounceyFactor *= 1.0f - kBounceyDecay * (1.0f / 60.0f);
    if (NormalDivergence > kMaxDivergence) {
        checkForReset(false, eAR_Stuck);
    } else if (getMotionState() == MS_Air ||
               (getMotionState() == MS_Wipeout && RiderHandler->getWipeoutMotionState() == 1)) {
        if ((AirPredictor->isSimDone() && AirPredictor->getAirTimeLeft() > 45.0f) || AirBounceyFactor > kMaxBouncey) {
            checkForReset(false, eAR_Stuck);
        }
    }
    updateBoost();
    updateLegIK();
}
#endif

INCLUDE_ASM("ai/rider", updateSplit4__6cRider);

INCLUDE_ASM("ai/rider", updateSplit5__6cRider);
#ifdef SKIP_ASM
void cRider::updateSplit5()
{
    RiderHandler->stepMotion();
}
#endif

INCLUDE_ASM("ai/rider", updateSplit6__6cRider);
#ifdef SKIP_ASM
void cRider::updateSplit6()
{
    if (!mPlayingNIS) {
        updateAnimation(TimeWarp);
    }
}
#endif

INCLUDE_ASM("ai/rider", updateSplit7__6cRider);
#ifdef SKIP_ASM
void cRider::updateSplit7()
{
    if (!mPlayingNIS) {
        updateSkeleton();
    }
}
#endif

INCLUDE_ASM("ai/rider", updateSplit8__6cRider);
#ifdef SKIP_ASM
// Resolves the motion, then moves the model by any offset the resolve left.
void cRider::updateSplit8()
{
    RiderHandler->resolveMotion();
    if (ResolveOffset != t4Vector::Zero) {
        AnimModel->applyOffset(ResolveOffset);
    }
}
#endif

INCLUDE_ASM("ai/rider", updateSplit9__6cRider);
#ifdef SKIP_ASM
void cRider::updateSplit9()
{
    AnimModel->buildSkelMatrices();
}
#endif

INCLUDE_ASM("ai/rider", updateSplit10__6cRider);
#ifdef SKIP_ASM
void cRider::updateSplit10()
{
    tInstanceRecord* instance = CollideIntersectInfo.Inst;
    if (instance) {
        if (instance->m_pActiveNode) {
            instance->m_pActiveNode->onCollide(&CollideInfo, &CollideIntersectInfo, this);
        } else {
            cWScriptMan::TheWScriptMan->doOnCollideScript(&CollideInfo, &CollideIntersectInfo, this);
        }
    }
    updateTestSurface();
    if (!mPlayingNIS) {
        updateTrackPath();
    }
    updateAIPath();
    updateFinishTest();
    if (!mPlayingNIS) {
        RiderMetrix->update();
    }
    updateFocus();
}
#endif

INCLUDE_ASM("ai/rider", updateSplit11__6cRider);
#ifdef SKIP_ASM
// Looks up the BE section of the ground patch, updates the rider's render state at its surface position and
// clears the handler's player lights.
void cRider::updateSplit11()
{
    if (PatchRID != tResourceID::Invalid()) {
        SectionID = SSXApp->getGame()->getSectionMan()->getBESectionIDFromWorldSectionID(PatchRID.m_Section);
    }
    cRenderStateMan::update(static_cast<eRenderStateQueryId>(getAIIndex()), SurfacePos.x, SurfacePos.y, -99999.0f);
    reinterpret_cast<cPlayerLights*>(RiderHandler ? RiderHandler->PlayerLights : 0)->Clear();
}
#endif

INCLUDE_ASM("ai/rider", updateSplit12__6cRider);
#ifdef SKIP_ASM
// Updates the world painter sounds, eases the vert angle toward the ground normal's angle from vertical (the
// short way round), then updates the danger level.
void cRider::updateSplit12()
{
    cAudioInterface::bxAudio()->UpdateAudioWorldPainter(this);
    if (isGroundNormalValid()) {
        t2Vector horizontal(GroundNormal);
        float angle = EA::Math::fATan2(~horizontal, GroundNormal.z);
        float delta = angle - VertAngle;
        if (delta > EA::Math::kPi) {
            delta -= EA::Math::kPi * 2.0f;
        } else if (delta < -EA::Math::kPi) {
            delta += EA::Math::kPi * 2.0f;
        }
        VertAngle += delta * 0.15f;
    }
    updateDangerLevel();
}
#endif

INCLUDE_ASM("ai/rider", alignRiderAxis__6cRiderRC8t4VectorT1ff);

INCLUDE_ASM("ai/rider", func_00121F30);

INCLUDE_ASM("ai/rider", func_00122048);

INCLUDE_ASM("ai/rider", updateActiveLights__6cRider);
#ifdef SKIP_ASM
// Picks the world lights that light the rider, scored from the hip position.
void cRider::updateActiveLights()
{
    t4Vector hip = getHipPosition();
    SSXApp->Game->WorldLightMan->IntersectLights(hip, OverlapList, ActiveLights, 8);
}
#endif

INCLUDE_ASM("ai/rider", SetRiderLights__6cRider);

INCLUDE_ASM("ai/rider", renderClip__6cRider);

INCLUDE_ASM("ai/rider", renderBody__6cRider);

INCLUDE_ASM("ai/rider", renderLights__6cRider);
#ifdef SKIP_ASM
// 74.58% (same behaviour): see docs/problematic_functions.md.
bool cRider::renderLights()
{
    bool onScreen = mIsRiderOnScreen;
    if (onScreen) {
        SetRiderLights();
        onScreen = true;
    }
    return onScreen;
}
#endif

INCLUDE_ASM("ai/rider", renderShadow__6cRider);
#ifdef SKIP_ASM
void cRider::renderShadow()
{
    if (mIsRiderOnScreen) {
        RenderShadow();
    }
}
#endif

INCLUDE_ASM("ai/rider", renderFX__6cRider);
#ifdef SKIP_ASM
void cRider::renderFX()
{
    RiderHandler->renderRiderFX();
}
#endif

INCLUDE_ASM("ai/rider", func_00122638__6cRider);
#ifdef SKIP_ASM
// PS2 only: the render step of the effect updateSplitMiscFX updates (called from cAI::render).
void cRider::func_00122638()
{
    Unknown88C->func_002F2088();
}
#endif

INCLUDE_ASM("ai/rider", flushActiveLights__6cRider);
#ifdef SKIP_ASM
void cRider::flushActiveLights()
{
    MEM_fill(ActiveLights, 0, sizeof(ActiveLights));
}
#endif

INCLUDE_ASM("ai/rider", func_00122680);

INCLUDE_ASM("ai/rider", RenderShadow__6cRider);

INCLUDE_ASM("ai/rider", getEventStartPos__6cRider);
#ifdef SKIP_ASM
// GCC 2.x named return value ("return pos"): retail builds the vector straight into the caller's result, which
// a local plus "return" doesn't reproduce (it builds on the stack and copies with lq/sq).
t4Vector cRider::getEventStartPos() return pos
{
    tPathStartpoint* start = D_004D33A0.getStartpoint(kPATH_START_Default, AIIndex);
    pos.x = start->Pos.x;
    pos.y = start->Pos.y;
    pos.z = start->Pos.z;
    pos.w = 1.0f;
}
#endif

INCLUDE_ASM("ai/rider", getVertDangerAngleMin__6cRider);
#ifdef SKIP_ASM
// The same limit isInVertZone tests (about 53 degrees in radians; no natural expression gives its bits).
float cRider::getVertDangerAngleMin()
{
    return 0.925081968f;
}
#endif

INCLUDE_ASM("ai/rider", isInVertZone__6cRider);
#ifdef SKIP_ASM
// Whether the vert angle is past the vert zone limit on either side.
bool cRider::isInVertZone()
{
    // No natural expression gives retail's bits (about 53 degrees in radians).
    float limit = 0.925081968f;
    return VertAngle >= limit || VertAngle < -limit;
}
#endif

INCLUDE_ASM("ai/rider", isVertZoneApplicable__6cRider);
#ifdef SKIP_ASM
bool cRider::isVertZoneApplicable()
{
    return isGroundNormalValid();
}
#endif

INCLUDE_ASM("ai/rider", updateDangerLevel__6cRider);
#ifdef SKIP_ASM
void cRider::updateDangerLevel()
{
    int oldLevel = DangerLevel;
    DangerLevel = SSXApp->getGame()->getAI()->getDangerMan()->GetRiderDangerLevel(AIIndex);
    if (DangerLevel == 0 && isVertZoneApplicable() && isInVertZone()) {
        DangerLevel = 1;
    }
    if (oldLevel != DangerLevel) {
        RiderMetrix->evDangerLevelChange(DangerLevel);
    }
}
#endif

INCLUDE_ASM("ai/rider", estimateFinishTick__6cRider);
#ifdef SKIP_ASM
// The tick the rider should finish on at its average speed so far (at least 30 less its AI index per tick).
int cRider::estimateFinishTick()
{
    int tick = SSXApp->getGame()->getAI()->getEventTimerTick();
    float rate = (getTotalPathDistance() - DistanceLeft) / tick;
    if (rate < 30.0f - getAIIndex()) {
        rate = 30.0f - getAIIndex();
    }
    return tick + static_cast<int>(DistanceLeft / rate);
}
#endif

INCLUDE_ASM("ai/rider", estimateFinishScore__6cRider);
#ifdef SKIP_ASM
// The points so far plus the same rate over the rest of the path (less its last 1000 units).
int cRider::estimateFinishScore()
{
    int points = getMetrix()->getTotals().TotalPoints + 1;
    float travelled = getTotalPathDistance() - DistanceLeft;
    if (travelled < 1.0f) {
        travelled = 1.0f;
    }
    float rate = points / travelled;
    float remaining = DistanceLeft - 1000.0f;
    if (remaining < 0.0f) {
        remaining = 0.0f;
    }
    return points + static_cast<int>(remaining * rate);
}
#endif

INCLUDE_ASM("ai/rider", getMissionInt__C6cRider13eMissionQuery);
#ifdef SKIP_ASM
// Answers a mission script's question about the rider: a state test (0 or 1) or a points total. Stall, off-axis and
// inverted are not answered on the PS2 (0).
int cRider::getMissionInt(eMissionQuery query) const
{
    int result;
    switch (query) {
    case kMQ_Wipeout:
        return getMotionState() == MS_Wipeout;
    case kMQ_Reset:
        return getControlState() == CS_Reset;
    case kMQ_Air: {
        bool air = false;
        if (getMotionState() == MS_Air ||
            (getMotionState() == MS_Wipeout && RiderHandler->getWipeoutMotionState() == 1)) {
            air = true;
        }
        return air;
    }
    case kMQ_Ground:
        return getMotionState() == MS_Ground;
    case kMQ_Railslide:
        return getMotionState() == MS_Railslide;
    case kMQ_GrabHeld:
        result = 0;
        if (getControlState() == CS_Spin) {
            result = RiderHandler->isGrabHeld() != 0;
        }
        return result;
    case kMQ_TweakHeld:
        result = 0;
        if (getControlState() == CS_Spin) {
            result = RiderHandler->isTweakHeld() != 0;
        }
        return result;
    case kMQ_UberHeld:
        result = 0;
        if (getControlState() == CS_Spin) {
            result = RiderHandler->isUberHeld() != 0;
        }
        return result;
    case kMQ_NosePress:
        return PressMode == kPM_Nose;
    case kMQ_TailPress:
        return PressMode == kPM_Tail;
    case kMQ_Boosting:
        return BoostWarp != 0.0f;
    case kMQ_TotalPoints:
        return RiderMetrix->getTotals().TotalPoints;
    case kMQ_NumPerfectLanding:
        return RiderMetrix->getTotals().NumPerfectLandingBonus;
    case kMQ_NumLastSecondLanding:
        return RiderMetrix->getTotals().NumLastSecondLandingBonus;
    case kMQ_TotalStylePoints:
        return RiderMetrix->getTotals().TotalStylePoints;
    case kMQ_Punching:
        result = 0;
        if (RiderAnim->getCurrentAnimCategory(kSEQR_Graft) == kANCAT_Punch) {
            if (RiderAnim->getCurrentAnimSequence(kSEQR_Graft)->isEventSet(0)) {
                result = RiderAnim->getCurrentAnimSequence(kSEQR_Graft)->isEventSet(1) == 0;
            }
        }
        return result;
    }
    return 0;
}
#endif

INCLUDE_ASM("ai/rider", getIdentity__C6cRider);
#ifdef SKIP_ASM
int cRider::getIdentity() const
{
    cBENewPlayerInterface* player = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    return player->getRiderCharID(AIIndex);
}
#endif

INCLUDE_ASM("ai/rider", getCheatIdentity__6cRider);
#ifdef SKIP_ASM
int cRider::getCheatIdentity()
{
    cBENewPlayerInterface* player = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    return player->getRiderCheatCharID(AIIndex);
}
#endif

INCLUDE_ASM("ai/rider", isGroundNormalValid__C6cRider);
#ifdef SKIP_ASM
// True on the ground (motion state 0), or in motion state 2 (wipeout) while the wipeout motion's state is 0.
bool cRider::isGroundNormalValid() const
{
    bool valid = false;
    if (getMotionState() == MS_Ground ||
        (getMotionState() == MS_Wipeout && RiderHandler->getWipeoutMotionState() == 0)) {
        valid = true;
    }
    return valid;
}
#endif

INCLUDE_ASM("ai/rider", transport__6cRiderRC8t4Matrix);

INCLUDE_ASM("ai/rider", initForMission__6cRiderRC8t4Matrix);
#ifdef SKIP_ASM
// 92.86% (same behaviour): see docs/problematic_functions.md.
// Puts the rider in its start gate at a mission's start transform (position from the offset row, heading from
// the X axis).
void cRider::initForMission(const t4Matrix& mat)
{
    SSXApp->Game->Replay->eventReset(AIIndex);
    t4Vector pos = mat.getOffset();
    t4Vector dir = mat * t4Vector::XAxis;
    RiderMetrix->evReset(true);
    setMotionState(MS_Static);
    setControlState(CS_Void);
    putAt(pos, dir, 0.0f, kAID_CruiseFwd);
    RiderHandler->setIsSitting();
    setControlState(CS_Gate);
    cancelRiderTransitions();
    RiderHandler->resetRiderFX();
    Unknown88C->func_002F1A00();
    if (ViewIndex >= 0 && ViewIndex < 2) {
        SSXApp->Game->ViewMan->getView(ViewIndex)->getChaseController()->snapCurrent();
    }
}
#endif

INCLUDE_ASM("ai/rider", resetForMission__6cRider);
#ifdef SKIP_ASM
// Puts the rider back at the start gate through an automatic reset.
void cRider::resetForMission()
{
    RiderHandler->setIsAutoReset(true);
    setControlState(CS_Reset);
    setMotionState(MS_Static);
    RiderHandler->setGateRock();
}
#endif

INCLUDE_ASM("ai/rider", OnStartObjectUse__6cRideri);

INCLUDE_ASM("ai/rider", OnEndObjectUse__6cRideri);

INCLUDE_ASM("ai/rider", OnInSeqUpdate__6cRiderP19cScriptPlayerEntityiffi);
#ifdef SKIP_ASM
// While the rider plays in a cutscene, applies its animation and sound keys for the frame.
void cRider::OnInSeqUpdate(cScriptPlayerEntity* pEntity, int channel, float currFrame, float frameDelta, int flags)
{
    if (mPlayingNIS) {
        tSSXFrameActor frame;
        GetSSXActorFrame(pEntity, &frame);
        DoInSeqAnimUpdate(&frame, currFrame, frameDelta, flags);
        DoInSeqSoundUpdate(&frame, currFrame, frameDelta, flags);
    }
}
#endif

INCLUDE_ASM("ai/rider", OnInSeqKeyEvent__6cRiderP19cScriptPlayerEntityifi);
#ifdef SKIP_ASM
// Plays the speech events of a key frame: ids below 100 are the rider's own, 100 and up are custom events about
// a subject rider, and 102 is skipped.
void cRider::OnInSeqKeyEvent(cScriptPlayerEntity* pEntity, int type, float time, int key)
{
    if (key & 0x10) {
        tSSXFrameActor frame;
        GetSSXActorFrame(pEntity, &frame);
        for (int i = 0; i < frame.numSpeechEvent; i++) {
            tSpeechEvent* event = &frame.pSpeechEventArray[i];
            int id = event->eventID;
            if (id != 0x66) {
                if (id < 0x64) {
                    cAudioInterface::bxAudio()->func_002A1B58(id, this);
                } else {
                    // func_002A1B88 placeholder signature takes the two riders as ints.
                    id -= 0x64;
                    cAudioInterface::bxAudio()->func_002A1B88(
                        id, reinterpret_cast<int>(this),
                        reinterpret_cast<int>(ScriptEngine->GetSubjectRider(event->pCustom->subject, pEntity->mpOwner)));
                }
                mHasTriggeredSpeechEvents = true;
            }
        }
    }
}
#endif

INCLUDE_ASM("ai/rider", GetNISEndPosition__6cRider);

INCLUDE_ASM("ai/rider", EulerToQuat__6cRiderR11tQuaternionfff);
#ifdef SKIP_ASM
// 90.07%: same behaviour, float registers differ (see docs/problematic_functions.md).
// Builds q from Euler angles (radians), z applied first.
void cRider::EulerToQuat(tQuaternion& q, float x, float y, float z)
{
    float sz, cz, sy, cy, sx, cx;
    EA::Math::fSinCos(z * 0.5f, sz, cz);
    EA::Math::fSinCos(y * 0.5f, sy, cy);
    EA::Math::fSinCos(x * 0.5f, sx, cx);
    float cycx = cy * cx;
    float sysx = sy * sx;
    tQuaternion result;
    result.x = sz * cycx - cz * sysx;
    result.y = cz * sy * cx + sz * cy * sx;
    result.z = cz * cy * sx - sz * sy * cx;
    result.w = cz * cycx + sz * sysx;
    q = result;
}
#endif

INCLUDE_ASM("ai/rider", SetNISGroundVectors__6cRiderP8t4Vector);

INCLUDE_ASM("ai/rider", DoInSeqAnimUpdate__6cRiderP14tSSXFrameActorffi);

INCLUDE_ASM("ai/rider", cancelRiderTransitions__6cRider);
#ifdef SKIP_ASM
// Ends a screen transition that a rider started on this rider's view.
void cRider::cancelRiderTransitions()
{
    if (SSXApp->getGame()->getViewMan() != 0 && getViewIndex() >= 0 &&
        SSXApp->getGame()->getTransitionMan(getViewIndex())->GetTransitionInitiator() == eTransitionInitiator_Rider) {
        SSXApp->getGame()->getTransitionMan(getViewIndex())->EndTransition();
    }
}
#endif

INCLUDE_ASM("ai/rider", applyBoost__6cRiderRC8t4Vector);
#ifdef SKIP_ASM
// Adds a boost to the velocity. A rider launching into the air has the flight predicted again, with a
// terminal velocity of 120 km/h (kph2cps in the PSP build).
void cRider::applyBoost(const t4Vector& boost)
{
    Velocity += boost;
    if (getMotionState() == MS_Air) {
        AirPredictor->startLaunchIntoAir(Orientation.P, Velocity, 120.0f * (100000.0f / 3600.0f));
    }
}
#endif

INCLUDE_ASM("ai/rider", doFinishEvent__6cRider);
#ifdef SKIP_ASM
// Records the finish: the online finished flags, the metrix, the finish tick, the game mode, the end-race camera
// and the finish sound.
void cRider::doFinishEvent()
{
    cGameComm* gameComm = cGameComm::instance;
    if (gameComm != 0 && !DidNotFinish && Human) {
        if (Local) {
            gameComm->mLocalFinishedRace = true;
        } else {
            gameComm->mRemoteFinishedRace = true;
        }
    }
    RiderMetrix->evFinishRace();
    FinishTick = SSXApp->Game->AI->EventTimerTick + PenaltyTick;
    if (PostFinishSec < 0.0f) {
        PostFinishSec = 0.0f;
    }
    cGameModeMan* gameModeMan = SSXApp->GameModeMan;
    gameModeMan->raceFinish(getAIIndex(), &RiderMetrix->Totals);
    if (ViewIndex >= 0 && ViewIndex < 2) {
        SSXApp->Game->ViewMan->getView(ViewIndex)->getChaseController()->switchCamera_EndRace();
    }
    cAudioInterface::bxAudio()->OnFinishEvent(this);
    if (DidNotFinish == true) {
        Unknown100 = 0;
    }
}
#endif

INCLUDE_ASM("ai/rider", updateFinishTest__6cRider);
#ifdef SKIP_ASM
// For a human rider still racing (not in half pipe): in a timed event with checkpoints, running out of time means
// did not finish. A rider marked as not finished gets the finish event in game state 4. Returns whether the rider
// is past the finish line.
bool cRider::updateFinishTest()
{
    if (isHuman() && !isPastFinishLine()) {
        cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
        if (race->getGameMode() == kGAMEMODE_HALFPIPE) {
            return isPastFinishLine();
        }
        if (SSXApp->getGameManager()->isTimed() && !cBERules::getNoCheckPoints()) {
            int tick = SSXApp->getGame()->getAI()->getEventTimerTick();
            if (SSXApp->getGameManager()->getTimeLimitSec() * 60 < tick) {
                setDidNotFinish(true);
                doFinishEvent();
                cAudioInterface::bxAudio()->func_002A3C00(this, 2);
                return isPastFinishLine();
            }
        }
        if (getDidNotFinish() == true && SSXApp->getGame()->getCurrentState() == 4) {
            doFinishEvent();
        }
    }
    return isPastFinishLine();
}
#endif

INCLUDE_ASM("ai/rider", quitEvent__6cRider);
#ifdef SKIP_ASM
// Gives up the event, unless the rider has already crossed the finish line.
void cRider::quitEvent()
{
    if (!isPastFinishLine()) {
        setDidNotFinish(true);
        cGameModeMan::bGiveUp[getAIIndex()] = true;
    }
}
#endif

INCLUDE_ASM("ai/rider", DoInSeqSoundUpdate__6cRiderP14tSSXFrameActorffi);

INCLUDE_ASM("ai/rider", setUbersAllowed__6cRideri);
#ifdef SKIP_ASM
void cRider::setUbersAllowed(int allowed)
{
    UbersAllowed = allowed;
    if (!allowed) {
        UberState = eUS_None;
        UberStateSec = 0.0f;
    }
}
#endif

INCLUDE_ASM("ai/rider", updateWind__6cRider);
#ifdef SKIP_ASM
// Pushes a human rider along the environment's wind (10 to 50 km/h) while it moves slower than the wind along
// the wind's direction.
void cRider::updateWind()
{
    if (Human) {
        float maxSpeed = 50.0f * (100.0f / 3.6f);
        float speed = cRenderStateMan::PlayerWindIntensity(static_cast<eRenderStateQueryId>(AIIndex)) * (100.0f / 3.6f);
        if (speed > maxSpeed) {
            speed = maxSpeed;
        }
        if (speed >= 10.0f * (100.0f / 3.6f)) {
            float angle = deg2rad(cRenderStateMan::WindRotation(static_cast<eRenderStateQueryId>(AIIndex)));
            t4Vector direction;
            direction.z = 0.0f;
            direction.w = 0.0f;
            cSinCosTable::sincos(angle, direction.y, direction.x);
            float deficit = speed - Velocity * direction;
            if (deficit > direction.z) { // retail compares with the stored zero z, not a constant
                t4Vector boost = direction * deficit * (0.9f * (1.0f / 60.0f));
                applyBoost(boost);
            }
        }
    }
}
#endif

INCLUDE_ASM("ai/rider", updateTestSurface__6cRider);
#ifdef SKIP_ASM
void cRider::updateTestSurface()
{
}
#endif

