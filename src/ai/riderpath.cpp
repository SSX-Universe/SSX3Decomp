#include "common.h"
#include "ai/rider.h"
#include "path/pathsys.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "ai/ai.h"
#include "eamath.h"
#include "realmem.h"

// How often (in AI ticks) a rider that has strayed from its path looks for a closer one (PSP name).
inline int kPathStraySearchDelay() { return 60; }

// How far ahead of the rider on its path the aim point is (PSP name).
static const float kPathAheadDist = 796.0f;

INCLUDE_ASM("ai/riderpath", initPath__6cRiderb);
#ifdef SKIP_ASM
// Puts the rider on its default startpoint (when place is set) and finds where it is on the track and AI paths.
void cRider::initPath(bool resetPosition)
{
    tPathStartpoint* start = gPaths.getStartpoint(kPATH_START_Default, AIIndex);
    if (resetPosition) {
        t4Vector dir(start->Dir, 0.0f);
        t4Vector pos(start->Pos, 1.0f);
        pos += dir * getStartGateHorizOffset();
        putAt(pos, dir, 0.0f, kAID_CruiseFwd);
    }
    AIPathIntersect->NodeID = -1;
    TrackPathIntersect->NodeID = -1;
    TrackPath = start->InitTrackPath;
    AIPath = start->InitAIPath;
    t4Vector point(0.0f, 0.0f, 0.0f, 1.0f);
    float dist;
    float param = TrackPath->intersectPath(Orientation.P, point, dist, *TrackPathIntersect, true);
    float base = TrackPath->BaseDistanceLeft;
    if (base < param) {
        param = 0.0f;
    }
    MinDistanceLeft = base - param;
    DistanceLeft = MinDistanceLeft;
    param = AIPath->intersectPath(Orientation.P, PathPos, PathDistXY, *AIPathIntersect, true);
    PrevPathParam = PathParam = param;
    IntersectPos = AIPath->getPathPos(param + kPathAheadDist, 0);
}
#endif

INCLUDE_ASM("ai/riderpath", updateTrackPath__6cRider);
#ifdef SKIP_ASM
// Follows the track path: switches paths when the rider strays, nears the end or passes a fork, then flags the
// path events the rider has entered and the ones it has left.
void cRider::updateTrackPath()
{
    static tPathEventNode pathEventsPrev[12];
    float pathDistXY;
    float pathParam;
    t4Vector pathPos;
    int e;
    int p;

    MEM_copy(pathEventsPrev, PathEventsCur, NumPathEventsCur * sizeof(tPathEventNode));
    int numPathEventsPrev = NumPathEventsCur;
    checkTrackPathEvents(pathDistXY, pathParam, pathPos);
    if (MinDistanceLeft > 0.0f) {
        cTrackPath* lastPath = TrackPath;
        if (pathDistXY > 500.0f && SSXApp->getGame()->getAI()->getAITick() % kPathStraySearchDelay() == 0) {
            checkTrackPathSwitch(false);
        } else if (TrackPath->getLength() - 200.0f < pathParam) {
            checkTrackPathSwitch(true);
        } else if (TrackPath->isForkInPath(MinDistanceLeft, DistanceLeft)) {
            checkTrackPathSwitch(false);
        }
        if (TrackPath != lastPath) {
            TrackPathIntersect->NodeID = -1;
            checkTrackPathEvents(pathDistXY, pathParam, pathPos);
        }
    }
    for (e = 0; e < NumPathEventsCur; e++) {
        for (p = 0; p < numPathEventsPrev; p++) {
            if (PathEventsCur[e].Type == pathEventsPrev[p].Type && PathEventsCur[e].Arg == pathEventsPrev[p].Arg) {
                pathEventsPrev[p].Type = PE_Null;
                break;
            }
        }
        flagEventPathEvent(&PathEventsCur[e], p < numPathEventsPrev, true);
    }
    for (e = 0; e < numPathEventsPrev; e++) {
        if (pathEventsPrev[e].Type != 0) {
            flagEventPathEvent(&pathEventsPrev[e], true, false);
        }
    }
}
#endif

INCLUDE_ASM("ai/riderpath", calculateAheadDist__6cRiderb);
#ifdef SKIP_ASM
float cRider::calculateAheadDist(bool UseNormalDistance)
{
    return !UseNormalDistance ? 200.0f : 796.0f;
}
#endif

INCLUDE_ASM("ai/riderpath", setAimTarget__6cRiderb);
#ifdef SKIP_ASM
void cRider::setAimTarget(bool UseNormalDistance)
{
    AimTargetPos = IntersectPos;
}
#endif

INCLUDE_ASM("ai/riderpath", isPipeJump__6cRider);
#ifdef SKIP_ASM
bool cRider::isPipeJump()
{
    return false;
}
#endif

INCLUDE_ASM("ai/riderpath", updateAIPath__6cRider);
#ifdef SKIP_ASM
// Follows the AI path: finds the rider on it, aims at a point further along, switches paths when the rider
// strays, nears the end or passes a fork, and works out the heading to the aim point.
void cRider::updateAIPath()
{
    PrevPathParam = PathParam;
    bool Use2D = !isPipeJump();
    if (Use2D) {
        PathParam = AIPath->intersectPath(Orientation.P, PathPos, PathDistXY, *AIPathIntersect, Use2D);
    } else {
        PathParam = AIPath->intersectPath(Orientation.P, PathPos, PathDistXY, false);
    }
    IntersectPos = AIPath->getPathPos(PathParam + calculateAheadDist(Use2D), 0);
    setAimTarget(Use2D);
    if (MinDistanceLeft > 0.0f) {
        if (PathDistXY > 500.0f && SSXApp->getGame()->getAI()->getAITick() % kPathStraySearchDelay() == 0) {
            checkAIPathSwitch(false);
        } else if (AIPath->getLength() - 200.0f < PathParam) {
            checkAIPathSwitch(true);
        } else if (AIPath->isForkInPath(PrevPathParam, PathParam)) {
            checkAIPathSwitch(false);
        }
    }
    PathHeading = EA::Math::fATan2(IntersectPos.Vector.Y - PathPos.Vector.Y, IntersectPos.Vector.X - PathPos.Vector.X);
}
#endif

INCLUDE_ASM("ai/riderpath", checkTrackPathSwitch__6cRiderb);
#ifdef SKIP_ASM
// Picks the track path nearest to where the rider is heading (any but the current one when mustSwitch is set).
void cRider::checkTrackPathSwitch(bool mustSwitch)
{
    cTrackPath* pathOpt[3];
    t4Vector aPos;
    float aDist;
    float bScore = 1e37f;
    cTrackPath* bPath = TrackPath;
    t4Vector futurePos;
    float speed = ~Velocity;
    if (speed == 0.0f) {
        futurePos = Orientation.P;
    } else {
        futurePos = Orientation.P + (calculateAheadDist(true) / speed) * Velocity;
    }
    int numOpt = gPaths.getNearTrackPaths(futurePos, pathOpt, 3);
    for (int i = 0; i < numOpt; i++) {
        if (!mustSwitch || pathOpt[i] != TrackPath) {
            float aParam = pathOpt[i]->intersectPath(futurePos, aPos, aDist, true);
            if (pathOpt[i] == TrackPath) {
                float curParam = TrackPath->BaseDistanceLeft - DistanceLeft;
                if (EA::Math::fAbs(curParam - aParam) > kPathAheadDist * 2.0f) {
                    TrackPathIntersect->NodeID = -1;
                }
            }
            t4Vector del = futurePos - pathOpt[i]->getPathPos(aParam + kPathAheadDist, 0);
            t4Vector curDel = Orientation.P - aPos;
            float aScore = curDel * curDel + del * del;
            if (aScore < bScore) {
                bPath = pathOpt[i];
                bScore = aScore;
            }
        }
    }
    TrackPath = bPath;
}
#endif

INCLUDE_ASM("ai/riderpath", checkAIPathSwitch__6cRiderb);
#ifdef SKIP_ASM
// Picks a better AI path near where the rider is heading: the one a computer rider scores highest, or the
// nearest for anyone else (any but the current one when mustSwitch is set).
void cRider::checkAIPathSwitch(bool mustSwitch)
{
    cAIPath* pathOpt[6];
    t4Vector aPos;
    float aDist;
    float bScore = 1e37f;
    cAIPath* bPath = 0;
    float bAIScore = -1.0f;
    t4Vector futurePos;
    float speed = ~Velocity;
    if (speed == 0.0f) {
        futurePos = Orientation.P;
    } else {
        futurePos = Orientation.P + (kPathAheadDist / speed) * Velocity;
    }
    int numOpt = gPaths.getNearAIPaths(futurePos, pathOpt, 6, false);
    for (int i = 0; i < numOpt; i++) {
        if (pathOpt[i] != AIPath || !mustSwitch) {
            float aParam = pathOpt[i]->intersectPath(futurePos, aPos, aDist, true);
            float aLen = pathOpt[i]->getLength();
            if (!(aLen - 200.0f < aParam)) {
                t4Vector del = futurePos - pathOpt[i]->getPathPos(aParam + kPathAheadDist, 0);
                t4Vector curDel = Orientation.P - aPos;
                float aScore = curDel * curDel + del * del;
                if (isComputer() == true) {
                    aScore = scorePath(pathOpt[i]);
                    if (bAIScore < aScore) {
                        bPath = pathOpt[i];
                        bAIScore = aScore;
                        if (bPath == AIPath) {
                            bPath = 0;
                        }
                    }
                } else if (aScore < bScore) {
                    bPath = pathOpt[i];
                    bScore = aScore;
                    if (bPath == AIPath) {
                        bPath = 0;
                    }
                }
            }
        }
    }
    if (bPath) {
        AIPath = bPath;
        AIPathIntersect->NodeID = -1;
        PathParam = AIPath->intersectPath(Orientation.P, PathPos, PathDistXY, *AIPathIntersect, true);
        IntersectPos = AIPath->getPathPos(PathParam + kPathAheadDist, 0);
        PrevPathParam = PathParam;
    }
}
#endif

INCLUDE_ASM("ai/riderpath", switchToResetPath__6cRider);
#ifdef SKIP_ASM
// Moves the rider onto the nearest reset path and puts its path position and aim point at reset positions.
void cRider::switchToResetPath()
{
    cAIPath* pathOpt[6];
    t4Vector aPos;
    float aDist;
    float bScore = 1e37f;
    cAIPath* bPath = 0;
    int numOpt = gPaths.getNearResetPaths(Orientation.P, pathOpt, 6);
    for (int i = 0; i < numOpt; i++) {
        float aParam = pathOpt[i]->intersectPath(Orientation.P, aPos, aDist, true);
        float aLen = pathOpt[i]->getLength();
        if (isHuman() || !(aLen - 200.0f < aParam)) {
            float ResetParam = aParam + kPathAheadDist;
            t4Vector del = Orientation.P - pathOpt[i]->getResetPos(ResetParam);
            t4Vector curDel = Orientation.P - aPos;
            float aScore = curDel * curDel + del * del;
            if (aScore < bScore) {
                bPath = pathOpt[i];
                bScore = aScore;
                if (bPath == AIPath) {
                    bPath = 0;
                }
            }
        }
    }
    if (AIPath) {
        if (bPath) {
            AIPath = bPath;
        }
        AIPathIntersect->NodeID = -1;
        PathParam = AIPath->intersectPath(Orientation.P, PathPos, PathDistXY, *AIPathIntersect, true);
        PathPos = AIPath->getResetPos(PathParam);
        float ResetParam = PathParam + kPathAheadDist;
        IntersectPos = AIPath->getResetPos(ResetParam);
        PrevPathParam = PathParam;
    }
}
#endif

INCLUDE_ASM("ai/riderpath", checkTrackPathEvents__6cRiderRfT1R8t4Vector);
#ifdef SKIP_ASM
void cRider::checkTrackPathEvents(float& pathDistXY, float& pathParam, t4Vector& pathPos)
{
    int i;
    tPathCheckpoint* checkpoint;
    cPathSys* paths;

    pathParam = TrackPath->intersectPath(Orientation.P, pathPos, pathDistXY, *TrackPathIntersect, true);
    DistanceLeft = TrackPath->BaseDistanceLeft - pathParam;
    if (DistanceLeft < MinDistanceLeft) {
        // Flag each checkpoint passed since the last check; the list ends at a zero distance.
        paths = &gPaths; // through a pointer, as retail adds the 0x18 to &gPaths rather than to the symbol
        for (i = 0; i < 6; i++) {
            checkpoint = &paths->CheckpointList[i];
            if (checkpoint->DistanceLeft == 0.0f || checkpoint->DistanceLeft < DistanceLeft) {
                break;
            }
            if (checkpoint->DistanceLeft < MinDistanceLeft) {
                flagEventPathCheckpoint(checkpoint);
            }
        }
        NumPathEventsCur = TrackPath->getEventsInRange(MinDistanceLeft, DistanceLeft, PathEventsCur, 12);
        MinDistanceLeft = DistanceLeft;
    } else {
        NumPathEventsCur = TrackPath->getEventsInRange(MinDistanceLeft, MinDistanceLeft, PathEventsCur, 12);
    }
}
#endif

INCLUDE_ASM("ai/riderpath", getDistanceLeft__C6cRider);
#ifdef SKIP_ASM
float cRider::getDistanceLeft() const
{
    return DistanceLeft;
}
#endif

INCLUDE_ASM("ai/riderpath", getTotalPathDistance__C6cRider);
#ifdef SKIP_ASM
float cRider::getTotalPathDistance() const
{
    return TotalPathDistance;
}
#endif
