#include "common.h"
#include "fe/textpictline.h"
#include "render/font.h"
#include "util/menu.h"
#include "bx/hashname.h"
#include "eamath.h"

INCLUDE_ASM("_Unknown/func_001E92A8", splitTextPictLine__FP13tTextPictLine);
#ifdef SKIP_ASM
// Cuts the line at each "@name" into runs of text and pictures, measures them and sets the line's size.
void splitTextPictLine(tTextPictLine* line)
{
    cFont* font = line->pFont;
    font->setScale(line->fontScaleBase);
    int count = 0;
    tTextPictElemSpec* elems = line->elems;
    elems[0].width = 0.0f;
    line->numElems = 0;
    elems[0].text = line->text;
    float maxHeight = elems[0].width;
    float width = maxHeight;
    tRect rect;
    unsigned short* p = line->text;
    while (*p) {
        if (*p == '@') {
            *p = 0;
            p++;
            tTextPictElemSpec& run = elems[count];
            if (*run.text) {
                run.width = font->textExtent(run.text, &rect, true);
                width += run.width;
            }
            count++;
            char name[32];
            char* d = name;
            while (1) {
                if (*p != ' ' && *p != 0) {
                    *d++ = *p++;
                } else {
                    break;
                }
            }
            *d = 0;
            unsigned int hash = GetHashValue32(name);
            const tUnknownTextPict* pict = 0;
            for (const tUnknownTextPict* entry = D_004C8980; entry->hashName; entry++) {
                if (entry->hashName == hash) {
                    pict = entry;
                    break;
                }
            }
            elems[count].pict = pict;
            elems[count].width = pict->width;
            width += elems[count].width;
            if (maxHeight < pict->height) {
                maxHeight = pict->height;
            }
            count++;
            elems[count].text = p;
            elems[count].width = 0.0f;
            if (*p) {
                p++;
            }
        } else {
            p++;
        }
    }
    tTextPictElemSpec& last = elems[count];
    if (*last.text) {
        last.width = font->textExtent(last.text, &rect, false);
        width += last.width;
        count++;
    }
    line->numElems = count;
    float textHeight = font->getMaxCharHeight() * line->fontScaleBase.y;
    line->width = width;
    line->height = textHeight >? maxHeight; // g++ max operator
    line->fontOffsetY = (line->height - textHeight) * 0.5f;
}
#endif
