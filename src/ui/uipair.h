#ifndef UI_UIPAIR_H
#define UI_UIPAIR_H

// Inline methods have out-of-line copies in inline/uipair_3A5420 (#pragma implementation).
#pragma interface

#include "common.h"
#include "ui/uithing.h"
#include "ui/uisound.h"

// The sound interface used when the engine has none (no source name).
extern cUISoundInterface gUISoundNull;

// A widget that pairs an entry with a value widget (PSP: base cUIThing, size 0x90; the July 17 prototype has its
// vtable and accessors). Only what decompiled code uses is declared.
class cUIPair : public cUIThing {
public:
    // Two flag bytes; the constructor keeps only their top two bits. Not in the PSP debug info, so the
    // names are descriptive.
    // The constructor is defined after cUIPair, so the cUIPair constructor calls it (as retail does) instead of
    // inlining it.
    struct tAttrPair {
        tAttrPair();

        /* 0x0 */ unsigned char m_ucFlags1;
        /* 0x1 */ unsigned char m_ucFlags2;
    };

    cUIPair() : cUIThing(0, 0) {}                       // PSP name
    cUIPair(cUIScreen* pScreen, cUIThing* parent) : cUIThing(pScreen, parent) // PSP name
    {
        mpEntry = 0;
        mpWidget = 0;
        mAttr.mActive = 1;
    }
    virtual ~cUIPair() { destroyPair(); }
    virtual char getType() { return 0x15; }
    virtual void* traverseFlat(cListOperator* pOperator);
    virtual void* traverseRecurse(cListOperator* pOperator);
    virtual void setActive(bool active);
    virtual void setFocus(bool focus);
    virtual void setVisible(bool visible);
    virtual void setUIData(tUIBaseObject* pUIBase);
    virtual bool onInput(const cUIInput* pInput);
    virtual void updateLocale();
    virtual void render2D(float x, float y);
    virtual void update(unsigned short FrameNum);
    void destroyPair();
    // PSP names. Setting a new entry or widget deletes the old one.
    cUIThing* getEntry() { return mpEntry; }
    void setEntry(cUIThing* pWidget)
    {
        if (mpEntry) {
            delete mpEntry;
        }
        mpEntry = pWidget;
    }
    cUIThing* getWidget() { return mpWidget; }
    void setWidget(cUIThing* pWidget)
    {
        if (mpWidget) {
            delete mpWidget;
        }
        mpWidget = pWidget;
    }

    /* 0x74 */ tAttrPair mAttrPair;
    /* 0x78 */ cUIThing* mpEntry;
    /* 0x7C */ cUIThing* mpWidget;
};

inline cUIPair::tAttrPair::tAttrPair()
{
    unsigned char flags2 = m_ucFlags2 & 0xC0;
    unsigned char flags1 = m_ucFlags1 & 0xC0;
    m_ucFlags1 = flags1;
    m_ucFlags2 = flags2;
}

#endif /* UI_UIPAIR_H */
