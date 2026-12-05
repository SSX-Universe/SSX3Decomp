#include "common.h"
#include "ai/rider.h"

INCLUDE_ASM("_Unknown/cRider_checkTrackPathEvents", checkTrackPathEvents__6cRiderRfT1R8t4Vector);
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
