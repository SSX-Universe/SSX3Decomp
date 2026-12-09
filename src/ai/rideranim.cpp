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

INCLUDE_ASM("ai/rideranim", updateRule__10cRiderAnimP14cAnimSequencerP13cAnimSequencef);
#ifdef SKIP_ASM
// Advances a sequence by its update rule. Unless the rule expired it, the local human's rider plays the
// sounds of the tags it passed.
void cRiderAnim::updateRule(cAnimSequencer* sequencer, cAnimSequence* sequence, float time)
{
    int expired = false;
    switch (cAIAnimEventMap::getUpdateRule(static_cast<tAIAnimID>(sequence->SequenceID))) {
    case 0:
        expired = onUpdateFWD(sequencer, sequence, time);
        break;
    case 1:
        expired = onUpdateHOLD_LAST(sequencer, sequence, time);
        break;
    case 2:
        expired = onUpdateCYCLE(sequencer, sequence, time);
        break;
    case 3:
        expired = onUpdateASYNC_CRUISE3(sequencer, sequence, time);
        break;
    case 4:
        expired = onUpdateASYNC_CRUISE5(sequencer, sequence, time);
        break;
    case 5:
        expired = onUpdateASYNC_RAIL(sequencer, sequence, time);
        break;
    case 6:
        expired = onUpdateASYNC_BRAKE(sequencer, sequence, time);
        break;
    case 7:
        expired = onUpdateASYNC_PREWIND(sequencer, sequence, time);
        break;
    case 8:
        expired = onUpdateASYNC_GATEROCK(sequencer, sequence, time);
        break;
    case 9:
        expired = onUpdateASYNC_HANDPLANT(sequencer, sequence, time);
        break;
    case 10:
        expired = onUpdateASYNC_UBERGRIND(sequencer, sequence, time);
        break;
    case 11:
        expired = onUpdateASYNC_AIR_ADJ(sequencer, sequence, time);
        break;
    case 12:
        expired = onUpdateASYNC_AIR_CYC(sequencer, sequence, time);
        break;
    case 13:
        expired = onUpdateASYNC_BP_PIVOT(sequencer, sequence, time);
        break;
    case 14:
        expired = onUpdateASYNC_BP_INTO(sequencer, sequence, time);
        break;
    case 15:
        expired = onUpdateASYNC_BP_BAL(sequencer, sequence, time);
        break;
    }
    if (!expired && Rider && Rider->isLocalHuman()) {
        checkForSoundEvents(sequence);
    }
}
#endif

INCLUDE_ASM("ai/rideranim", expireRule__10cRiderAnimP14cAnimSequencerP13cAnimSequence);
#ifdef SKIP_ASM
// Runs the finished animation's expire rule; the handler returns what now plays on that sequencer.
void cRiderAnim::expireRule(cAnimSequencer* sequencer, cAnimSequence* sequence)
{
    int index = sequencer - Sequencer;
    switch (cAIAnimEventMap::getExpireRule(static_cast<tAIAnimID>(sequence->SequenceID))) {
    case 0:
        CurrentAnimID[index] = onExpireNOP(sequencer, sequence);
        break;
    case 1:
        CurrentAnimID[index] = onExpireINTO_AIR(sequencer, sequence);
        break;
    case 2:
        CurrentAnimID[index] = onExpireINTO_SPIN_CYC(sequencer, sequence);
        break;
    case 3:
        CurrentAnimID[index] = onExpireINTO_CRUISE(sequencer, sequence);
        break;
    case 4:
        CurrentAnimID[index] = onExpireBLENDTO_CRUISE(sequencer, sequence);
        break;
    case 5:
        CurrentAnimID[index] = onExpireBLENDTO_AIR(sequencer, sequence);
        break;
    case 6:
        CurrentAnimID[index] = onExpireBLENDTO_RAIL(sequencer, sequence);
        break;
    case 7:
        CurrentAnimID[index] = onExpireINTO_FL_STAND(sequencer, sequence);
        break;
    case 8:
        CurrentAnimID[index] = onExpireINTO_RSFS(sequencer, sequence);
        break;
    case 9:
        CurrentAnimID[index] = onExpireINTO_PRESS(sequencer, sequence);
        break;
    case 10:
        CurrentAnimID[index] = onExpireBLENDTO_GEAR_CYC(sequencer, sequence);
        break;
    }
}
#endif

INCLUDE_ASM("ai/rideranim", checkForSoundEvents__10cRiderAnimP13cAnimSequence);
#ifdef SKIP_ASM
// Plays the sound of each tag the animation has just reached (tag IDs with the top bit set are sounds).
void cRiderAnim::checkForSoundEvents(cAnimSequence* sequence)
{
    tAnimID anim = sequence->getAnimID(0);
    int numTags = cAnimDataBase::getAnimDataBase()->getNumTags(anim);
    for (int i = 0; i < numTags; i++) {
        if (sequence->isEventJustSet(i)) {
            unsigned short tag = cAnimDataBase::getAnimDataBase()->getTagID(sequence->getAnimID(0), i);
            if (tag & 0x8000) {
                sequence->clearEvent(i);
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
int cRiderAnim::updatePosNegSlider(cAnimSequencer* sequencer, cAnimSequence* sequence, float time,
                                   tGameAnimDataID first, tGameAnimDataID second, float slider)
{
    if (slider < 0.0f) {
        sequence->setSubAnim(0, cGameAnimMap::TheGameAnimMap->getMap(second));
        sequence->setSubAnimTime(0, -slider * sequence->getTotalTime(0));
    } else {
        sequence->setSubAnim(0, cGameAnimMap::TheGameAnimMap->getMap(first));
        sequence->setSubAnimTime(0, slider * sequence->getTotalTime(0));
    }
    if (sequence->updateWeight(time * (1.0f / 60.0f))) {
        sequencer->expire(sequence);
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("ai/rideranim", update3Cycle__10cRiderAnimP14cAnimSequencerP13cAnimSequencef15tGameAnimDataIDN24f);
#ifdef SKIP_ASM
// Blends the middle animation with the first or third one by the size of value; the second follows the
// progress of the first.
int cRiderAnim::update3Cycle(cAnimSequencer* sequencer, cAnimSequence* sequence, float time, tGameAnimDataID first,
                             tGameAnimDataID second, tGameAnimDataID third, float value)
{
    sequence->setSubAnim(0, cGameAnimMap::TheGameAnimMap->getMap(second));
    if (value > 0.0f) {
        sequence->setSubAnim(1, cGameAnimMap::TheGameAnimMap->getMap(third));
    } else {
        value = -value;
        sequence->setSubAnim(1, cGameAnimMap::TheGameAnimMap->getMap(first));
    }
    sequence->setSubAnimWeight(0, 1.0f - value);
    sequence->setSubAnimWeight(1, value);
    sequence->setSubAnimType(0, cAnimSequence::kSequenceLoop);
    float timeStep = time * (1.0f / 60.0f);
    sequence->updateSubAnim(0, timeStep);
    sequence->setSubAnimTime(1, sequence->getTime(0) / sequence->getTotalTime(0) * sequence->getTotalTime(1));
    if (sequence->updateWeight(timeStep)) {
        sequencer->expire(sequence);
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("ai/rideranim", update5Cycle__10cRiderAnimP14cAnimSequencerP13cAnimSequencef15tGameAnimDataIDN44f);
#ifdef SKIP_ASM
// Blends the pair of neighbouring animations around value (-1 to 1 across the five), keeping the progress of
// the primary one when it changes.
int cRiderAnim::update5Cycle(cAnimSequencer* sequencer, cAnimSequence* sequence, float time, tGameAnimDataID first,
                             tGameAnimDataID second, tGameAnimDataID third, tGameAnimDataID fourth,
                             tGameAnimDataID fifth, float value)
{
    tGameAnimDataID primary;
    tGameAnimDataID other;
    float weight;
    if (value > 0.5f) {
        primary = fifth;
        other = fourth;
        weight = (value - 0.5f) * 2.0f;
    } else if (value > 0.0f) {
        primary = fourth;
        other = third;
        weight = value * 2.0f;
    } else if (value > -0.5f) {
        primary = third;
        other = second;
        weight = value * 2.0f + 1.0f;
    } else {
        primary = second;
        other = first;
        weight = (value + 1.0f) * 2.0f;
    }
    if (cGameAnimMap::TheGameAnimMap->getMap(primary) != sequence->SubAnims[0].AnimID) {
        float percent = sequence->getTime(0) / sequence->getTotalTime(0);
        sequence->setSubAnim(0, cGameAnimMap::TheGameAnimMap->getMap(primary));
        sequence->setSubAnimTime(0, sequence->getTotalTime(0) * percent);
    }
    sequence->setSubAnim(1, cGameAnimMap::TheGameAnimMap->getMap(other));
    sequence->setSubAnimWeight(0, weight);
    sequence->setSubAnimWeight(1, 1.0f - weight);
    sequence->setSubAnimType(0, cAnimSequence::kSequenceLoop);
    float timeStep = time * (1.0f / 60.0f);
    sequence->updateSubAnim(0, timeStep);
    sequence->setSubAnimTime(1, sequence->getTime(0) / sequence->getTotalTime(0) * sequence->getTotalTime(1));
    if (sequence->updateWeight(timeStep)) {
        sequencer->expire(sequence);
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("ai/rideranim", updateIntoCycle__10cRiderAnimP14cAnimSequencerP13cAnimSequencef15tGameAnimDataIDT4);
#ifdef SKIP_ASM
// Plays first once, then loops second.
int cRiderAnim::updateIntoCycle(cAnimSequencer* sequencer, cAnimSequence* sequence, float time,
                                tGameAnimDataID first, tGameAnimDataID second)
{
    if (sequence->SubAnims[0].AnimID == cGameAnimMap::TheGameAnimMap->getMap(first)) {
        sequence->setSubAnimType(0, cAnimSequence::kSequenceHold);
        sequence->updateSubAnim(0, time * (1.0f / 60.0f));
        if (sequence->getTime(0) >= sequence->getTotalTime(0)) {
            sequence->setSubAnim(0, cGameAnimMap::TheGameAnimMap->getMap(second));
            sequence->setSubAnimType(0, cAnimSequence::kSequenceLoop);
            sequence->setSubAnimTime(0, 0.0f);
        }
    } else {
        sequence->updateSubAnim(0, time * (1.0f / 60.0f));
    }
    if (sequence->updateWeight(time * (1.0f / 60.0f))) {
        sequencer->expire(sequence);
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("ai/rideranim", onUpdateASYNC_CRUISE3__10cRiderAnimP14cAnimSequencerP13cAnimSequencef);
#ifdef SKIP_ASM
// The lean slider is negated when the rider is riding fakie.
int cRiderAnim::onUpdateASYNC_CRUISE3(cAnimSequencer* sequencer, cAnimSequence* sequence, float time)
{
    float lean = Rider->IsRidingFakie ? -Rider->AnimLean.Value : Rider->AnimLean.Value;
    tGameAnimDataID first;
    tGameAnimDataID second;
    tGameAnimDataID third;
    if (sequence->SequenceID == 7) {
        first = kGAD_RCROUCHSLOW_TURN_HS_CYC;
        second = kGAD_RCROUCHSLOW_FWD_CYC;
        third = kGAD_RCROUCHSLOW_TURN_TS_CYC;
    } else if (sequence->SequenceID != 10) {
        first = kGAD_RAIR_HS_CYC;
        second = kGAD_RAIR_NORM_CYC;
        third = kGAD_RAIR_TS_CYC;
    } else {
        first = kGAD_RAIR_HS_CYC;
        second = kGAD_RAIR_CROUCH_CYC;
        third = kGAD_RAIR_TS_CYC;
    }
    return update3Cycle(sequencer, sequence, time, first, second, third, lean);
}
#endif

INCLUDE_ASM("ai/rideranim", onUpdateASYNC_CRUISE5__10cRiderAnimP14cAnimSequencerP13cAnimSequencef);
#ifdef SKIP_ASM
// As onUpdateASYNC_CRUISE3, with a five-way blend.
int cRiderAnim::onUpdateASYNC_CRUISE5(cAnimSequencer* sequencer, cAnimSequence* sequence, float time)
{
    float lean = Rider->IsRidingFakie ? -Rider->AnimLean.Value : Rider->AnimLean.Value;
    tGameAnimDataID first;
    tGameAnimDataID second;
    tGameAnimDataID third;
    tGameAnimDataID fourth;
    tGameAnimDataID fifth;
    if (sequence->SequenceID == 6) {
        first = kGAD_RCROUCH_TURN_HS_2_CYC;
        second = kGAD_RCROUCH_TURN_HS_1_CYC;
        third = kGAD_RCROUCH_FWD_CYC;
        fourth = kGAD_RCROUCH_TURN_TS_1_CYC;
        fifth = kGAD_RCROUCH_TURN_TS_2_CYC;
    } else if (sequence->SequenceID == 8) {
        first = kGAD_RFAST_TURN_HS_2_CYC;
        second = kGAD_RFAST_TURN_HS_1_CYC;
        third = kGAD_RFAST_FWD_CYC;
        fourth = kGAD_RFAST_TURN_TS_1_CYC;
        fifth = kGAD_RFAST_TURN_TS_2_CYC;
    } else if (sequence->SequenceID == 14) {
        first = kGAD_RICE_HS_2_CYC;
        second = kGAD_RICE_HS_1_CYC;
        third = kGAD_RICE_FWD_CYC;
        fourth = kGAD_RICE_TS_1_CYC;
        fifth = kGAD_RICE_TS_2_CYC;
    } else if (sequence->SequenceID != 15) {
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
    return update5Cycle(sequencer, sequence, time, first, second, third, fourth, fifth, lean);
}
#endif

INCLUDE_ASM("ai/rideranim", onUpdateASYNC_RAIL__10cRiderAnimP14cAnimSequencerP13cAnimSequencef);
#ifdef SKIP_ASM
// The balance slider is negated when the rider is riding fakie (the sequence and animation IDs are unnamed).
int cRiderAnim::onUpdateASYNC_RAIL(cAnimSequencer* sequencer, cAnimSequence* sequence, float time)
{
    float balance = Rider->IsRidingFakie ? -Rider->AnimRailBalance.Value : Rider->AnimRailBalance.Value;
    tGameAnimDataID first;
    tGameAnimDataID second;
    tGameAnimDataID third;
    if (sequence->SequenceID == 0x12) {
        first = kGAD_RS_BAL_R_CYC;
        second = kGAD_RS_FWD_CYC;
        third = kGAD_RS_BAL_L_CYC;
    } else if (sequence->SequenceID != 0x13) {
        first = kGAD_RSBS_BAL_R_CYC;
        second = kGAD_RSBS_FWD_CYC;
        third = kGAD_RSBS_BAL_L_CYC;
    } else {
        first = kGAD_RSFS_BAL_R_CYC;
        second = kGAD_RSFS_FWD_CYC;
        third = kGAD_RSFS_BAL_L_CYC;
    }
    return update3Cycle(sequencer, sequence, time, first, second, third, balance);
}
#endif

INCLUDE_ASM("ai/rideranim", onUpdateASYNC_BRAKE__10cRiderAnimP14cAnimSequencerP13cAnimSequencef);
#ifdef SKIP_ASM
// The brake slider is negated unless the rider is riding fakie.
int cRiderAnim::onUpdateASYNC_BRAKE(cAnimSequencer* sequencer, cAnimSequence* sequence, float time)
{
    float brake = Rider->IsRidingFakie ? Rider->Brake.Value : -Rider->Brake.Value;
    return update3Cycle(sequencer, sequence, time, kGAD_R_BRAKE_HS2_CYC, kGAD_R_BRAKE_FWD_CYC, kGAD_R_BRAKE_TS2_CYC,
                 brake);
}
#endif

INCLUDE_ASM("ai/rideranim", onUpdateASYNC_UBERGRIND__10cRiderAnimP14cAnimSequencerP13cAnimSequencef);
#ifdef SKIP_ASM
// Each uber grind balances with its own animation pair (the IDs have no PSP names).
int cRiderAnim::onUpdateASYNC_UBERGRIND(cAnimSequencer* sequencer, cAnimSequence* sequence, float time)
{
    if (sequence->SequenceID == 0xDA) {
        return updatePosNegSlider(sequencer, sequence, time, kGAD_RSFS_GRIND1_BAL_L,
                                  kGAD_RSFS_GRIND1_BAL_R, Rider->AnimRailBalance.Value);
    } else if (sequence->SequenceID == 0xE2) {
        return updatePosNegSlider(sequencer, sequence, time, kGAD_RSFS_GRIND2_BAL_L,
                                  kGAD_RSFS_GRIND2_BAL_R, Rider->AnimRailBalance.Value);
    } else if (sequence->SequenceID == 0xEA) {
        return updatePosNegSlider(sequencer, sequence, time, kGAD_RSFS_GRIND3_BAL_L,
                                  kGAD_RSFS_GRIND3_BAL_R, Rider->AnimRailBalance.Value);
    } else {
        return updatePosNegSlider(sequencer, sequence, time, kGAD_RSFS_GRIND4_BAL_L,
                                  kGAD_RSFS_GRIND4_BAL_R, Rider->AnimRailBalance.Value);
    }
}
#endif

INCLUDE_ASM("ai/rideranim", onUpdateASYNC_PREWIND__10cRiderAnimP14cAnimSequencerP13cAnimSequencef);
#ifdef SKIP_ASM
// The wind-up animation follows the stronger of the two prewinds; only its weight is advanced by time.
int cRiderAnim::onUpdateASYNC_PREWIND(cAnimSequencer* sequencer, cAnimSequence* sequence, float time)
{
    float spin = EA::Math::fAbs(Rider->PrewindSpin.Value);
    float flip = EA::Math::fAbs(Rider->PrewindFlip.Value);
    float prewind = flip < spin ? spin : flip;
    sequence->setSubAnimTime(0, prewind * sequence->getTotalTime(0));
    if (sequence->updateWeight(time * (1.0f / 60.0f))) {
        sequencer->expire(sequence);
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("ai/rideranim", onUpdateASYNC_AIR_ADJ__10cRiderAnimP14cAnimSequencerP13cAnimSequencef);
#ifdef SKIP_ASM
// Mid-air adjustments: each air adjust sequence layers its own animation (the IDs have no PSP names) over the
// base pose, weighted by the stronger of the two air adjust sliders.
int cRiderAnim::onUpdateASYNC_AIR_ADJ(cAnimSequencer* sequencer, cAnimSequence* sequence, float time)
{
    int anim = 0xA5;
    switch (sequence->SequenceID) {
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
    sequence->setSubAnim(1, cGameAnimMap::TheGameAnimMap->getMap(static_cast<tGameAnimDataID>(anim)));
    sequence->setSubAnimType(1, cAnimSequence::kSequenceLoop);
    float rotLR = EA::Math::fAbs(Rider->AirAdjRotLR.Value);
    float rotFB = EA::Math::fAbs(Rider->AirAdjRotFB.Value);
    float amount = rotFB < rotLR ? rotLR : rotFB;
    float one = 1.0f;
    amount = bracket(0.0f, amount, one);
    float weight = amount * 0.75f + 0.25f;
    sequence->setSubAnimWeight(0, one - weight);
    sequence->setSubAnimWeight(1, weight);
    sequence->setSubAnimTime(0, amount * sequence->getTotalTime(0));
    float timeStep = time * (1.0f / 60.0f);
    sequence->updateSubAnim(1, timeStep);
    if (sequence->updateWeight(timeStep)) {
        sequencer->expire(sequence);
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("ai/rideranim", onUpdateASYNC_AIR_CYC__10cRiderAnimP14cAnimSequencerP13cAnimSequencef);
#ifdef SKIP_ASM
int cRiderAnim::onUpdateASYNC_AIR_CYC(cAnimSequencer* sequencer, cAnimSequence* sequence, float time)
{
    return updateIntoCycle(sequencer, sequence, time, kGAD_A_CYC_1, kGAD_A_CYC_2);
}
#endif

INCLUDE_ASM("ai/rideranim", onUpdateASYNC_GATEROCK__10cRiderAnimP14cAnimSequencerP13cAnimSequencef);
#ifdef SKIP_ASM
// The rock animation follows how far the rider is pulled back; only its weight is advanced by time.
int cRiderAnim::onUpdateASYNC_GATEROCK(cAnimSequencer* sequencer, cAnimSequence* sequence, float time)
{
    sequence->setSubAnimTime(0, sequence->getTotalTime(0) * Rider->RiderHandler->getGateAnticipate());
    if (sequence->updateWeight(time * (1.0f / 60.0f))) {
        sequencer->expire(sequence);
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("ai/rideranim", onUpdateASYNC_HANDPLANT__10cRiderAnimP14cAnimSequencerP13cAnimSequencef);
#ifdef SKIP_ASM
// Sequence 0x2D balances with its own animation pair (the IDs have no PSP names). Returning
// updatePosNegSlider's result is what merges the two calls into one, as in retail.
int cRiderAnim::onUpdateASYNC_HANDPLANT(cAnimSequencer* sequencer, cAnimSequence* sequence, float time)
{
    float balance = Rider->HandplantBalance.Value;
    if (sequence->SequenceID == 0x2D) {
        return updatePosNegSlider(sequencer, sequence, time, kGAD_HPHS_BAL_REFLECT,
                                  kGAD_HPHS_BAL_THROUGH, balance);
    } else {
        return updatePosNegSlider(sequencer, sequence, time, kGAD_HPTS_BAL_REFLECT,
                                  kGAD_HPTS_BAL_THROUGH, balance);
    }
}
#endif

INCLUDE_ASM("ai/rideranim", onUpdateASYNC_BP_BAL__10cRiderAnimP14cAnimSequencerP13cAnimSequencef);
#ifdef SKIP_ASM
// The board press balance slider runs from -1 to 1 (the sequence and animation IDs are unnamed).
int cRiderAnim::onUpdateASYNC_BP_BAL(cAnimSequencer* sequencer, cAnimSequence* sequence, float time)
{
    float balance = bracket(-1.0f, Rider->BoardPressBal.Value * 2.0f - 1.0f, 1.0f);
    tGameAnimDataID first;
    tGameAnimDataID second;
    tGameAnimDataID third;
    if (sequence->SequenceID != 0x1C) {
        first = kGAD_BP_TAIL_BAL_BWD_CYC;
        second = kGAD_BP_TAIL_CYC;
        third = kGAD_BP_TAIL_BAL_FWD_CYC;
    } else {
        first = kGAD_BP_NOSE_BAL_FWD_CYC;
        second = kGAD_BP_NOSE_CYC;
        third = kGAD_BP_NOSE_BAL_BWD_CYC;
    }
    return update3Cycle(sequencer, sequence, time, first, second, third, balance);
}
#endif

INCLUDE_ASM("ai/rideranim", onUpdateASYNC_BP_INTO__10cRiderAnimP14cAnimSequencerP13cAnimSequencef);
#ifdef SKIP_ASM
// The board press entry animation follows the entry slider; sequences 0x19 and 0x21 (unnamed) play it
// backwards. Only its weight is advanced by time.
int cRiderAnim::onUpdateASYNC_BP_INTO(cAnimSequencer* sequencer, cAnimSequence* sequence, float time)
{
    float into;
    if (sequence->SequenceID == 0x19 || sequence->SequenceID == 0x21) {
        float reversed = bracket(0.0f, 1.0f - Rider->BoardPressInto.Value, 1.0f);
        into = reversed;
    } else {
        into = Rider->BoardPressInto.Value;
    }
    sequence->setSubAnimTime(0, into * sequence->getTotalTime(0));
    if (sequence->updateWeight(time * (1.0f / 60.0f))) {
        sequencer->expire(sequence);
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("ai/rideranim", onUpdateASYNC_BP_PIVOT__10cRiderAnimP14cAnimSequencerP13cAnimSequencef);
#ifdef SKIP_ASM
// The board press pivot animation follows the size of the pivot slider; sequences 0x25 and 0x26 (unnamed)
// play it backwards. Only its weight is advanced by time.
int cRiderAnim::onUpdateASYNC_BP_PIVOT(cAnimSequencer* sequencer, cAnimSequence* sequence, float time)
{
    float pivot;
    if (sequence->SequenceID == 0x25) {
        pivot = 1.0f - EA::Math::fAbs(Rider->BoardPressPivot.Value);
    } else if (sequence->SequenceID == 0x26) {
        pivot = 1.0f - EA::Math::fAbs(Rider->BoardPressPivot.Value);
    } else {
        pivot = EA::Math::fAbs(Rider->BoardPressPivot.Value);
    }
    sequence->setSubAnimTime(0, bracket(0.0f, pivot, 1.0f) * sequence->getTotalTime(0));
    if (sequence->updateWeight(time * (1.0f / 60.0f))) {
        sequencer->expire(sequence);
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("ai/rideranim", onUpdateFWD__10cRiderAnimP14cAnimSequencerP13cAnimSequencef);
#ifdef SKIP_ASM
int cRiderAnim::onUpdateFWD(cAnimSequencer* sequencer, cAnimSequence* sequence, float time)
{
    return sequencer->update(time * (1.0f / 60.0f), sequence);
}
#endif

INCLUDE_ASM("ai/rideranim", onUpdateHOLD_LAST__10cRiderAnimP14cAnimSequencerP13cAnimSequencef);
#ifdef SKIP_ASM
int cRiderAnim::onUpdateHOLD_LAST(cAnimSequencer* sequencer, cAnimSequence* sequence, float time)
{
    return sequencer->update(time * (1.0f / 60.0f), sequence);
}
#endif

INCLUDE_ASM("ai/rideranim", onUpdateCYCLE__10cRiderAnimP14cAnimSequencerP13cAnimSequencef);
#ifdef SKIP_ASM
int cRiderAnim::onUpdateCYCLE(cAnimSequencer* sequencer, cAnimSequence* sequence, float time)
{
    return sequencer->update(time * (1.0f / 60.0f), sequence);
}
#endif

INCLUDE_ASM("ai/rideranim", onExpireINTO_AIR__10cRiderAnimP14cAnimSequencerP13cAnimSequence);
#ifdef SKIP_ASM
tAIAnimID cRiderAnim::onExpireINTO_AIR(cAnimSequencer* sequencer, cAnimSequence* sequence)
{
    return playInto(sequencer, sequence, kAID_AirCycle);
}
#endif

INCLUDE_ASM("ai/rideranim", onExpireINTO_SPIN_CYC__10cRiderAnimP14cAnimSequencerP13cAnimSequence);
#ifdef SKIP_ASM
// Leads each spin-in sequence into its spin cycle (the animation IDs are unnamed).
tAIAnimID cRiderAnim::onExpireINTO_SPIN_CYC(cAnimSequencer* sequencer, cAnimSequence* sequence)
{
    switch (sequence->SequenceID) {
    case 0x10F:
    case 0x11D:
        return playInto(sequencer, sequence, static_cast<tAIAnimID>(0x123));
    case 0x110:
    case 0x118:
    case 0x119:
    case 0x11E:
        return playInto(sequencer, sequence, static_cast<tAIAnimID>(0x124));
    case 0x10D:
    case 0x116:
    case 0x11B:
        return playInto(sequencer, sequence, static_cast<tAIAnimID>(0x121));
    case 0x10E:
    case 0x117:
    case 0x11C:
        return playInto(sequencer, sequence, static_cast<tAIAnimID>(0x122));
    case 0x111:
        return playInto(sequencer, sequence, static_cast<tAIAnimID>(0x125));
    case 0x112:
        return playInto(sequencer, sequence, static_cast<tAIAnimID>(0x126));
    case 0x113:
        return playInto(sequencer, sequence, static_cast<tAIAnimID>(0x127));
    case 0x114:
        return playInto(sequencer, sequence, static_cast<tAIAnimID>(0x128));
    default:
        return kAID_Invalid;
    }
}
#endif

INCLUDE_ASM("ai/rideranim", onExpireBLENDTO_AIR__10cRiderAnimP14cAnimSequencerP13cAnimSequence);
#ifdef SKIP_ASM
tAIAnimID cRiderAnim::onExpireBLENDTO_AIR(cAnimSequencer* sequencer, cAnimSequence* sequence)
{
    if (FERider != 0) {
        return playBlendIn(sequencer, sequence, static_cast<tAIAnimID>(0x1B4)); // a front-end rider's air cycle; unnamed
    }
    return playBlendIn(sequencer, sequence, kAID_AirCycle);
}
#endif

INCLUDE_ASM("ai/rideranim", onExpireINTO_CRUISE__10cRiderAnimP14cAnimSequencerP13cAnimSequence);
#ifdef SKIP_ASM
tAIAnimID cRiderAnim::onExpireINTO_CRUISE(cAnimSequencer* sequencer, cAnimSequence* sequence)
{
    return playInto(sequencer, sequence, kAID_CruiseFwd);
}
#endif

INCLUDE_ASM("ai/rideranim", onExpireINTO_FL_STAND__10cRiderAnimP14cAnimSequencerP13cAnimSequence);
#ifdef SKIP_ASM
tAIAnimID cRiderAnim::onExpireINTO_FL_STAND(cAnimSequencer* sequencer, cAnimSequence* sequence)
{
    return playInto(sequencer, sequence, kAID_FinishStand);
}
#endif

INCLUDE_ASM("ai/rideranim", onExpireINTO_RSFS__10cRiderAnimP14cAnimSequencerP13cAnimSequence);
#ifdef SKIP_ASM
tAIAnimID cRiderAnim::onExpireINTO_RSFS(cAnimSequencer* sequencer, cAnimSequence* sequence)
{
    return playInto(sequencer, sequence, static_cast<tAIAnimID>(0x13)); // what INTO_RSFS leads into; unnamed
}
#endif

INCLUDE_ASM("ai/rideranim", onExpireINTO_PRESS__10cRiderAnimP14cAnimSequencerP13cAnimSequence);
#ifdef SKIP_ASM
tAIAnimID cRiderAnim::onExpireINTO_PRESS(cAnimSequencer* sequencer, cAnimSequence* sequence)
{
    // The two press cycles have no PSP names.
    if (Rider->PressMode == kPM_Nose) {
        return playBlendIn(sequencer, sequence, static_cast<tAIAnimID>(0x1C));
    }
    return playBlendIn(sequencer, sequence, static_cast<tAIAnimID>(0x24));
}
#endif

INCLUDE_ASM("ai/rideranim", onExpireBLENDTO_CRUISE__10cRiderAnimP14cAnimSequencerP13cAnimSequence);
#ifdef SKIP_ASM
tAIAnimID cRiderAnim::onExpireBLENDTO_CRUISE(cAnimSequencer* sequencer, cAnimSequence* sequence)
{
    return playBlendIn(sequencer, sequence, kAID_CruiseFwd);
}
#endif

INCLUDE_ASM("ai/rideranim", onExpireBLENDTO_RAIL__10cRiderAnimP14cAnimSequencerP13cAnimSequence);
#ifdef SKIP_ASM
// Picks the rail animation that follows the blend that just ended (the IDs are unnamed).
tAIAnimID cRiderAnim::onExpireBLENDTO_RAIL(cAnimSequencer* sequencer, cAnimSequence* sequence)
{
    tAIAnimID anim;
    switch (sequence->SequenceID) {
    case 0x45:
        anim = static_cast<tAIAnimID>(0x14);
        break;
    case 0x46:
        anim = static_cast<tAIAnimID>(0x13);
        break;
    default:
        anim = static_cast<tAIAnimID>(0x12);
        break;
    }
    return playBlendIn(sequencer, sequence, anim);
}
#endif

INCLUDE_ASM("ai/rideranim", onExpireBLENDTO_GEAR_CYC__10cRiderAnimP14cAnimSequencerP13cAnimSequence);
#ifdef SKIP_ASM
tAIAnimID cRiderAnim::onExpireBLENDTO_GEAR_CYC(cAnimSequencer* sequencer, cAnimSequence* sequence)
{
    return playBlendIn(sequencer, sequence, static_cast<tAIAnimID>(0x1B2)); // what BLENDTO_GEAR_CYC blends into; unnamed
}
#endif

INCLUDE_ASM("ai/rideranim", onExpireNOP__10cRiderAnimP14cAnimSequencerP13cAnimSequence);
#ifdef SKIP_ASM
tAIAnimID cRiderAnim::onExpireNOP(cAnimSequencer* sequencer, cAnimSequence* sequence)
{
    sequencer->expire(sequence);
    return kAID_Invalid;
}
#endif

INCLUDE_ASM("ai/rideranim", triggerAnimSound__10cRiderAnimUs);
#ifdef SKIP_ASM
void cRiderAnim::triggerAnimSound(unsigned short tag)
{
    if (Rider != 0) {
        gSSXAudio->PlayAniTag(Rider, tag);
    }
}
#endif

INCLUDE_ASM("ai/rideranim", mapAIDToGAD__C10cRiderAnim9tAIAnimID);
#ifdef SKIP_ASM
// Which animation data plays for an AI animation, for this rider's animation set.
tGameAnimDataID cRiderAnim::mapAIDToGAD(tAIAnimID anim) const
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
    return AIAnimEventMap->mapAIDToGAD(anim, filter);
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
void cRiderAnim::writeToReplayFrame(cReplayFramePtr* frame)
{
    // the base state up to the sequencer pointer, then each sequencer
    frame->write(reinterpret_cast<char*>(this), 0x50);
    for (int i = 0; i < kSEQR_Num; i++)
        Sequencer[i].writeToReplayFrame(frame);
}
#endif

INCLUDE_ASM("ai/rideranim", readFromReplayFrame__10cRiderAnimP15cReplayFramePtr);
#ifdef SKIP_ASM
void cRiderAnim::readFromReplayFrame(cReplayFramePtr* frame)
{
    frame->read(reinterpret_cast<char*>(this), 0x50);
    for (int i = 0; i < kSEQR_Num; i++) {
        Sequencer[i].expireAll();
        Sequencer[i].readFromReplayFrame(frame);
    }
}
#endif

