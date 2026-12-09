#ifndef FE_TEXTPICTLINE_H
#define FE_TEXTPICTLINE_H

#include "common.h"
#include "vector.h"

class cFont;

// A picture that "@name" in a line stands for; no source name. Size 0x24.
struct tUnknownTextPict {
    /* 0x00 */ unsigned int hashName; // 0 ends the table
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int texId; // texture id for the draw state
    /* 0x0C */ float width;
    /* 0x10 */ float height;
    /* 0x14 */ t2Vector uv0; // top left (onCreateScreen copies the texture element's left and top)
    /* 0x1C */ t2Vector uv1; // bottom right
};

extern tUnknownTextPict gTextPictDB[];

// PSP name and layout. Even elements are runs of text and odd ones pictures.
struct tTextPictElemSpec {
    /* 0x0 */ float width;
    /* 0x4 */ union {
        unsigned short* text;
        const tUnknownTextPict* pict;
    };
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
void makeTextPictLine(tTextPictLine* line, const char* text, cFont* font, const t2Vector& fontScale);
void makeTextPictLine(tTextPictLine* line, const unsigned short* text, cFont* font, const t2Vector& fontScale);
// Draws the line at pos with the given scale and colour; alignX and alignY are the tHUDDef pivots (PSP name and
// signature).
struct tARGB;
void drawTextPictLine(tTextPictLine* line, t2Vector pos, const t2Vector& scale, const tARGB& colour, int alignX,
                      int alignY);

#endif /* FE_TEXTPICTLINE_H */
