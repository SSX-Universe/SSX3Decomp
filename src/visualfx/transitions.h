#ifndef VISUALFX_TRANSITIONS_H
#define VISUALFX_TRANSITIONS_H

#pragma interface

#include "common.h"
#include "argb.h"
#include "visualfx/transitionman.h"

// The transition texture's UV rectangle (PSP names, in small data).
extern float gUStart;
extern float gUEnd;
extern float gUWidth;
extern float gVStart;
extern float gVEnd;
extern float gVHeight;

struct tRect;
struct tBxVertex;
// Draws the transition texture over pos (screen units) with the texture rectangle uv, at depth z.
void drawRect(const tRect& pos, const tRect& uv, const tARGB& colour, float z);

// PSP name: fills a vertex at screen position (x, y), its UVs the transition texture's there. The colour is
// scaled to 128, or to 255 for red, green and blue with no texture set.
void InitVertex(tBxVertex& vertex, float x, float y, const tARGB& colour);

// A screen fade in one colour. Only the members used by decompiled code are declared.
class cFade_TObj : public cTransitionObj {
public:
    cFade_TObj(tARGB colour)
        : mColour(colour)
    {
    }
    virtual ~cFade_TObj();
    virtual void Draw(float alpha);

    /* 0x4 */ tARGB mColour; // PSP 0x10
};

// Wipe directions (PSP values).
enum eTransitionHorizontal {
    kHTransitionLeft = -1,
    kHTransitionNone = 0,
    kHTransitionRight = 1,
};

enum eTransitionVertical {
    kVTransitionUp = -1,
    kVTransitionNone = 0,
    kVTransitionDown = 1,
};

// A screen wipe in one colour, sideways or up/down. Size 0x1C (PSP 0x30).
class cWipe_TObj : public cTransitionObj {
public:
    cWipe_TObj(tARGB colour, eTransitionHorizontal hDir, eTransitionVertical vDir);
    virtual ~cWipe_TObj();
    virtual void Draw(float alpha);

    /* 0x04 */ tARGB mColour; // PSP 0x10
    /* 0x14 */ eTransitionHorizontal mHDir;
    /* 0x18 */ eTransitionVertical mVDir;
};

// A circular wipe from a random point on the screen. Size 0x1C (PSP 0x30).
class cCircle_TObj : public cTransitionObj {
public:
    cCircle_TObj(tARGB screenColour);
    cCircle_TObj(tARGB screenColour, float originX, float originY); // not in the PSP build
    virtual ~cCircle_TObj();
    virtual void Draw(float alpha);

    /* 0x04 */ tARGB mScreenColour; // PSP 0x10
    /* 0x14 */ float mOriginX;
    /* 0x18 */ float mOriginY;
};

// Inline bodies (their out-of-line copies are in inline/transitions_2F8030).
inline cFade_TObj::~cFade_TObj()
{
}

// Inline bodies (their out-of-line copies are in inline/transitions_2F80D8).
inline cWipe_TObj::~cWipe_TObj()
{
}

inline cCircle_TObj::~cCircle_TObj()
{
}

#endif /* VISUALFX_TRANSITIONS_H */
