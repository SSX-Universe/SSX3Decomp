#ifndef UI_UIVECTOR_H
#define UI_UIVECTOR_H

#include "common.h"

#include "ui/uithing.h"
#include "ui/uianimation.h"

struct tBxVertex;

// A vector-drawn UI element. Only what decompiled code uses is declared.
class cUIVector : public cUIThing {
public:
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

    /* 0x74 */ tAttrVector mAttrVector;
    /* 0x78 */ unsigned char* mpTriangles;
    /* 0x7C */ tARGB* mpVertexColour;
    /* 0x80 */ t3Vector* mpVertexPosition;
    /* 0x84 */ t3Vector* mpVertexPositionRender;
    /* 0x88 */ t2Vector* mpUV;
    /* 0x8C */ tBxVertex* mpVertices;
};

#endif /* UI_UIVECTOR_H */
