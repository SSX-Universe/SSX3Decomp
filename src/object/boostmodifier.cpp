#include "common.h"
#include "object/physicsmodifier.h"
#include "bx/appman.h"

INCLUDE_ASM("object/boostmodifier", __14cBoostModifierRC13tAddBoostDataP15tInstanceRecord);
#ifdef SKIP_ASM
cBoostModifier::cBoostModifier(const tAddBoostData& data, tInstanceRecord* instance)
{
    Instance = instance;
    Type = static_cast<short>(data.Type);
    BoostTime = static_cast<int>(data.BoostTime * cAppMan::getAppMan()->getTimerHz());
    Boost = t4Vector(data.BoostX, data.BoostY, data.BoostZ, 0.0f);
    MaxSpeed = data.MaxSpeed * 100.0f;
    Drag = data.Drag;
    Time = Type == 1 ? BoostTime : 0;
}
#endif

INCLUDE_ASM("object/boostmodifier", __14cBoostModifierP14cBxReplayFrame);

INCLUDE_ASM("object/boostmodifier", update__14cBoostModifier);

INCLUDE_ASM("object/boostmodifier", func_003429E0);

INCLUDE_ASM("object/boostmodifier", func_00342A88);

INCLUDE_ASM("object/boostmodifier", func_00342B80);

INCLUDE_ASM("object/boostmodifier", writeToReplayFrame__14cBoostModifierP14cBxReplayFrame);
