#include "common.h"
#include "fe/ovstatehud.h"
#include "render/font.h"
#include <stdio.h>

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A22F0[] = "%02d";
char D_004A22F8[] = ".%02d";
#endif

INCLUDE_ASM("_Unknown/cOVStateHUD1P_renderTime", renderTime__13cOVStateHUD1PiiiiiRC8t2VectorT6RC5tARGBiii);
#ifdef SKIP_ASM
void cOVStateHUD1P::renderTime(int hour, int min, int sec, int frac, int flags, const t2Vector& pos,
                               const t2Vector& scale, const tARGB& colour, int alignX, int alignY, int alignFlags)
{
    float pairs = 3.0f;
    if (flags & 1) {
        pairs = 4.0f;
    }
    t2Vector size;
    t2Vector at;
    size.y = mpHUDFont->MaxCharHeight * mpHUDFont->BaseScale.y;
    size.x = mTimeValueWidth * pairs + (mTimeSeparatorWidth + 2.0f + 2.0f) * (pairs - 1.0f);
    calcElemPos(at, pos, size, scale, alignX, alignY, alignFlags);
    mpHUDFont->setScale(scale);
    mpHUDFont->setColor(colour);

    float valueStep = (mTimeValueWidth + 2.0f) * scale.x;
    float separatorStep = (mTimeSeparatorWidth + 2.0f) * scale.x;
    float digitOne = mDigitOneOffsetX * scale.x;
    if (flags & 6) {
        if (flags & 2) {
            mpHUDFont->text(at.x, at.y, "-");
        } else {
            mpHUDFont->text(at.x, at.y, "+");
        }
        at.x += mTimePrefixWidth;
    }

    char digits[3][4];
    sprintf(digits[0], "%02d", hour);
    sprintf(digits[1], "%02d", min);
    sprintf(digits[2], "%02d", sec);
    // A '1' is narrower: move the pair right by the offset for each one.
    float firstOffset = 0;
    if (digits[0][0] == '1') {
        firstOffset = digitOne;
    }
    if (digits[0][1] == '1') {
        firstOffset += digitOne;
    }
    mpHUDFont->text(at.x + firstOffset, at.y, digits[0]);
    at.x += valueStep;
    for (int i = 1; i < 3; i++) {
        char* pair = digits[i];
        mpHUDFont->text(at.x, at.y, mpTimeDivider);
        at.x += separatorStep;
        float offset = 0;
        if (pair[0] == '1') {
            offset = digitOne;
        }
        if (pair[1] == '1') {
            offset += digitOne;
        }
        mpHUDFont->text(at.x + offset, at.y, pair);
        at.x += valueStep;
    }
    if (flags & 1) {
        mpHUDFont->textf(at.x, at.y, ".%02d", frac);
    }
}
#endif
