#include "common.h"
#include "fe/ovstatehud.h"
#include "util/menu.h"
#include "render/font.h"

extern cFont* D_004A2764; // the shared font the part loads
extern float D_004C8CA0[]; // the arrow icon record's height (the icon table at D_004C8C58, entry 4)

INCLUDE_ASM("_Unknown/tUnknownHUDRiderPart", __20tUnknownHUDRiderPart);
#ifdef SKIP_ASM
tUnknownHUDRiderPart::tUnknownHUDRiderPart()
{
    tRect screen(0.0f, 0.0f, 640.0f, 480.0f);
    func_0020EC18(screen, screen);
    D_004A276C++;
}
#endif

INCLUDE_ASM("_Unknown/tUnknownHUDRiderPart", _$_20tUnknownHUDRiderPart);
#ifdef SKIP_ASM
// The last instance to go clears the shared "loaded" flag.
tUnknownHUDRiderPart::~tUnknownHUDRiderPart()
{
    if (--D_004A276C == 0) {
        D_004A2768 = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tUnknownHUDRiderPart", func_0020EB50__20tUnknownHUDRiderPartRC5tRectT1);

INCLUDE_ASM("_Unknown/tUnknownHUDRiderPart", func_0020EC18__20tUnknownHUDRiderPartRC5tRectT1);
#ifdef SKIP_ASM
// Lays the part out in a rectangle: the percentage text at the bottom centre, the bar between the arrow rows, and the
// rectangle itself at 0x20.
void tUnknownHUDRiderPart::func_0020EC18(const tRect& rect, const tRect& area)
{
    float textHeight;
    if (D_004A2768 != 0) {
        cFont* font = D_004A2764;
        textHeight = (float)font->MaxCharHeight * font->BaseScale.y * 0.6667f;
    } else {
        textHeight = 30.0f;
    }
    float arrowHeight = D_004C8CA0[0];
    *(t2Vector*)&Unknown00[0x00] = t2Vector(area.X + area.W * 0.5f, (area.Y + area.H) - textHeight);
    *(float*)&Unknown00[0x08] = area.Y;
    *(float*)&Unknown00[0x0C] = area.Y + area.H - textHeight - arrowHeight;
    *(float*)&Unknown00[0x10] = area.X + area.W * 0.5f;
    *(float*)&Unknown00[0x14] = area.Y + arrowHeight;
    *(float*)&Unknown00[0x18] = *(float*)&Unknown00[0x0C];
    *(float*)&Unknown00[0x1C] = (*(float*)&Unknown00[0x0C] - *(float*)&Unknown00[0x08] - arrowHeight) * 0.0001f;
    *(tRect*)&Unknown00[0x20] = area;
    *(float*)&Unknown00[0x30] = ((tRect*)&Unknown00[0x20])->H * 0.0001f;
}
#endif
