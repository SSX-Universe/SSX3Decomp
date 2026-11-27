#include "common.h"
#include "object/modifierblock.h"
#include "bx/appman.h"
#include "bx/bxutil.h"
#include "eamath.h"

INCLUDE_ASM("object/texflipmodifier", __16cTexFlipModifierRC15tAddTexFlipDataP15tInstanceRecord);
#ifdef SKIP_ASM
cTexFlipModifier::cTexFlipModifier(const tAddTexFlipData& data, tInstanceRecord* instance)
{
    Instance = instance;
    TexIndex = 0;
    NumMaterials = 0;
    NumTexFlipMaterials = 0;
    Type = data.Type;
    Speed = data.Speed * (1.0f / cAppMan::getAppMan()->getTimerHz());
    Dir = data.Dir;
    Time = 0.0f;
    BaseSpeed = Speed;
    if (data.StartId < Time) {
        TexIndex = static_cast<int>(EA::Math::fCeil(frand(8.0f)));
    } else {
        TexIndex = data.StartId;
    }
    setupTexFlip();
}
#endif

INCLUDE_ASM("object/texflipmodifier", func_0035F1A8);

INCLUDE_ASM("object/texflipmodifier", setupTexFlip__16cTexFlipModifier);

INCLUDE_ASM("object/texflipmodifier", func_0035F378);

INCLUDE_ASM("object/texflipmodifier", func_0035F3A8);

INCLUDE_ASM("object/texflipmodifier", update__16cTexFlipModifier);

INCLUDE_ASM("object/texflipmodifier", signal__16cTexFlipModifierif);

