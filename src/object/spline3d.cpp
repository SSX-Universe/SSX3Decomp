#include "common.h"
#include "object/spline3d.h"
#include "replay/frameptr.h"
#include "util/objectinterface.h"
#include "world/worldcache.h"
#include "render/graphicsman.h"
#include "eamath.h"

INCLUDE_ASM("object/spline3d", getPos__C14cSplineSegmentfR8t4VectorN22);
#ifdef SKIP_ASM
void cSplineSegment::getPos(float distance, t4Vector& pos, t4Vector& dir, t4Vector& ddir) const
{
    float s = distance - mDistance; // the distance into the segment
    float t = ((mInv.x * s + mInv.y) * s + mInv.z) * s + mInv.w;
    float t2 = t * t;
    float t3 = t2 * t;
    float dt = (mInv.x * (s * 3.0f) + 2.0f * mInv.y) * s + mInv.z;
    t4Vector accel(6.0f * t, 2.0f, 0.0f, 0.0f);
    ddir = (mBasisMat * accel) * dt;
    t4Vector point(t3, t2, t, 1.0f);
    pos = mBasisMat * point;
    t4Vector tangent(3.0f * t2, 2.0f * t, 1.0f, 0.0f);
    dir = mBasisMat * tangent;
}
#endif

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

INCLUDE_ASM("object/spline3d", getPos__7cSplinefR8t4VectorN22);
#ifdef SKIP_ASM
// Wraps distance into the spline's length, walks to the segment holding it and evaluates that segment.
void cSpline::getPos(float distance, t4Vector& pos, t4Vector& dir, t4Vector& ddir)
{
    distance -= EA::Math::fFloor(distance / Length) * Length;
    while (distance < Seg->getDistance() && Seg->getPrevSegment()) {
        Seg = Seg->getPrevSegment();
        SegNum--;
    }
    while (Seg->getNextSegment() && Seg->getNextSegment()->getDistance() <= distance) {
        Seg = Seg->getNextSegment();
        SegNum++;
    }
    Seg->getPos(distance, pos, dir, ddir);
}
#endif

INCLUDE_ASM("object/spline3d", isVisible__C7cSpline);
#ifdef SKIP_ASM
bool cSpline::isVisible() const
{
    tSplineRecord* spline = cObjectInterface::getWorld()->getSplineResource(SplineId);
    t4Vector boxMin(spline->mBoxMin, 1.0f);
    t4Vector boxMax(spline->mBoxMax, 1.0f);
    return D_004A5B80->ClipBoundBox(boxMin, boxMax, D_004A5B80->GetNetMatrix()) != 1;
}
#endif

INCLUDE_ASM("object/spline3d", draw__7cSplineRC5tARGB);
#ifdef SKIP_ASM
// Draws the visible segments, ten lines each.
void cSpline::draw(const tARGB& colour)
{
    cSplineSegment* segment = getStartSegment();
    int numSegments = getNumSegments();
    cGraphicsMan* graphics = cGraphicsMan::TheGraphicsMan;
    graphics->SetTexture(-1, 0);
    graphics->SetBlendMode(1);
    for (int i = 0; i < numSegments; i++) {
        if (segment->isVisible()) {
            graphics->RenderSplineFast(segment->mBasisMat, colour, 10);
        }
        segment = segment->getNextSegment();
    }
}
#endif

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

INCLUDE_ASM("object/spline3d", isVisible__C14cSplineSegment);
#ifdef SKIP_ASM
bool cSplineSegment::isVisible() const
{
    return D_004A5B80->ClipBoundBox(t4Vector(mBoxMin, 1.0f), t4Vector(mBoxMax, 1.0f),
                                    D_004A5B80->GetNetMatrix()) != 1;
}
#endif

