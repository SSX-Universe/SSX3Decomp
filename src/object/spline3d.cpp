#include "common.h"
#include "object/spline3d.h"
#include "replay/frameptr.h"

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
#ifdef SKIP_ASM
void cSpline::writeToReplayFrame(cBxReplayFrame* data)
{
    data->write(reinterpret_cast<const char*>(this), 8);
}
#endif

INCLUDE_ASM("object/spline3d", readFromReplayFrame__7cSplineP14cBxReplayFrame);

