#ifndef UI_UIVECTOR_H
#define UI_UIVECTOR_H

// Inline methods have out-of-line copies in _Unknown units (#pragma implementation).
#pragma interface

#include "common.h"
#include "argb.h"
#include "vector.h"

#include "ui/uithing.h"
#include "ui/uianimation.h"

// A drawing vertex (PSP layout). Size 0x30.
struct tBxVertex {
    /* 0x00 */ float u;
    /* 0x04 */ float v;
    /* 0x08 */ float one;
    /* 0x0C */ float pad;
    /* 0x10 */ unsigned int r;
    /* 0x14 */ unsigned int g;
    /* 0x18 */ unsigned int b;
    /* 0x1C */ unsigned int a;
    /* 0x20 */ t4Vector p;
};

// A vector shape's record in the screen data (PSP layout); the triangle list follows it.
struct tUIVector : public tUIBaseObject {
    /* 0x20 */ char mNumVertices;
    /* 0x21 */ char mNumTriangles;
    /* 0x22 */ char mFlags;
    /* 0x23 */ char mPad;
};

// A vector-drawn UI element. Only what decompiled code uses is declared.
class cUIVector : public cUIThing {
public:
    // Out of line at 0x3A64F8 (July 17 .gnu.linkonce.t.__9cUIVector). Declared before tAttrVector: there retail
    // calls the tAttrVector constructor instead of inlining it.
    cUIVector() : cUIThing(0, 0) {}
    // Names from the PSP build. Size 4.
    struct tAttrVector {
        tAttrVector()
        {
            mFill = 0;
            mLoop = 0;
            mNumVertices = 0;
        }

        unsigned int mFill : 1;
        unsigned int mLoop : 1;
        unsigned int mNumTriangles : 15;
        unsigned int mNumVertices : 15;
    };

    cUIVector(cUIScreen* screen, cUIThing* parent);
    ~cUIVector();
    void update(unsigned short ev);
    virtual void render2D(float x, float y);
    virtual void setUIData(tUIBaseObject* data);
    virtual void setColour(const tARGB& colour);
    virtual void setChannelData(unsigned short channel, float value);
    virtual void setChannelDataKCP(unsigned int numChannels, short* data);
    virtual void getSize(t3Vector& size);
    virtual void setSize(const t3Vector& size);
    virtual char getType();

    /* 0x74 */ tAttrVector mAttrVector;
    /* 0x78 */ unsigned char* mpTriangles;
    /* 0x7C */ tARGB* mpVertexColour;
    /* 0x80 */ t3Vector* mpVertexPosition;
    /* 0x84 */ t3Vector* mpVertexPositionRender;
    /* 0x88 */ t2Vector* mpUV;
    /* 0x8C */ tBxVertex* mpVertices;
};

// Inline bodies (their out-of-line copies are in inline/uivector_3A6540).
inline char cUIVector::getType()
{
    return 0x18;
}

#endif /* UI_UIVECTOR_H */
