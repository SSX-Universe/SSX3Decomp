#include "common.h"
#include "fe/ovstatehiscorelist.h"
#include "fe/ovstatehud.h"
#include "ui/uiscreen.h"
#include "ui/uiengine.h"
#include "ui/uithing.h"
#include "ui/uistatestack.h"
#include "bx/hashname.h"
#include "be/be.h"
#include "be/beintnewrace.h"
#include "be/beintscore.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"

INCLUDE_RODATA("fe/ovstatehiscorelist", D_0046E9D8);

INCLUDE_RODATA("fe/ovstatehiscorelist", D_0046E9E8);

INCLUDE_RODATA("fe/ovstatehiscorelist", D_0046E9F8);

INCLUDE_RODATA("fe/ovstatehiscorelist", D_0046EA08);

INCLUDE_RODATA("fe/ovstatehiscorelist", D_0046EA18);

INCLUDE_ASM("fe/ovstatehiscorelist", onCreateScreen__19cOVStateHiScoreList);
#ifdef SKIP_ASM
void cOVStateHiScoreList::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("hiscorelist"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cOVState::onCreateScreen();
    cBENewRaceInterface* newRace =
        static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    switch (newRace->getGameMode()) {
    case kGAMEMODE_RACE:
    case kGAMEMODE_TIMECHALLENGE:
        showObjSafe("helptext02");
        break;
    case kGAMEMODE_SLOPESTYLE:
    case kGAMEMODE_BIGAIR:
    case kGAMEMODE_HALFPIPE:
    case kGAMEMODE_FREERIDE:
    case kGAMEMODE_PNTSCHALLENGE:
    default:
        hideObjSafe("helptext01");
        break;
    }
    cBEScoreInterface* score = static_cast<cBEScoreInterface*>(cBE::getBE()->getInterface(kInt_Score));
    bool newHighScore = score->mNewTrackHighScoreIndex[0] >= 0 || score->mNewTrackHighScoreIndex[1] >= 0;
    if (!newHighScore) {
        hideObjSafe("helptxt01");
        hideObjSafe("helptxt02");
    }
    cAudioInterface::bxAudio()->MenuSound(keMenuSoundType_IGOverlayPopup);
}
#endif

INCLUDE_ASM("fe/ovstatehiscorelist", onWidgetEvent__19cOVStateHiScoreListP8cUIThingUi);
#ifdef SKIP_ASM
// Leaving the list: misc data 1 asks the front end for the next state; the stack gets whatever comes back.
void cOVStateHiScoreList::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget != 0 && event == cUIState::kONNEXT) {
        cUIState* next = 0;
        if (widget->getMiscData() == 1) {
            next = getEngine()->getCustomInterface()->getNextState(this, 1);
        }
        getEngine()->getStateStack()->push(next);
    }
}
#endif

INCLUDE_ASM("fe/ovstatehiscorelist", getColour__CQ213cOVStateHUD1P7tHUDDefR5tARGB);
#ifdef SKIP_ASM
void cOVStateHUD1P::tHUDDef::getColour(tARGB& colour) const
{
    colour.A = a;
    colour.R = r;
    colour.G = g;
    colour.B = b;
}
#endif

INCLUDE_ASM("fe/ovstatehiscorelist", getColour__CQ213cOVStateHUD1P7tHUDDefR8t4Vector);
#ifdef SKIP_ASM
void cOVStateHUD1P::tHUDDef::getColour(t4Vector& colour) const
{
    colour.Vector.W = a;
    colour.Vector.X = r;
    colour.Vector.Y = g;
    colour.Vector.Z = b;
}
#endif

INCLUDE_ASM("fe/ovstatehiscorelist", getPos__CQ213cOVStateHUD1P7tHUDDefR8t2Vector);
#ifdef SKIP_ASM
void cOVStateHUD1P::tHUDDef::getPos(t2Vector& pos) const
{
    pos.Vector.X = px;
    pos.Vector.Y = py;
}
#endif

INCLUDE_ASM("fe/ovstatehiscorelist", getSize__CQ213cOVStateHUD1P7tHUDDefR8t2VectorP15cTextureElement);
#ifdef SKIP_ASM
void cOVStateHUD1P::tHUDDef::getSize(t2Vector& size, cTextureElement* texture) const
{
    if (sx >= 0.0f) {
        size.Vector.X = sx;
    } else {
        size.Vector.X = 0.0f;
        if (texture) {
            size.Vector.X = texture->mWidth;
        }
    }
    if (sy >= 0.0f) {
        size.Vector.Y = sy;
    } else {
        size.Vector.Y = 0.0f;
        if (texture) {
            size.Vector.Y = texture->mHeight;
        }
    }
}
#endif

INCLUDE_ASM("fe/ovstatehiscorelist", getScale__CQ213cOVStateHUD1P7tHUDDefR8t2Vector);
#ifdef SKIP_ASM
void cOVStateHUD1P::tHUDDef::getScale(t2Vector& scale) const
{
    scale.Vector.X = xx;
    scale.Vector.Y = xy;
}
#endif
