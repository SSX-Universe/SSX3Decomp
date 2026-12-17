#ifndef OBJECT_RAILMANNODE_H
#define OBJECT_RAILMANNODE_H

#pragma interface

#include "common.h"
#include "object/objnode.h"
#include "wscript/wscriptman.h"

// One rail the rail manager tracks (PSP layout). Size 0x4.
struct tRailInfo {
    tRailInfo() { RailRID.m_uiRID = 0xFFFFFFFF; }

    /* 0x0 */ tResourceID RailRID;
};

// Keeps the rails of the loaded sections (PSP layout, 4 bytes later on the PS2 because of cSortObjNode).
// Only what decompiled code uses is declared.
class cRailManNode : public cSortObjNode {
public:
    cRailManNode(const int bucket);
    cRailManNode(const int bucket, cBxReplayFrame* data);
    virtual ~cRailManNode();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual unsigned int getSectionId();
    void enableRail(int index);
    void disableRail(int index);
    static void addRail(tResourceID railRID, int enable);
    static void unloadSection(unsigned int sectionId);

    /* 0x18 */ tRailInfo RailInfo[128];

    static cRailManNode* ActiveNode;
};

// Inline bodies (their out-of-line copies are in inline/railmannode_361D78).
inline unsigned int cRailManNode::getSectionId()
{
    return 0xFFFFFFFF;
}

#endif /* OBJECT_RAILMANNODE_H */
