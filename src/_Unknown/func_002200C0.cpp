#include "common.h"
#include "fe/ovstatehud.h"
#include "be/be.h"
#include "be/beintoption.h"
#include "ai/rider.h"
#include "render/font.h"
#include "util/menu.h"
#include "path/pathsys.h"
#include "eamath.h"
#include <stdio.h>
#include <string.h>

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A2308[] = "KM/H";
char D_004A2310[] = "MPH";
#endif

extern const char D_004A2138[]; // "%d"

INCLUDE_ASM("_Unknown/func_002200C0", renderSpeed__13cOVStateHUD1PPCQ213cOVStateHUD1P7tHUDDefP6cRideri);
#ifdef SKIP_ASM
void cOVStateHUD1P::renderSpeed(const tHUDDef* defs, cRider* rider, int flags)
{
    cBEOptionInterface* option = static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(kInt_Option));
    tBEOptionDB options = option->getOptions();
    const char* kph = "KM/H";
    const char* mph = "MPH";
    const char* units = kph;
    float speed = cps2kph(~rider->getVelocity());
    if (!options.iUseMetricUnits) {
        speed *= 0.621f;
        units = mph;
    }
    t2Vector pos;
    t2Vector scale;
    tARGB colour;
    defs[kHUD_Speed].getPos(pos);
    defs[kHUD_Speed].getScale(scale);
    defs[kHUD_Speed].getColour(colour);
    mpHUDFont->setColor(colour);
    mpHUDFont->setScale(scale);
    tRect rect;
    mpHUDFont->textExtent(units, &rect, false);
    t2Vector at;
    t2Vector size;
    size.x = rect.W;
    size.y = rect.H;
    calcElemPos(at, pos, size, t2Vector(1.0f, 1.0f), defs[kHUD_Speed].pivotX, defs[kHUD_Speed].pivotY, flags);
    mpHUDFont->text(at.x, at.y, units);
    char text[8];
    sprintf(text, D_004A2138, static_cast<int>(speed + 0.5f));
    // A wider number gets a smaller grow.
    if (strlen(text) >= 3) {
        float grow = 1.121412039f;
        scale.x *= grow;
        scale.y *= grow;
    } else {
        float grow = 1.362367511f;
        scale.x *= grow;
        scale.y *= grow;
    }
    mpHUDFont->setScale(scale);
    at.x += size.x * 0.5f;
    at.y -= mpHUDFont->getMaxCharHeight() * scale.y * 0.5f + 14.00328732f;
    mpHUDFont->centertext(at.x, at.y, text);
    mpHUDFont->setScale(t2Vector(1.0f, 1.0f));
}
#endif
