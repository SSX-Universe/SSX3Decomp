#ifndef FE_FESTATENETHELPPOPUP_H
#define FE_FESTATENETHELPPOPUP_H

#pragma interface

#include "common.h"
#include "ui/uistate.h"

class cUIText;
class cUIIcon;

// The online help popup. Only what decompiled code uses is declared.
class cFEStateNetHelpPopup : public cUIState {
public:
    cFEStateNetHelpPopup();
    virtual ~cFEStateNetHelpPopup();
    cFEStateNetHelpPopup(cUIEngine* engine, cUIState* parentState); // allocation tag "cFEStateNetHelpPopup", 0x140 bytes
    virtual void onCreateScreen();
    virtual bool onGainTransition(bool firstTime);
    virtual bool onLoseTransition();
    virtual bool onInputBegin(cUIInput* input);
    virtual void onUpdate();
    virtual void onWidgetCreate(cUIThing* widget);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual int handleEvent(int event, void* data);

    // The button pictures an option line can show (PSP names and values; the PS2's onWidgetCreate files the icon
    // widgets under the same indices: "xselect", "ps2triangle", "ps2circle", "updownarrows", "leftrightarrows",
    // "ps2r1", "ps2l1", "ps2sel", "actrl").
    enum eHelpObjectType {
        eHelpObjectType_Invalid = -1,
        eHelpObjectType_X = 0,
        eHelpObjectType_Tri = 1,
        eHelpObjectType_Circle = 2,
        eHelpObjectType_VArrows = 3,
        eHelpObjectType_HArrows = 4,
        eHelpObjectType_R1 = 5,
        eHelpObjectType_L1 = 6,
        eHelpObjectType_Sel = 7,
        eHelpObjectType_Analog = 8,
        eHelpObjectType_Count = 9,
    };

    // PSP names and layout.
    // PSP names; out of line in retail.
    // An option line and its button picture (an eHelpObjectType).
    void setOption(int index, unsigned int stringID, int object);
    void setNumHelpOptions(int numOptions);
    void setDescription(int index, unsigned int stringID); // a line of the description
    void setScreenName(unsigned int stringID);
    void setBottomText(unsigned int stringID);
    // PSP names; the PSP's are bool, the PS2 copies pass the int member straight through.
    void setReferEventsToParent(int refer);
    int getReferEventsToParent();
    // Empties the screen name, description, bottom text and options (PSP name; the body clears those members).
    void clear();
    // Joins the description lines into one string for mpDescription (PSP name).
    void createAndSetDescriptionString();

    /* 0x048 */ int miNumOptions;
    /* 0x04C */ int miReleasedCount;
    /* 0x050 */ int mbReferEventsToParent; // set to 1 by cFEStateNet::onWidgetEvent
    /* 0x054 */ unsigned int muiScreenName;
    /* 0x058 */ unsigned int muiDescription[3];
    /* 0x064 */ unsigned int muiBottomText;
    /* 0x068 */ unsigned int muiOptions[7];
    /* 0x084 */ int meObject[9]; // eHelpObjectType in the PSP build
    /* 0x0A8 */ cUIText* mpScreenName;
    /* 0x0AC */ cUIText* mpDescription;
    /* 0x0B0 */ cUIText* mpBottom;
    /* 0x0B4 */ cUIText* mpOptions[7];
    /* 0x0D0 */ cUIIcon* mpObject[eHelpObjectType_Count];
    // PSP name and count; the element type is inferred. The PSP element is t3Vector (class 0x148), but the PS2
    // allocation is 0x140, so the seven elements (built with an empty constructor) are at most 10 bytes each.
    /* 0x0F4 */ t2Vector mtObjectInitialPos[7];
    /* 0x12C */ char Unknown12C[0x14]; // not used by any decompiled code yet; size 0x140
};


// Out-of-line copies in inline/festatenethelppopup_1DF900 (#pragma implementation).

inline cFEStateNetHelpPopup::cFEStateNetHelpPopup() : cUIState(0)
{
}

inline cFEStateNetHelpPopup::~cFEStateNetHelpPopup()
{
}

inline bool cFEStateNetHelpPopup::onLoseTransition()
{
    return true;
}

inline void cFEStateNetHelpPopup::setScreenName(unsigned int stringID)
{
    muiScreenName = stringID;
}

inline void cFEStateNetHelpPopup::setBottomText(unsigned int stringID)
{
    muiBottomText = stringID;
}

inline void cFEStateNetHelpPopup::setReferEventsToParent(int refer)
{
    mbReferEventsToParent = refer;
}

inline int cFEStateNetHelpPopup::getReferEventsToParent()
{
    return mbReferEventsToParent;
}

#endif /* FE_FESTATENETHELPPOPUP_H */
