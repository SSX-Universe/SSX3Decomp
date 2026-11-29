#ifndef FE_TEXTPICTLINE_H
#define FE_TEXTPICTLINE_H

#include "common.h"
#include "vector.h"

class cFont;

// PSP name and layout.
struct tTextPictElemSpec {
    /* 0x0 */ float width;
    /* 0x4 */ char Unknown004[0x4];
};

// A line of text with inline pictures (PSP name and layout). Size 0x14C.
struct tTextPictLine {
    /* 0x000 */ float width;
    /* 0x004 */ float height;
    /* 0x008 */ cFont* pFont;
    /* 0x00C */ float fontOffsetY;
    /* 0x010 */ t2Vector fontScaleBase;
    /* 0x018 */ int numElems;
    /* 0x01C */ tTextPictElemSpec elems[6];
    /* 0x04C */ unsigned short text[128];
};

void splitTextPictLine(tTextPictLine* line);
void makeTextPictLine(tTextPictLine* line, const unsigned short* text, cFont* font, const t2Vector& fontScale);

#endif /* FE_TEXTPICTLINE_H */
