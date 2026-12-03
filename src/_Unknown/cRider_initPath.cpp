#include "common.h"
#include "ai/rider.h"
#include "path/pathsys.h"

INCLUDE_ASM("_Unknown/cRider_initPath", initPath__6cRiderb);
#ifdef SKIP_ASM
// Puts the rider on its default startpoint (when place is set) and finds where it is on the track and AI paths.
void cRider::initPath(bool place)
{
    tPathStartpoint* start = D_004D33A0.getStartpoint(kPATH_START_Default, AIIndex);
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
