#include "common.h"
#include "ai/control/wipeoutcontrol.h"
#include "eamath.h"
#include "animation/animsequencer.h"
#include "ai/riderhandler.h"
#include "ai/rideranim.h"
#include "ai/ai.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("ai/control/wipeoutcontrol", gainFocus__15cWipeoutControl13eControlState);

INCLUDE_ASM("ai/control/wipeoutcontrol", update__15cWipeoutControlRC11tWipeoutCmd);

INCLUDE_ASM("ai/control/wipeoutcontrol", func_0012CD20);

INCLUDE_ASM("ai/control/wipeoutcontrol", func_0012D160);

INCLUDE_ASM("ai/control/wipeoutcontrol", func_0012D4E8);

INCLUDE_ASM("ai/control/wipeoutcontrol", func_0012D848);

INCLUDE_ASM("ai/control/wipeoutcontrol", updateStuck__15cWipeoutControl);
#ifdef SKIP_ASM
void cWipeoutControl::updateStuck()
{
    bool done = RecoverPercent >= 1.0f || isPastFinishLine();
    if (RiderAnim->isCurrentAnimEndFlag(kSEQR_Body) || done) {
        flagEventWipeoutRecover(done);
        checkForReset(false, eAR_Stuck);
    }
}
#endif

INCLUDE_ASM("ai/control/wipeoutcontrol", func_0012DA88);

INCLUDE_ASM("ai/control/wipeoutcontrol", func_0012DCB0);

INCLUDE_ASM("ai/control/wipeoutcontrol", func_0012DD98__15cWipeoutControl);
#ifdef SKIP_ASM
void cWipeoutControl::func_0012DD98()
{
    tAIAnimID current = RiderAnim->getCurrentAnimID(kSEQR_Body);
    tAIAnimID anim = current;
    bool riderOriented = !UseBoardOrientation;
    if (riderOriented) {
        switch (current) {
        case 0x175:
            anim = (tAIAnimID)0x16A;
            break;
        case 0x176:
            anim = (tAIAnimID)0x16B;
            break;
        case 0x177:
            anim = (tAIAnimID)0x16C;
            break;
        case 0x178:
            anim = (tAIAnimID)0x16D;
            break;
        case 0x179:
            anim = (tAIAnimID)0x16E;
            break;
        case 0x17A:
            anim = (tAIAnimID)0x16F;
            break;
        case 0x17B:
            anim = (tAIAnimID)0x170;
            break;
        case 0x17C:
            anim = (tAIAnimID)0x171;
            break;
        case 0x17D:
            anim = (tAIAnimID)0x172;
            break;
        case 0x17E:
            anim = (tAIAnimID)0x173;
            break;
        case 0x180:
            anim = (tAIAnimID)0x170;
            break;
        case 0x181:
            anim = (tAIAnimID)0x171;
            break;
        case 0x182:
            anim = (tAIAnimID)0x172;
            break;
        case 0x183:
            anim = (tAIAnimID)0x173;
            break;
        }
    } else {
            anim = (tAIAnimID)0x174;
    }
    if (anim != current) {
        RiderAnim->play(anim, false, -1.0f);
        chooseTumbleAnimRate();
    }
}
#endif

INCLUDE_ASM("ai/control/wipeoutcontrol", func_0012DE80__15cWipeoutControl);
#ifdef SKIP_ASM
void cWipeoutControl::func_0012DE80()
{
    tAIAnimID current = RiderAnim->getCurrentAnimID(kSEQR_Body);
    tAIAnimID anim = current;
    switch (current) {
    case 0x175:
        anim = (tAIAnimID)0x18F;
        break;
    case 0x176:
        anim = (tAIAnimID)0x190;
        break;
    case 0x177:
        anim = (tAIAnimID)0x191;
        break;
    case 0x178:
        anim = (tAIAnimID)0x192;
        break;
    case 0x179:
        anim = (tAIAnimID)0x193;
        break;
    case 0x17A:
        anim = (tAIAnimID)0x194;
        break;
    case 0x17B:
        anim = (tAIAnimID)0x195;
        break;
    case 0x17C:
        anim = (tAIAnimID)0x196;
        break;
    case 0x17D:
        anim = (tAIAnimID)0x197;
        break;
    case 0x17E:
        anim = (tAIAnimID)0x198;
        break;
    }
    if (anim != current) {
        RiderAnim->play(anim, false, -1.0f);
    }
}
#endif

INCLUDE_ASM("ai/control/wipeoutcontrol", func_0012DF48__15cWipeoutControl);
#ifdef SKIP_ASM
void cWipeoutControl::func_0012DF48()
{
    tAIAnimID current = RiderAnim->getCurrentAnimID(kSEQR_Body);
    tAIAnimID anim = current;
    switch (current) {
    case 0x16A:
        anim = (tAIAnimID)0x185;
        break;
    case 0x16B:
        anim = (tAIAnimID)0x186;
        break;
    case 0x16C:
        anim = (tAIAnimID)0x187;
        break;
    case 0x16D:
        anim = (tAIAnimID)0x188;
        break;
    case 0x16E:
        anim = (tAIAnimID)0x189;
        break;
    case 0x16F:
        anim = (tAIAnimID)0x18A;
        break;
    case 0x170:
        anim = (tAIAnimID)0x18B;
        break;
    case 0x171:
        anim = (tAIAnimID)0x18C;
        break;
    case 0x172:
        anim = (tAIAnimID)0x18D;
        break;
    case 0x173:
        anim = (tAIAnimID)0x18E;
        break;
    case 0x180:
        anim = (tAIAnimID)0x18B;
        break;
    case 0x181:
        anim = (tAIAnimID)0x18C;
        break;
    case 0x182:
        anim = (tAIAnimID)0x18D;
        break;
    case 0x183:
        anim = (tAIAnimID)0x18E;
        break;
    }
    if (anim != current) {
        RiderAnim->play(anim, false, -1.0f);
    }
}
#endif

INCLUDE_ASM("ai/control/wipeoutcontrol", func_0012E010);

INCLUDE_ASM("ai/control/wipeoutcontrol", func_0012E468__15cWipeoutControl);
#ifdef SKIP_ASM
void cWipeoutControl::func_0012E468()
{
    switch (RiderAnim->getCurrentAnimID(kSEQR_Body)) {
    case 0x17B:
        RiderAnim->play((tAIAnimID)0x180, false, -1.0f);
        break;
    case 0x17C:
        RiderAnim->play((tAIAnimID)0x181, false, -1.0f);
        break;
    case 0x17D:
        RiderAnim->play((tAIAnimID)0x182, false, -1.0f);
        break;
    case 0x17E:
        RiderAnim->play((tAIAnimID)0x183, false, -1.0f);
        break;
    case 0x17F:
        RiderAnim->play((tAIAnimID)0x184, false, -1.0f);
        break;
    }
}
#endif

INCLUDE_ASM("ai/control/wipeoutcontrol", chooseTumbleAnimRate__15cWipeoutControl);
#ifdef SKIP_ASM
float cWipeoutControl::chooseTumbleAnimRate()
{
    const t4Vector& angVel = RiderHandler->getRiderAngVel();
    float totalTime = RiderAnim->getCurrentAnimSequence(kSEQR_Body)->getTotalTime(0);
    float rate = bracket(0.5f, ~angVel * totalTime * (1.0f / (EA::Math::kPi * 2.0f)), 2.0f);
    if (RiderAnim->getCurrentAnimCategory(kSEQR_Body) == kANCAT_WSlide ||
        RiderAnim->getCurrentAnimCategory(kSEQR_Body) == kANCAT_WSlideNoBoard) {
        RiderAnim->getCurrentAnimSequence(kSEQR_Body)->setTimeScale(1.0f);
    } else if (RecoverPercent >= 1.0f || isPastFinishLine()) {
        RiderAnim->getCurrentAnimSequence(kSEQR_Body)->setTimeScale(rate >? 2.0f);
    } else {
        RiderAnim->getCurrentAnimSequence(kSEQR_Body)->setTimeScale(rate);
    }
    return rate;
}
#endif

INCLUDE_ASM("ai/control/wipeoutcontrol", loseFocus__15cWipeoutControl13eControlState);
#ifdef SKIP_ASM
void cWipeoutControl::loseFocus(eControlState next)
{
    if (AITick() % 2 == 0) {
        if (isHuman()) {
            flagEventReaction(kREACT_Neg, 0.0f);
        }
        cAudioInterface::bxAudio()->func_002A02D8(this);
    }
}
#endif

