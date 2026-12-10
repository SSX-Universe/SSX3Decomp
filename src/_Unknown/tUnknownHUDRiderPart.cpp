#include "common.h"
#include "fe/ovstatehud.h"
#include "util/menu.h"
#include "render/font.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "ui/uiengine.h"

extern cFont* gpHUDPartFont; // the shared font the part loads
extern float D_004C8CA0[]; // the arrow icon record's height (the icon table at D_004C8C58, entry 4)

INCLUDE_ASM("_Unknown/tUnknownHUDRiderPart", __20tUnknownHUDRiderPart);
#ifdef SKIP_ASM
tUnknownHUDRiderPart::tUnknownHUDRiderPart()
{
    tRect screen(0.0f, 0.0f, 640.0f, 480.0f);
    func_0020EC18(screen, screen);
    gHUDRiderPartCount++;
}
#endif

INCLUDE_ASM("_Unknown/tUnknownHUDRiderPart", _$_20tUnknownHUDRiderPart);
#ifdef SKIP_ASM
// The last instance to go clears the shared "loaded" flag.
tUnknownHUDRiderPart::~tUnknownHUDRiderPart()
{
    if (--gHUDRiderPartCount == 0) {
        gHUDRiderPartLoaded = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tUnknownHUDRiderPart", func_0020EB50__20tUnknownHUDRiderPartRC5tRectT1);
#ifdef SKIP_ASM
// One of the 11 icons the parts share: the texture name hash, two words and the texture element it is looked up as.
struct tUnknownHUDIcon {
    /* 0x0 */ unsigned int Unknown0;
    /* 0x4 */ int Unknown4;
    /* 0x8 */ int Unknown8;
    /* 0xC */ cTextureElement* element;
};
extern tUnknownHUDIcon D_004C8C58[11];

// The first part to be laid out loads the shared icons and the "fefont" font; every call then lays the part out.
void tUnknownHUDRiderPart::func_0020EB50(const tRect& rect, const tRect& area)
{
    if (gHUDRiderPartLoaded == 0) {
        cUIEngine* engine = SSXApp->getGame()->getUI();
        for (int i = 0; i < 11; i++) {
            D_004C8C58[i].element = engine->mTextureBank.getElementByHashname(D_004C8C58[i].Unknown0);
        }
        gpHUDPartFont = engine->getFontInterface()->getFontByHashName(GetHashValue32("fefont"));
        gHUDRiderPartLoaded = 1;
    }
    func_0020EC18(rect, area);
}
#endif

INCLUDE_ASM("_Unknown/tUnknownHUDRiderPart", func_0020EC18__20tUnknownHUDRiderPartRC5tRectT1);
#ifdef SKIP_ASM
// Lays the part out in a rectangle: the percentage text at the bottom centre, the bar between the arrow rows, and the
// rectangle itself at 0x20.
void tUnknownHUDRiderPart::func_0020EC18(const tRect& rect, const tRect& area)
{
    float textHeight;
    if (gHUDRiderPartLoaded != 0) {
        cFont* font = gpHUDPartFont;
        textHeight = (float)font->MaxCharHeight * font->BaseScale.y * 0.6667f;
    } else {
        textHeight = 30.0f;
    }
    float arrowHeight = D_004C8CA0[0];
    Unknown00 = t2Vector(area.X + area.W * 0.5f, (area.Y + area.H) - textHeight);
    Unknown08 = area.Y;
    Unknown0C = area.Y + area.H - textHeight - arrowHeight;
    Unknown10 = area.X + area.W * 0.5f;
    Unknown14 = area.Y + arrowHeight;
    Unknown18 = Unknown0C;
    Unknown1C = (Unknown0C - Unknown08 - arrowHeight) * 0.0001f;
    Unknown20 = area;
    Unknown30 = Unknown20.H * 0.0001f;
}
#endif
