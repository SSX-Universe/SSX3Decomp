#ifndef UI_UIPROGRESS_H
#define UI_UIPROGRESS_H

#pragma interface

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

// Inline bodies (their out-of-line copies are in inline/uiprogress_3A60E0).
inline cUIProgress::cUIProgress() : cUIThing(0, 0)
{
}

inline cUIProgress::cUIProgress(cUIScreen* screen, cUIThing* parent) : cUIThing(screen, parent)
{
    mpObjBackground = 0;
    mpObjKnob = 0;
    mValue = 0;
    mNumValues = 0;
    mBackWidth = 0;
}

inline char cUIProgress::getType()
{
    return 0x19;
}

inline void cUIProgress::setBackgroundObject(cUIThing* object)
{
    mpObjBackground = object;
}

inline void cUIProgress::setKnobObject(cUIThing* object)
{
    mpObjKnob = object;
}

// Inline bodies (their out-of-line copies are in inline/uiprogress_3A6188).
inline void cUIProgress::setNumValues(int numValues)
{
    mNumValues = numValues;
}

#endif /* UI_UIPROGRESS_H */
