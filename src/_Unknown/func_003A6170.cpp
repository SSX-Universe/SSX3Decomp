#include "common.h"
#include "ui/uiprogress.h"

INCLUDE_ASM("_Unknown/func_003A6170", setBackgroundObject__11cUIProgressP8cUIThing);
#ifdef SKIP_ASM
void cUIProgress::setBackgroundObject(cUIThing* object)
{
    mpObjBackground = object;
}
#endif
