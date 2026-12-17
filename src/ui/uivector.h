#ifndef UI_UIVECTOR_H
#define UI_UIVECTOR_H

// Inline methods have out-of-line copies in src/inline units (#pragma implementation).
#pragma interface

#include "common.h"
#include "argb.h"
#include "vector.h"

#include "ui/uithing.h"
#include "ui/uianimation.h"

#include "bx/bxvertex.h"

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

    cUIVector(cUIScreen* pScreen, cUIThing* pParent);
    ~cUIVector();
    void update(unsigned short FrameNum);
    virtual void render2D(float x, float y);
    virtual void setUIData(tUIBaseObject* pUIBase);
    virtual void setColour(const tARGB& colour);
    virtual void setChannelData(unsigned short channel, float data);
    virtual void setChannelDataKCP(unsigned int NumChannels, short* pPtr);
    virtual void getSize(t3Vector& Size);
    virtual void setSize(const t3Vector& vec);
    virtual char getType();

    /* 0x74 */ tAttrVector mAttrVector;
    /* 0x78 */ unsigned char* mpTriangles;
    /* 0x7C */ tARGB* mpVertexColour;
    /* 0x80 */ t3Vector* mpVertexPosition;
    /* 0x84 */ t3Vector* mpVertexPositionRender;
    /* 0x88 */ t2Vector* mpUV;
    /* 0x8C */ tBxVertex* mpVertices;
};

// Inline bodies (their out-of-line copies are in inline/uivector_3A64F8).
inline char cUIVector::getType()
{
    return 0x18;
}

#endif /* UI_UIVECTOR_H */
