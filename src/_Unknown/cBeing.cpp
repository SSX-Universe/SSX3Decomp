#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "being.h"
#endif
#include "ai/being.h"

// Out-of-line copies of the inlines in ai/being.h: cBeing's destructor and default virtuals (#pragma implementation).
INCLUDE_ASM("_Unknown/cBeing", _$_6cBeing);

INCLUDE_ASM("_Unknown/cBeing", getVelocity__6cBeing);

INCLUDE_ASM("_Unknown/cBeing", isIntersecting__C6cBeingP15tInstanceRecord);

INCLUDE_ASM("_Unknown/cBeing", applyBoost__6cBeingRC8t4Vector);

INCLUDE_ASM("_Unknown/cBeing", getPosition__6cBeing);

INCLUDE_ASM("_Unknown/cBeing", getTransform__6cBeing);

INCLUDE_ASM("_Unknown/cBeing", getAIIndex__C6cBeing);

INCLUDE_ASM("_Unknown/cBeing", isHuman__C6cBeing);

INCLUDE_ASM("_Unknown/cBeing", isComputer__C6cBeing);

INCLUDE_ASM("_Unknown/cBeing", transport__6cBeingRC8t4Matrix);

INCLUDE_ASM("_Unknown/cBeing", resetToPath__6cBeing);

INCLUDE_ASM("_Unknown/cBeing", initForMission__6cBeingRC8t4Matrix);

INCLUDE_ASM("_Unknown/cBeing", flagEventSpeedBoost__6cBeingf);

INCLUDE_ASM("_Unknown/cBeing", flagEventTrickBoost__6cBeingf);

INCLUDE_ASM("_Unknown/cBeing", flagEventTrickMultiplier__6cBeingf);
