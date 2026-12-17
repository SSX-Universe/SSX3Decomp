#ifndef UI_UIPROGRESS_H
#define UI_UIPROGRESS_H

#pragma interface

#include "common.h"
#include "ui/uithing.h"

// A progress bar. PSP names; the PS2 cUIThing is 0xC smaller than the PSP one.
class cUIProgress : public cUIThing {
public:
    cUIProgress();
    cUIProgress(cUIScreen* pScreen, cUIThing* pParent); // PSP name
    void setBackgroundObject(cUIThing* pObject); // PSP name
    void setKnobObject(cUIThing* pObject);       // PSP name
    int getValue() const { return mValue; }     // July 17 name
    void setNumValues(int numValues);           // descriptive name
    virtual ~cUIProgress();
    virtual char getType();
    virtual void setUIData(tUIBaseObject* pUIBase);
    virtual void render2D(float x, float y);
    virtual void update(unsigned short FrameNum);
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

inline cUIProgress::cUIProgress(cUIScreen* pScreen, cUIThing* pParent) : cUIThing(pScreen, pParent)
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

inline void cUIProgress::setBackgroundObject(cUIThing* pObject)
{
    mpObjBackground = pObject;
}

inline void cUIProgress::setKnobObject(cUIThing* pObject)
{
    mpObjKnob = pObject;
}

// Inline bodies (their out-of-line copies are in inline/uiprogress_3A6188).
inline void cUIProgress::setNumValues(int numValues)
{
    mNumValues = numValues;
}

#endif /* UI_UIPROGRESS_H */
