#ifndef FE_FESTATENETBASE_H
#define FE_FESTATENETBASE_H

#include "common.h"
#include "fe/festate.h"
#include "bx/bxstring.h"

class cUIThing;
class cScreenPopup;
class cTextureElement;
class cUIText;

// The base class of the online front-end screens (retail vtable 0x0046B808; 0x0046B6F8 is an intermediate class).
// Named from the July 17 prototype, whose cFEStateNet constructor (0x001D6890 there, vtable _vt$11cFEStateNet) has
// the same shape (list link, then a 0xC-byte allocation into the last member) and whose cFEStateOnlineMainMenu derives
// from it directly. That build also has inline getFEPath() and isProcessingEvents() const.
// Size 0x6D0; only what decompiled code uses is declared.
class cFEStateNet : public cFEState {
protected:
    // For the derived classes whose constructors aren't declared yet.
    cFEStateNet() {}

public:
    // True on the online path (D_004A1A70 == 1).
    bool fePathIsOnline();
    cFEStateNet(cUIEngine* engine, cUIState* parentState);
    virtual ~cFEStateNet();
    virtual void onCreateScreen();
    virtual void onGainFocus(cUIState* state);
    virtual void onUpdate();
    virtual void onPopupEvent(cUIState* state, unsigned int event);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual int handleEvent(int event, void* data);
    // The base's own slots after cUIState's (0xCC-0x104). updateSkip comes from the derived screens' sibling
    // vtables (reward galleries); treat that name as unconfirmed.
    virtual void func_001DE868(cUIState* popup); // onWidgetEvent passes its help popup
    virtual void func_001A89B0();
    virtual void func_001AAB68(); // screen set-up (named getTextureElement from reward-gallery vtables before; the body disagrees)
    virtual void func_001AA9B0(); // screen set-up (likewise named allocRewards before)
    // True here, false on the Blank screen and the DNAS error screen; updateSkip picks the buddy presence from it.
    virtual bool func_001DE870();
    virtual void func_001DE8A8();
    virtual int func_001A8E40(int event, void* data); // the events common to the online screens (0xDC-0x116)
    virtual void updateSkip();
    // Pushes popup onto the state stack from the bottom state of this one's parent chain.
    bool func_001A8A40(cUIState* popup);
    // The state's popup (allocation tag "createPopup"): made on first use, otherwise its info is cleared.
    cScreenPopup* createPopup();
    // onPopupEvent's handlers (unnamed): func_001A94E0 for the popup in Unknown69C, the others by popup id
    // (miMiscData 0x832-0x83E), func_001A93D0 for any other.
    void func_001A94E0(cUIState* state, unsigned int event);
    void func_001A9438(cUIState* state, unsigned int event);
    void func_001A9268(cUIState* state, unsigned int event);
    void func_001A92D8(cUIState* state, unsigned int event);
    void func_001A9578(cUIState* state, unsigned int event);
    void func_001A9638(cUIState* state, unsigned int event);
    void func_001A9668(cUIState* state, unsigned int event);
    void func_001A9710(cUIState* state, unsigned int event);
    void func_001A93D0(cUIState* state, unsigned int event);
    // Writes one '*' per character of text (at least one space) into Unknown05C (unnamed).
    void func_001A98B8(const char* text);
    void func_001A9930(); // unnamed
    // Open a keyboard popup (stored in Unknown69C) that edits input for target, under the given title (unnamed).
    void func_001A9090(cUIText* target, const char* title, const char* input, bool password, int miscData,
                       int maxChars);
    void func_001A90F0(cUIText* target, const unsigned short* title, const char* input, bool password, int miscData,
                       int maxChars);
    void func_001A9150(cUIText* target, unsigned int titleID, const char* input, bool password, int miscData,
                       int maxChars);
    void func_001A91B0(cUIText* target, bool password, int miscData, int maxChars);
    // Pushes popup on the UI stack, or redraws it if it is already showing (unnamed).
    void func_001A9BC0(cScreenPopup* popup);

    /* 0x048 */ int Unknown48; // set to 1 by onGainFocus
    /* 0x04C */ char Unknown04C[0x10];
    /* 0x05C */ char Unknown05C[0x40]; // the last string func_001A98B8 masked
    /* 0x09C */ char Unknown09C[0x600];
    /* 0x69C */ cUIState* Unknown69C; // a popup whose events go to func_001A94E0
    /* 0x6A0 */ cScreenPopup* mPopup; // made on first use by createPopup
    /* 0x6A4 */ cUIText* Unknown6A4; // the text the account screens type into
    /* 0x6A8 */ int Unknown6A8; // cleared by the derived screens' constructors
    /* 0x6AC */ char Unknown6AC[0x24];
};

// Empty in retail; in the festatenetaccount unit.
void func_001A94D8();

// An online screen between cFEStateNet and cUnknownFEStateNet4687D0 (retail vtable 0x0046B6F8, constructor
// 0x001ABF70; no source name). It shows the "Blank" screen and overrides func_001DE870 and updateSkip.
class cUnknownFEStateNet46B6F8 : public cFEStateNet {
protected:
    cUnknownFEStateNet46B6F8() {} // for the derived classes whose constructors aren't declared yet

public:
    cUnknownFEStateNet46B6F8(cUIEngine* engine, cUIState* parentState);
    virtual ~cUnknownFEStateNet46B6F8();
    virtual void onCreateScreen();
    virtual bool func_001DE870();
    virtual void updateSkip();
};

// Cleared by the challenge popup's constructor; nonzero keeps func_001A9578 out of the chat room (unnamed global).
extern int D_004A4E88;

#endif /* FE_FESTATENETBASE_H */
