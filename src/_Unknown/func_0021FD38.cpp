#include "common.h"
#include "fe/ovstatehud.h"
#include "be/be.h"
#include "be/beintmission.h"
#include "render/font.h"
#include "render/graphicsman.h"

extern const char D_004A2138[]; // "%d"
extern const tARGB D_004C8828;
extern const tARGB D_004C8848;
extern const tARGB D_004C8868;

INCLUDE_ASM("_Unknown/func_0021FD38", renderMissionIndicator__13cOVStateHUD1PPCQ213cOVStateHUD1P7tHUDDef);
#ifdef SKIP_ASM
void cOVStateHUD1P::renderMissionIndicator(const tHUDDef* defs)
{
    static t2Vector one(1.0f, 1.0f);
    static t2Vector border(6.0f, 6.0f);
    static t2Vector iconSize(34.0f, 34.0f);
    t2Vector centre = border + iconSize * 0.5f;
    t2Vector at;
    tARGB colour;
    t2Vector pos;
    t2Vector size;
    const tHUDDef& def = defs[kHUD_MissionIndicator];
    int layer = def.layer;
    def.getPos(pos);
    def.getSize(size, mpGenTexElem[14]);
    calcElemPos(at, pos, size, one, def.pivotX, def.pivotY, 0);
    def.getColour(colour);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(layer);
    renderBitmap(mpGenTexElem[14], at, size, one, colour);
    cBEMissionInterface* mission = static_cast<cBEMissionInterface*>(cBE::getBE()->getInterface(kInt_Mission));
    if (!mission->isMissionCompleted(mLastMissionID)) {
        colour = D_004C8848;
    } else {
        colour = D_004C8828;
    }
    // The PSP build has the same y from at.x.
    t2Vector iconAt(at.x + border.x, at.x + border.y);
    layer++;
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(layer);
    renderBitmap(mpGenTexElem[15], iconAt, iconSize, one, colour);
    float textHeight = mpHUDFont->getMaxCharHeight() * 0.3880567849f;
    int idx = mission->getMissionIdx(mLastMissionID);
    colour = D_004C8868;
    mpHUDFont->setColor(colour);
    mpHUDFont->setScale(0.7761135697f, 0.7761135697f);
    layer += 2;
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(layer);
    mpHUDFont->centertextf(at.x + centre.x, at.y + centre.y - textHeight, D_004A2138, idx + 1);
    mpHUDFont->setScale(1.0f, 1.0f);
}
#endif
