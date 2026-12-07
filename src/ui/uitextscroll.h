#ifndef UI_UITEXTSCROLL_H
#define UI_UITEXTSCROLL_H

#include "common.h"
#include "argb.h"
#include "ui/uiscreen.h"
#include "ui/uiengine.h"
#include "ui/uitext.h"
#include "ui/uimenu.h"

class cFont;

// A scrolling block of text lines. Only the methods used by decompiled code are declared.
// A text scroll's data in a screen file (PSP name and layout). Size 0x2C.
struct tUITextScroll : public tUIBaseObject {
    /* 0x20 */ unsigned char mFontID;
    /* 0x21 */ unsigned char mTextFlags; // bit 0: shadow
    /* 0x22 */ unsigned char mNumItems;
    /* 0x23 */ unsigned char mPad1_tUITextScroll;
    /* 0x24 */ unsigned int mStringID;
    /* 0x28 */ tUIARGB mSColour;
};

class cUITextScroll : public cUIThing {
public:
    cUITextScroll(cUIScreen* screen, cUIThing* parent);
    virtual ~cUITextScroll();
    void addUnicodeStringByID(unsigned int stringID);
    void addAsciiString(const char* text);
    void setAsciiString(const char* text);
    void deleteLineByIndex(int index);
    unsigned short* getStringByIndex(int index); // PSP name; out of line in an _Unknown unit
    virtual void updateLocale();
    virtual void setUIData(tUIBaseObject* data);
    void setFontIndex(unsigned char font);
    bool isUnicode() const;
    void setShadowColour(tARGB* colour);
    cFont* getFont();
    void setInputMap(char map);
    void clearBuffer();
    unsigned short allocLine();
    void addUnicodeString(const unsigned short* text);
    void setUnicodeStringWrap(const unsigned short* text);
    void addUnicodeStringWrap(const unsigned short* text);

    // PSP names. One byte; the next member starts at 0x78.
    struct tAttrTextScroll {
        tAttrTextScroll()
        {
            mMode = 0;
            mShadow = 0;
            mUnicode = 0;
            mStaticColour = 0;
        }

        unsigned char mMode : 1; // set for the chat window
        unsigned char mFont : 2;
        unsigned char mShadow : 1;
        unsigned char mUnicode : 1;
        unsigned char mStaticColour : 1;
    };

    // PSP inlines.
    bool isChatWindowMode() const { return mAttrTextScroll.mMode; }
    bool hasShadow() const { return mAttrTextScroll.mShadow; }
    virtual bool onInput(const cUIInput* input);
    virtual void render2D(float x, float y);
    // The class's own slots, in retail vtable order (0x494278).
    virtual char getType();
    virtual void setShadow(bool shadow);
    virtual void setUnicode(bool unicode);

    /* 0x74 */ tAttrTextScroll mAttrTextScroll;
    /* 0x78 */ tARGB mShadowColour;
    /* 0x88 */ char mInputMap[4]; // the keys that scroll up and down come first
    /* 0x8C */ cList mList; // PSP name
    /* 0xA8 */ tARGB mSelectedColour; // the chat window's selected line
    /* 0xB8 */ cUIScrollBar* mpScrollBar;
    /* 0xBC */ unsigned short** mpLineOffset; // 0xD4 in the PSP build
    /* 0xC0 */ unsigned int mStringID; // 0xD8 in the PSP build
    /* 0xC4 */ unsigned short mSelectedIndex;
    /* 0xC6 */ unsigned short mLinesOffset;
    /* 0xC8 */ unsigned short mLineSize;
    /* 0xCC */ float mPixelOffset; // added to each line's y
};

#endif /* UI_UITEXTSCROLL_H */
