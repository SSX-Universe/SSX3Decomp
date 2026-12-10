#include "common.h"
#include "fe/ovstatehud.h"
#include "be/be.h"
#include "be/beintmission.h"
#include "ai/rider.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "main/sectionman.h"
#include "render/font.h"
#include "render/graphicsman.h"
#include "eamath.h"
#include <stdio.h>

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A2300[] = "%d/%d";
#endif

extern const tARGB D_004C8648;

INCLUDE_ASM("_Unknown/func_0021F9B0", func_0021F9B0__13cOVStateHUD1PfPCQ213cOVStateHUD1P7tHUDDefP6cRideri);
#ifdef SKIP_ASM
void cOVStateHUD1P::func_0021F9B0(float alpha, const tHUDDef* defs, cRider* rider, int flags)
{
    cSectionMan* sectionMan = SSXApp->getGame()->getSectionMan();
    eBELocationID location = sectionMan->mBELocationID;
    if (!sectionMan->func_0022D390(location)) {
        return;
    }
    t2Vector one(1.0f, 1.0f);
    float grow = 1.0f;
    cBEMissionInterface* mission = static_cast<cBEMissionInterface*>(cBE::getBE()->getInterface(kInt_Mission));
    if (alpha < 0.4399542809f) {
        grow = getConfirmScaleMult(alpha * 2.272963524f, 0.1999619901f);
    }
    t2Vector at;
    t2Vector pos;
    t2Vector size;
    t2Vector scale;
    defs[57].getPos(pos);
    defs[57].getSize(size, mpGenTexElem[5]);
    defs[57].getScale(scale);
    size.x *= grow;
    size.y *= grow;
    scale.x *= grow;
    scale.y *= grow;
    calcElemPos(at, pos, size, one, defs[57].pivotX, defs[57].pivotY, flags);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(defs[57].layer);
    tARGB colour(1.0f, 1.0f, 1.0f, 1.0f);
    renderBitmap(mpGenTexElem[5], at, size, one, colour);
    at.x += size.x;
    at.y += (size.y - mpHUDFont->getMaxCharHeight() * scale.y) * 0.5f;
    if (alpha > 0.4399542809f) {
        defs[57].getColour(colour);
    } else {
        colour = D_004C8648;
    }
    mpHUDFont->setScale(scale);
    mpHUDFont->setColor(colour);
    char text[64];
    sprintf(text, "%d/%d", mission->getCurrentCollectForSection(rider->getAIIndex(), location),
            mission->getTotalCollectForSection(location));
    mpHUDFont->text(at.x, at.y, text);
    mpHUDFont->setScale(one);
}
#endif
