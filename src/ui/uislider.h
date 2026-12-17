#ifndef UI_UISLIDER_H
#define UI_UISLIDER_H

// Inline methods have out-of-line copies in inline/uislider_3A6190 (#pragma implementation).
#pragma interface

#include "common.h"
#include "ui/uithing.h"

// A slider the player moves with left and right. PSP names; only the methods used by decompiled code are
// declared (the destructor isn't: symbol_addrs.txt gives its name to a class in online/lobbyman).
class cUISlider : public cUIThing {
public:
    cUISlider() : cUIThing(0, 0) {}
    cUISlider(cUIScreen* pScreen, cUIThing* pParent) : cUIThing(pScreen, pParent) // PSP name
    {
        mValue = 0;
        mNumValues = 0;
        mStartPixel = 0;
        mBackWidth = 0;
        mpObjBackground = 0;
        mpObjKnob = 0;
    }
    void setBackgroundObject(cUIThing* pObject) { mpObjBackground = pObject; } // PSP name
    void setKnobObject(cUIThing* pObject) { mpObjKnob = pObject; }             // PSP name
    virtual ~cUISlider();
    virtual char getType() { return 0x16; }
    virtual void setUIData(tUIBaseObject* pUIBase);
    virtual bool onInput(const cUIInput* pInput);
    virtual void render2D(float x, float y);

    int getValue() const { return mValue; } // PSP name
    void setValue(int value) { mValue = value; } // PSP name
    void setNumValues(int numValues) { mNumValues = numValues; } // PSP name

    /* 0x74 */ int mValue;
    /* 0x78 */ int mNumValues;
    /* 0x7C */ int mStartPixel;
    /* 0x80 */ int mBackWidth;
    /* 0x84 */ cUIThing* mSliderObj;
    /* 0x88 */ cUIThing* mpObjBackground;
    /* 0x8C */ cUIThing* mpObjKnob;
};

#endif /* UI_UISLIDER_H */
