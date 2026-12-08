#ifndef UI_UISLIDER_H
#define UI_UISLIDER_H

#include "common.h"
#include "ui/uithing.h"

// A slider the player moves with left and right. PSP names; only the methods used by decompiled code are
// declared (the destructor isn't: symbol_addrs.txt gives its name to a class in online/lobbyman).
class cUISlider : public cUIThing {
public:
    cUISlider();
    cUISlider(cUIScreen* screen, cUIThing* parent); // PSP name
    void setBackgroundObject(cUIThing* object); // PSP name
    void setKnobObject(cUIThing* object);       // PSP name
    virtual ~cUISlider();
    virtual char getType();
    virtual void setUIData(tUIBaseObject* data);
    virtual bool onInput(const cUIInput* input);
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
