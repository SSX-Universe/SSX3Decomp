#include "common.h"
#include "render/font.h"
#include "filesys.h"
#include "bx/bxstring.h"
#include "stdio.h"
#include "render/graphicsman.h"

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
void cFont::loadFont(const char* fileName, int memFlags)
{
    sprintf(FontName, "font:%24s", fileName);
    char* data = FILE_load(fileName, memFlags ^ 0x100);
    linkFont(data, memFlags);
    delete[] data;
}
#endif

INCLUDE_ASM("render/font", linkFont__5cFontPCci);

INCLUDE_ASM("render/font", purge__5cFont);
#ifdef SKIP_ASM
// 87.46%: same behaviour, one store scheduled differently (see docs/problematic_functions.md).
void cFont::purge()
{
    delete[] Glyphs;
    Glyphs = 0;
    NumGlyphs = 0;
    if (TextureID >= 0) {
        cGraphicsMan::TheGraphicsMan->RemoveTexture(TextureID);
    }
}
#endif

INCLUDE_ASM("render/font", downloadTexture__5cFontPC5SHAPE);

INCLUDE_ASM("render/font", vtextf__5cFontffPCcPc);
#ifdef SKIP_ASM
void cFont::vtextf(float x, float y, const char* format, char* args)
{
    static char buffer[0x400];
    vsprintf(buffer, format, args);
    text(x, y, buffer);
}
#endif

INCLUDE_ASM("render/font", text__5cFontffPCc);
#ifdef SKIP_ASM
// Draws str at (x, y), with a drop shadow one layer further back when the font has a shadow offset.
void cFont::text(float x, float y, const char* str)
{
    cGraphicsMan* graphics = D_004A5B80;
    graphics->m_currentDrawState->m_textureState.m_texid[0] = getTextureID();
    t4Vector position(x + Offset.x * Scale.x, y + Offset.y * Scale.y, 0.0f, 0.0f);

    if (ShadowOffset.x != 0.0f || ShadowOffset.y != 0.0f) {
        int layer = graphics->m_currentDrawState->getDrawLayer();
        int shadowLayer = layer - 1;
        if (shadowLayer < 0) {
            shadowLayer = 0;
        }
        graphics->m_currentDrawState->setDrawLayer(shadowLayer);
        graphics->DrawString3D(*this, position.x + ShadowOffset.x, position.y + ShadowOffset.y, str, Scale.x,
            Scale.y, UVScale.x, UVScale.y, ShadowColor, position.z);
        graphics->m_currentDrawState->setDrawLayer(layer);
    }
    graphics->DrawString3D(*this, position.x, position.y, str, Scale.x, Scale.y, UVScale.x, UVScale.y, Color,
        position.z);
}
#endif

INCLUDE_ASM("render/font", text__5cFontffPCUs);
#ifdef SKIP_ASM
void cFont::text(float x, float y, const unsigned short* str)
{
    cGraphicsMan* graphics = D_004A5B80;
    graphics->m_currentDrawState->m_textureState.m_texid[0] = getTextureID();
    t4Vector position(x + Offset.x * Scale.x, y + Offset.y * Scale.y, 0.0f, 0.0f);

    if (ShadowOffset.x != 0.0f || ShadowOffset.y != 0.0f) {
        int layer = graphics->m_currentDrawState->getDrawLayer();
        int shadowLayer = layer - 1;
        if (shadowLayer < 0) {
            shadowLayer = 0;
        }
        graphics->m_currentDrawState->setDrawLayer(shadowLayer);
        graphics->DrawString3D(*this, position.x + ShadowOffset.x, position.y + ShadowOffset.y, str, Scale.x,
            Scale.y, UVScale.x, UVScale.y, ShadowColor, position.z);
        graphics->m_currentDrawState->setDrawLayer(layer);
    }
    graphics->DrawString3D(*this, position.x, position.y, str, Scale.x, Scale.y, UVScale.x, UVScale.y, Color,
        position.z);
}
#endif

INCLUDE_ASM("render/font", textExtent__C5cFontffPCcP5tRectb);

INCLUDE_ASM("render/font", textExtent__C5cFontffPCUsP5tRectb);

INCLUDE_ASM("render/font", func_00392430);

INCLUDE_ASM("render/font", func_00392680);

INCLUDE_ASM("render/font", centertext__5cFontffPCc);
#ifdef SKIP_ASM
void cFont::centertext(float x, float y, const char* str)
{
    text(x - textExtent(str, 0, false) * 0.5f, y, str);
}
#endif

INCLUDE_ASM("render/font", func_00392980);

INCLUDE_ASM("render/font", vcentertextf__5cFontffPCcPc);
#ifdef SKIP_ASM
void cFont::vcentertextf(float x, float y, const char* format, char* args)
{
    cBXString buffer;
    buffer.vprintf(format, args);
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

INCLUDE_ASM("render/font", func_00392AD0);

INCLUDE_ASM("render/font", vrighttextf__5cFontffPCcPc);
#ifdef SKIP_ASM
void cFont::vrighttextf(float x, float y, const char* format, char* args)
{
    cBXString buffer;
    buffer.vprintf(format, args);
    righttext(x, y, buffer);
}
#endif

INCLUDE_ASM("render/font", charAdvance__C5cFontc);
#ifdef SKIP_ASM
float cFont::charAdvance(char ch) const
{
    const tGlyph* glyph = findChar(ch);
    if (glyph != 0) {
        return glyph->advance;
    }
    return 0.0f;
}
#endif

INCLUDE_ASM("render/font", charAdvance__C5cFontUs);
#ifdef SKIP_ASM
float cFont::charAdvance(unsigned short ch) const
{
    const tGlyph* glyph = findChar(ch);
    if (glyph != 0) {
        return glyph->advance;
    }
    return 0.0f;
}
#endif

