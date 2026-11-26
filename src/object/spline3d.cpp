#include "common.h"
#include "object/spline3d.h"

INCLUDE_ASM("object/spline3d", calcLength__7cSpline);
#ifdef SKIP_ASM
// The spline's length: where its last segment starts, plus that segment's length.
float cSpline::calcLength()
{
    cSplineSegment* segment = getStartSegment();
    int numSegments = getNumSegments();
    for (int i = 1; i < numSegments; i++) {
        segment = segment->getNextSegment();
    }
    return segment->getDistance() + segment->getLength();
}
#endif

INCLUDE_ASM("object/spline3d", writeToReplayFrame__7cSplineP14cBxReplayFrame);

INCLUDE_ASM("object/spline3d", readFromReplayFrame__7cSplineP14cBxReplayFrame);

