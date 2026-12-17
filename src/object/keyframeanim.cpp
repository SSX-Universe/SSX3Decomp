#include "common.h"
#include "world/chunkresolve.h"
#include "object/keyframeanim.h"
#include "bx/replayframe.h"
#include "realmem.h"
#include "eamath.h"

INCLUDE_ASM("object/keyframeanim", __10cAnimFramePC11tAnimRecordf);
#ifdef SKIP_ASM
// Starts on record at time.
cAnimFrame::cAnimFrame(const tAnimRecord* record, float time)
{
    init();
    setAnimRecord(record);
    update(time);
}
#endif

INCLUDE_ASM("object/keyframeanim", setAnimRecord__10cAnimFramePC11tAnimRecord);
#ifdef SKIP_ASM
void cAnimFrame::setAnimRecord(const tAnimRecord* animrecord)
{
    AnimRecord = animrecord;
    Vals[0] = animrecord->m_fvTranslation.Vector.X;
    Vals[1] = animrecord->m_fvTranslation.Vector.Y;
    Vals[2] = animrecord->m_fvTranslation.Vector.Z;
    Vals[3] = animrecord->m_fvRotation.Vector.X;
    Vals[4] = animrecord->m_fvRotation.Vector.Y;
    Vals[5] = animrecord->m_fvRotation.Vector.Z;
}
#endif

INCLUDE_ASM("object/keyframeanim", init__10cAnimFrame);
#ifdef SKIP_ASM
void cAnimFrame::init()
{
    MEM_fill(Seg, 0, sizeof(Seg));
    MEM_fill(Vals, 0, sizeof(Vals));
    AnimRecord = 0;
}
#endif

INCLUDE_ASM("object/keyframeanim", writeToReplayFrame__10cAnimFrameP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAnimFrame::writeToReplayFrame(cBxReplayFrame* data)
{
    data->write(reinterpret_cast<const char*>(Seg), sizeof(Seg));
}
#endif

INCLUDE_ASM("object/keyframeanim", readFromReplayFrame__10cAnimFrameP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAnimFrame::readFromReplayFrame(cBxReplayFrame* data)
{
    data->read(reinterpret_cast<char*>(Seg), sizeof(Seg));
}
#endif

INCLUDE_ASM("object/keyframeanim", __14cMeshAnimFramePC11tAnimRecordf);
#ifdef SKIP_ASM
cMeshAnimFrame::cMeshAnimFrame(const tAnimRecord* record, float time) : cAnimFrame(record, time)
{
    FrameMatrix = t4Matrix::Identity;
    AnimRecord = record;
    update(time);
}
#endif

INCLUDE_ASM("object/keyframeanim", getStartTime__C10cAnimFrame);
#ifdef SKIP_ASM
// The start of the first channel's first segment, or zero when there is none.
float cAnimFrame::getStartTime() const
{
    float time = 0.0f;
    tChannelID* channels = AnimRecord->m_pChannels;
    tChannelRecord* channel = channels[0].m_pChannel;
    if (channels != 0 && channel != 0 && channel->m_Segments.m_pSegment != 0) {
        time = channel->m_Segments.m_pSegment->m_fStart;
    }
    return time;
}
#endif

INCLUDE_ASM("object/keyframeanim", update__10cAnimFramef);
#ifdef SKIP_ASM
// Evaluates every active channel at time into Vals. update and getDeriv follow the PSP build: its declaration
// order (channel, bit, segment, seg, then the values) gives retail's saved registers.
void cAnimFrame::update(float time)
{
    cAnimChannel** channel = reinterpret_cast<cAnimChannel**>(AnimRecord->m_pChannels);
    unsigned int bit = 1;
    cAnimSegment* segment;
    int* seg = Seg;
    float* val = Vals;
    for (int i = 0; i < 16; i++, bit <<= 1, val++) {
        cAnimChannel* current = *channel;
        if (AnimRecord->m_ChannelMask & bit) {
            segment = current->getSegment(*seg);
            if (!segment->checkTime(time)) {
                segment = current->nextSegment(*seg, time);
            }
            *val = segment->getValue(time);
            channel++;
            seg++;
        }
    }
}
#endif

INCLUDE_ASM("object/keyframeanim", getDeriv__10cAnimFramefR8t4VectorT2);
#ifdef SKIP_ASM
// The rates of change of the position (channels 0-2) and the angles (3-5, negated) at time.
void cAnimFrame::getDeriv(float time, t4Vector& dTrans, t4Vector& dAng)
{
    cAnimChannel** channel = reinterpret_cast<cAnimChannel**>(AnimRecord->m_pChannels);
    unsigned int bit = 1;
    cAnimSegment* segment;
    int* seg = Seg;
    float vals[16];
    float* val = vals;
    for (int i = 0; i < 16; i++, bit <<= 1, val++) {
        cAnimChannel* current = *channel;
        if (AnimRecord->m_ChannelMask & bit) {
            segment = current->getSegment(*seg);
            if (!segment->checkTime(time)) {
                segment = current->nextSegment(*seg, time);
            }
            *val = segment->getDeriv(time);
            channel++;
            seg++;
        } else {
            *val = 0.0f;
        }
    }
    dTrans = t4Vector(vals[0], vals[1], vals[2], 0.0f);
    dAng = t4Vector(-vals[3], -vals[4], -vals[5], 0.0f);
}
#endif

INCLUDE_ASM("object/keyframeanim", update__14cMeshAnimFramef);
#ifdef SKIP_ASM
void cMeshAnimFrame::update(float time)
{
    cAnimFrame::update(time);
    t3Vector rot(deg2rad(-Vals[3]), deg2rad(-Vals[4]), deg2rad(-Vals[5]));
    FrameMatrix.makeAnimMat(*reinterpret_cast<const t3Vector*>(Vals), rot);
}
#endif

INCLUDE_ASM("object/keyframeanim", transform__14cMeshAnimFrameRC8t4Matrix);
#ifdef SKIP_ASM
// Applies a matrix to the frame's (PSP name).
void cMeshAnimFrame::transform(const t4Matrix& xform)
{
    FrameMatrix = FrameMatrix * xform;
}
#endif

INCLUDE_ASM("object/keyframeanim", __13cCamAnimFramePC11tAnimRecordf);
#ifdef SKIP_ASM
cCamAnimFrame::cCamAnimFrame(const tAnimRecord* record, float time) : cAnimFrame(record, time)
{
    update(time);
}
#endif

INCLUDE_ASM("object/keyframeanim", update__13cCamAnimFramef);
#ifdef SKIP_ASM
void cCamAnimFrame::update(float time)
{
    cAnimFrame::update(time);
}
#endif

INCLUDE_ASM("object/keyframeanim", nextSegment__12cAnimChannelRif);
#ifdef SKIP_ASM
cAnimSegment* cAnimChannel::nextSegment(int& seg, const float time)
{
    cAnimSegment* segment;
    seg++;
    if (seg < m_NumSegments) {
        segment = getSegment(seg);
        if (segment->checkTime(time)) {
            return segment;
        }
    }
    segment = getSegment(0);
    for (seg = 0; seg < m_NumSegments - 1; seg++, segment++) {
        if (segment->checkEndTime(time)) {
            return segment;
        }
    }
    return segment;
}
#endif
