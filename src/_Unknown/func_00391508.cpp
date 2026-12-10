#include "common.h"
#include "argb.h"
#include "vector.h"

// The font object the text renderer draws with (PSP layout, size 0x90; only what its default constructor sets is
// declared here).
class cFont {
public:
    cFont();

    /* 0x00 */ int NumGlyphs;
    /* 0x04 */ void* Glyphs;
    /* 0x08 */ void* MissingGlyph;
    /* 0x0C */ int FirstCode;
    /* 0x10 */ int LastLinearCode;
    /* 0x14 */ int MaxCharHeight;
    /* 0x18 */ t2Vector Offset;
    /* 0x20 */ t2Vector UVScale;
    /* 0x28 */ t2Vector ShadowOffset;
    /* 0x30 */ t2Vector BaseScale;
    /* 0x38 */ t2Vector Scale;
    /* 0x40 */ tARGB Color;
    /* 0x50 */ tARGB ShadowColor;
    /* 0x60 */ int TextureID;
    /* 0x64 */ char FontName[32];
};

INCLUDE_ASM("_Unknown/func_00391508", __5cFont);
#ifdef SKIP_ASM
// Sets the font to its defaults without loading anything: no glyphs, no shadow offset, a scale of 1, white text,
// a black shadow and no texture. Offset and UVScale stay as they are. Nothing in retail calls it out of line.
cFont::cFont()
{
    ShadowOffset = t2Vector(0.0f, 0.0f);
    BaseScale = t2Vector(1.0f, 1.0f);
    Scale = BaseScale;
    {
        tARGB allOnes;
        allOnes.A = 1.0f;
        allOnes.R = 1.0f;
        allOnes.G = 1.0f;
        allOnes.B = 1.0f;
        Color = allOnes;
    }
    ShadowColor = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
    TextureID = -1;
    NumGlyphs = 0;
    Glyphs = 0;
    MissingGlyph = 0;
    MaxCharHeight = 0;
    FirstCode = 0;
    LastLinearCode = 0;
    FontName[0] = 0;
}
#endif
