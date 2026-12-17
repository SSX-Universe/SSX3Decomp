#include "common.h"
#include "ai/rideranim.h"
#include "animation/animsequencer.h"
#include "animation/gameanimmap.h"
#include "ai/rider.h"
#include "ai/riderhandler.h"
#include "eamath.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"
#include "replay/frameptr.h"
#include "animation/animdatabase.h"

INCLUDE_RODATA("ai/rideranim", D_00456900);

INCLUDE_ASM("ai/rideranim", updateRule__10cRiderAnimP14cAnimSequencerP13cAnimSequencef);
#ifdef SKIP_ASM
// Advances a sequence by its update rule. Unless the rule expired it, the local human's rider plays the
// sounds of the tags it passed.
void cRiderAnim::updateRule(cAnimSequencer* pSeqr, cAnimSequence* pSeq, float ts)
{
    int expired = false;
    switch (cAIAnimEventMap::getUpdateRule(static_cast<tAIAnimID>(pSeq->SequenceID))) {
    case 0:
        expired = onUpdateFWD(pSeqr, pSeq, ts);
        break;
    case 1:
        expired = onUpdateHOLD_LAST(pSeqr, pSeq, ts);
        break;
    case 2:
        expired = onUpdateCYCLE(pSeqr, pSeq, ts);
        break;
    case 3:
        expired = onUpdateASYNC_CRUISE3(pSeqr, pSeq, ts);
        break;
    case 4:
        expired = onUpdateASYNC_CRUISE5(pSeqr, pSeq, ts);
        break;
    case 5:
        expired = onUpdateASYNC_RAIL(pSeqr, pSeq, ts);
        break;
    case 6:
        expired = onUpdateASYNC_BRAKE(pSeqr, pSeq, ts);
        break;
    case 7:
        expired = onUpdateASYNC_PREWIND(pSeqr, pSeq, ts);
        break;
    case 8:
        expired = onUpdateASYNC_GATEROCK(pSeqr, pSeq, ts);
        break;
    case 9:
        expired = onUpdateASYNC_HANDPLANT(pSeqr, pSeq, ts);
        break;
    case 10:
        expired = onUpdateASYNC_UBERGRIND(pSeqr, pSeq, ts);
        break;
    case 11:
        expired = onUpdateASYNC_AIR_ADJ(pSeqr, pSeq, ts);
        break;
    case 12:
        expired = onUpdateASYNC_AIR_CYC(pSeqr, pSeq, ts);
        break;
    case 13:
        expired = onUpdateASYNC_BP_PIVOT(pSeqr, pSeq, ts);
        break;
    case 14:
        expired = onUpdateASYNC_BP_INTO(pSeqr, pSeq, ts);
        break;
    case 15:
        expired = onUpdateASYNC_BP_BAL(pSeqr, pSeq, ts);
        break;
    }
    if (!expired && Rider && Rider->isLocalHuman()) {
        checkForSoundEvents(pSeq);
    }
}
#endif

INCLUDE_ASM("ai/rideranim", expireRule__10cRiderAnimP14cAnimSequencerP13cAnimSequence);
#ifdef SKIP_ASM
// Runs the finished animation's expire rule; the handler returns what now plays on that sequencer.
void cRiderAnim::expireRule(cAnimSequencer* pSeqr, cAnimSequence* pSeq)
{
    int index = pSeqr - Sequencer;
    switch (cAIAnimEventMap::getExpireRule(static_cast<tAIAnimID>(pSeq->SequenceID))) {
    case 0:
        CurrentAnimID[index] = onExpireNOP(pSeqr, pSeq);
        break;
    case 1:
        CurrentAnimID[index] = onExpireINTO_AIR(pSeqr, pSeq);
        break;
    case 2:
        CurrentAnimID[index] = onExpireINTO_SPIN_CYC(pSeqr, pSeq);
        break;
    case 3:
        CurrentAnimID[index] = onExpireINTO_CRUISE(pSeqr, pSeq);
        break;
    case 4:
        CurrentAnimID[index] = onExpireBLENDTO_CRUISE(pSeqr, pSeq);
        break;
    case 5:
        CurrentAnimID[index] = onExpireBLENDTO_AIR(pSeqr, pSeq);
        break;
    case 6:
        CurrentAnimID[index] = onExpireBLENDTO_RAIL(pSeqr, pSeq);
        break;
    case 7:
        CurrentAnimID[index] = onExpireINTO_FL_STAND(pSeqr, pSeq);
        break;
    case 8:
        CurrentAnimID[index] = onExpireINTO_RSFS(pSeqr, pSeq);
        break;
    case 9:
        CurrentAnimID[index] = onExpireINTO_PRESS(pSeqr, pSeq);
        break;
    case 10:
        CurrentAnimID[index] = onExpireBLENDTO_GEAR_CYC(pSeqr, pSeq);
        break;
    }
}
#endif

INCLUDE_ASM("ai/rideranim", checkForSoundEvents__10cRiderAnimP13cAnimSequence);
#ifdef SKIP_ASM
// Plays the sound of each tag the animation has just reached (tag IDs with the top bit set are sounds).
void cRiderAnim::checkForSoundEvents(cAnimSequence* pSeq)
{
    tAnimID anim = pSeq->getAnimID(0);
    int numTags = cAnimDataBase::getAnimDataBase()->getNumTags(anim);
    for (int i = 0; i < numTags; i++) {
        if (pSeq->isEventJustSet(i)) {
            unsigned short tag = cAnimDataBase::getAnimDataBase()->getTagID(pSeq->getAnimID(0), i);
            if (tag & 0x8000) {
                pSeq->clearEvent(i);
                triggerAnimSound(tag & 0x7FFF);
            }
        }
    }
}
#endif

INCLUDE_ASM("ai/rideranim", updatePosNegSlider__10cRiderAnimP14cAnimSequencerP13cAnimSequencef15tGameAnimDataIDT4f);
#ifdef SKIP_ASM
// Shows one of two animations by the slider's sign, at the time its size gives (negative values use the second
// one). Only the sequence's weight is advanced by time.
int cRiderAnim::updatePosNegSlider(cAnimSequencer* pSeqr, cAnimSequence* pSeq, float ts,
                                   tGameAnimDataID posAnim, tGameAnimDataID negAnim, float w)
{
    if (w < 0.0f) {
        pSeq->setSubAnim(0, cGameAnimMap::TheGameAnimMap->getMap(negAnim));
        pSeq->setSubAnimTime(0, -w * pSeq->getTotalTime(0));
    } else {
        pSeq->setSubAnim(0, cGameAnimMap::TheGameAnimMap->getMap(posAnim));
        pSeq->setSubAnimTime(0, w * pSeq->getTotalTime(0));
    }
    if (pSeq->updateWeight(ts * (1.0f / 60.0f))) {
        pSeqr->expire(pSeq);
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("ai/rideranim", update3Cycle__10cRiderAnimP14cAnimSequencerP13cAnimSequencef15tGameAnimDataIDN24f);
#ifdef SKIP_ASM
// Blends the middle animation with the first or third one by the size of value; the second follows the
// progress of the first.
int cRiderAnim::update3Cycle(cAnimSequencer* pSeqr, cAnimSequence* pSeq, float ts, tGameAnimDataID negAnim,
                             tGameAnimDataID cenAnim, tGameAnimDataID posAnim, float w)
{
    pSeq->setSubAnim(0, cGameAnimMap::TheGameAnimMap->getMap(cenAnim));
    if (w > 0.0f) {
        pSeq->setSubAnim(1, cGameAnimMap::TheGameAnimMap->getMap(posAnim));
    } else {
        w = -w;
        pSeq->setSubAnim(1, cGameAnimMap::TheGameAnimMap->getMap(negAnim));
    }
    pSeq->setSubAnimWeight(0, 1.0f - w);
    pSeq->setSubAnimWeight(1, w);
    pSeq->setSubAnimType(0, cAnimSequence::kSequenceLoop);
    float percent = ts * (1.0f / 60.0f);
    pSeq->updateSubAnim(0, percent);
    pSeq->setSubAnimTime(1, pSeq->getTime(0) / pSeq->getTotalTime(0) * pSeq->getTotalTime(1));
    if (pSeq->updateWeight(percent)) {
        pSeqr->expire(pSeq);
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("ai/rideranim", update5Cycle__10cRiderAnimP14cAnimSequencerP13cAnimSequencef15tGameAnimDataIDN44f);
#ifdef SKIP_ASM
// Blends the pair of neighbouring animations around value (-1 to 1 across the five), keeping the progress of
// the primary one when it changes.
int cRiderAnim::update5Cycle(cAnimSequencer* pSeqr, cAnimSequence* pSeq, float ts, tGameAnimDataID negEndAnim,
                             tGameAnimDataID negMidAnim, tGameAnimDataID cenAnim, tGameAnimDataID posMidAnim,
                             tGameAnimDataID posEndAnim, float w)
{
    tGameAnimDataID primary;
    tGameAnimDataID other;
    float weight;
    if (w > 0.5f) {
        primary = posEndAnim;
        other = posMidAnim;
        weight = (w - 0.5f) * 2.0f;
    } else if (w > 0.0f) {
        primary = posMidAnim;
        other = cenAnim;
        weight = w * 2.0f;
    } else if (w > -0.5f) {
        primary = cenAnim;
        other = negMidAnim;
        weight = w * 2.0f + 1.0f;
    } else {
        primary = negMidAnim;
        other = negEndAnim;
        weight = (w + 1.0f) * 2.0f;
    }
    if (cGameAnimMap::TheGameAnimMap->getMap(primary) != pSeq->SubAnims[0].AnimID) {
        float percent = pSeq->getTime(0) / pSeq->getTotalTime(0);
        pSeq->setSubAnim(0, cGameAnimMap::TheGameAnimMap->getMap(primary));
        pSeq->setSubAnimTime(0, pSeq->getTotalTime(0) * percent);
    }
    pSeq->setSubAnim(1, cGameAnimMap::TheGameAnimMap->getMap(other));
    pSeq->setSubAnimWeight(0, weight);
    pSeq->setSubAnimWeight(1, 1.0f - weight);
    pSeq->setSubAnimType(0, cAnimSequence::kSequenceLoop);
    float timeStep = ts * (1.0f / 60.0f);
    pSeq->updateSubAnim(0, timeStep);
    pSeq->setSubAnimTime(1, pSeq->getTime(0) / pSeq->getTotalTime(0) * pSeq->getTotalTime(1));
    if (pSeq->updateWeight(timeStep)) {
        pSeqr->expire(pSeq);
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("ai/rideranim", updateIntoCycle__10cRiderAnimP14cAnimSequencerP13cAnimSequencef15tGameAnimDataIDT4);
#ifdef SKIP_ASM
// Plays first once, then loops second.
int cRiderAnim::updateIntoCycle(cAnimSequencer* pSeqr, cAnimSequence* pSeq, float ts,
                                tGameAnimDataID intoAnim, tGameAnimDataID cycleAnim)
{
    if (pSeq->SubAnims[0].AnimID == cGameAnimMap::TheGameAnimMap->getMap(intoAnim)) {
        pSeq->setSubAnimType(0, cAnimSequence::kSequenceHold);
        pSeq->updateSubAnim(0, ts * (1.0f / 60.0f));
        if (pSeq->getTime(0) >= pSeq->getTotalTime(0)) {
            pSeq->setSubAnim(0, cGameAnimMap::TheGameAnimMap->getMap(cycleAnim));
            pSeq->setSubAnimType(0, cAnimSequence::kSequenceLoop);
            pSeq->setSubAnimTime(0, 0.0f);
        }
    } else {
        pSeq->updateSubAnim(0, ts * (1.0f / 60.0f));
    }
    if (pSeq->updateWeight(ts * (1.0f / 60.0f))) {
        pSeqr->expire(pSeq);
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("ai/rideranim", onUpdateASYNC_CRUISE3__10cRiderAnimP14cAnimSequencerP13cAnimSequencef);
#ifdef SKIP_ASM
// The lean slider is negated when the rider is riding fakie.
int cRiderAnim::onUpdateASYNC_CRUISE3(cAnimSequencer* pSeqr, cAnimSequence* pSeq, float ts)
{
    float lean = Rider->IsRidingFakie ? -Rider->AnimLean.Value : Rider->AnimLean.Value;
    tGameAnimDataID first;
    tGameAnimDataID second;
    tGameAnimDataID third;
    if (pSeq->SequenceID == 7) {
        first = kGAD_RCROUCHSLOW_TURN_HS_CYC;
        second = kGAD_RCROUCHSLOW_FWD_CYC;
        third = kGAD_RCROUCHSLOW_TURN_TS_CYC;
    } else if (pSeq->SequenceID != 10) {
        first = kGAD_RAIR_HS_CYC;
        second = kGAD_RAIR_NORM_CYC;
        third = kGAD_RAIR_TS_CYC;
    } else {
        first = kGAD_RAIR_HS_CYC;
        second = kGAD_RAIR_CROUCH_CYC;
        third = kGAD_RAIR_TS_CYC;
    }
    return update3Cycle(pSeqr, pSeq, ts, first, second, third, lean);
}
#endif

INCLUDE_ASM("ai/rideranim", onUpdateASYNC_CRUISE5__10cRiderAnimP14cAnimSequencerP13cAnimSequencef);
#ifdef SKIP_ASM
// As onUpdateASYNC_CRUISE3, with a five-way blend.
int cRiderAnim::onUpdateASYNC_CRUISE5(cAnimSequencer* pSeqr, cAnimSequence* pSeq, float ts)
{
    float lean = Rider->IsRidingFakie ? -Rider->AnimLean.Value : Rider->AnimLean.Value;
    tGameAnimDataID first;
    tGameAnimDataID second;
    tGameAnimDataID third;
    tGameAnimDataID fourth;
    tGameAnimDataID fifth;
    if (pSeq->SequenceID == 6) {
        first = kGAD_RCROUCH_TURN_HS_2_CYC;
        second = kGAD_RCROUCH_TURN_HS_1_CYC;
        third = kGAD_RCROUCH_FWD_CYC;
        fourth = kGAD_RCROUCH_TURN_TS_1_CYC;
        fifth = kGAD_RCROUCH_TURN_TS_2_CYC;
    } else if (pSeq->SequenceID == 8) {
        first = kGAD_RFAST_TURN_HS_2_CYC;
        second = kGAD_RFAST_TURN_HS_1_CYC;
        third = kGAD_RFAST_FWD_CYC;
        fourth = kGAD_RFAST_TURN_TS_1_CYC;
        fifth = kGAD_RFAST_TURN_TS_2_CYC;
    } else if (pSeq->SequenceID == 14) {
        first = kGAD_RICE_HS_2_CYC;
        second = kGAD_RICE_HS_1_CYC;
        third = kGAD_RICE_FWD_CYC;
        fourth = kGAD_RICE_TS_1_CYC;
        fifth = kGAD_RICE_TS_2_CYC;
    } else if (pSeq->SequenceID != 15) {
        first = kGAD_RNORM_TURN_HS_2_CYC;
        second = kGAD_RNORM_TURN_HS_1_CYC;
        third = kGAD_RNORM_FWD_CYC;
        fourth = kGAD_RNORM_TURN_TS_1_CYC;
        fifth = kGAD_RNORM_TURN_TS_2_CYC;
    } else {
        first = kGAD_RICE_HS_2_CYC;
        second = kGAD_RICE_HS_1_CYC;
        third = kGAD_RICECROUCH_FWD_CYC;
        fourth = kGAD_RICE_TS_1_CYC;
        fifth = kGAD_RICE_TS_2_CYC;
    }
    return update5Cycle(pSeqr, pSeq, ts, first, second, third, fourth, fifth, lean);
}
#endif

INCLUDE_ASM("ai/rideranim", onUpdateASYNC_RAIL__10cRiderAnimP14cAnimSequencerP13cAnimSequencef);
#ifdef SKIP_ASM
// The balance slider is negated when the rider is riding fakie (the sequence and animation IDs are unnamed).
int cRiderAnim::onUpdateASYNC_RAIL(cAnimSequencer* pSeqr, cAnimSequence* pSeq, float ts)
{
    float balance = Rider->IsRidingFakie ? -Rider->AnimRailBalance.Value : Rider->AnimRailBalance.Value;
    tGameAnimDataID first;
    tGameAnimDataID second;
    tGameAnimDataID third;
    if (pSeq->SequenceID == 0x12) {
        first = kGAD_RS_BAL_R_CYC;
        second = kGAD_RS_FWD_CYC;
        third = kGAD_RS_BAL_L_CYC;
    } else if (pSeq->SequenceID != 0x13) {
        first = kGAD_RSBS_BAL_R_CYC;
        second = kGAD_RSBS_FWD_CYC;
        third = kGAD_RSBS_BAL_L_CYC;
    } else {
        first = kGAD_RSFS_BAL_R_CYC;
        second = kGAD_RSFS_FWD_CYC;
        third = kGAD_RSFS_BAL_L_CYC;
    }
    return update3Cycle(pSeqr, pSeq, ts, first, second, third, balance);
}
#endif

INCLUDE_ASM("ai/rideranim", onUpdateASYNC_BRAKE__10cRiderAnimP14cAnimSequencerP13cAnimSequencef);
#ifdef SKIP_ASM
// The brake slider is negated unless the rider is riding fakie.
int cRiderAnim::onUpdateASYNC_BRAKE(cAnimSequencer* pSeqr, cAnimSequence* pSeq, float ts)
{
    float brake = Rider->IsRidingFakie ? Rider->Brake.Value : -Rider->Brake.Value;
    return update3Cycle(pSeqr, pSeq, ts, kGAD_R_BRAKE_HS2_CYC, kGAD_R_BRAKE_FWD_CYC, kGAD_R_BRAKE_TS2_CYC,
                 brake);
}
#endif

INCLUDE_ASM("ai/rideranim", onUpdateASYNC_UBERGRIND__10cRiderAnimP14cAnimSequencerP13cAnimSequencef);
#ifdef SKIP_ASM
// Each uber grind balances with its own animation pair (the IDs have no PSP names).
int cRiderAnim::onUpdateASYNC_UBERGRIND(cAnimSequencer* pSeqr, cAnimSequence* pSeq, float ts)
{
    if (pSeq->SequenceID == 0xDA) {
        return updatePosNegSlider(pSeqr, pSeq, ts, kGAD_RSFS_GRIND1_BAL_L,
                                  kGAD_RSFS_GRIND1_BAL_R, Rider->AnimRailBalance.Value);
    } else if (pSeq->SequenceID == 0xE2) {
        return updatePosNegSlider(pSeqr, pSeq, ts, kGAD_RSFS_GRIND2_BAL_L,
                                  kGAD_RSFS_GRIND2_BAL_R, Rider->AnimRailBalance.Value);
    } else if (pSeq->SequenceID == 0xEA) {
        return updatePosNegSlider(pSeqr, pSeq, ts, kGAD_RSFS_GRIND3_BAL_L,
                                  kGAD_RSFS_GRIND3_BAL_R, Rider->AnimRailBalance.Value);
    } else {
        return updatePosNegSlider(pSeqr, pSeq, ts, kGAD_RSFS_GRIND4_BAL_L,
                                  kGAD_RSFS_GRIND4_BAL_R, Rider->AnimRailBalance.Value);
    }
}
#endif

INCLUDE_ASM("ai/rideranim", onUpdateASYNC_PREWIND__10cRiderAnimP14cAnimSequencerP13cAnimSequencef);
#ifdef SKIP_ASM
// The wind-up animation follows the stronger of the two prewinds; only its weight is advanced by time.
int cRiderAnim::onUpdateASYNC_PREWIND(cAnimSequencer* pSeqr, cAnimSequence* pSeq, float ts)
{
    float spin = EA::Math::fAbs(Rider->PrewindSpin.Value);
    float flip = EA::Math::fAbs(Rider->PrewindFlip.Value);
    float prewind = flip < spin ? spin : flip;
    pSeq->setSubAnimTime(0, prewind * pSeq->getTotalTime(0));
    if (pSeq->updateWeight(ts * (1.0f / 60.0f))) {
        pSeqr->expire(pSeq);
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("ai/rideranim", onUpdateASYNC_AIR_ADJ__10cRiderAnimP14cAnimSequencerP13cAnimSequencef);
#ifdef SKIP_ASM
// Mid-air adjustments: each air adjust sequence layers its own animation (the IDs have no PSP names) over the
// base pose, weighted by the stronger of the two air adjust sliders.
int cRiderAnim::onUpdateASYNC_AIR_ADJ(cAnimSequencer* pSeqr, cAnimSequence* pSeq, float ts)
{
    int anim = 0xA5;
    switch (pSeq->SequenceID) {
    case 0x129:
        anim = 0xA5;
        break;
    case 0x12A:
        anim = 0xAB;
        break;
    case 0x12B:
        anim = 0xA8;
        break;
    case 0x12C:
        anim = 0xAC;
        break;
    case 0x12D:
        anim = 0xA6;
        break;
    case 0x12E:
        anim = 0xAA;
        break;
    case 0x12F:
        anim = 0xA7;
        break;
    case 0x130:
        anim = 0xA9;
        break;
    }
    pSeq->setSubAnim(1, cGameAnimMap::TheGameAnimMap->getMap(static_cast<tGameAnimDataID>(anim)));
    pSeq->setSubAnimType(1, cAnimSequence::kSequenceLoop);
    float rotLR = EA::Math::fAbs(Rider->AirAdjRotLR.Value);
    float rotFB = EA::Math::fAbs(Rider->AirAdjRotFB.Value);
    float amount = rotFB < rotLR ? rotLR : rotFB;
    float one = 1.0f;
    amount = bracket(0.0f, amount, one);
    float weight = amount * 0.75f + 0.25f;
    pSeq->setSubAnimWeight(0, one - weight);
    pSeq->setSubAnimWeight(1, weight);
    pSeq->setSubAnimTime(0, amount * pSeq->getTotalTime(0));
    float timeStep = ts * (1.0f / 60.0f);
    pSeq->updateSubAnim(1, timeStep);
    if (pSeq->updateWeight(timeStep)) {
        pSeqr->expire(pSeq);
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("ai/rideranim", onUpdateASYNC_AIR_CYC__10cRiderAnimP14cAnimSequencerP13cAnimSequencef);
#ifdef SKIP_ASM
int cRiderAnim::onUpdateASYNC_AIR_CYC(cAnimSequencer* pSeqr, cAnimSequence* pSeq, float ts)
{
    return updateIntoCycle(pSeqr, pSeq, ts, kGAD_A_CYC_1, kGAD_A_CYC_2);
}
#endif

INCLUDE_ASM("ai/rideranim", onUpdateASYNC_GATEROCK__10cRiderAnimP14cAnimSequencerP13cAnimSequencef);
#ifdef SKIP_ASM
// The rock animation follows how far the rider is pulled back; only its weight is advanced by time.
int cRiderAnim::onUpdateASYNC_GATEROCK(cAnimSequencer* pSeqr, cAnimSequence* pSeq, float ts)
{
    pSeq->setSubAnimTime(0, pSeq->getTotalTime(0) * Rider->RiderHandler->getGateAnticipate());
    if (pSeq->updateWeight(ts * (1.0f / 60.0f))) {
        pSeqr->expire(pSeq);
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("ai/rideranim", onUpdateASYNC_HANDPLANT__10cRiderAnimP14cAnimSequencerP13cAnimSequencef);
#ifdef SKIP_ASM
// Sequence 0x2D balances with its own animation pair (the IDs have no PSP names). Returning
// updatePosNegSlider's result is what merges the two calls into one, as in retail.
int cRiderAnim::onUpdateASYNC_HANDPLANT(cAnimSequencer* pSeqr, cAnimSequence* pSeq, float ts)
{
    float bal = Rider->HandplantBalance.Value;
    if (pSeq->SequenceID == 0x2D) {
        return updatePosNegSlider(pSeqr, pSeq, ts, kGAD_HPHS_BAL_REFLECT,
                                  kGAD_HPHS_BAL_THROUGH, bal);
    } else {
        return updatePosNegSlider(pSeqr, pSeq, ts, kGAD_HPTS_BAL_REFLECT,
                                  kGAD_HPTS_BAL_THROUGH, bal);
    }
}
#endif

INCLUDE_ASM("ai/rideranim", onUpdateASYNC_BP_BAL__10cRiderAnimP14cAnimSequencerP13cAnimSequencef);
#ifdef SKIP_ASM
// The board press balance slider runs from -1 to 1 (the sequence and animation IDs are unnamed).
int cRiderAnim::onUpdateASYNC_BP_BAL(cAnimSequencer* pSeqr, cAnimSequence* pSeq, float ts)
{
    float balance = bracket(-1.0f, Rider->BoardPressBal.Value * 2.0f - 1.0f, 1.0f);
    tGameAnimDataID first;
    tGameAnimDataID second;
    tGameAnimDataID third;
    if (pSeq->SequenceID != 0x1C) {
        first = kGAD_BP_TAIL_BAL_BWD_CYC;
        second = kGAD_BP_TAIL_CYC;
        third = kGAD_BP_TAIL_BAL_FWD_CYC;
    } else {
        first = kGAD_BP_NOSE_BAL_FWD_CYC;
        second = kGAD_BP_NOSE_CYC;
        third = kGAD_BP_NOSE_BAL_BWD_CYC;
    }
    return update3Cycle(pSeqr, pSeq, ts, first, second, third, balance);
}
#endif

INCLUDE_ASM("ai/rideranim", onUpdateASYNC_BP_INTO__10cRiderAnimP14cAnimSequencerP13cAnimSequencef);
#ifdef SKIP_ASM
// The board press entry animation follows the entry slider; sequences 0x19 and 0x21 (unnamed) play it
// backwards. Only its weight is advanced by time.
int cRiderAnim::onUpdateASYNC_BP_INTO(cAnimSequencer* pSeqr, cAnimSequence* pSeq, float ts)
{
    float into;
    if (pSeq->SequenceID == 0x19 || pSeq->SequenceID == 0x21) {
        float reversed = bracket(0.0f, 1.0f - Rider->BoardPressInto.Value, 1.0f);
        into = reversed;
    } else {
        into = Rider->BoardPressInto.Value;
    }
    pSeq->setSubAnimTime(0, into * pSeq->getTotalTime(0));
    if (pSeq->updateWeight(ts * (1.0f / 60.0f))) {
        pSeqr->expire(pSeq);
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("ai/rideranim", onUpdateASYNC_BP_PIVOT__10cRiderAnimP14cAnimSequencerP13cAnimSequencef);
#ifdef SKIP_ASM
// The board press pivot animation follows the size of the pivot slider; sequences 0x25 and 0x26 (unnamed)
// play it backwards. Only its weight is advanced by time.
int cRiderAnim::onUpdateASYNC_BP_PIVOT(cAnimSequencer* pSeqr, cAnimSequence* pSeq, float ts)
{
    float piv;
    if (pSeq->SequenceID == 0x25) {
        piv = 1.0f - EA::Math::fAbs(Rider->BoardPressPivot.Value);
    } else if (pSeq->SequenceID == 0x26) {
        piv = 1.0f - EA::Math::fAbs(Rider->BoardPressPivot.Value);
    } else {
        piv = EA::Math::fAbs(Rider->BoardPressPivot.Value);
    }
    pSeq->setSubAnimTime(0, bracket(0.0f, piv, 1.0f) * pSeq->getTotalTime(0));
    if (pSeq->updateWeight(ts * (1.0f / 60.0f))) {
        pSeqr->expire(pSeq);
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("ai/rideranim", onUpdateFWD__10cRiderAnimP14cAnimSequencerP13cAnimSequencef);
#ifdef SKIP_ASM
int cRiderAnim::onUpdateFWD(cAnimSequencer* pSeqr, cAnimSequence* pSeq, float ts)
{
    return pSeqr->update(ts * (1.0f / 60.0f), pSeq);
}
#endif

INCLUDE_ASM("ai/rideranim", onUpdateHOLD_LAST__10cRiderAnimP14cAnimSequencerP13cAnimSequencef);
#ifdef SKIP_ASM
int cRiderAnim::onUpdateHOLD_LAST(cAnimSequencer* pSeqr, cAnimSequence* pSeq, float ts)
{
    return pSeqr->update(ts * (1.0f / 60.0f), pSeq);
}
#endif

INCLUDE_ASM("ai/rideranim", onUpdateCYCLE__10cRiderAnimP14cAnimSequencerP13cAnimSequencef);
#ifdef SKIP_ASM
int cRiderAnim::onUpdateCYCLE(cAnimSequencer* pSeqr, cAnimSequence* pSeq, float ts)
{
    return pSeqr->update(ts * (1.0f / 60.0f), pSeq);
}
#endif

INCLUDE_ASM("ai/rideranim", onExpireINTO_AIR__10cRiderAnimP14cAnimSequencerP13cAnimSequence);
#ifdef SKIP_ASM
tAIAnimID cRiderAnim::onExpireINTO_AIR(cAnimSequencer* pSeqr, cAnimSequence* pSeq)
{
    return playInto(pSeqr, pSeq, kAID_AirCycle);
}
#endif

INCLUDE_ASM("ai/rideranim", onExpireINTO_SPIN_CYC__10cRiderAnimP14cAnimSequencerP13cAnimSequence);
#ifdef SKIP_ASM
// Leads each spin-in sequence into its spin cycle (the animation IDs are unnamed).
tAIAnimID cRiderAnim::onExpireINTO_SPIN_CYC(cAnimSequencer* pSeqr, cAnimSequence* pSeq)
{
    switch (pSeq->SequenceID) {
    case 0x10F:
    case 0x11D:
        return playInto(pSeqr, pSeq, kAID_FlipBwdCycle);
    case 0x110:
    case 0x118:
    case 0x119:
    case 0x11E:
        return playInto(pSeqr, pSeq, kAID_FlipFwdCycle);
    case 0x10D:
    case 0x116:
    case 0x11B:
        return playInto(pSeqr, pSeq, kAID_SpinBSCycle);
    case 0x10E:
    case 0x117:
    case 0x11C:
        return playInto(pSeqr, pSeq, kAID_SpinFSCycle);
    case 0x111:
        return playInto(pSeqr, pSeq, kAID_MistyBSCycle);
    case 0x112:
        return playInto(pSeqr, pSeq, kAID_MistyFSCycle);
    case 0x113:
        return playInto(pSeqr, pSeq, kAID_RodeoBSCycle);
    case 0x114:
        return playInto(pSeqr, pSeq, kAID_RodeoFSCycle);
    default:
        return kAID_Invalid;
    }
}
#endif

INCLUDE_ASM("ai/rideranim", onExpireBLENDTO_AIR__10cRiderAnimP14cAnimSequencerP13cAnimSequence);
#ifdef SKIP_ASM
tAIAnimID cRiderAnim::onExpireBLENDTO_AIR(cAnimSequencer* pSeqr, cAnimSequence* pSeq)
{
    if (FERider != 0) {
        return playBlendIn(pSeqr, pSeq, static_cast<tAIAnimID>(0x1B4)); // a front-end rider's air cycle; unnamed
    }
    return playBlendIn(pSeqr, pSeq, kAID_AirCycle);
}
#endif

INCLUDE_ASM("ai/rideranim", onExpireINTO_CRUISE__10cRiderAnimP14cAnimSequencerP13cAnimSequence);
#ifdef SKIP_ASM
tAIAnimID cRiderAnim::onExpireINTO_CRUISE(cAnimSequencer* pSeqr, cAnimSequence* pSeq)
{
    return playInto(pSeqr, pSeq, kAID_CruiseFwd);
}
#endif

INCLUDE_ASM("ai/rideranim", onExpireINTO_FL_STAND__10cRiderAnimP14cAnimSequencerP13cAnimSequence);
#ifdef SKIP_ASM
tAIAnimID cRiderAnim::onExpireINTO_FL_STAND(cAnimSequencer* pSeqr, cAnimSequence* pSeq)
{
    return playInto(pSeqr, pSeq, kAID_FinishStand);
}
#endif

INCLUDE_ASM("ai/rideranim", onExpireINTO_RSFS__10cRiderAnimP14cAnimSequencerP13cAnimSequence);
#ifdef SKIP_ASM
tAIAnimID cRiderAnim::onExpireINTO_RSFS(cAnimSequencer* pSeqr, cAnimSequence* pSeq)
{
    return playInto(pSeqr, pSeq, kAID_RSFSBalance); // what INTO_RSFS leads into; unnamed
}
#endif

INCLUDE_ASM("ai/rideranim", onExpireINTO_PRESS__10cRiderAnimP14cAnimSequencerP13cAnimSequence);
#ifdef SKIP_ASM
tAIAnimID cRiderAnim::onExpireINTO_PRESS(cAnimSequencer* pSeqr, cAnimSequence* pSeq)
{
    // The two press cycles have no PSP names.
    if (Rider->PressMode == kPM_Nose) {
        return playBlendIn(pSeqr, pSeq, kAID_NoseBalance);
    }
    return playBlendIn(pSeqr, pSeq, kAID_TailBalance);
}
#endif

INCLUDE_ASM("ai/rideranim", onExpireBLENDTO_CRUISE__10cRiderAnimP14cAnimSequencerP13cAnimSequence);
#ifdef SKIP_ASM
tAIAnimID cRiderAnim::onExpireBLENDTO_CRUISE(cAnimSequencer* pSeqr, cAnimSequence* pSeq)
{
    return playBlendIn(pSeqr, pSeq, kAID_CruiseFwd);
}
#endif

INCLUDE_ASM("ai/rideranim", onExpireBLENDTO_RAIL__10cRiderAnimP14cAnimSequencerP13cAnimSequence);
#ifdef SKIP_ASM
// Picks the rail animation that follows the blend that just ended (the IDs are unnamed).
tAIAnimID cRiderAnim::onExpireBLENDTO_RAIL(cAnimSequencer* pSeqr, cAnimSequence* pSeq)
{
    tAIAnimID anim;
    switch (pSeq->SequenceID) {
    case 0x45:
        anim = kAID_RSBSBalance;
        break;
    case 0x46:
        anim = kAID_RSFSBalance;
        break;
    default:
        anim = kAID_RSBalance;
        break;
    }
    return playBlendIn(pSeqr, pSeq, anim);
}
#endif

INCLUDE_ASM("ai/rideranim", onExpireBLENDTO_GEAR_CYC__10cRiderAnimP14cAnimSequencerP13cAnimSequence);
#ifdef SKIP_ASM
tAIAnimID cRiderAnim::onExpireBLENDTO_GEAR_CYC(cAnimSequencer* pSeqr, cAnimSequence* pSeq)
{
    return playBlendIn(pSeqr, pSeq, static_cast<tAIAnimID>(0x1B2)); // what BLENDTO_GEAR_CYC blends into; unnamed
}
#endif

INCLUDE_ASM("ai/rideranim", onExpireNOP__10cRiderAnimP14cAnimSequencerP13cAnimSequence);
#ifdef SKIP_ASM
tAIAnimID cRiderAnim::onExpireNOP(cAnimSequencer* pSeqr, cAnimSequence* pSeq)
{
    pSeqr->expire(pSeq);
    return kAID_Invalid;
}
#endif

INCLUDE_ASM("ai/rideranim", triggerAnimSound__10cRiderAnimUs);
#ifdef SKIP_ASM
void cRiderAnim::triggerAnimSound(unsigned short soundID)
{
    if (Rider != 0) {
        gSSXAudio->PlayAniTag(Rider, soundID);
    }
}
#endif

INCLUDE_ASM("ai/rideranim", mapAIDToGAD__C10cRiderAnim9tAIAnimID);
#ifdef SKIP_ASM
// Which animation data plays for an AI animation, for this rider's animation set.
tGameAnimDataID cRiderAnim::mapAIDToGAD(tAIAnimID aid) const
{
    unsigned int filter = 0;
    if (FERider)
    {
        filter = FERider->getAnimFilter();
    }
    else if (Rider)
    {
        filter = Rider->getAnimFilter();
    }
    return AIAnimEventMap->mapAIDToGAD(aid, filter);
}
#endif

INCLUDE_ASM("ai/rideranim", linkToRider__10cRiderAnimP6cRider);
#ifdef SKIP_ASM
void cRiderAnim::linkToRider(cRider* rider)
{
    FERider = 0;
    Rider = rider;
    AnimModel = rider->getAnimModel();
}
#endif

INCLUDE_ASM("ai/rideranim", linkToFERider__10cRiderAnimP8cFERider);
#ifdef SKIP_ASM
void cRiderAnim::linkToFERider(cFERider* rider)
{
    FERider = rider;
    Rider = 0;
    AnimModel = rider->mpAnimModel;
}
#endif

INCLUDE_ASM("ai/rideranim", writeToReplayFrame__10cRiderAnimP15cReplayFramePtr);
#ifdef SKIP_ASM
void cRiderAnim::writeToReplayFrame(cReplayFramePtr* data)
{
    // the base state up to the sequencer pointer, then each sequencer
    data->write(reinterpret_cast<char*>(this), 0x50);
    for (int i = 0; i < kSEQR_Num; i++)
        Sequencer[i].writeToReplayFrame(data);
}
#endif

INCLUDE_ASM("ai/rideranim", readFromReplayFrame__10cRiderAnimP15cReplayFramePtr);
#ifdef SKIP_ASM
void cRiderAnim::readFromReplayFrame(cReplayFramePtr* data)
{
    data->read(reinterpret_cast<char*>(this), 0x50);
    for (int i = 0; i < kSEQR_Num; i++) {
        Sequencer[i].expireAll();
        Sequencer[i].readFromReplayFrame(data);
    }
}
#endif

