#ifndef OBJECT_ANIMCOMBO_H
#define OBJECT_ANIMCOMBO_H

#include "common.h"
#include "object/animobject.h"

// The saved state of a blend of two object animations (PSP layout). Size 0x18.
// The saved state of a combo-animated node (PSP names). Size 0x18.
class cAnimComboNodeState {
public:
    /* 0x00 */ float AnimSpeed2;
    /* 0x04 */ float CurrTime2;
    /* 0x08 */ float FromTime2;
    /* 0x0C */ float ToTime2;
    /* 0x10 */ float ComboTime;
    /* 0x14 */ char AnimActive2;
    /* 0x15 */ char AnimComplete2;
    /* 0x16 */ char Stop;
    /* 0x17 */ char StopInPlace;
};

struct tMakeAnimComboData;

// A node blending two object animations. Only what decompiled code uses is declared.
class cAnimComboNode : public cAnimComboNodeState, public cAnimObjectNode {
public:
    cAnimComboNode(int id, tInstanceRecord* instance, const tMakeAnimComboData* data);
    virtual void* getNodeState();
// An animated object node that combines two animations. Only what decompiled code uses is declared.
    cAnimComboNode(const int id, cBxReplayFrame* data);
    virtual ~cAnimComboNode();
    virtual void loseFocus();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    void setComboXform();

    /* 0x84 */ t4Matrix* ComboXform; // PSP 0x80; one per mesh
};

#endif /* OBJECT_ANIMCOMBO_H */
