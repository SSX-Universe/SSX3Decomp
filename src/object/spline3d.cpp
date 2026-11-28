#include "common.h"
#include "object/spline3d.h"
#include "replay/frameptr.h"
#include "util/objectinterface.h"
#include "world/worldcache.h"

INCLUDE_ASM("object/spline3d", init__7cSplineG11tResourceID);
#ifdef SKIP_ASM
void cSpline::init(tResourceID splineId)
{
    SplineId = splineId;
    Seg = cObjectInterface::getWorld()->getSplineResource(SplineId)->mpStartSegment;
    SegNum = 0;
    Length = calcLength();
}
#endif

INCLUDE_ASM("object/spline3d", func_00345248);

INCLUDE_ASM("object/spline3d", func_00345320);

INCLUDE_ASM("object/spline3d", draw__7cSplineRC5tARGB);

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
#ifdef SKIP_ASM
// Reads the spline ID and segment number back, then finds that segment again.
void cSpline::readFromReplayFrame(cBxReplayFrame* data)
{
    data->read(reinterpret_cast<char*>(this), 8);
    Seg = cObjectInterface::getWorld()->getSplineResource(SplineId)->mpStartSegment;
    for (int i = 0; i < SegNum; i++) {
        Seg = Seg->getNextSegment();
    }
    Length = calcLength();
}
#endif

INCLUDE_ASM("object/spline3d", func_00345638);

