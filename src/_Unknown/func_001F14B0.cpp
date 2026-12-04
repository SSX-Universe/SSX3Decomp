#include "common.h"
#include "fe/ovstatehud.h"
#include "render/font.h"
#include "string.h"

INCLUDE_ASM("_Unknown/func_001F14B0", renderExplodeText__13cOVStateHUD1PPCcfP5cFontff);
#ifdef SKIP_ASM
// Draws text one character at a time, each pushed away from the middle of the string by t times an offset made
// from its position and character code, so the text flies apart as t grows.
void cOVStateHUD1P::renderExplodeText(const char* text, float t, cFont* font, float x, float y)
{
    t2Vector scale = font->getScale();
    int len = strlen(text);
    char ch[2];
    ch[1] = 0;
    for (int i = 0; i < len; i++) {
        ch[0] = text[i];
        bool left = false;
        int dist = i - (len >> 1);
        if (dist == 0) {
            dist++;
        } else if (dist < 0) {
            left = true;
            dist = -dist;
        }
        float dx = (dist * (ch[0] & 0xF) * 4) & 0x7F;
        float dy = -(float)(((dist + dist) * ((ch[0] & 0x7F) >> 1) * 5) & 0x7F);
        if (left) {
            dx = -dx;
        }
        font->text(x + t * dx, y + t * dy, ch);
        const tGlyph* glyph = font->findChar(ch[0]);
        x += (glyph->xoffset + glyph->width) * scale.x;
    }
}
#endif
