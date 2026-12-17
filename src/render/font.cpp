#include "common.h"
#include "argb.h"
#include "vector.h"
#include "render/font.h"
#include "filesys.h"
#include "bx/bxstring.h"
#include "stdio.h"
#include <math.h>
#include "eamath.h"
#include "bx/memman.h"
#include "realmem.h"
#include "shape.h"
#include "render/graphicsman.h"
#include "util/menu.h"

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A46F8[] = "Glyphs";
#endif

INCLUDE_ASM("render/font", __5cFont);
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

INCLUDE_ASM("render/font", __5cFontPCci);
#ifdef SKIP_ASM
cFont::cFont(const char* fileName, int memFlags)
{
    MissingGlyph = 0;
    ShadowOffset = t2Vector(0.0f, 0.0f);
    BaseScale = t2Vector(1.0f, 1.0f);
    Scale = BaseScale;
    {
        tARGB colour;
        colour.A = 1.0f;
        colour.R = 1.0f;
        colour.G = 1.0f;
        colour.B = 1.0f;
        Color = colour;
    }
    {
        tARGB colour;
        colour.A = 1.0f;
        colour.R = 0.0f;
        colour.G = 0.0f;
        colour.B = 0.0f;
        ShadowColor = colour;
    }
    FontName[0] = 0;
    loadFont(fileName, memFlags);
}
#endif

INCLUDE_ASM("render/font", _$_5cFont);
#ifdef SKIP_ASM
cFont::~cFont()
{
    purge();
}
#endif

INCLUDE_ASM("render/font", loadFont__5cFontPCci);
#ifdef SKIP_ASM
void cFont::loadFont(const char* name, int memtype)
{
    sprintf(FontName, "font:%24s", name);
    char* data = FILE_load(name, memtype ^ 0x100);
    linkFont(data, memtype);
    delete[] data;
}
#endif

INCLUDE_ASM("render/font", linkFont__5cFontPCci);
#ifdef SKIP_ASM
// Copies the file's glyph table, then downloads its texture. A non-breaking space takes the space's glyph.
void cFont::linkFont(const char* data, int memtype)
{
    const tFontFile* file = reinterpret_cast<const tFontFile*>(data);
    const tGlyph* table = reinterpret_cast<const tGlyph*>(data + file->GlyphTableOffset);
    Offset = t2Vector(file->OffsetX, file->OffsetY);
    NumGlyphs = file->NumGlyphs;
    Glyphs = new ("Glyphs", memtype, 0) tGlyph[NumGlyphs];
    MaxCharHeight = 0;
    LastLinearCode = FirstCode = table[0].code;
    int space = 0;
    for (int i = 0; i < NumGlyphs; i++) {
        Glyphs[i].code = table[i].code;
        Glyphs[i].width = table[i].width;
        Glyphs[i].height = table[i].height;
        Glyphs[i].u = table[i].u;
        Glyphs[i].v = table[i].v;
        Glyphs[i].advance = table[i].advance;
        Glyphs[i].xoffset = table[i].xoffset;
        Glyphs[i].yoffset = table[i].yoffset;
        if (i != 0 && Glyphs[i].code == LastLinearCode + 1) {
            LastLinearCode = Glyphs[i].code;
        }
        if (Glyphs[i].code == ' ') {
            space = i;
        }
        if (Glyphs[i].code == 0xAC) {
            MissingGlyph = &Glyphs[i];
        }
        if (Glyphs[i].code == 0xA0) { // non-breaking space
            Glyphs[i].width = table[space].width;
            Glyphs[i].height = table[space].height;
            Glyphs[i].u = table[space].u;
            Glyphs[i].v = table[space].v;
            Glyphs[i].advance = table[space].advance;
            Glyphs[i].xoffset = table[space].xoffset;
            Glyphs[i].yoffset = table[space].yoffset;
        }
        int height = Glyphs[i].height + Glyphs[i].yoffset;
        if (MaxCharHeight < height) {
            MaxCharHeight = height;
        }
    }
    downloadTexture(reinterpret_cast<const SHAPE*>(data + file->ShapeOffset));
}
#endif

INCLUDE_ASM("render/font", purge__5cFont);
#ifdef SKIP_ASM
void cFont::purge()
{
    delete[] Glyphs;
    Glyphs = 0;
    NumGlyphs = 0;
    cGraphicsMan* graphics = GrMan;
    if (TextureID >= 0) {
        graphics->RemoveTexture(TextureID);
    }
}
#endif

INCLUDE_ASM("render/font", downloadTexture__5cFontPC5SHAPE);
#ifdef SKIP_ASM
// Uploads the font's 4-bit image with a white palette whose alpha ramps from clear to solid.
void cFont::downloadTexture(const SHAPE* shape)
{
    cGraphicsMan* graphics = GrMan;
    int height = 1;
    do {
        height <<= 1;
    } while (!(shape->height < height));

    t2Vector uvScale;
    uvScale.Vector.X = 1.0f / shape->width;
    uvScale.Vector.Y = 1.0f / height;
    UVScale = uvScale;

    char* pixels = new ("FontTemp", 0x100, 0) char[shape->width * height >> 1];
    char* palette = new ("FontPalTemp", 0x100, 0) char[16 * 4];
    MEM_fill(pixels, 0, shape->width * height >> 1);
    MEM_fill(palette, 0, 16 * 4);
    MEM_copy(pixels, INLINESHAPE_data(shape), shape->width * shape->height >> 1);

    for (int i = 0; i < 16; i++) {
        palette[i * 4 + 0] = 0x80;
        palette[i * 4 + 1] = 0x80;
        palette[i * 4 + 2] = 0x80;
        palette[i * 4 + 3] = (i << 7) / 15;
    }

    TextureID = graphics->AddTexture(pixels, FontName, shape->width, height, 0, GM_TEXEL_INDEX4, GM_CLUT_ARGB8888, palette,
                                     GM_TEXTYPE_DYNAMIC, true, -1);
    delete[] pixels;
    delete[] palette;
}
#endif

INCLUDE_ASM("render/font", vtextf__5cFontffPCcPc);
#ifdef SKIP_ASM
void cFont::vtextf(float x, float y, const char* fmt, char* va)
{
    static char buffer[0x400];
    vsprintf(buffer, fmt, va);
    text(x, y, buffer);
}
#endif

INCLUDE_ASM("render/font", text__5cFontffPCc);
#ifdef SKIP_ASM
// Draws str at (x, y), with a drop shadow one layer further back when the font has a shadow offset.
void cFont::text(float x, float y, const char* str)
{
    cGraphicsMan* grMan = GrMan;
    grMan->m_pCurrentDrawState->m_textureState.m_texid[0] = getTextureID();
    t4Vector pos(x + Offset.Vector.X * Scale.Vector.X, y + Offset.Vector.Y * Scale.Vector.Y, 0.0f, 0.0f);

    if (ShadowOffset.Vector.X != 0.0f || ShadowOffset.Vector.Y != 0.0f) {
        int layer = grMan->m_pCurrentDrawState->getDrawLayer();
        int shadowLayer = layer - 1;
        if (shadowLayer < 0) {
            shadowLayer = 0;
        }
        grMan->m_pCurrentDrawState->setDrawLayer(shadowLayer);
        grMan->DrawString3D(*this, pos.Vector.X + ShadowOffset.Vector.X, pos.Vector.Y + ShadowOffset.Vector.Y, str, Scale.Vector.X,
            Scale.Vector.Y, UVScale.Vector.X, UVScale.Vector.Y, ShadowColor, pos.Vector.Z);
        grMan->m_pCurrentDrawState->setDrawLayer(layer);
    }
    grMan->DrawString3D(*this, pos.Vector.X, pos.Vector.Y, str, Scale.Vector.X, Scale.Vector.Y, UVScale.Vector.X, UVScale.Vector.Y, Color,
        pos.Vector.Z);
}
#endif

INCLUDE_ASM("render/font", text__5cFontffPCUs);
#ifdef SKIP_ASM
void cFont::text(float x, float y, const unsigned short* str)
{
    cGraphicsMan* grMan = GrMan;
    grMan->m_pCurrentDrawState->m_textureState.m_texid[0] = getTextureID();
    t4Vector pos(x + Offset.Vector.X * Scale.Vector.X, y + Offset.Vector.Y * Scale.Vector.Y, 0.0f, 0.0f);

    if (ShadowOffset.Vector.X != 0.0f || ShadowOffset.Vector.Y != 0.0f) {
        int layer = grMan->m_pCurrentDrawState->getDrawLayer();
        int shadowLayer = layer - 1;
        if (shadowLayer < 0) {
            shadowLayer = 0;
        }
        grMan->m_pCurrentDrawState->setDrawLayer(shadowLayer);
        grMan->DrawString3D(*this, pos.Vector.X + ShadowOffset.Vector.X, pos.Vector.Y + ShadowOffset.Vector.Y, str, Scale.Vector.X,
            Scale.Vector.Y, UVScale.Vector.X, UVScale.Vector.Y, ShadowColor, pos.Vector.Z);
        grMan->m_pCurrentDrawState->setDrawLayer(layer);
    }
    grMan->DrawString3D(*this, pos.Vector.X, pos.Vector.Y, str, Scale.Vector.X, Scale.Vector.Y, UVScale.Vector.X, UVScale.Vector.Y, Color,
        pos.Vector.Z);
}
#endif

INCLUDE_ASM("render/font", textExtent__C5cFontffPCcP5tRectb);
#ifdef SKIP_ASM
// The bounds of str at the given scale, including the shadow offset; returns the width. With shadow set, a
// character reaches its advance rather than its glyph width.
float cFont::textExtent(float sx, float sy, const char* str, tRect* rect, bool addCharAdvanceOnEnd) const
{
    tRect bounds;
    tRect* box = rect ? rect : &bounds;
    box->X = 0.0f;
    box->Y = 0.0f;
    box->W = 0.0f;
    box->H = 0.0f;
    float x = 0.0f;
    float y = 0.0f;
    for (; *str; str++) {
        const tGlyph* glyph = findChar(static_cast<unsigned char>(*str));
        if (glyph) {
            float advance = glyph->advance * sx;
            box->X = x + glyph->xoffset * sx <? box->X;
            box->Y = y + glyph->yoffset * sy <? box->Y;
            box->H = y + (glyph->yoffset + glyph->height) * sy >? box->H;
            float next;
            if (!addCharAdvanceOnEnd) {
                next = x + advance;
                box->W = x + (glyph->xoffset + glyph->width) * sx >? box->W;
            } else {
                box->W = x + advance >? box->W;
                next = x + advance;
            }
            x = next;
        }
    }
    box->W += box->X;
    box->H += box->Y;
    if (ShadowOffset.Vector.X < 0.0f) {
        box->X -= ShadowOffset.Vector.X;
        box->W -= ShadowOffset.Vector.X;
    } else {
        box->W += ShadowOffset.Vector.X;
    }
    if (ShadowOffset.Vector.Y < 0.0f) {
        box->Y -= ShadowOffset.Vector.Y;
        box->H -= ShadowOffset.Vector.Y;
    } else {
        box->H += ShadowOffset.Vector.Y;
    }
    return box->W;
}
#endif

INCLUDE_ASM("render/font", textExtent__C5cFontffPCUsP5tRectb);
#ifdef SKIP_ASM
// The bounds of str at the given scale, including the shadow offset; returns the width. With shadow set, a
// character reaches its advance rather than its glyph width.
float cFont::textExtent(float sx, float sy, const unsigned short* str, tRect* rect, bool addCharAdvanceOnEnd) const
{
    tRect bounds;
    tRect* box = rect ? rect : &bounds;
    box->X = 0.0f;
    box->Y = 0.0f;
    box->W = 0.0f;
    box->H = 0.0f;
    float x = 0.0f;
    float y = 0.0f;
    for (; *str; str++) {
        const tGlyph* glyph = findChar(*str);
        if (glyph) {
            float advance = glyph->advance * sx;
            box->X = x + glyph->xoffset * sx <? box->X;
            box->Y = y + glyph->yoffset * sy <? box->Y;
            box->H = y + (glyph->yoffset + glyph->height) * sy >? box->H;
            float next;
            if (!addCharAdvanceOnEnd) {
                next = x + advance;
                box->W = x + (glyph->xoffset + glyph->width) * sx >? box->W;
            } else {
                box->W = x + advance >? box->W;
                next = x + advance;
            }
            x = next;
        }
    }
    box->W += box->X;
    box->H += box->Y;
    if (ShadowOffset.Vector.X < 0.0f) {
        box->X -= ShadowOffset.Vector.X;
        box->W -= ShadowOffset.Vector.X;
    } else {
        box->W += ShadowOffset.Vector.X;
    }
    if (ShadowOffset.Vector.Y < 0.0f) {
        box->Y -= ShadowOffset.Vector.Y;
        box->H -= ShadowOffset.Vector.Y;
    } else {
        box->H += ShadowOffset.Vector.Y;
    }
    return box->W;
}
#endif

INCLUDE_ASM("render/font", textSmartLimit__C5cFontfPCcfPci);
#ifdef SKIP_ASM
// Copies the part of str that fits in width at scale into dest (max characters, breaking after a whole word) and
// returns where the rest starts, or 0 when it all fits.
const char* cFont::textSmartLimit(float sx, const char* str, float maxWidth, char* pTextLimited, int textLimitedCharsMax) const
{
    maxWidth -= EA::Math::fAbs(ShadowOffset.Vector.X);
    if (maxWidth < 0.0f)
        maxWidth = 0.0f;
    const char* start = str;
    float extent = 0.0f;
    float trailing = extent;
    int lastSpace = -1;
    int count = 0;
    int index = 0;
    while (*str) {
        int isSpace = *str == 0x20;
        if (isSpace) {
            if (maxWidth <= extent) {
                pTextLimited[lastSpace + 1] = 0;
                const char* rest = start + lastSpace;
                do {
                    rest++;
                } while (*rest == ' ');
                return rest;
            }
            if (index > 0 && start[index - 1] != ' ')
                lastSpace = index - 1;
        }
        const tGlyph* glyph = findChar(static_cast<unsigned char>(*str));
        if (glyph) {
            float right = (glyph->xoffset + glyph->width) * sx;
            extent += trailing + right;
            trailing = glyph->advance * sx - right;
        }
        if (maxWidth <= extent && lastSpace == -1) {
            pTextLimited[count] = 0;
            return str;
        }
        pTextLimited[count] = *str;
        count++;
        index++;
        str++;
        if (count == textLimitedCharsMax - 1)
            break;
    }
    if (maxWidth <= extent) {
        pTextLimited[lastSpace + 1] = 0;
        const char* rest = start + lastSpace;
        do {
            rest++;
        } while (*rest == ' ');
        return rest;
    }
    pTextLimited[count] = 0;
    return 0;
}
#endif

INCLUDE_ASM("render/font", textSmartLimit__C5cFontfPCUsfPUsi);
#ifdef SKIP_ASM
// The unsigned short version of textSmartLimit.
const unsigned short* cFont::textSmartLimit(float sx, const unsigned short* str, float maxWidth, unsigned short* pTextLimited,
                                            int textLimitedCharsMax) const
{
    maxWidth -= EA::Math::fAbs(ShadowOffset.Vector.X);
    if (maxWidth < 0.0f)
        maxWidth = 0.0f;
    const unsigned short* start = str;
    float extent = 0.0f;
    float trailing = extent;
    int lastSpace = -1;
    int count = 0;
    int index = 0;
    while (*str) {
        int isSpace = *str == 0x20;
        if (isSpace) {
            if (maxWidth <= extent) {
                pTextLimited[lastSpace + 1] = 0;
                const unsigned short* rest = start + lastSpace;
                do {
                    rest++;
                } while (*rest == 0x20);
                return rest;
            }
            if (index > 0 && start[index - 1] != 0x20)
                lastSpace = index - 1;
        }
        const tGlyph* glyph = findChar(*str);
        if (glyph) {
            float right = (glyph->xoffset + glyph->width) * sx;
            extent += trailing + right;
            trailing = glyph->advance * sx - right;
        }
        if (maxWidth <= extent && lastSpace == -1) {
            pTextLimited[count] = 0;
            return str;
        }
        pTextLimited[count] = *str;
        count++;
        index++;
        str++;
        if (count == textLimitedCharsMax - 1)
            break;
    }
    if (maxWidth <= extent) {
        pTextLimited[lastSpace + 1] = 0;
        const unsigned short* rest = start + lastSpace;
        do {
            rest++;
        } while (*rest == 0x20);
        return rest;
    }
    pTextLimited[count] = 0;
    return 0;
}
#endif

INCLUDE_ASM("render/font", centertext__5cFontffPCc);
#ifdef SKIP_ASM
void cFont::centertext(float x, float y, const char* str)
{
    text(x - textExtent(str, 0, false) * 0.5f, y, str);
}
#endif

INCLUDE_ASM("render/font", centertext__5cFontffPCUs);
#ifdef SKIP_ASM
void cFont::centertext(float x, float y, const unsigned short* str)
{
    text(x - textExtent(str, 0, false) * 0.5f, y, str);
}
#endif

INCLUDE_ASM("render/font", vcentertextf__5cFontffPCcPc);
#ifdef SKIP_ASM
void cFont::vcentertextf(float x, float y, const char* fmt, char* va)
{
    cBXString buffer;
    buffer.vprintf(fmt, va);
    centertext(x, y, buffer);
}
#endif

INCLUDE_ASM("render/font", righttext__5cFontffPCc);
#ifdef SKIP_ASM
void cFont::righttext(float x, float y, const char* str)
{
    text(x - textExtent(str, 0, false), y, str);
}
#endif

INCLUDE_ASM("render/font", righttext__5cFontffPCUs);
#ifdef SKIP_ASM
void cFont::righttext(float x, float y, const unsigned short* str)
{
    text(x - textExtent(str, 0, false), y, str);
}
#endif

INCLUDE_ASM("render/font", vrighttextf__5cFontffPCcPc);
#ifdef SKIP_ASM
void cFont::vrighttextf(float x, float y, const char* fmt, char* va)
{
    cBXString buffer;
    buffer.vprintf(fmt, va);
    righttext(x, y, buffer);
}
#endif

INCLUDE_ASM("render/font", charAdvance__C5cFontc);
#ifdef SKIP_ASM
float cFont::charAdvance(char c) const
{
    const tGlyph* glyph = findChar(c);
    if (glyph != 0) {
        return glyph->advance;
    }
    return 0.0f;
}
#endif

INCLUDE_ASM("render/font", charAdvance__C5cFontUs);
#ifdef SKIP_ASM
float cFont::charAdvance(unsigned short c) const
{
    const tGlyph* glyph = findChar(c);
    if (glyph != 0) {
        return glyph->advance;
    }
    return 0.0f;
}
#endif

INCLUDE_RODATA("render/font", D_00492F30);

INCLUDE_RODATA("render/font", D_00492F40);

INCLUDE_RODATA("render/font", D_00492F50);

