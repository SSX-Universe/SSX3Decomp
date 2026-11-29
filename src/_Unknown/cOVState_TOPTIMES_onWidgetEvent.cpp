#include "common.h"
#include "fe/ovstates.h"

INCLUDE_ASM("_Unknown/cOVState_TOPTIMES_onWidgetEvent", onWidgetEvent__17cOVState_TOPTIMESP8cUIThingUi);
#ifdef SKIP_ASM
void cOVState_TOPTIMES::onWidgetEvent(cUIThing* thing, unsigned int event)
{
    if (thing && event == 5) {
        handleNext(thing);
    }
}
#endif
