#include "common.h"
#include "realmem.h"
#include "object/keyframeanim.h"

INCLUDE_ASM("_Unknown/cAnimFrame_init", init__10cAnimFrame);
#ifdef SKIP_ASM
void cAnimFrame::init()
{
    MEM_fill(Unknown00, 0, sizeof(Unknown00));
    MEM_fill(Vals, 0, sizeof(Vals));
    AnimRecord = 0;
}
#endif
