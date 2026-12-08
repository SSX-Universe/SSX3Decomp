#ifndef UI_UIPROGRESS_H
#define UI_UIPROGRESS_H

#include "common.h"
#include "ui/uithing.h"

// A progress bar. PSP names; the PS2 cUIThing is 0xC smaller than the PSP one.
class cUIProgress : public cUIThing {
public:
    cUIProgress();
    cUIProgress(cUIScreen* screen, cUIThing* parent); // PSP name
    void setBackgroundObject(cUIThing* object); // PSP name
    void setKnobObject(cUIThing* object);       // PSP name
    int getValue();                             // descriptive name
    void setNumValues(int numValues);           // descriptive name
    virtual ~cUIProgress();
    virtual char getType();
    virtual void setUIData(tUIBaseObject* data);
    virtual void render2D(float x, float y);
    virtual void update(unsigned short frame);
    // Stretches the knob to value out of mNumValues.
    void setValue(int value);

    /* 0x74 */ cUIThing* mpObjBackground;
    /* 0x78 */ cUIThing* mpObjKnob;
    /* 0x7C */ int mValue;
    /* 0x80 */ int mNumValues;
    /* 0x84 */ int mBackWidth;
};

#endif /* UI_UIPROGRESS_H */
