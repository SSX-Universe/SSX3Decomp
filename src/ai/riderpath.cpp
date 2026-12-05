#include "common.h"
#include "ai/rider.h"
#include "path/pathsys.h"

INCLUDE_ASM("ai/riderpath", initPath__6cRiderb);
#ifdef SKIP_ASM
// Puts the rider on its default startpoint (when place is set) and finds where it is on the track and AI paths.
void cRider::initPath(bool place)
{
    tPathStartpoint* start = gPaths.getStartpoint(kPATH_START_Default, AIIndex);
    if (place) {
        t4Vector dir(start->Dir, 0.0f);
        t4Vector pos(start->Pos, 1.0f);
        pos += dir * getStartGateHorizOffset();
        putAt(pos, dir, 0.0f, static_cast<tAIAnimID>(5));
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
    IntersectPos = AIPath->getPathPos(param + 796.0f, 0);
}
#endif

INCLUDE_ASM("ai/riderpath", updateTrackPath__6cRider);

INCLUDE_ASM("ai/riderpath", calculateAheadDist__6cRiderb);
#ifdef SKIP_ASM
float cRider::calculateAheadDist(bool unknown)
{
    return !unknown ? 200.0f : 796.0f;
}
#endif

INCLUDE_ASM("ai/riderpath", setAimTarget__6cRiderb);
#ifdef SKIP_ASM
void cRider::setAimTarget(bool unknown)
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

INCLUDE_ASM("ai/riderpath", checkTrackPathSwitch__6cRiderb);

INCLUDE_ASM("ai/riderpath", checkAIPathSwitch__6cRiderb);

INCLUDE_ASM("ai/riderpath", switchToResetPath__6cRider);

INCLUDE_ASM("ai/riderpath", checkTrackPathEvents__6cRiderRfT1R8t4Vector);
#ifdef SKIP_ASM
void cRider::checkTrackPathEvents(float& dist, float& param, t4Vector& point)
{
    int i;
    tPathCheckpoint* checkpoint;
    cPathSys* paths;

    param = TrackPath->intersectPath(Orientation.P, point, dist, *TrackPathIntersect, true);
    DistanceLeft = TrackPath->BaseDistanceLeft - param;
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
        Unknown59C = TrackPath->getEventsInRange(MinDistanceLeft, DistanceLeft, Unknown4DC, 12);
        MinDistanceLeft = DistanceLeft;
    } else {
        Unknown59C = TrackPath->getEventsInRange(MinDistanceLeft, MinDistanceLeft, Unknown4DC, 12);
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
