#include "common.h"
#include "ai/airpredictor.h"
#include "eamath.h"
#include "intersect/bxnash.h"
#include "intersect/intersectinfo.h"
#include "intersect/worldinttypes.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "world/worldcache.h"
#include "replay/frameptr.h"

INCLUDE_ASM("ai/airpredictor", __13cAirPredictor);
#ifdef SKIP_ASM
cAirPredictor::cAirPredictor()
{
    GuessLandPatchRID = tResourceID::Invalid();
    reset();
}
#endif

INCLUDE_ASM("ai/airpredictor", _$_13cAirPredictor);
#ifdef SKIP_ASM
cAirPredictor::~cAirPredictor()
{
}
#endif

INCLUDE_ASM("ai/airpredictor", reset__13cAirPredictor);
#ifdef SKIP_ASM
// Clears the prediction: no landing found yet and no air time.
void cAirPredictor::reset()
{
    SimState = kSS_Sim;
    CurAirTime = 0.0f;
    TotalAirTime = 0.0f;
    ApexTime = 0.0f;
    PrevTickTime = 0.0f;
    GuessLandNormal = t4Vector::ZAxis;
    GuessLandVelocity = t4Vector::Zero;
    GuessLandSurface = eST_Undefined;
    GuessLandPatchRID = tResourceID::Invalid(); // invalid; tResourceID::Invalid() shares the -1 above and differs
    GuessLandPatchUV = t2Vector::Zero;
}
#endif

INCLUDE_ASM("ai/airpredictor", simStep__13cAirPredictor);
#ifdef SKIP_ASM
// Flies on for up to 270000 / TerminalVel ticks, or until the flight turns well away from the way it started,
// then casts a line back along that stretch. A hit that faces the flight is the predicted landing.
void cAirPredictor::simStep()
{
    t4Vector startPos = CurSimPos;
    t4Vector startVel = CurSimVel;
    t4Vector startDir = !CurSimVel;
    float ticks = 0.0f;
    float maxTicks = 270000.0f / TerminalVel;
    for (;;) {
        TotalAirTime += 1.0f / 60.0f;
        float height = CurSimPos.Vector.Z;
        ticks += 1.0f;
        float speed = simOneTick(CurSimPos, CurSimVel, CurSimPos, CurSimVel);
        if (height <= CurSimPos.Vector.Z) {
            ApexTime = TotalAirTime;
            ApexPos = CurSimPos;
        }
        if (ticks > maxTicks || startDir * CurSimVel < speed * 0.99f) {
            break;
        }
    }

    t4Vector lineEnd = startPos;
    t4Vector lineStart = CurSimPos;
    t4Vector extension = lineStart - lineEnd;
    extension *= 0.02f;
    lineEnd -= extension;
    lineStart += extension;
    tIntersectInfo info;
    cWorldLine line(lineStart, lineEnd, 1.0f, kIntPrecision_Med);
    float depth;
    if (SimState == kSS_Sim) {
        depth = SSXApp->getGame()->getNash()->terrainIntersect(line, info, 0);
    } else {
        depth = SSXApp->getGame()->getNash()->staticObjectIntersect(line, info, false);
    }
    if (depth >= 0.0f) {
        if (extension * info.Inorm < 0.0f) {
            GuessLandPosition = info.Ipos;
            TotalAirTime -= ticks * (depth * (1.0f / 60.0f));
            GuessLandVelocity = startVel * depth + CurSimVel * (1.0f - depth);
            if (SimState == kSS_SimCheckObjects) {
                SimState = kSS_SimCheckObjectsDone;
                GuessLandNormal = t4Vector::ZAxis;
                GuessLandSurface = eST_Impassable;
            } else {
                SimState = kSS_SimDone;
                GuessLandNormal = info.Inorm;
                GuessLandSurface = info.Stype;
            }
            if (info.Patch && SimState == kSS_SimDone) {
                SurfaceFlags = info.getPatchFlags();
                GuessLandPatchRID = info.Patch->m_RID;
                GuessLandPatchUV.Vector.X = info.u;
                GuessLandPatchUV.Vector.Y = info.v;
            } else {
                SurfaceFlags = -1;
                GuessLandPatchRID = tResourceID::Invalid();
            }
        }
    }
}
#endif

INCLUDE_ASM("ai/airpredictor", startLaunchIntoAir__13cAirPredictorRC8t4VectorT1f);
#ifdef SKIP_ASM
void cAirPredictor::startLaunchIntoAir(const t4Vector& launchPos, const t4Vector& launchVel, float terminalVel)
{
    reset();
    TerminalVel = terminalVel;
    initLaunch(launchPos, launchVel);
}
#endif

INCLUDE_ASM("ai/airpredictor", initLaunch__13cAirPredictorRC8t4VectorT1);
#ifdef SKIP_ASM
void cAirPredictor::initLaunch(const t4Vector& launchPos, const t4Vector& launchVel)
{
    SimState = kSS_Sim;
    PrevTickPos = launchPos;
    PrevTickVel = launchVel;
    CurSimPos = launchPos;
    CurSimVel = launchVel;
    TotalAirTime = CurAirTime;
}
#endif

INCLUDE_ASM("ai/airpredictor", updateFlightPath__13cAirPredictorfR8t4VectorT2);
#ifdef SKIP_ASM
// Keeps the landing prediction ahead of the flight and gives the position and velocity timeStep later. A flight
// predicted past 60 seconds gets a fixed landing at the origin.
void cAirPredictor::updateFlightPath(float dt, t4Vector& airPos, t4Vector& airVel)
{
    if (TotalAirTime > 60.0f) {
        if (SimState == kSS_SimCheckObjects) {
            SimState = kSS_SimCheckObjectsDone;
            GuessLandPosition = t4Vector::Origin;
            GuessLandVelocity = t4Vector::XAxis;
            GuessLandNormal = t4Vector::ZAxis;
            GuessLandSurface = eST_Impassable;
        } else {
            initLaunch(airPos, airVel);
            SimState = kSS_SimCheckObjects;
        }
    } else {
        if (SimState == kSS_SimDone && TotalAirTime - CurAirTime < -0.2f) {
            initLaunch(airPos, airVel);
        }
        if (SimState == kSS_Sim) {
            simStep();
            while (SimState == kSS_Sim && TotalAirTime < CurAirTime + dt) {
                simStep();
            }
        } else if (SimState == kSS_SimCheckObjects) {
            simStep();
            while (SimState == kSS_SimCheckObjects && TotalAirTime < CurAirTime + dt) {
                simStep();
            }
        }
    }

    float sinceLastTick = CurAirTime - PrevTickTime + dt;
    while (sinceLastTick >= 1.0f / 60.0f) {
        sinceLastTick -= 1.0f / 60.0f;
        simOneTick(PrevTickPos, PrevTickVel, PrevTickPos, PrevTickVel);
        PrevTickTime += 1.0f / 60.0f;
    }
    if (sinceLastTick > 0.01f) {
        t4Vector nextPos;
        t4Vector nextVel;
        simOneTick(PrevTickPos, PrevTickVel, nextPos, nextVel);
        float fraction = sinceLastTick * (1.0f / (1.0f / 60.0f));
        airPos = nextPos * fraction + PrevTickPos * (1.0f - fraction);
        airVel = nextVel * fraction + PrevTickVel * (1.0f - fraction);
        airPos.Vector.W = 1.0f;
    } else {
        airPos = PrevTickPos;
        airVel = PrevTickVel;
    }
    CurAirTime += dt;
}
#endif

INCLUDE_ASM("ai/airpredictor", land__13cAirPredictorRC8t4VectorT1);
#ifdef SKIP_ASM
void cAirPredictor::land(const t4Vector& landPos, const t4Vector& landVel)
{
    TotalAirTime = 0.0f;
}
#endif

INCLUDE_ASM("ai/airpredictor", simOneTick__13cAirPredictorRC8t4VectorT1R8t4VectorT3);
#ifdef SKIP_ASM
// Drag on the horizontal velocity, a weaker gravity while rising, and a cap at TerminalVel.
float cAirPredictor::simOneTick(const t4Vector& curPos, const t4Vector& curVel, t4Vector& nextPos,
                                t4Vector& nextVel)
{
    nextPos = curPos + curVel * (1.0f / 60.0f);
    nextVel = curVel + t4Vector(curVel.Vector.X * (-0.2f * (1.0f / 60.0f)),
                                      curVel.Vector.Y * (-0.2f * (1.0f / 60.0f)),
                                      curVel.Vector.Z > 0.0f ? -850.0f * (1.0f / 60.0f) : -1900.0f * (1.0f / 60.0f), 0.0f);
    float speed = ~nextVel;
    if (speed > TerminalVel) {
        nextVel *= TerminalVel / speed;
        speed = TerminalVel;
    }
    return speed;
}
#endif

INCLUDE_ASM("ai/airpredictor", debugRender__13cAirPredictor);
#ifdef SKIP_ASM
// Draws the predicted path in the PSP debug build; empty in retail.
void cAirPredictor::debugRender() {}
#endif

INCLUDE_ASM("ai/airpredictor", writeToReplayFrame__13cAirPredictorP15cReplayFramePtr);
#ifdef SKIP_ASM
void cAirPredictor::writeToReplayFrame(cReplayFramePtr* data)
{
    data->write(reinterpret_cast<char*>(this), sizeof(cAirPredictor));
}
#endif

INCLUDE_ASM("ai/airpredictor", readFromReplayFrame__13cAirPredictorP15cReplayFramePtr);
#ifdef SKIP_ASM
void cAirPredictor::readFromReplayFrame(cReplayFramePtr* data)
{
    data->read(reinterpret_cast<char*>(this), sizeof(cAirPredictor));
}
#endif
