#include "common.h"
#include "fe/ovstatehud.h"
#include "fe/textpictline.h"
#include "render/graphicsman.h"
#include "render/font.h"
#include "be/be.h"
#include "be/beintoption.h"
#include "scripter/ssxscriptengine.h"
#include "wscript/wscriptman.h"
#include "argb.h"

INCLUDE_ASM("_Unknown/func_00220AD0", renderNISSkipMessage__13cOVStateHUD1PPCQ213cOVStateHUD1P7tHUDDeff);
#ifdef SKIP_ASM
// Draws the NIS skip prompt line (mSkipMessage) at element kHUD_NISSkipMessage, fading in up to frame 0.5 and out
// after it. While a video plays on a non-widescreen display, the line is squashed to 0.75 high and moved up 60.
// PSP name and signature.
void cOVStateHUD1P::renderNISSkipMessage(const tHUDDef* defs, float frame)
{
    t2Vector pos;
    t2Vector scale;
    tBEOptionDB options;
    tARGB colour;
    t2Vector shadow;
    const tHUDDef* def = &defs[kHUD_NISSkipMessage];
    def->getPos(pos);
    def->getScale(scale);
    cBE::getBE()->getInterface(kInt_Option); // looked up but unused: the options are read from the static copy
    options = cBEOptionInterface::mOption;
    if (ScriptEngine->mIsPlaying && options.iUseWidescreen != 2) {
        scale.y *= 0.75f;
        pos.y -= 60.0f;
    }
    defs[kHUD_NISSkipMessage].getColour(colour);
    if (frame <= 0.5f) {
        colour.A *= frame * 2.0f;
    } else {
        colour.A *= (1.0f - frame) * 2.0f;
    }
    shadow.x = 2.0f;
    shadow.y = 2.0f;
    mSkipMessage.pFont->setShadowOffset(shadow);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(defs[kHUD_NISSkipMessage].layer);
    drawTextPictLine(&mSkipMessage, pos, scale, colour, defs[kHUD_NISSkipMessage].pivotX,
                     defs[kHUD_NISSkipMessage].pivotY);
}
#endif
