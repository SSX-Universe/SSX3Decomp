#ifndef FE_FESTATENETHELPPOPUP_H
#define FE_FESTATENETHELPPOPUP_H

#include "common.h"
#include "ui/uistate.h"

class cUIText;
class cUIIcon;

// The online help popup. Only what decompiled code uses is declared.
class cFEStateNetHelpPopup : public cUIState {
public:
    virtual ~cFEStateNetHelpPopup();
    cFEStateNetHelpPopup(cUIEngine* engine, cUIState* parentState); // allocation tag "cFEStateNetHelpPopup", 0x140 bytes
    virtual void onCreateScreen();
    virtual bool onLoseTransition();
    virtual bool onInputBegin(cUIInput* input);
    virtual void onUpdate();
    virtual void onWidgetCreate(cUIThing* widget);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual int handleEvent(int event, void* data);

    // PSP names and layout.
    // Unnamed setters (kept out of line in retail).
    void func_001DA510(int index, unsigned int stringID, int object); // an option line and its button picture
    void func_001DA528(int numOptions);
    void func_001DA530(int index, unsigned int stringID); // a line of the description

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
    /* 0x0D0 */ cUIIcon* mpObject[9];
    /* 0x0F4 */ char Unknown0F4[0x4C]; // size 0x140 (the allocation)
};

#endif /* FE_FESTATENETHELPPOPUP_H */
