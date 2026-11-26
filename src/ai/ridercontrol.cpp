#include "common.h"
#include "ai/rider.h"
#include "be/beintcharacter.h"
#include "be/be.h"

INCLUDE_ASM("ai/ridercontrol", isChangeFakieGround__6cRider);

INCLUDE_ASM("ai/ridercontrol", isChangeFakieAir__6cRider);

INCLUDE_ASM("ai/ridercontrol", doChangeFakie__6cRider);

INCLUDE_ASM("ai/ridercontrol", doRailslideModeOrientation__6cRider);

INCLUDE_ASM("ai/ridercontrol", undoRailslideModeOrientation__6cRider);

INCLUDE_ASM("ai/ridercontrol", snapAxisIncrement__6cRiderRfT1ff);

INCLUDE_ASM("ai/ridercontrol", getStartGateKneeOffset__6cRider);
#ifdef SKIP_ASM
// How far the rider crouches at the start gate, from the character's scale.
float cRider::getStartGateKneeOffset()
{
    cBECharacterInterface* character = static_cast<cBECharacterInterface*>(cBE::getBE()->getInterface(kInt_Character));
    return character->getScale(AIIndex) * -90.0f + 75.0f;
}
#endif

INCLUDE_ASM("ai/ridercontrol", getStartGateHorizOffset__6cRider);
#ifdef SKIP_ASM
float cRider::getStartGateHorizOffset()
{
    cBECharacterInterface* character = static_cast<cBECharacterInterface*>(cBE::getBE()->getInterface(kInt_Character));
    return character->getScale(AIIndex) * 90.0f - 90.0f;
}
#endif

INCLUDE_ASM("ai/ridercontrol", checkForReaction__6cRider);

INCLUDE_ASM("ai/ridercontrol", checkForProximityAction__6cRider);

INCLUDE_ASM("ai/ridercontrol", checkForReset__6cRiderb10eAutoReset);

