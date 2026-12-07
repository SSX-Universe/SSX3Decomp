#ifndef UI_UIPAIR_H
#define UI_UIPAIR_H

#include "common.h"
#include "ui/uithing.h"
#include "ui/uisound.h"

// The sound interface used when the engine has none (no source name).
extern cUISoundInterface D_004A5A58;

// A widget that pairs an entry with a value widget (PSP: base cUIThing, size 0x90; the July 17 prototype has its
// vtable and accessors). Only what decompiled code uses is declared.
class cUIPair : public cUIThing {
public:
    // Two flag bytes; the constructor keeps only their top two bits. Not in the PSP debug info, so the
    // names are descriptive.
    struct tAttrPair {
        tAttrPair();

        /* 0x0 */ unsigned char m_ucFlags1;
        /* 0x1 */ unsigned char m_ucFlags2;
    };

    virtual ~cUIPair();
    virtual char getType();
    virtual void* traverseFlat(cListOperator* op);
    virtual void* traverseRecurse(cListOperator* op);
    virtual void setActive(bool active);
    virtual void setFocus(bool focus);
    virtual void setVisible(bool visible);
    virtual void setUIData(tUIBaseObject* data);
    virtual bool onInput(const cUIInput* input);
    virtual void updateLocale();
    virtual void render2D(float x, float y);
    virtual void update(unsigned short FrameNum);
    void destroyPair();

    /* 0x74 */ tAttrPair mAttrPair;
    /* 0x78 */ cUIThing* mpEntry;
    /* 0x7C */ cUIThing* mpWidget;
};

#endif /* UI_UIPAIR_H */
