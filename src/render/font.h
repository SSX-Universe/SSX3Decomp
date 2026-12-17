#ifndef RENDER_FONT_H
#define RENDER_FONT_H

#pragma interface

#include "common.h"
#include "vector.h"
#include "argb.h"

struct tRect;
struct SHAPE;

// One character of a font texture. Size 0xC.
struct tGlyph {
    /* 0x0 */ unsigned short code;
    /* 0x2 */ unsigned char width;
    /* 0x3 */ unsigned char height;
    /* 0x4 */ unsigned short u;
    /* 0x6 */ unsigned short v;
    /* 0x8 */ signed char advance;
    /* 0x9 */ signed char xoffset;
    /* 0xA */ signed char yoffset;
    /* 0xB */ unsigned char pad;
};

// The header of a font file in memory; no source name. Only the fields linkFont reads are declared.
struct tFontFile {
    /* 0x00 */ char Unknown00[0xA];
    /* 0x0A */ short NumGlyphs;
    /* 0x0C */ char Unknown0C[0x4];
    /* 0x10 */ signed char OffsetX;
    /* 0x11 */ signed char OffsetY;
    /* 0x12 */ char Unknown12[0x2];
    /* 0x14 */ int GlyphTableOffset;
    /* 0x18 */ char Unknown18[0x4];
    /* 0x1C */ int ShapeOffset;
};

// A bitmap font. Size 0x90; layout from the PSP debug info, matching the PS2 code.
class cFont {
public:
    cFont();
    cFont(const char* fileName, int memFlags);
    ~cFont();
    void purge();
    void loadFont(const char* name, int memtype);
    void linkFont(const char* data, int memtype);
    void downloadTexture(const SHAPE* shape);
    void text(float x, float y, const char* str);
    void text(float x, float y, const unsigned short* str);
    void vtextf(float x, float y, const char* fmt, char* va);
    void textf(float x, float y, const char* format, ...);
    // Unnamed: the same body as textf(x, y, format, ...), emitted a second time (inline/font_1DC990).
    void func_001DC990(float x, float y, const char* format, ...);
    void textf(float x, float y, float sx, float sy, const char* fmt, ...);
    void centertext(float x, float y, const char* str);
    void centertext(float x, float y, const unsigned short* str);
    // Copy the part of str that fits in width at scale into dest (max characters, breaking after a whole word) and
    // return where the rest starts, or 0 when it all fits. Parameter order from the PSP map:
    // textSmartLimit(float, const char*, float, char*, int) const.
    const char* textSmartLimit(float sx, const char* str, float maxWidth, char* pTextLimited, int textLimitedCharsMax) const;
    const unsigned short* textSmartLimit(float sx, const unsigned short* str, float maxWidth, unsigned short* pTextLimited,
                                         int textLimitedCharsMax) const;
    // At the current x scale (a PSP inline).
    const char* textSmartLimit(const char* str, float maxWidth, char* pTextLimited, int textLimitedCharsMax) const
    {
        return textSmartLimit(Scale.Vector.X, str, maxWidth, pTextLimited, textLimitedCharsMax);
    }
    void vcentertextf(float x, float y, const char* fmt, char* va);
    void centertextf(float x, float y, const char* fmt, ...);
    void righttext(float x, float y, const char* str);
    void righttext(float x, float y, const unsigned short* str);
    void vrighttextf(float x, float y, const char* fmt, char* va);
    void righttextf(float x, float y, const char* fmt, ...);
    // Width of str drawn at the given scale; fills rect with its bounds if rect isn't null.
    float textExtent(float sx, float sy, const char* str, tRect* rect, bool addCharAdvanceOnEnd) const;
    float textExtent(float sx, float sy, const unsigned short* str, tRect* rect, bool addCharAdvanceOnEnd) const;
    float textExtent(const char* str, tRect* rect, bool shadow) const
    {
        return textExtent(Scale.Vector.X, Scale.Vector.Y, str, rect, shadow);
    }
    float textExtent(const unsigned short* str, tRect* rect, bool shadow) const
    {
        return textExtent(Scale.Vector.X, Scale.Vector.Y, str, rect, shadow);
    }
    void setShadowOffset(const t2Vector& offset) { ShadowOffset = offset; }
    void clearShadowOffset() { setShadowOffset(t2Vector(0.0f, 0.0f)); }
    int getTextureID() const { return TextureID; }
    float getMaxCharHeight() const { return MaxCharHeight * BaseScale.Vector.Y; }
    float charAdvance(char c) const;
    float charAdvance(unsigned short c) const;
    // Codes up to LastLinearCode index Glyphs directly; the rest are sorted and binary searched.
    const tGlyph* findChar(int c) const
    {
        if (c < FirstCode) {
            return 0;
        }
        if (c <= LastLinearCode) {
            return Glyphs + c - FirstCode;
        }
        int low = LastLinearCode - FirstCode;
        int high = NumGlyphs;
        do {
            int mid = (low + high) >> 1;
            const tGlyph* glyph = &Glyphs[mid];
            if (c == glyph->code) {
                return glyph;
            }
            if (c < glyph->code) {
                high = mid;
            } else {
                low = mid + 1;
            }
        } while (low < high);
        return MissingGlyph;
    }
    // The scale set on top of the font's own (PSP name; out of line in the PSP build).
    t2Vector getScale() const { return t2Vector(Scale.Vector.X / BaseScale.Vector.X, Scale.Vector.Y / BaseScale.Vector.Y); }
    void setColor(const tARGB& colour) { Color = colour; }
    void clearScale() { Scale = BaseScale; } // PSP name
    void setScale(float x, float y)
    {
        Scale.Vector.X = BaseScale.Vector.X * x;
        Scale.Vector.Y = BaseScale.Vector.Y * y;
    }
    void setScale(const t2Vector& scale)
    {
        Scale.Vector.X = BaseScale.Vector.X * scale.Vector.X;
        Scale.Vector.Y = BaseScale.Vector.Y * scale.Vector.Y;
    }

    /* 0x00 */ int NumGlyphs;
    /* 0x04 */ tGlyph* Glyphs;
    /* 0x08 */ tGlyph* MissingGlyph;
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


// Out-of-line copies in inline/font_1DC990 (#pragma implementation).
// These use string literals, static data or other headers, so the real build (which links every function
// from asm) only gets the declarations (docs/data_sections.md).
#ifdef SKIP_ASM
#include <stdarg.h>

// textf at a scale relative to the font's base scale.
inline void cFont::textf(float x, float y, float sx, float sy, const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    Scale.Vector.X = BaseScale.Vector.X * sx;
    Scale.Vector.Y = BaseScale.Vector.Y * sy;
    vtextf(x, y, fmt, args);
    Scale = BaseScale;
}

inline void cFont::func_001DC990(float x, float y, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    vtextf(x, y, format, args);
}

inline void cFont::centertextf(float x, float y, const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    vcentertextf(x, y, fmt, args);
}

inline void cFont::righttextf(float x, float y, const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    vrighttextf(x, y, fmt, args);
}
#endif

#endif /* RENDER_FONT_H */
