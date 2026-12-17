#include "common.h"
#include "object/railmannode.h"
#include "replay/frameptr.h"
#include "bx/memman.h"
#include "util/objectinterface.h"
#include "world/worldcache.h"
#include "object/spline3d.h"
#include "intersect/bxnash.h"

INCLUDE_ASM("object/railmannode", __12cRailManNodei);
#ifdef SKIP_ASM
cRailManNode::cRailManNode(const int bucket) : cSortObjNode(bucket, ATYPE_RAILMAN)
{
    ActiveNode = this;
    for (int i = 0; i < 128; i++) {
        RailInfo[i].RailRID.m_uiRID = 0xFFFFFFFF;
    }
}
#endif

INCLUDE_ASM("object/railmannode", __12cRailManNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
// Restores the tracked rails and disables each of them again.
cRailManNode::cRailManNode(const int bucket, cBxReplayFrame* data) : cSortObjNode(bucket, data)
{
    ActiveNode = this;
    data->read(reinterpret_cast<char*>(RailInfo), sizeof(RailInfo));
    for (int i = 0; i < 128; i++) {
        if (RailInfo[i].RailRID.m_uiRID != 0xFFFFFFFF) {
            disableRail(i);
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", _$_12cRailManNode);
#ifdef SKIP_ASM
// Enables every tracked rail again.
cRailManNode::~cRailManNode()
{
    for (int i = 0; i < 128; i++) {
        if (RailInfo[i].RailRID.m_uiRID != 0xFFFFFFFF) {
            enableRail(i);
        }
    }
    ActiveNode = 0;
}
#endif

INCLUDE_ASM("object/railmannode", unloadSection__12cRailManNodeUi);
#ifdef SKIP_ASM
// Calls enableRail on every tracked rail of the section.
void cRailManNode::unloadSection(unsigned int sectionId)
{
    if (ActiveNode) {
        for (int i = 0; i < 128; i++) {
            if (ActiveNode->RailInfo[i].RailRID != tResourceID::Invalid()) {
                if (ActiveNode->RailInfo[i].RailRID.m_bfRID.m_uiSectionID == sectionId) {
                    ActiveNode->enableRail(i);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", disableRail__12cRailManNodei);
#ifdef SKIP_ASM
// Takes every segment of the rail out of the collision tree.
void cRailManNode::disableRail(int index)
{
    tResourceID railRID = RailInfo[index].RailRID;
    tSplineRecord* spline = cObjectInterface::getWorld()->getSplineResource(railRID);
    cSplineSegment* segment = spline->mpStartSegment;
    for (int i = 0; i < spline->mNumSegments; i++) {
        tBoundBox box;
        box.MinPoint.Vector.X = segment->mBoxMin.Vector.X;
        box.MinPoint.Vector.Y = segment->mBoxMin.Vector.Y;
        box.MinPoint.Vector.Z = segment->mBoxMin.Vector.Z;
        box.MinPoint.Vector.W = 1.0f;
        box.MaxPoint.Vector.X = segment->mBoxMax.Vector.X;
        box.MaxPoint.Vector.Y = segment->mBoxMax.Vector.Y;
        box.MaxPoint.Vector.Z = segment->mBoxMax.Vector.Z;
        box.MaxPoint.Vector.W = 1.0f;
        cObjectInterface::getNash()->remnode(nash::kNodeType2, reinterpret_cast<nash::Node*>(segment), box);
        segment = segment->mpNext;
    }
}
#endif

INCLUDE_ASM("object/railmannode", enableRail__12cRailManNodei);
#ifdef SKIP_ASM
// Puts every segment of the rail back into the collision tree and stops tracking it.
void cRailManNode::enableRail(int index)
{
    tResourceID railRID = RailInfo[index].RailRID;
    tSplineRecord* spline = cObjectInterface::getWorld()->getSplineResource(railRID);
    cSplineSegment* segment = spline->mpStartSegment;
    for (int i = 0; i < spline->mNumSegments; i++) {
        tBoundBox box;
        box.MinPoint.Vector.X = segment->mBoxMin.Vector.X;
        box.MinPoint.Vector.Y = segment->mBoxMin.Vector.Y;
        box.MinPoint.Vector.Z = segment->mBoxMin.Vector.Z;
        box.MinPoint.Vector.W = 1.0f;
        box.MaxPoint.Vector.X = segment->mBoxMax.Vector.X;
        box.MaxPoint.Vector.Y = segment->mBoxMax.Vector.Y;
        box.MaxPoint.Vector.Z = segment->mBoxMax.Vector.Z;
        box.MaxPoint.Vector.W = 1.0f;
        cObjectInterface::getNash()->addnode(nash::kNodeType2, reinterpret_cast<nash::Node*>(segment), box);
        segment = segment->mpNext;
    }
    RailInfo[index] = tRailInfo();
}
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
cRailManNode* cRailManNode::ActiveNode = 0;
#endif

INCLUDE_ASM("object/railmannode", addRail__12cRailManNodeG11tResourceIDi);
#ifdef SKIP_ASM
// Adds a disabled rail to the list, or enables a listed one. The list keeps one slot per disabled rail.
void cRailManNode::addRail(tResourceID railRID, int enable)
{
    if (ActiveNode == 0) {
        new ("RailMan", 0x20000000, 0) cRailManNode(1);
    }
    int slot = -1;
    for (int i = 0; i < 128; i++) {
        if (slot == -1) {
            // An empty slot (the value tRailInfo's constructor sets).
            if (ActiveNode->RailInfo[i].RailRID == tRailInfo().RailRID) {
                slot = i;
            }
        }
        if (ActiveNode->RailInfo[i].RailRID == railRID) {
            slot = i;
            break;
        }
    }
    if (slot != -1) {
        if (ActiveNode->RailInfo[slot].RailRID == railRID) {
            if (!enable) {
                return;
            }
        } else {
            if (enable) {
                return;
            }
        }
        ActiveNode->RailInfo[slot].RailRID = railRID;
        if (enable) {
            ActiveNode->enableRail(slot);
        } else {
            ActiveNode->disableRail(slot);
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__12cRailManNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRailManNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cSortObjNode::writeToReplayFrame(data);
    data->write(reinterpret_cast<const char*>(RailInfo), sizeof(RailInfo));
}
#endif

